#!/usr/bin/env bash
# Install or update self-hosted Umami analytics for cfromthegroundup.com
# (BUILD.md W9, decision D9). Run as root under the shared lock, from a
# checkout of this repository on the server:
#
#   /usr/local/sbin/with-deploy-lock site/deploy/umami/install.sh
#
# Idempotent. Creates, only where missing:
# - the system user `umami`
# - PostgreSQL 18 role and database `umami` (the role owns the database, so
#   Umami's own build can create its tables), reachable over 127.0.0.1 only
# - root-only /etc/web-apps/umami/umami.env (DATABASE_URL and APP_SECRET)
# Then builds the pinned Umami release (UMAMI_VERSION) as the `umami` user in
# /srv/www/umami/releases/<version>, points /srv/www/umami/current at it,
# installs umami.service and waits until the tracker script answers.
#
# Nothing else on the host changes: the site's Caddy file (deployed with the
# site) already passes /stats/script.js and /stats/api/send to port 4321.
# Umami's first build creates the login admin / umami, a password anyone can
# look up. This script replaces it with a random one before the service
# starts and keeps it in root-only /etc/web-apps/umami/admin-password
# (README.md, "Analytics").
set -Eeuo pipefail
here=$(cd "$(dirname "$0")" && pwd)
# shellcheck source=site/deploy/common.sh
source "$here/../common.sh"
require_lock

UMAMI_VERSION=v3.4.1
# Umami is built and run with the host's pinned web toolchain: Node 26 in
# /opt/node-26 and pnpm in /opt/pnpm (ubuntu-vm-backup, docs/web-platform.md).
# Umami's own build scripts call plain `pnpm`, so both are on the build PATH.
# v3.4.1 names pnpm 12.3.4 in `engines.pnpm`; the host's pnpm 12.18.0 installs
# its lockfile unchanged and builds it (checked 2026-11-21). When changing
# UMAMI_VERSION, check that release's `engines` against the host toolchain.
UMAMI_ROOT=/srv/www/umami
UMAMI_ENV_DIR=/etc/web-apps/umami
UMAMI_ENV=$UMAMI_ENV_DIR/umami.env
UMAMI_ADMIN=$UMAMI_ENV_DIR/admin-password
UMAMI_UNIT=/etc/systemd/system/umami.service
HBA=/etc/postgresql/18/main/pg_hba.conf
release=$UMAMI_ROOT/releases/$UMAMI_VERSION

psql_admin() { runuser -u postgres -- psql -X -v ON_ERROR_STOP=1 -q "$@"; }

# --- The port must be free, or already ours. ---------------------------------
if ss -Hltn "sport = :$UMAMI_PORT" | grep -q .; then
  systemctl is-active --quiet umami.service || die "port $UMAMI_PORT is taken by something other than umami.service"
fi

# --- System user. -------------------------------------------------------------
id umami >/dev/null 2>&1 || useradd --system --home-dir /nonexistent --shell /usr/sbin/nologin umami

# --- Credentials: keep existing ones. -----------------------------------------
install -d -o root -g root -m 0700 "$UMAMI_ENV_DIR"
password=$(sed -nE 's#^DATABASE_URL="?postgresql://umami:([^@]+)@.*#\1#p' "$UMAMI_ENV" 2>/dev/null || true)
secret=$(sed -nE 's#^APP_SECRET=##p' "$UMAMI_ENV" 2>/dev/null || true)
[[ -n $password ]] || password=$(openssl rand -hex 24)
[[ -n $secret ]] || secret=$(openssl rand -hex 32)
database_url="postgresql://umami:$password@127.0.0.1:5432/umami"

# --- Role and database. ---------------------------------------------------------
[[ $(psql_admin -At -c "select 1 from pg_roles where rolname = 'umami'") == 1 ]] || psql_admin -c 'create role umami login'
# The password goes in through stdin so it never appears in a process list.
psql_admin <<SQL
alter role umami with login password '$password';
SQL
if [[ $(psql_admin -At -c "select 1 from pg_database where datname = 'umami'") != 1 ]]; then
  psql_admin -c 'create database umami owner umami'
fi
psql_admin -d umami -c 'revoke all on database umami from public'

# --- pg_hba.conf: local TCP only, before the catch-all rejects. ----------------
if ! grep -qE '^host[[:space:]]+umami[[:space:]]+umami[[:space:]]' "$HBA"; then
  cp -a "$HBA" "/root/pg_hba.conf.before-umami-$(date -u +%Y%m%dT%H%M%SZ)"
  grep -qE '^host[[:space:]]+all[[:space:]]+all[[:space:]]+0\.0\.0\.0/0[[:space:]]+reject' "$HBA" || die "no catch-all reject line in $HBA to insert before"
  awk '
    !done && $1 == "host" && $2 == "all" && $3 == "all" && $4 == "0.0.0.0/0" && $5 == "reject" {
      print "host umami umami 127.0.0.1/32 scram-sha-256"
      done = 1
    }
    { print }
  ' "$HBA" > "$HBA.next"
  chown --reference="$HBA" "$HBA.next"
  chmod --reference="$HBA" "$HBA.next"
  mv -f "$HBA.next" "$HBA"
fi
[[ $(psql_admin -At -c "select count(*) from pg_hba_file_rules where error is not null") == 0 ]] || die "$HBA has errors (see pg_hba_file_rules); not reloading"
psql_admin -At -c 'select pg_reload_conf()' >/dev/null

# --- Environment file (root-only; systemd reads it as root). -------------------
umask 077
printf 'DATABASE_URL=%s\nAPP_SECRET=%s\n' "$database_url" "$secret" > "$UMAMI_ENV.next"
chmod 0600 "$UMAMI_ENV.next"
mv -f "$UMAMI_ENV.next" "$UMAMI_ENV"
umask 022

# --- Build the pinned release as the umami user. -------------------------------
install -d -o root -g root -m 0755 "$UMAMI_ROOT" "$UMAMI_ROOT/releases"
if [[ ! -f $release/.built ]]; then
  work=$UMAMI_ROOT/releases/.build-$UMAMI_VERSION
  rm -rf "$work"
  install -d -o umami -g umami -m 0750 "$work"
  # Run a build command as the umami user with a clean environment. The two
  # secrets are exported, never passed as arguments (`env NAME=value command`
  # would show them in /proc/<pid>/cmdline to every user on the host for the
  # whole build). The function body is a subshell, so nothing leaks back.
  runuser_bin=$(command -v runuser)
  as_umami() (
    # Unquoted on purpose: a list of variable names, with no spaces or globs.
    # shellcheck disable=SC2046
    unset $(compgen -e) 2>/dev/null || true
    export PATH=/opt/node-26/bin:/opt/pnpm:/usr/bin:/bin DISABLE_TELEMETRY=1
    export DATABASE_URL="$database_url" APP_SECRET="$secret"
    # runuser sets HOME to the account's (/nonexistent), so set it after.
    exec "$runuser_bin" -u umami -- env HOME="$work/.home" "$@"
  )
  as_umami git clone --quiet --depth 1 --branch "$UMAMI_VERSION" https://github.com/umami-software/umami.git "$work/app"
  # The first build creates Umami's tables, and the admin / umami login that
  # the "Admin login" step below replaces.
  ( cd "$work/app" && as_umami pnpm install --frozen-lockfile && as_umami pnpm build ) \
    || die "building Umami $UMAMI_VERSION failed; $work is kept for inspection"
  rm -rf "$work/app/.next/cache"
  ln -s /var/cache/umami "$work/app/.next/cache"
  touch "$work/app/.built"
  # Read-only for the service: root owns the code, the umami group may read it.
  chown -R root:umami "$work/app"
  chmod -R g+rX,o-rwx "$work/app"
  rm -rf "$release" "$work/.home"
  mv "$work/app" "$release"
  rmdir "$work"
fi
ln -sfn "releases/$UMAMI_VERSION" "$UMAMI_ROOT/current.next"
mv -Tf "$UMAMI_ROOT/current.next" "$UMAMI_ROOT/current"

# --- Admin login: never leave Umami's published default in place. ----------------
# Replace the password only while `umami` still works; one the maintainer chose
# is left alone. Umami stores a bcrypt hash (src/lib/password.ts), so its own
# bcryptjs checks the old hash and makes the new one, as the umami user. The
# new password reaches node on stdin and is kept in root-only $UMAMI_ADMIN: it
# is never an argument and never printed. A changed hash also ends every
# session opened with the old password (Umami binds its tokens to the hash).
admin_note='There is no admin login to check.'
current_hash=$(psql_admin -d umami -At -c "select password from \"user\" where username = 'admin' and deleted_at is null")
if [[ -n $current_hash ]]; then
  new_password=$(openssl rand -hex 16)
  # Prints the new hash, or nothing when the current password is not `umami`.
  new_hash=$(printf '%s\n%s\n' "$current_hash" "$new_password" | (
    cd "$release" && runuser -u umami -- /opt/node-26/bin/node --input-type=module -e '
      import { readFileSync } from "node:fs";
      import bcrypt from "bcryptjs";
      const [current, next] = readFileSync(0, "utf8").split("\n");
      if (bcrypt.compareSync("umami", current)) process.stdout.write(bcrypt.hashSync(next, 10));
    '
  )) || die 'could not check the Umami admin password (is bcryptjs still a dependency of this Umami version?)'
  if [[ -n $new_hash ]]; then
    [[ $new_hash =~ ^\$2[aby]\$10\$[./A-Za-z0-9]{53}$ ]] || die 'the new Umami admin hash is not a bcrypt hash; nothing was changed'
    # File first, then the database: a crash in between leaves the password
    # that is about to be set on disk, not lost.
    ( umask 077; printf '%s\n' "$new_password" > "$UMAMI_ADMIN.next" )
    updated=$(
      psql_admin -d umami -At <<SQL
update "user" set password = '$new_hash', updated_at = now()
  where username = 'admin' and password = '$current_hash' returning 1;
SQL
    )
    if [[ $updated != 1 ]]; then
      rm -f "$UMAMI_ADMIN.next"
      die 'the Umami admin password changed while this script ran; nothing was replaced'
    fi
    mv -f "$UMAMI_ADMIN.next" "$UMAMI_ADMIN"
    admin_note="The default admin password was replaced. The new one is in $UMAMI_ADMIN (root only)."
  else
    admin_note='The admin password is not the default; it was left alone.'
  fi
fi

# --- Service. ----------------------------------------------------------------------
install -m 0644 -o root -g root "$here/umami.service" "$UMAMI_UNIT"
systemctl daemon-reload
systemctl enable --quiet umami.service
systemctl restart umami.service
for _ in {1..60}; do
  if curl -fsS -o /dev/null --max-time 5 "http://127.0.0.1:$UMAMI_PORT/script.js"; then
    # The running service must refuse the published default (which is why it
    # may appear on this command line: it is not a secret).
    default_login=$(curl -s -o /dev/null -w '%{http_code}' --max-time 10 -H 'content-type: application/json' \
      -d '{"username":"admin","password":"umami"}' "http://127.0.0.1:$UMAMI_PORT/api/auth/login") || true
    [[ $default_login != 200 ]] || die 'Umami still accepts the default login admin / umami'
    [[ $default_login == 401 ]] || echo "Note: the default login answered $default_login, not 401; check it by hand (README.md, \"Analytics\")."
    echo "Umami $UMAMI_VERSION is running on 127.0.0.1:$UMAMI_PORT."
    echo "$admin_note"
    echo "Next: sign in over the SSH tunnel and add the website (README.md, \"Analytics\")."
    exit 0
  fi
  sleep 2
done
die "Umami did not answer on 127.0.0.1:$UMAMI_PORT (journalctl -u umami)"
