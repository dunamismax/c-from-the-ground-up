# BUILD.md

The roadmap and work record for `c-from-the-ground-up`, which is complete
at v2.0.0. Start with **Now**.
Read [AGENTS.md](AGENTS.md) for conventions and the verification workflow.

## Now

**The course is complete.** [v2.0.0](https://github.com/dunamismax/c-from-the-ground-up/releases/tag/v2.0.0),
released 2026-11-22, is the final release: 38 lessons in six parts, the
book mirror and https://cfromthegroundup.com. No new lessons or features are
planned. A review of the whole repository on 2026-11-30 found bugs and
hardening work, and the maintainer asked for all of it to be planned here:
that is [Phase R](#phase-r-review-follow-up-opened-2026-11-30), the open
work.

| | |
| --- | --- |
| **Status** | Complete at v2.0.0 (see the 2026-11-22 entry in the Decision log), with Phase R (review follow-up) done in code: R1 is done and applied on the server (R1.7 waits for a decision), and R2-R7 are done and deployed. Phase W's milestones W1-W7 are done; W9 is installed but switched off. |
| **Next step** | Nothing is planned. Phase R's only open item is R1.7, which waits for the maintainer (step 6 under [Needs the maintainer](#needs-the-maintainer)). Everything else is live. |
| **In progress** | Nothing. |
| **Optional maintainer steps** | None of these blocks anything; the site works fully without them. (1) Accounts: the GitHub OAuth app and `accounts.env` (W0); the steps are under "Accounts" in [`site/deploy/README.md`](site/deploy/README.md). R1 and R2 are done and deployed; R1.7 (step 6 below) is still open. (2) A manual screen-reader pass (W7). (3) Analytics: add the website in Umami over the SSH tunnel (runbook, "Analytics", steps 2-4), then commit `UMAMI_WEBSITE_ID` and deploy. (4) The steps under [Needs the maintainer](#needs-the-maintainer) in Phase R; the one that gates accounts is step 6 (the privacy page against the off-site backup's retention, R1.7). |
| **Live** | https://cfromthegroundup.com serves `fa199a6`, deployed 2026-11-30 at the maintainer's request: all of Phase R (R2-R7), Part 2's worked solutions being the newest. The earlier Phase R deploy's first attempt, `be5afb0`, stopped safely at the candidate check and was fixed forward in `08f939b` (Done log). Node 26.13.1, pnpm-built, `pg` driver. Umami v3.4.1 runs on the same host (127.0.0.1:4321) with analytics off on the site; its admin password is in `/etc/web-apps/umami/admin-password`. The backup script and unit are `8b6bec3`'s (root-only archives, 28-day retention). Accounts are off. |
| **`main`** | v2.0.0 plus Phase R: R1 (deploy scripts), R2 (site server hardening), R3 (interface corrections), R4 (lesson corrections), R5 (checks and CI), R6 (documentation) and R7 (curriculum, including the worked solutions for chapters 10-15), all live since `fa199a6`. `make verify GCC=gcc-16` green. |
| **Last updated** | 2026-11-30 |

### After 2.0

Phase R is the planned work. What else was not built is kept below, unticked,
as a record; it is not planned.

- **Exercise solutions for Parts 3-6** (chapters 16-38). Parts 1 and 2 have
  worked solutions (Part 2's were R7.3); the later chapters keep their
  "Try It Yourself" exercises without them.
- **Content expansion ideas** (a C23 lesson, CMake, `poll()` and Unix
  sockets, libsodium, cross-compilation) and **W8+** (quizzes,
  certificates, notes, offline, translations).
- **Yearly upkeep, if anyone picks the project up again:** the GitHub
  Actions versions ("CI upkeep"), the Compiler Explorer GCC pin (Ideas
  inbox), and the pinned tool versions in AGENTS.md.

### Milestones at a glance

| Milestone | Status |
| --- | --- |
| [R1. Production secrets and data retention](#r1-production-secrets-and-data-retention-sitedeploy) | Done and applied on the server; R1.7 needs a decision |
| [R2. Site server hardening](#r2-site-server-hardening-sitesrc-mostly-the-accounts-paths) | Done; deployed 2026-11-30 |
| [R3. Site interface corrections](#r3-site-interface-corrections) | Done; deployed 2026-11-30 |
| [R4. Lesson corrections](#r4-lesson-corrections) | Done |
| [R5. Checks and CI](#r5-checks-and-ci) | Done |
| [R6. Documentation](#r6-documentation) | Done |
| [R7. Curriculum improvements](#r7-curriculum-improvements-no-new-lessons) | Done; deployed 2026-11-30 |
| [W0. Inputs from the maintainer](#w0-inputs-from-the-maintainer-agents-ask-do-not-block-on-these) | Done, except the optional OAuth app |
| [W1. Scaffold the app](#w1-scaffold-the-app) | Done |
| [W2. Course content pipeline](#w2-course-content-pipeline) | Done |
| [W3. Design system and core pages](#w3-design-system-and-core-pages) | Done |
| [W4. Learner experience](#w4-learner-experience-no-accounts-yet) | Done |
| [W5. Production deployment](#w5-production-deployment) | Done |
| [W6. Accounts and synced progress](#w6-accounts-and-synced-progress-built-with-d7s-default) | Done in code; off in production (no OAuth app) |
| [W7. Launch](#w7-launch-and-make-the-site-the-front-door) | Done; the manual screen-reader pass was not run |
| [W9. Analytics](#w9-analytics-d9-self-hosted-umami) | Built and installed; off on the site (no website ID) |
| [W8+. Beyond parity](#w8-beyond-parity-triage-into-milestones-when-w7-is-done) | Not planned |

## How to work this file

1. **Orient.** Read **Now**, then run `git status --short` and
   `git log -5 --oneline`. Leave alone any changes in the tree that you did
   not make: another session may be working in this checkout.
2. **Choose.** The maintainer's request in chat comes first. Otherwise take
   **Next step**. Work Phase R's milestones in order (Phase W and the course
   content track are finished apart from the items they leave unticked as a
   record). Skip anything that waits on an open
   decision; where the decision has a stated **default**, build with the
   default and say so.
3. **Claim.** When sessions run in parallel, claim the item under
   **In progress** first, and stay out of the files another claim covers.
4. **Build and verify.** Each milestone lists what "done" means. Check it
   through the real entry point as well as the tests (see "Start and finish a
   session" in AGENTS.md), then run `make verify`.
5. **Record.** Tick the box (`- [x]`) in the same commit as the change, with a
   sentence on how it was verified. If you only partly finish, leave the box
   unchecked and add a `Remaining:` line saying exactly what is left. Add a
   short entry to the top of the **Done log**; the details belong in the
   commit body.
6. **Advance.** Update **Now**: next step, in progress, optional maintainer
   steps, live, and the date. When a milestone's "Done when" holds, set
   its **Status** line and its row in **Milestones at a glance**.

**Changing the plan.** You may split, add or reword unchecked items when real
work calls for it; say why in the commit body. Keep items concrete: name the
files, the lessons and what "done" looks like. Never delete a checked item; if
a regression undoes one, uncheck it and say why. Deleting unfinished work,
lowering a "Done when" or changing a settled decision needs the maintainer.

**New ideas** you are not doing now go in the **Ideas inbox** with one line of
context (what, where, why), never only in chat or a commit message.

**Decisions.** When the maintainer settles an open decision, move it to the
**Decision log** with the date and outcome, then turn its consequences into
backlog items. Decisions are numbered D1-D10: D1-D5 cover course content and
D6-D10 the website.

---

## Phase R: review follow-up (opened 2026-11-30)

A review of the whole repository on 2026-11-30 (lessons, checks and CI, the
site, the deploy scripts and the docs) found the work below. Every item was
checked again against the code at `145f911` before it was written here, and
each says how: **Reproduced** means a build or a tool showed the fault,
**Read** means the code was read and the fault follows from it. Claims from
the review that did not hold are under
[Checked and dropped](#checked-and-dropped), so nobody raises them again.

The course stays complete: nothing here adds a lesson, renames a file,
changes the stack, adds a dependency or settles a decision differently
(D1-D10). The work is corrections and hardening, plus R7, which improves
existing lessons and which the maintainer asked for on 2026-11-30 (Decision
log).

### How to work this phase

- Work the milestones in order. R1 and R2 come first because they concern
  production secrets and learner data; R2 must be finished before accounts
  are switched on. Items inside a milestone are independent unless one says
  otherwise, and one commit per item is the right size.
- **Start each fix with a check that fails without it** (AGENTS.md, "Start
  and finish a session"): a smoke-check assertion, a case in `tests/`, a
  `*.spec.ts` or an `*.e2e.ts`. Where no such check is possible the item
  says so; say it again in the Done log entry.
- A lesson change also needs `make format`, `make sync`, the chapter prose
  above `## Full Source`, the glossary if a term changed, and
  `make smoke-linux` and `make sanitize-linux` when includes, library calls
  or memory handling changed.
- The deploy scripts are changed and committed here, but **nothing reaches
  the server until the maintainer asks for a deploy** (AGENTS.md). An item
  whose code is done but not applied on `ubuntu-vm` stays unticked with a
  `Remaining:` line, and the step goes under "Needs the maintainer" below.
- Re-read the code before you start an item: line numbers are from
  `145f911` and move as other items land.

### Needs the maintainer

None of these blocks the code work.

1. **Umami's default login (R1.3): done 2026-11-30.** The maintainer asked
   for R1 to be applied; `umami/install.sh` replaced the password. To use
   the dashboard, open the SSH tunnel (runbook, "Analytics", step 2) and
   sign in as `admin` with `sudo cat /etc/web-apps/umami/admin-password`.
2. **Apply R1.1 and R1.2 on the server: done 2026-11-30** with
   `provision.sh`. One thing to know: `sawyer` can no longer read
   `/var/backups/cfromthegroundup`; use `sudo`.
3. **Decide whether to rotate credentials.** The nightly archives were
   readable by `sawyer` from 2026-11-20 (R1.1), and builds run third-party
   install scripts as `sawyer`. If that worries you, rotate the two database
   passwords (`provision.sh` keeps existing ones, so delete the two env
   files first) and, once accounts exist, `BETTER_AUTH_SECRET` and the
   GitHub client secret.
4. **GitHub: switch on private vulnerability reporting** (Settings, Code
   security) so `SECURITY.md` (R6.4) can point at it.
5. **Say whether outside pull requests are welcome** (R6.4). The default
   written into `CONTRIBUTING.md` is: issues for anything, small pull
   requests for corrections.
6. **Privacy page or off-site retention (R1.7).** The host's off-site
   backup keeps database snapshots for up to 24 months; `/privacy` promises
   30 days, on the server only. Say which of the two should change, before
   accounts are switched on.
7. **The other sites' archives.** `bin/site-backup` in `ubuntu-vm-backup`
   makes the same kind of archive (database dump plus `credentials.tar.gz`)
   `root:sawyer 0640` for the other sites it serves, with `0600` only for
   status-dunamismax. That is the host's repository, not this one, so
   nothing was changed there; R1.1's reasoning applies to it as well.

### Review milestones

#### R1. Production secrets and data retention (`site/deploy/`)

**Status:** done and applied on the server on 2026-11-30, except R1.7, which
waits for a decision.
None of the deploy scripts can run on a Mac, so each change was tested in an
Ubuntu container with the real `find`, `runuser`, `ps`, `systemd-analyze`,
PostgreSQL and bcryptjs; the tests are described per item and in the Done
log. Before starting, the host's contract and backup docs
(`docs/web-platform.md`, `docs/BACKUPS.md` and `bin/` in `ubuntu-vm-backup`)
were read; three items changed because of them (R1.1, R1.5 and the new R1.7).

- [x] **R1.1 Nightly archives are readable by `sawyer`.** Read:
      `cfromthegroundup-backup` puts `/etc/web-apps/cfromthegroundup` (the
      database passwords, and `accounts.env` once it exists) and a full
      database dump into each archive, then made it `root:sawyer 0640` in a
      `root:sawyer 0750` directory. Code done 2026-11-30: the script and
      `provision.sh` make the directory `root:root 0700` and every archive
      `0600`, and both correct the archives already there. The host's own
      backup does not need the group: `bin/backup` runs as root and dumps
      every database itself. Tested in a container: a `root:sawyer 0750`
      directory of `0640` archives came out `root:root`, `0700` and `0600`.
      Applied 2026-11-30: `provision.sh` ran on the server at `8b6bec3`
      (it kept both passwords and rewrote the env files byte for byte,
      checked beforehand). The directory is `root:root 0700`, all 42
      existing files went from `root:sawyer 0640` to `root:root 0600`, and
      `sawyer` can no longer list it. The job was then started once by hand
      under its systemd sandbox: it succeeded, and the new archive and its
      checksum file are `root:root 0600`.
- [x] **R1.2 Pre-migration dumps are never deleted.** Read: `cutover.sh`
      writes `/var/backups/cfromthegroundup.com/pre-migrate-<commit>.dump`
      on every deploy and nothing removed them (the host's
      `server-disk-cleanup` does not touch `/var/backups`), while `/privacy`
      promises that a deleted account leaves the backups within 30 days.
      Code done 2026-11-30: the nightly script deletes archives and
      pre-migration dumps with `-mtime +27` (see the Decision log for why
      27), the backup unit may write to the dump directory, and
      `provision.sh` creates it root-only. Tested in a container with files
      dated by `touch -d`: an archive of 28 days and an hour and a dump of
      29 days were deleted; an archive of 27 days 23 hours, a 27-day dump
      and files with other names were kept. Applied 2026-11-30 with R1.1: the
      installed script and unit are the new ones, and the hand-started run
      could write to both directories. Nothing on the server is 28 days old
      yet (the oldest archive is from 2026-11-20, the one dump from
      2026-11-21), so the first live deletion is due with the run of
      2026-12-19; look at both directories after that date.
- [x] **R1.3 Umami is installed with its default login.** Code done
      2026-11-30: `umami/install.sh` replaces the password with a random one
      before the service starts, only while `umami` still works, keeps it in
      root-only `/etc/web-apps/umami/admin-password`, and ends by checking
      that the running service refuses `admin` / `umami`. Umami v3.4.1
      stores a bcrypt hash made by bcryptjs (`src/lib/password.ts`) and
      binds its tokens to the hash, so the change also ends sessions opened
      with the default. The script uses the release's own bcryptjs, as the
      `umami` user, with the password on stdin. Tested by running the
      script's "Admin login" block in a container against PostgreSQL, the
      row Umami's first migration inserts and bcryptjs 3.0.3: the default
      stopped working, the password in the file worked, the file was
      `root:root 0600`, a second run left a non-default password alone, and
      a missing admin row was reported. Applied 2026-11-30: `install.sh` ran on
      the server at `8b6bec3` against the existing v3.4.1 release (no
      rebuild) and reported "The default admin password was replaced".
      Checked afterwards on the server: `admin` / `umami` answers 401, the
      password in `/etc/web-apps/umami/admin-password` (`root:root 0600`)
      answers 200, `/stats/script.js` answers 200 through Caddy, and the
      site's `/healthz` is unchanged. Not tested: the block as part of a
      first-time build from an empty database.
- [x] **R1.4 Secrets on command lines.** Done 2026-11-30. `provision.sh`
      checked its logins with `env "DATABASE_URL=..." ... psql "$DATABASE_URL"`
      and `as_umami` in `umami/install.sh` passed `DATABASE_URL` and
      `APP_SECRET` as arguments to `env` for the whole build, against the
      host contract ("never pass a secret on a command line").
      `provision.sh` now gives psql the password as `PGPASSWORD`, and
      `as_umami` exports the two secrets from a subshell with an otherwise
      empty environment. Tested in a container with real `runuser` and `ps`:
      the old forms showed the secret in 1 and 2 process lines, the new
      ones in none, and the command still ran as `umami` / `nobody` with the
      same variables, `HOME`, working directory and exit status.
- [x] **R1.5 `cutover.sh` loose ends.** Done 2026-11-30. (a) Step 5 now
      checks a copy of the new unit with `systemd-analyze verify` before it
      replaces the installed one (the contract's verify after `install`
      stays). Tested with systemd 255 in a container: the real unit passes,
      and one whose `ExecStart` binary is missing is refused with the
      installed unit untouched. (b) The exit trap stops and removes the
      candidate unit, `HUP` / `INT` / `TERM` go through the same trap, and
      step 4 first clears a candidate a killed cutover left behind. Tested
      with a stub `systemctl`: after `die`, a failing command, `SIGTERM` and
      a normal run the unit file is gone. The next real deploy is the first
      live run of both. (c) Dropped: the host already prunes releases
      (`server-disk-cleanup` keeps the newest five) and `~/web-work` (14
      days), as the contract says.
- [x] **R1.6 Run shellcheck on the deploy scripts, in CI.** Done
      2026-11-30. SC1087 at `provision.sh:63` and SC1090 at `prepare.sh:41`
      are fixed. `make check-shell` (part of `make verify`, and a step of
      CI's `mdbook` job) runs shellcheck on the deploy scripts at severity
      `warning` and on `scripts/*.sh` at severity `error`. It failed on the
      old `provision.sh` and passes now (shellcheck 0.11.0).
- [ ] **R1.7 The privacy page does not match the host's off-site backup.**
      Found 2026-11-30 while reading the host's `docs/BACKUPS.md`: its daily
      job puts a dump of every database, this one included, into a restic
      repository in a Backblaze B2 bucket and keeps 30 daily, 12 weekly and
      24 monthly snapshots. `/privacy` says backups are "on the same server"
      and "kept for 30 days", and that a deleted account is gone from them
      "within 30 days". True of the site's own archives (now 28 days, so
      "kept for 30 days" wants rewording too); not true of the off-site
      copy, where a deleted learner's rows would stay for up to two years.
      No learner data exists while accounts are off. This needs the
      maintainer (step 6 under "Needs the maintainer"): either the privacy
      page says what the host does, or the host's retention for this
      database changes. Default, if the maintainer only says "fix the
      page": describe the encrypted off-site copy and its two-year
      retention in "Where it is kept" and "Getting or deleting your data".
      Do it before accounts are switched on.
- **Done when:** no archive or dump holding credentials or learner data is
  readable by anyone but root, every copy of the database is gone when the
  privacy page says it is, Umami never runs with a published password, and
  shellcheck gates the deploy scripts.

#### R2. Site server hardening (`site/src`, mostly the accounts paths)

**Status:** done 2026-11-30 and deployed with `08f939b` the same day
(accounts are off, so none of it was exploitable before). Each fix started with a check that failed against
the old code; how each was shown is under the item.

- [x] **R2.1 `/api/progress` accepts lesson slugs that do not exist.** Read:
      `progress-schema.ts:7` checks only the shape `NN-name`, and `applyOps`
      (`progress.ts`) inserts whatever passes, so a signed-in client can
      fill `app.lesson_progress` with made-up rows (50 per request, 120
      requests a minute). Fix: accept only the course's real slugs. The
      production server has no repository to read, so produce the list at
      build time (for example a generated module the validator imports),
      and keep the validator server-only. Check: a spec that `99-nope` is
      rejected with 400 for `POST` and `PUT`, and an e2e that a real slug
      still works.
      Done 2026-11-30: `lesson-slugs.ts` inlines `src/SUMMARY.md` at build
      time (Vite `?raw`; it lands in the progress endpoint's server chunk
      only) and parses it with the content loader's `parseSummary`; the
      schema accepts only those slugs. `progress-schema.spec.ts` checks the
      list against `src/chapters/` and that `99-nope` gets 400 through
      `readBody` for every op type and for both `completed` and
      `lastViewed` in a `PUT`; its two refusal cases failed against the old
      schema. The account e2e test now posts and puts `99-nope` (400) and
      still completes `01-hello-world` (200).
- [x] **R2.2 Rate limiter gaps.** Read, in `rate-limit.ts` and
      `hooks.server.ts`: (a) `take()` re-sets an expired key without
      deleting it first (lines 19-23), so the key keeps its old place in
      the `Map` and `#prune`'s "oldest first" loop can evict a window that
      was just renewed: delete before set, with a spec that fills the
      limiter to `maxKeys` and shows a renewed key surviving. (b) Keys are
      whole addresses, and one IPv6 customer holds a /64: key IPv6 clients
      by their /64 prefix (see what Better Auth's own limiter does). (c)
      Only writes are limited (`hooks.server.ts:32`): `GET /healthz` runs
      `select 1` for anyone, on every request, and `GET /api/account/export`
      runs four queries per call for a signed-in learner. Cache the health
      result for a second or two (the cutover's exact-body check must still
      pass) and give reads under `/api/` a limit of their own.
      Done 2026-11-30. (a) `take()` deletes an expired key before setting
      it; the new spec (a renewed window survives when the full limiter
      drops its oldest) failed with only that line removed. (b)
      `clientKey()` counts IPv4 addresses one by one, IPv6 by /64 (Better
      Auth's default too, `ipv6Subnet`), and `::ffff:a.b.c.d` as the IPv4
      address; specs cover compressed, uppercase, zone-id and hex-mapped
      forms. (c) `/healthz` shares one `select 1` per two seconds
      (`shareResult` in `health.ts`, specs for sharing a run in progress,
      expiry and not keeping a failure); the body is unchanged and the
      deploy's `get()` retries for 45 s, so its checks still pass. Reads
      under `/api/` get 300 a minute per client, writes keep 120. The whole
      e2e suite (74 tests, all from one address) stays under both.
      Fixed 2026-11-30 after the first deploy attempt (`be5afb0`) stopped at
      the candidate check: production sets `ADDRESS_HEADER=X-Forwarded-For`,
      and `getClientAddress()` throws for a request without it, as the
      deploy's own checks send. Before R2 only writes asked for the address;
      the read limit made `GET /api/account` a 500. The hook now counts such
      requests under one `unknown` key. `startup.e2e.ts` starts the build
      with production's `ADDRESS_HEADER` and requests `/api/account` without
      the header (500 before the fix, 200 after).
- [x] **R2.3 A partial `accounts.env` does not stop the server at startup.**
      Read: `getAuth()` (`auth.ts:27-30`) calls `resolveAccounts` on the
      first `/api/` request, so with one variable missing the server starts,
      `/healthz` answers 200 and every `/api/` request is a 500. The comment
      in `auth-options.ts`, AGENTS.md ("a partial set fails at startup") and
      the runbook (`site/deploy/README.md:143`) all say "at startup". A
      deploy does catch it, because `smoke_app` requests `/api/account` from
      the candidate. Fix: resolve the configuration when the server starts
      (an `init` hook or module scope, guarded by `!building`) so the
      process exits with the message; check it with a test that starts the
      built server with three of the four variables.
      Done 2026-11-30: `hooks.server.ts` exports an `init` hook that creates
      the auth instance (`!building`); adapter-node awaits it before it
      listens. `startup.e2e.ts` starts `node build` with each three-of-four
      set (exits non-zero with `resolveAccounts`' message, never listens)
      and with all four (listens). With the hook's one line removed the
      three-of-four test failed. The docs already said "at startup"; they are
      now true, and AGENTS.md names the hook and the test.
- [x] **R2.4 The account export leaves out stored columns.** Read: the
      `user` table has `image` and `email_verified` (`schema.ts:25-26`);
      `api/account/export/+server.ts:15-21` selects neither, and `/privacy`
      says the download is everything stored. Default: stop storing the
      GitHub avatar URL, which nothing displays (map it to null in Better
      Auth's profile mapping; check the current docs), and export
      `emailVerified`. Otherwise export both and name the avatar on
      `/privacy`. Check: a spec that fails when a non-secret column of
      `user`, `account` or `session` is missing from the export.
      Done 2026-11-30 with the default. The GitHub provider's
      `mapProfileToUser` returns `{ image: undefined }` (Better Auth 1.7's
      type allows `string | undefined`, not `null`; the provider spreads it
      over `image: avatar_url`, so the column stays NULL). The export now
      takes each table's columns from the schema minus named secrets
      (`account-export.ts`: the session token, the three OAuth tokens and
      the unused password column), so `emailVerified`, `image`, the
      accounts' token expiry dates and the row ids are in it.
      `account-export.spec.ts` compares the exported columns with every
      column of `user`, `account` and `session` minus a list of secrets it
      keeps itself, so a new column fails it until someone decides. The
      account e2e test checks the download has `emailVerified: true` and
      `image: null`. `/privacy` needed no change: it never listed the
      avatar.
- [x] **R2.5 Synced-progress edge cases** in
      `src/lib/progress/account-backend.ts`. Read, not reproduced: write
      the failing spec for each in `account-backend.spec.ts` first, and
      drop any that cannot be made to fail. (a) `write()` diffs against
      `local.read()` (line 214); when localStorage is blocked or full that
      is always empty, so an "incomplete" op is never sent: keep the last
      snapshot in memory as the base. (b) `send()` (lines 160-174) fires
      requests without waiting for the one before, so a quick complete and
      un-complete can reach the server in the other order: send them one
      after another. (c) Signing out while the first merge is in flight
      lets the `ready` handler (lines 187-199) write the old learner's
      snapshot back into localStorage after `clearLocalProgress`: give the
      backend a way to be cancelled.
      Done 2026-11-30; all three failed first in `account-backend.spec.ts`,
      for the reason given. (a) The backend keeps the last snapshot in
      memory (updated by its own writes, the account's answers and other
      tabs' storage events) and diffs against that. (b) Operations go
      through an outbox, one request at a time and at most 50 per request
      (the server's limit); the spec holds the first request and checks
      the second waits. (c) `ProgressBackend` has an optional `close()`,
      which the progress store calls on the old backend when it connects a
      new one (sign-out, account deletion); a closed backend writes nothing
      to storage or the network. A new e2e test holds the first `PUT`, signs
      out, then answers it with progress: against the old code that
      progress landed in localStorage; now it does not.
- **Done when:** the unit and e2e suites cover each case above with accounts
  on, and the docs describe the startup behaviour the code has.

#### R3. Site interface corrections

**Status:** done 2026-11-30; deployed with `08f939b`. Each item has an e2e
or unit test that failed against the old code (8 new e2e tests were run
against the old components and all failed; the print and copy-button tests
against the old `app.css` and setup page). The setup page, whose layout
changed, was checked against `node build` at phone width in both themes.

- [x] **R3.1 "Five parts" in a six-part course.** Read:
      `routes/lessons/+page.svelte:23` says "Five parts, taken in order"
      seven lines under a description that says six; `routes/about/
      +page.svelte:18-20` ends the course at the text adventure and leaves
      out Part 6; `routes/home.e2e.ts:10` only looks for parts 1-5. Take
      the number from `data.parts.length` so it cannot go stale again, and
      make the e2e test check every part the course has.
      Done 2026-11-30: `countWord()` in `#lib/text.js` spells the count; the
      lessons page (heading and description) and the home page take it
      from `data.parts.length`. The about page now ends the course with
      Part 6. `home.e2e.ts` reads the number of parts from `src/SUMMARY.md`
      and checks the home page, `/lessons` and `/about` against it.
- [x] **R3.2 "On this page" stops following after moving between lessons.**
      Read: `TableOfContents.svelte:9-23` creates its
      `IntersectionObserver` in `onMount`, but going from one lesson to the
      next (PrevNext, the sidebar, `j` / `k`) reuses the component with new
      `entries`, so it keeps watching the previous lesson's headings. Use
      an `$effect` that depends on `entries`. Also: the lesson page renders
      the component twice (`routes/lessons/[slug]/+page.svelte:78` and
      `:134`), so `id="toc-heading"` is in the document twice and the
      phone layout shows "On this page" twice (the `<summary>` and the
      heading): give each instance its own id and let the phone one hide
      its heading. Check: an e2e that opens lesson 1, follows "next",
      scrolls, and finds `aria-current="location"` on a heading of lesson
      2; and one that finds no duplicate ids on a lesson page.
      Done 2026-11-30: the observer lives in an `$effect` on `entries`;
      each instance's heading id comes from `$props.id()`, and the phone
      copy (`heading={false}`) is labelled with `aria-label` instead of
      repeating "On this page". Both tests are in
      `routes/lessons/lesson-page.e2e.ts` (the duplicate-id one on lessons
      1, 26 and 31). `lessons.e2e.ts` found the TOC by the old fixed id and
      now finds it by name.
- [x] **R3.3 Interface state survives a lesson-to-lesson move.** Read: the
      same reuse leaves the phone "Course contents" panel open
      (`CourseSidebar.svelte:9`), the phone "On this page" `<details>` open,
      and "Try it online" showing its failure message
      (`TryOnline.svelte:8`) on the next lesson. Reset them when the slug
      changes. Check: an e2e at phone width that opens the outline, taps
      another lesson and finds it closed.
      Done 2026-11-30: `CourseSidebar` and `TryOnline` reset their state in
      an `$effect.pre` on the lesson; the phone `<details>` is inside a
      `{#key lesson.slug}`. Three phone-width e2e tests (outline, "On this
      page", a failed "Try it online") each failed on the old code.
- [x] **R3.4 "Try it online" can wait forever.** Read: neither the fetch of
      the lesson file (`TryOnline.svelte:18`) nor the shortener call
      (`compiler-explorer.ts:50`) has a timeout, so a stalled request
      leaves the button disabled on "Opening Compiler Explorer..." and a
      blank tab open. Add `AbortSignal.timeout(...)` to both, and use the
      new tab only if it is still open (`tab && !tab.closed`, line 21).
      Check: a spec with a fetcher that never answers.
      Done 2026-11-30: `lessonLink()` in `compiler-explorer.ts` fetches the
      file and calls the shortener under one `AbortSignal.timeout` (15 s);
      `TryOnline` uses the tab only while it is open, the current page only
      when the pop-up was blocked, and does nothing when the learner closed
      the tab. Specs: a fetcher that never answers, for the file and for
      the shortener, rejects.
- [x] **R3.5 Invalid nesting in `LessonCard.svelte`.** Read: line 29 wraps
      `<LessonBadges>`, which renders a `<ul>` (`LessonBadges.svelte:45`),
      in a `<span>`. A list may not sit inside a span; Svelte does not
      notice because the two are in different components. Use `<div>`s
      inside the link. Check: an e2e assertion that no `span` on `/lessons`
      contains a `ul`.
      Done 2026-11-30, checked on `/lessons` and `/parts/4` (Part 1's cards
      have no badges, so no list).
- [x] **R3.6 Small improvements.** (a) Search covers only lessons
      (`routes/search-index.json/+server.ts` loops over `course.lessons`):
      index `/glossary` (one entry per term) and `/setup` too, and teach
      `SearchDialog.svelte` to link to them. (b) The shell blocks on
      `/setup` are bare `<pre>` elements (`routes/setup/+page.svelte:28`)
      without the copy button every lesson command has. (c) There are no
      print styles: add a small `@media print` block to `app.css` that
      hides the header, sidebars and buttons and prints code dark-on-white,
      so a lesson prints or saves to PDF cleanly.
      Done 2026-11-30. (a) Search documents now carry their page path and a
      label; the glossary is indexed one document per term (each term's
      `<li>` gets an id, `term-<slug>`, from `renderMarkdownPage`) and the
      site's `/setup` page, which is Svelte rather than `src/setup.md`, is
      indexed from its own prerendered HTML, one document per `<h2 id>`
      section (`html-sections.ts`). The dialog says "Search the course".
      (b) The setup page's command blocks use the lesson pages' layout and
      `CopyButton`; `.prose pre` no longer styles a `pre` inside
      `.not-prose`, which had drawn a second frame. (c) `@media print` in
      `app.css`: light tokens in both themes, the site header, footer,
      sidebars, navigation, dialogs and buttons hidden, code black on
      white and wrapped. Tests: search lands on `/glossary#term-bitmask`
      and `/setup#macos`; every setup command has a copy button that copies
      it; in print media a dark-theme lesson has no visible button and
      white code with black tokens. Specs for term anchors and the HTML
      splitter.
- **Done when:** every item has its test, and `make site-verify` and
  `make site-e2e` pass.

#### R4. Lesson corrections

**Status:** done 2026-11-30. `make verify GCC=gcc-16`, `make smoke-linux`
(GCC and Clang) and `make sanitize-linux` (209 runs, MemorySanitizer
included) pass. The lessons reach the site with its next deploy and the
book with the next push.

- [x] **R4.1 Lesson 17 drops the last record of a file with no final
      newline.** Reproduced: with `students.db` holding
      `1,Ann,3.00\n2,Bob,3.50` (no `\n` at the end), "Load" prints
      "Successfully loaded 1 record(s)" and "Skipped 1 invalid record(s)".
      `read_line_from_stream` (lines 161-182) treats any line without `\n`
      as too long; lessons 34 and 35 check `feof(stream)` first. Do the
      same here. Check: that file in `run_student_record_checks`, expecting
      2 records.
      Done 2026-11-30: a line without `\n` is complete when `feof` is true;
      the reader also stops at once when `feof` or `ferror` is already set
      (clang-tidy's `unix.Stream` flagged reading again after the end, once
      R4.9 removed what had hidden that path). The lesson explains both
      functions where they first appear; chapter 17's prose and the
      glossary have them. The new check failed on the old lesson ("loaded
      1", "Skipped 1").
- [x] **R4.2 Lesson 17 accepts `nan` as a GPA.** Reproduced: entering `nan`
      prints "Student added successfully." and saves `42,Jane Doe,nan`.
      `strtod` parses it, and `gpa < 0.0 || gpa > 4.0` is false for a NaN.
      Write the range check so a NaN fails it (`!(gpa >= 0.0 && gpa <=
      4.0)`), in the interactive path and in `parse_student_record` (line
      319), with a comment saying why it is written that way. Check: `nan`
      and `inf` in `run_student_record_checks`.
      Done 2026-11-30, in both places, with NOT A NUMBER explained in the
      lesson, the chapter prose and the glossary. The check types `nan`,
      `NAN`, `inf` and `-inf` and loads a file with `nan` and `inf` GPAs;
      the old lesson added the `nan` record.
- [x] **R4.3 Lesson 17 dead code.** Read: `clear_input_buffer` is declared
      (line 67) and defined (line 152) and never called; and the
      `strchr(first_comma + 1, ',')` test at line 309 cannot be true,
      because line 295 already rejected a third comma and the second one
      is now a `\0`. Remove both and any prose in chapter 17 about them.
      Done 2026-11-30; the chapter prose mentioned neither. Nothing can
      fail first for dead code: the smoke check and `make tidy` pass.
- [x] **R4.4 Lesson 25 uses `strtol` without checking `errno`.** Read:
      `parse_line_number` (lines 218-231) relies on `value > INT_MAX` to
      catch overflow. That works where `long` is 64 bits; on a 32-bit
      system (a 32-bit Raspberry Pi OS, for one) an overflowing input
      comes back as `LONG_MAX`, which equals `INT_MAX`, and is accepted.
      Set `errno = 0` and test `errno == ERANGE`, as lesson 17's
      `parse_int_value` and lesson 26's client do. (Lesson 15, which the
      comment cites, gets away without it only because its own range is
      small.) No failing-first check is possible on a 64-bit host;
      `run_text_editor_check` must still pass.
      Done 2026-11-30: `errno = 0` before `strtol` and `errno == ERANGE`
      in the test, with a comment on why `value > INT_MAX` alone fails
      where `long` is 32 bits. Shown on real 32-bit Linux after all
      (`i386/debian:stable-slim` in Docker, `long` 32 bits, GCC): typing
      `d 99999999999`, the old lesson parsed it as a number and only
      complained that the line did not exist; the new one answers
      "'99999999999' is not a valid line number". `run_text_editor_check`
      passes.
- [x] **R4.5 Lesson 28: use-after-free when a key is updated with its own
      value.** Reproduced under AddressSanitizer:
      `ht_insert(ht, "name", ht_search(ht, "name"))` reports
      heap-use-after-free in `copy_string`, called from `ht_insert` line
      218, because line 217 frees the old value before copying the new
      one. Copy first, then free, and say why in the comment. Check: that
      call as a new case in `tests/test_hash_table.c`.
      Done 2026-11-30. The new case reproduced the heap-use-after-free
      under ASan against the old lesson and passes now (12 checks).
- [x] **R4.6 Lesson 29's example does not print what a reader expects.**
      Reproduced: `echo "Hello from my own shell!"` (line 219, and chapter
      29's synced listing) prints the quote marks, because the lesson's
      `strtok` parser splits on spaces and knows nothing about quoting.
      Keep the example and say so (it is a good one-line lesson in what a
      real shell does for you), or drop the quotes. Add the command to
      `run_tiny_shell_check`.
      Done 2026-11-30: kept, with a comment under the example and a
      paragraph in chapter 29's prose on what quoting is and that TinyShell
      does not do it. The smoke check runs the command and expects the
      quote marks in the output, as the comment now says.
- [x] **R4.7 Lesson 35's status line keeps old characters.** Read:
      `ui_draw` (lines 744-748) redraws the status window without
      `werase`, though it erases the input and main windows just below, so
      going from room 10 to room 1 leaves "Room 10" on screen. The sample
      map's ids are single digits, so the lesson's own run does not show
      it. Add `werase(game->status_win)`. Check, if the pseudo-terminal log
      allows a reliable assertion: a map with rooms 10 and 1 in the
      sanitizer check's terminal run; otherwise say so in the Done log.
      Done 2026-11-30 without a new check: the pseudo-terminal log is raw
      ncurses output, which redraws only changed cells, so "a 0 is left
      over" has no stable byte pattern to assert on. Lesson 35 still runs
      in the pseudo-terminal under the sanitizers.
- [x] **R4.8 Lesson 26's server cannot be restarted at once, and prints
      addresses with `inet_ntoa`.** Read: there is no `SO_REUSEADDR`, so a
      learner who stops the server and starts it again right after a
      client connected gets "Address already in use"; and line 158 uses
      `inet_ntoa` (IPv4 only, returns a shared static buffer) while the
      client teaches `inet_pton`. Add `setsockopt(..., SO_REUSEADDR, ...)`
      before `bind` with a comment on what it is for, and print with
      `inet_ntop`. Update chapter 26's prose and the glossary. Check: the
      smoke check's socket test starts the server twice in a row on one
      port (run it with `make smoke-linux`, where the wait is real).
      Done 2026-11-30. The restart check failed on the old server on macOS
      too ("Bind failed: Address already in use") and passes on macOS and
      under `make smoke-linux` (GCC and Clang). It also checks the address
      printed is `127.0.0.1`. Chapter 26's server prose shows the
      `setsockopt` line and explains `inet_ntop`; the glossary has
      `SO_REUSEADDR`, TIME_WAIT and `inet_ntop()`/`inet_pton()`.
- [x] **R4.9 Turn `clang-analyzer-security.ArrayBound` back on.** Read:
      `.clang-tidy` switches the check off for every file because of one
      idiom, an index taken from `strcspn`, in three places: lesson 17
      line 172, lesson 25 line 110 and lesson 35 line 159. Lessons 25 and
      34 already find the newline with `strchr` elsewhere. Rewrite the
      three, remove the exclusion and its comment, and run `make tidy` with
      clang-tidy 23. If it still reports something that is not a bug, keep
      the exclusion and correct the comment to say what really needs it.
      Do this after R4.1, which changes the same function in lesson 17.
      Done 2026-11-30, keeping the exclusion. With the check on, clang-tidy
      23 reported lessons 17 and 35 (the `strcspn` index; lesson 25's was
      not reported) and lesson 30's `file_buffer[chunk_start - 1]`, which
      is in bounds (`chunk_start` is at most 3/4 of the file size and the
      code checks `chunk_start > 0`). Lessons 17 and 35 now find the
      newline with `strchr`; lesson 25's one-line `strcspn` stays, as it is
      not reported. `.clang-tidy` keeps the check off, and its comment now
      names lesson 30's index as the reason.
- **Done when:** each lesson does what its comments say, the new checks fail
  against the old lessons, and `make verify`, `make smoke-linux` and
  `make sanitize-linux` pass.

#### R5. Checks and CI

**Status:** done 2026-11-30. `make verify GCC=gcc-16` passes and
`actionlint` accepts the workflows; the new deploy trigger and the audit
job run for the first time on GitHub after this push.

- [x] **R5.1 The sanitizer check can skip lesson 26 where nothing may be
      skipped.** Read: `run_socket_pair` (`scripts/sanitizer_check.sh:242-281`)
      treats a server that exits early as "port in use", never reads that
      run's log, and after five tries prints "Skipping lesson 26" and
      returns 0, even under `SANITIZERS_REQUIRED=1`. A server that crashes
      at startup with a sanitizer report therefore passes. Fix: when the
      server has exited, fail on status 86 or a report in its log, and end
      with `skip_or_fail`. Prove it on a scratch copy of the server with an
      overflow before `listen`.
      Done 2026-11-30: a server that exits early is now waited for and its
      log read; a sanitizer report, status 86 or a signal fails, "Address
      already in use" tries another port, "Operation not permitted" stops
      trying, anything else fails, and giving up goes through
      `skip_or_fail`. Proved with an out-of-bounds write put before
      `listen` (then removed): the old script printed "Skipping lesson 26"
      and passed, the new one fails with UBSan's report.
- [x] **R5.2 Lesson 31's program is built and never run.** Read:
      `scripts/smoke_check.sh:795-799` builds `31_project_main`, tests that
      the file exists and runs `make clean`; `sanitizer_check.sh:337` and
      `:346` glob `"$P5"/*.c`, which does not reach
      `31_make_files_for_multi_file_projects/`. Run the program in the
      smoke check and assert on its output, and build and run it with the
      sanitizer flags too (through its own Makefile with `CC` and `CFLAGS`
      set).
      Done 2026-11-30. The smoke check runs `31_project_main` and asserts
      on its three lines; the sanitizer check builds a copy of the
      directory with its Makefile (`CFLAGS` carries the sanitizer flags,
      and the Makefile links with them) and runs it as a case. Proved with
      an out-of-bounds write put into `helper.c` (then removed): the new
      case reported it.
- [x] **R5.3 `.clangd` uses a different standard from the course.** Read:
      line 9 is `-std=c23`, while the lessons teach `-std=c17` (D1) and
      CI's first pass compiles with it, so an editor accepts C23-only code
      that CI then rejects, against the file's own comment. Use
      `-std=c17` and fix the comment.
      Done 2026-11-30. No test is possible for an editor setting.
- [x] **R5.4 `scripts/pty_run.py` races and can die with a traceback.**
      Read: the window size is set from the parent after `pty.fork()`
      (line 64), so the child can reach `initscr()` before the terminal is
      80x24; and `os.write` at line 78 is not guarded, so typing at a
      child that has already crashed raises `OSError` instead of reporting
      the child's status and log. Set the size before the child execs
      (open the pty first, or set it in the child), and treat a failed
      write as "the child is gone".
      Done 2026-11-30, without a failing check: neither fault could be made
      to happen. The child saw 80x24 in 30 of 30 runs on macOS and in a
      Linux container with the old script, and a write to a terminal the
      child had closed did not raise. The child now sets the size on its
      own terminal before `execvp`, and a failed write stops the typing
      and reports the child's status. Both still behave on macOS and
      Linux, and lessons 33 and 35 run under it in the sanitizer check.
- [x] **R5.5 The book is published without waiting for `verify`.** Read:
      `deploy.yml` runs on every push to `main` alongside `verify.yml`,
      does not run `scripts/check_book_links.py`, and sets
      `cancel-in-progress: true` on the Pages group (lines 18-20), which
      can cancel a deployment half way; GitHub's own Pages workflows use
      `false`. Publish only after `verify` succeeds on `main` (a
      `workflow_run` trigger, keeping `workflow_dispatch`), or at least
      add the link check, and set `cancel-in-progress: false`.
      Done 2026-11-30, all three: `deploy.yml` runs on `workflow_run` of
      `verify` on main, deploys only when it succeeded, checks out the
      commit it verified (`head_sha`), runs the link check, and never
      cancels a deployment in progress. `actionlint` passes. First real
      run: the push of `2cbaab1`, whose deploy ran from `workflow_run` and
      succeeded.
- [x] **R5.6 Workflow hygiene.** Read: only `pnpm/action-setup` is pinned
      to a commit; `taiki-e/install-action@v2` and the `actions/*@vN` steps
      follow tags that can move. No job has `timeout-minutes`, and
      `verify.yml` has no `concurrency` group, so superseded runs keep
      going. Pin every action to a full commit SHA with the version in a
      comment (look the SHAs up; do not guess), add timeouts and a
      concurrency group, and note the pins in the yearly "CI upkeep" item.
      Done 2026-11-30. Every action in the three workflows is pinned to the
      commit its major tag pointed at (looked up with `gh api`, the exact
      version in a comment); every job has `timeout-minutes` (10-30, for
      jobs that take 12 s to 150 s); `verify` cancels a superseded run of
      the same ref, which on main also means only the newest commit's book
      is published. `actionlint` passes.
- [x] **R5.7 Nothing watches the site's dependencies for advisories.** The
      project is in maintenance, so nobody will notice a CVE in `site/`.
      Dependabot is the wrong tool here: it opens pull requests and bumps
      versions, and this repository takes neither (work on `main` only;
      the host contract pins every dependency at its baseline). Add a
      weekly scheduled workflow that runs `pnpm audit --prod` in `site/`
      and fails on a high or critical advisory, which emails the
      maintainer; the fix is then a deliberate pin bump.
      Done 2026-11-30 as `.github/workflows/audit.yml` (Mondays, and by
      hand), with one change: it audits every dependency, because the site
      lists them all as devDependencies (adapter-node bundles them), so
      `--prod` found nothing to check. Today it passes: three moderate
      advisories, all in build-time tools (drizzle-kit's esbuild dev
      server, satori's fflate, a postcss parser), none in the server.
      First run on GitHub (by hand, 2026-11-30): passed.
- [x] **R5.8 Stale comment in the `Makefile`** (lines 78-81): it says CI
      runs GCC's analyzer "without failing the build while it proves
      itself". The step has been blocking since 2026-11-20.
      Done 2026-11-30.
- **Done when:** a crash in any lesson fails the check that runs it, lesson
  31 runs under the smoke and sanitizer checks, and the book cannot be
  published from a commit that fails `verify`.

#### R6. Documentation

**Status:** done 2026-11-30. Two things in `SECURITY.md` and
`CONTRIBUTING.md` wait on the maintainer (steps 4 and 5 under "Needs the
maintainer"); both files work as they are.

- [x] **R6.1 Glossary entries that cite the wrong lesson** (`src/glossary.md`).
      Read: "Conditional statement" (line 41) lists `switch` and cites
      lesson 5, which has no `switch` (lesson 16 is its first use; see
      R7.1); "Buffer" (line 28) cites lesson 6 with an `fgets` example, and
      `fgets` first appears in lesson 9; "Cast" (line 34) cites lesson 13,
      but lesson 4 teaches `(double)a / b` (its lines 58-62); "POSIX" (line
      131) cites lesson 30 and says "Lessons 26-30 use it", when lesson 26
      is the first and 27 and 28 are plain ISO C. Fix each against the
      lessons, then read the other entries the same way.
      Done 2026-11-30. The four: Conditional statement no longer lists
      `switch` (R7.1 gives it its own entry); Buffer cites lesson 9, where
      `fgets` first fills a `char` array; Cast cites lesson 4; POSIX cites
      lesson 26, the first lesson that uses it, and names 26, 29 and 30.
      Then a script compared every entry with the lesson it cites and with
      where its term first appears in UPPERCASE: Edge case moved from
      lesson 38 to 16, where EDGE CASE is introduced. The other entries it
      flagged use the word in passing earlier (such as "function" in
      lesson 1) and cite the lesson that teaches it.
- [x] **R6.2 The setup page overstates which lessons need POSIX or
      ncurses.** Read: `src/setup.md:16-19` and
      `site/src/routes/setup/+page.svelte:64` say "Lessons 26 to 35"; the
      lessons that need them are 26, 29 and 30 (POSIX) and 33 and 35
      (ncurses). 27, 28, 31, 32 and 34 are portable. On the site, take the
      list from `metadata.ts` so it cannot drift. Also add `git` to the
      apt, dnf and pacman lines in both: the page tells the reader to
      `git clone` further down.
      Done 2026-11-30. The site's setup page takes both lists from
      `lessonsOnPlatform()` in `metadata.ts`; `src/setup.md` is static, so
      a spec in `metadata.spec.ts` fails if its sentences disagree with the
      metadata (it failed against the old text). An e2e test checks the
      site page's lists and the `git` in the apt line. `git` is in the
      apt, dnf and pacman commands in both. (macOS gets `git` with the
      command line tools; WSL follows the apt steps.)
- [x] **R6.3 `gcc` in the lessons, `cc` everywhere else.** Reproduced by
      counting: 37 of the 40 lesson files and all 27 solutions give their
      compile command as `gcc ...`, and lesson 1 says "we will use GCC";
      the chapters' run sections, the site's generated commands
      (`COMPILER = 'cc'` in `metadata.ts`), the setup page and the glossary
      say `cc`, and lessons 36 and 37 use both. On macOS `gcc` is Clang, so
      `cc` is the honest name. Use `cc` in every "HOW TO COMPILE" comment,
      have lesson 1 explain that `cc` is the system's C compiler (GCC on
      Linux, Clang on macOS), then `make sync`. Comments only; record the
      choice in the Decision log.
      Done 2026-11-30 in 66 files: every `gcc ...` command in a comment is
      `cc ...`, "Use the GCC compiler" is "Use the C compiler, `cc`,", and
      lesson 1 explains that `cc` is GCC on most Linux systems and Clang on
      macOS. Lesson 31's Makefile says `CC = cc` (its comments say `cc` and
      "the compiler"), and chapters 15 and 31's prose follow. Sentences
      about GCC itself stay (the exercise showing GCC's error message,
      `-Wsequence-point` in GCC, where ASan runs). No code changed; the
      smoke check and `make check-format` pass.
- [x] **R6.4 Community files.** `README.md:183-185` sends contributors to
      AGENTS.md, whose rules (commit to `main`, no pull requests) are for
      the maintainer's own sessions. Add `CONTRIBUTING.md` (how to report
      a wrong lesson, how to run `make verify`, and the pull-request
      default from "Needs the maintainer"), `SECURITY.md` (how to report a
      problem with the site privately) and two issue forms under
      `.github/ISSUE_TEMPLATE/` (a lesson correction; a site bug). Point
      the README at them.
      Done 2026-11-30 with the default for pull requests (issues for
      anything, small pull requests for corrections). `CONTRIBUTING.md`
      says AGENTS.md's commit-to-`main` rules are not for outside
      contributors. `SECURITY.md` points at GitHub's private vulnerability
      reporting, which is still off (step 4), and until then asks for a
      detail-free issue so the maintainer can offer a private channel.
      The issue forms use the existing `bug` label, as new labels are a
      repository setting.
- **Done when:** the glossary, the setup pages and the lessons agree with
  each other, and an outside contributor is told what to do in a file
  written for them.

#### R7. Curriculum improvements (no new lessons)

**Status:** Done 2026-11-30 (R7.1-R7.3) and deployed; R7.3 went live
with `fa199a6`. These change what existing lessons teach, so they
need more care than a correction: keep each addition short, use only what
the course has taught by that lesson, and update the chapter prose, the
exercises if they are affected, and the glossary.

- [x] **R7.1 Explain five things the course uses but never teaches.** Check
      each claim with `grep` first.
  - `switch`: first used in lesson 16 with a one-line comment (line 108)
    and used in five later lessons. Explain `case`, `break`, fall-through
    and `default` where it first appears, and give it a glossary entry.
  - `typedef`: first used in lesson 17 (line 51) and in seven later
    lessons; the glossary has no entry.
  - `const`: in parameters from lesson 16 (`const char *text`, line 46)
    onward; never explained, no glossary entry.
  - `snprintf`: in no lesson at all. Show it as the bounded way to build a
    string in whichever lesson first formats into a buffer or uses
    `strcat` (AGENTS.md priority 3: say what to use instead).
  - Undefined, unspecified and implementation-defined behaviour: lesson 37
    covers only the first, and neither other term appears in any lesson
    or in the glossary. Add a short section to lesson 37 that tells the
    three apart; lesson 23's read of `data.i` after storing a `double`
    (its lines 121-124) is a ready example of a result that depends on the
    implementation. Check the C17 wording before naming its category.
      Done 2026-11-30 (every claim checked with `grep` first; all held,
      and lesson 11's CONSTANT POINTER is a different idea from the
      keyword). Lesson 16 explains `switch` (`case`, `default`, `break`,
      FALL-THROUGH, whole-number values only) and `const` parameters;
      lesson 17 explains `typedef` against Lesson 12's `struct Student`;
      lesson 9 adds `snprintf` after `strcat`, with a buffer too small on
      purpose, its return value used to report the cut (which also keeps
      GCC's `-Wformat-truncation` quiet under `-Werror`), and a takeaway;
      lesson 37 gains a section telling undefined, unspecified and
      implementation-defined behavior apart, with lesson 23's union read
      as the example. C17 6.5.2.3 (footnote 97) allows that read and
      reinterprets the bytes, which "might be a trap representation", so
      the lesson calls it not undefined where an `int` has no invalid bit
      patterns (every machine the course targets) and not portable;
      lesson 23 points to it. Chapters 9, 16, 17 and 37 have matching
      prose, and the glossary has `const`, Fall-through,
      Implementation-defined behavior, `snprintf()`, `switch`, `typedef`
      and Unspecified behavior. Lesson 9 compiles with the smoke flags
      under Clang and GCC 16.
- [x] **R7.2 Point to the sanitizers before Part 6.** Lesson 36 is the
      first to explain `-g` and `-fsanitize=address,undefined`, after the
      reader has met pointers (10), `malloc` (13) and linked lists (20).
      Chapter 13's third exercise already uses `-fsanitize=address -g`;
      the lessons themselves say nothing. Add a short note to the "How to
      Compile and Run" sections of chapters 10, 13 and 20, and the
      matching lesson comments: if the program crashes or prints garbage,
      rebuild with those flags, and lesson 36 explains the report.
      Done 2026-11-30: one paragraph in each lesson's "HOW TO COMPILE"
      comment and the chapter's run section, as prose with the flags
      inline (the site drops code blocks from that section and shows its
      own commands). The suggested command builds and runs cleanly for all
      three lessons.
- [x] **R7.3 Worked solutions for Part 2** (chapters 10-15, 18 files). This
      is the first slice of the unfinished **Exercise solutions** item in
      the course content track (Later, P3), which has the conventions and
      the checks each solution needs. Part 2 comes first because pointers,
      structs, `malloc` and file I/O are where beginners get stuck. Tick
      it here and update that item's `Remaining:` line.
      Done 2026-11-30: 18 solutions in `exercises/10-pointers/` to
      `exercises/15-command-line-arguments/`, and the linking paragraph at
      the end of chapters 10-15. Where a solution needs something the
      course has not taught yet, it explains it on the spot (`const` before
      Lesson 16, `continue`, `errno`/ERANGE and `LONG_MAX` in 15's sum) or
      names the lesson that covers it. The "what happens" exercises answer
      with real output: 10.3's addresses and 15.3's `strtol` results come
      from running the programs, and 13.3's leak report from removing
      `free` and building with `-fsanitize=address -g` under GCC 15 in
      Docker (on macOS it needs `ASAN_OPTIONS=detect_leaks=1`, which the
      comments say). 10.3 deliberately does not subtract the two addresses,
      which would be undefined behavior. `run_exercise_checks` now runs the
      solutions in a scratch directory (chapter 14 writes files) and passes
      program arguments (chapter 15); 47 new assertions, including an
      append that must keep the first run's line and a sum that must refuse
      to overflow (shown to fail with the overflow guard removed: the total
      wrapped to -2). Each compiles warning-free under Clang and GCC 16 in
      C17 and C23 and is clean under clang-tidy, `make analyze GCC=gcc-16`,
      `make sanitize` and `make sanitize-linux`; `make smoke-linux` passes.
- **Done when:** a reader meets no keyword or library call that the course
  has not explained by that point, and Part 2's exercises have solutions on
  the site.

### Checked and dropped

Claims from the review that did not survive a second look. Do not redo them.

- **`noindex` on the error page.** Error pages are served with their 4xx or
  5xx status, which already keeps them out of search indexes.
- **`IPAddressDeny` / `IPAddressAllow` on `umami.service`.** It already
  listens on 127.0.0.1 only; the exposure in R1.3 is to local processes,
  which those settings would not change.
- **Dependabot.** See R5.7.
- **"A partial `accounts.env` gets through a deploy."** It does not: the
  candidate check requests `/api/account`. What is wrong is the startup
  behaviour and the docs (R2.3).
- **"`fgets` is not taught until lesson 14."** Lesson 9 uses it first
  (R6.1 has the corrected citation).

---

## Phase W: cfromthegroundup.com

### Vision

`https://cfromthegroundup.com` becomes **the** place to take this course. It
should be fast and beautiful, and it should feel like a real course rather than
a code dump. A learner lands on it, sees the path from Hello World to systems
programming, starts lesson 1, and comes back days later to the exact place they
left off.

The site is the pinnacle of the project. The GitHub repo becomes "the source
code of the course", and the mdBook on GitHub Pages becomes a mirror until the
site reaches parity (see D6).

### Tech stack (fixed by the maintainer)

| Layer | Choice |
| --- | --- |
| Framework | SvelteKit **3** with Svelte **5** (runes) |
| Language | TypeScript (strict) |
| Styling | Tailwind CSS **4** (CSS-first config) |
| Database | PostgreSQL **18** + Drizzle ORM / drizzle-kit |
| Runtime | Node 26.13.1 (the host's platform contract, 2026-11-21) via `@sveltejs/adapter-node` |
| Edge / TLS | Caddy reverse proxy on the same Ubuntu server, behind Cloudflare DNS |

Do not swap any of these without the maintainer's approval. These tools change
quickly, so **check current documentation** (Context7 or the official docs)
before relying on memory. In particular:

- **SvelteKit 3 is not SvelteKit 2.** Configuration lives in the `sveltekit({...})`
  plugin call in `vite.config.ts`. SvelteKit 3 does not read `svelte.config.js`,
  and options are no longer nested under `kit`.
- SvelteKit 3 needs Node >= 22.17, TypeScript 6, Vite 8, Svelte >= 5.57 and
  `@sveltejs/vite-plugin-svelte` 7.
- CSRF protection is always on. Use `csrf.trustedOrigins` if you need
  cross-origin posts.
- Remote functions (`query` / `form` / `command` / `prerender` in `*.remote.ts`
  files) are available for client-server calls.
- Most tutorials online still show the 2.x layout.

### Architecture (decided defaults: follow them unless the maintainer says otherwise)

- **One repo.** The site lives in `site/` in this repository. The lessons stay in
  `Part */`, and their chapters stay in `src/chapters/`.
- **Content stays in git, not in the database.** The site reads course content
  at build time from:
  - `src/SUMMARY.md` for order, parts and titles
  - `src/chapters/*.md` for prose
  - the lesson source files, through the existing `<!-- source: ... -->` markers
  Never copy lesson text or code into `site/`. The single-source-of-truth rule
  in AGENTS.md applies to the site too.
- **Lesson pages are prerendered.** Course pages are static HTML generated at
  build time (`export const prerender = true`), which keeps them fast and
  cacheable. Only learner-specific features (progress, accounts) hit the Node
  server and the database.
- **Markdown pipeline:** unified (`remark-parse`, `remark-gfm`, `remark-rehype`,
  `rehype-slug`, `rehype-autolink-headings`), with Shiki for syntax highlighting
  (`c`, `makefile`, `sh`) at build time. Ship zero highlighting JavaScript to the
  browser.
- **Stable URLs:**
  - lessons at `/lessons/<chapter-slug>` (for example `/lessons/01-hello-world`,
    matching the chapter file names)
  - parts at `/parts/<n>`
  Once published, URLs never change; add redirects instead.
- **The database holds learner state only:** users, sessions, lesson progress
  and, later, notes and exercise results. Schema in
  `site/src/lib/server/db/schema.ts`. Migrations are generated with
  `drizzle-kit generate`, committed under `site/drizzle/`, and applied at deploy
  time before the new build starts.
- **Svelte 5 only:**
  - runes (`$state`, `$derived`, `$props`, `$effect`) and snippets
  - no `export let`, no `$:` and no legacy stores in new code
- **Tailwind 4 is configured in CSS:** `@import "tailwindcss";` plus `@theme`
  tokens in `site/src/app.css`. Add `@tailwindcss/typography` through `@plugin`
  for prose. There is no `tailwind.config.js`.
- **Toolchain (host web platform contract, 2026-11-21):** pnpm 12.18.0
  (`packageManager`) with a committed `pnpm-lock.yaml`; Node 26.13.1 in
  `site/.node-version` and `engines`; every dependency pinned exactly at the
  host's baseline version; `pg` with `drizzle-orm/node-postgres` as the only
  database driver; the host PostgreSQL 18 cluster for production and tests.
- **Secrets stay out of git.** Commit `site/.env.example`; `site/.env` is ignored.
  Production configuration lives in an environment file on the server (see W5).
- **Deploys go through `site/deploy/`.** Configs, scripts and the runbook
  (`site/deploy/README.md`) live in git. Agents may run them over
  `ssh root@ubuntu-vm` only when the maintainer asks for a deploy.

### Milestones

#### W0. Inputs from the maintainer (agents: ask, do not block on these)

- [x] Server facts (found by inspection, 2026-11-20):
  - `ubuntu-vm`, Ubuntu 26.04.1 LTS, x86_64; reached as `ssh root@ubuntu-vm`
  - Caddy 2.11 (custom build) and PostgreSQL 18.6 were already installed, and
    about ten other sites run on the box, each with its own
    `/etc/caddy/sites/*.caddy`, `/srv/www/<site>/releases`, systemd unit and
    database, deployed under the host-wide lock `with-deploy-lock`
  - app directory `/srv/www/cfromthegroundup.com` (host convention), checkout
    at `/home/sawyer/github/c-from-the-ground-up`
- [x] Cloudflare setup: both records are **DNS only**. They resolve straight to
      the host's public IP, so Caddy's automatic HTTPS applies (D10).
- [x] Decisions D6-D10, settled 2026-11-20 (see the Decision log): keep the
      book as a mirror, GitHub sign-in only, Compiler Explorer links, Umami
      analytics, DNS only.
- [ ] A GitHub OAuth app for sign-in (W6), under the maintainer's account:
      homepage `https://cfromthegroundup.com`, callback
      `https://cfromthegroundup.com/api/auth/callback/github`. Then write
      `/etc/web-apps/cfromthegroundup/accounts.env` on the server as
      `site/deploy/README.md` ("Accounts") says. Until then accounts are off
      and the site works as in W4.

#### W1. Scaffold the app

- [x] Create `site/` with `npx sv create site`: SvelteKit minimal template with
      TypeScript.
- [x] Add the add-ons with `npx sv add`:
  - tailwindcss
  - drizzle (PostgreSQL)
  - eslint
  - prettier
  - vitest
  - playwright
  - the node adapter
  Confirm that the result has the SvelteKit 3 layout described above. Record
  the Postgres client choice (`postgres` / postgres.js or `pg` /
  node-postgres) in the Decision log.
- [x] Add a local development database: `site/compose.yaml` running `postgres:18`
      on localhost, with a `DATABASE_URL` example in `site/.env.example`.
- [x] Add npm scripts:
  - `dev`, `build`, `preview`
  - `check` (svelte-check), `lint`, `format`
  - `test` (vitest), `test:e2e` (playwright)
  - `db:generate`, `db:migrate`, `db:studio`
- [x] Add a `/healthz` endpoint that returns 200 when the app is up and can run
      `select 1` against the database. Caddy and the deploy script will use it.
- [x] Update the root `.gitignore`: `site/node_modules/`, `site/.svelte-kit/`,
      `site/build/`, `site/.env`, `site/test-results/`, `site/playwright-report/`.
- [x] Wire the site into the repo gates:
  - a `make site-verify` target that runs `npm ci`, `check`, `lint`, `test` and
    `build` in `site/`
  - `make verify` runs `site-verify` too
  - a `site` job in `.github/workflows/verify.yml` on Node 24, with a
    `postgres:18` service container for tests that need a database
- [x] Update AGENTS.md:
  - the `site/` layout
  - the site commands
  - Svelte, Tailwind and Drizzle conventions
- **Done when:**
  - `make verify` and CI are green
  - `npm run build && node build` serves a placeholder page
  - `/healthz` returns 200 against the local database
- **Status:** done 2026-11-20 (see the Done log).

#### W2. Course content pipeline

- [x] Write a content loader in `site/src/lib/server/content/`. It parses
      `src/SUMMARY.md` into parts and lessons, loads each chapter, resolves the
      source markers and returns typed `Lesson` objects (types in
      `site/src/lib/content/types.ts`) with these fields:
  - number, slug, title and part
  - prose HTML and a table of contents
  - source files, each with path, language and contents
  - compile and run instructions
  - previous and next lesson
- [x] Render the markdown to HTML at build time with the unified and Shiki
      pipeline. Give headings anchors, and render the "Full Source" listings with
      file names. The body comes back as ordered segments (HTML, source listing,
      compile-and-run section) so the lesson page can render listings and the
      run panel as components; each source carries its name, highlighted HTML
      and GitHub links.
- [x] Add a small per-lesson metadata table in code
      (`site/src/lib/server/content/metadata.ts`) covering:
  - required link flags (`-pthread`, `-lm`, ncurses)
  - whether the lesson needs command-line arguments or stdin
  - platform: portable C, POSIX, or ncurses
  The UI uses it for compile commands and badges. `metadata.spec.ts` asserts
  that the flags agree with `compile_lesson()` in `scripts/smoke_check.sh`.
- [x] Generate compile commands from that metadata rather than copying them
      from prose, so resolving D1 later is a one-line change (`C_STANDARD` in
      `metadata.ts`).
- [x] Add Vitest tests that check:
  - every chapter in `SUMMARY.md` yields a lesson
  - slugs are unique and match the chapter file names
  - every embedded source equals the file on disk
  - no lesson has empty prose
- **Done when:** all 35 chapters (36 source pages, counting both files of
  lesson 26) load through the loader with passing tests, and the content changes
  automatically when a `.c` file changes and `make sync` runs.
- **Status:** done 2026-11-20 (see the Done log).

#### W3. Design system and core pages

- [x] Visual identity: a logo or wordmark, a color palette and a type scale.
  - a readable serif or sans for long-form prose, plus a monospace for code
  - light and dark themes, with dark preferred for code
  - define everything as Tailwind `@theme` tokens
  Done: the mark (a C on two layers of ground, `Logo.svelte` and
  `favicon.svg`), warm paper neutrals with a "C blue" accent and an ember
  highlight, system font stacks only (serif prose, sans UI, mono code), all as
  `--c-*` properties per theme exposed through `@theme inline` in `app.css`.
  Code is dark in both themes.
- [x] Layout: a header and footer, plus a course sidebar that lists the parts
      and lessons. The sidebar collapses on mobile. Add skip links.
- [x] Pages:
  - landing (`/`): pitch, curriculum overview, "Start lesson 1" call to action
  - course overview (`/lessons`): all parts, lesson cards, what each part
    covers (part summaries are parsed from the Structure list in
    `src/index.md`)
  - lesson pages (`/lessons/[slug]`)
  - part pages (`/parts/[n]`), per the stable-URL plan
  - Setup guide (`/setup`): installing a compiler on macOS, Linux and Windows
    (WSL), and running your first program. This absorbs the "Setup chapter"
    item from the Later backlog.
  - about (`/about`), with a GitHub link and the license
  - a custom 404 page
- [x] Lesson page components:
  - code block with copy button, line numbers, file name, download link and a
    "View on GitHub" link (downloads are prerendered at
    `/lessons/<slug>/files/<name>`)
  - compile and run panel with macOS / Linux / Windows (WSL) tabs
  - an "on this page" table of contents
  - previous and next navigation
  - part and lesson breadcrumbs
  - platform badges (POSIX, ncurses)
- [x] Accessibility target: WCAG 2.2 AA. Pages must be fully keyboard navigable,
      use visible focus rings, and respect `prefers-reduced-motion`.
      `src/routes/a11y.e2e.ts` runs axe-core (WCAG 2.2 AA rules) on every kind
      of page in both themes; other e2e tests cover the skip link, keyboard tab
      switching and the mobile outline. A manual screen-reader pass belongs to
      the W7 launch check.
- [x] Performance target: Lighthouse 95+ on mobile for lesson pages.
      Measured 2026-11-20 with Lighthouse 12 (mobile, against `node build`
      locally): performance 100 on `/`, `/lessons` and lesson 1, and 99 on
      lesson 35 (the largest page); accessibility, best practices and SEO 100
      on all four. Re-measure on the production URL in the W7 launch check.
- **Done when:** every lesson is readable on the site at parity with the mdBook,
  on desktop and mobile, in both themes, and Playwright e2e tests cover the
  landing page, a lesson page and navigation.
- **Status:** done 2026-11-20.

#### W4. Learner experience (no accounts yet)

- [x] Progress tracking in `localStorage`, behind a small progress-store
      interface so W6 can swap in the database
      (`site/src/lib/progress/progress.ts`: `ProgressSnapshot` and
      `ProgressBackend`; `progress.svelte.ts` is the reactive store):
  - mark a lesson complete
  - per-part progress bars
  - "Continue where you left off" on the landing page and the course overview
- [x] Site search over lesson titles, headings and prose, using a client-side
      index generated at build time (MiniSearch, `/search-index.json`, 34 KB
      with Brotli, loaded when search first opens). It also indexes each
      source file's comments, since those are the lesson.
- [x] "Try it online" button for portable lessons. It opens the lesson in
      Compiler Explorer (godbolt.org) with the source and flags preloaded and
      execution enabled (GCC 16.2, `cg162`, through Compiler Explorer's
      shortener API, called from the browser only on click). POSIX, ncurses,
      multi-file and file-reading lessons instead say to run locally, with a
      link to `/setup`. Native in-browser execution is D8.
- [x] Keyboard shortcuts: `j` / `k` or arrow keys for previous and next lesson,
      and `/` (or Ctrl/Cmd+K) for search.
- [x] Downloads: each lesson's source files, a zip per lesson
      (`/downloads/<slug>.zip`) and a zip of the whole course
      (`/downloads/c-from-the-ground-up.zip`), built reproducibly at build
      time with fflate.
- **Done when:** a learner can work through the course from start to finish
  with persistent progress in one browser, find any topic by search, and run
  portable lessons without installing anything.
- **Status:** done 2026-11-20 (see the Done log).

#### W5. Production deployment

Everything goes in `site/deploy/`, with a step-by-step `site/deploy/README.md`
runbook.

- [x] `Caddyfile` (`site/deploy/cfromthegroundup.com.caddy`):
  - `cfromthegroundup.com` reverse-proxies to `127.0.0.1:4317` (3000 was the
    plan; 4311-4316 belong to other sites), serves client assets from disk,
    and `www` redirects to the apex
  - `encode zstd gzip`
  - long-lived `Cache-Control` for `/_app/immutable/*`
  - security headers: HSTS, `X-Content-Type-Options`, `Referrer-Policy`
  - a `/healthz` health check (cutover waits on it and checks it through
    Caddy)
  - TLS according to D10 (automatic HTTPS, Let's Encrypt)
- [x] `cfromthegroundup.service`: a systemd unit that runs `node build` as a
      dedicated unprivileged user (`DynamicUser`), with
      `EnvironmentFile=/etc/web-apps/cfromthegroundup/web.env` (host convention),
      `Restart=on-failure` and systemd hardening (`NoNewPrivileges`,
      `ProtectSystem=strict` and so on).
- [x] Production environment template: `DATABASE_URL` in `web.env`
      (written by `provision.sh`), the optional `accounts.env` (W6), and
      `ORIGIN`, `PORT`, `HOST`, `ADDRESS_HEADER=X-Forwarded-For` and
      `XFF_DEPTH=1` in the unit (DNS only, so Caddy is the only proxy). Tested
      2026-11-20: `GET /healthz/address` reports `getClientAddress()`.
      `healthz/address/address.e2e.ts` starts `node build` with the unit's
      proxy settings and checks that the right-most `X-Forwarded-For` entry
      wins, then puts a real Caddy in front (when `caddy` is installed, as on
      the maintainer's Mac) and checks that a spoofed header is ignored.
      Caddy's documented default is to ignore incoming `X-Forwarded-*` from
      untrusted clients. `cutover.sh` repeats the spoof check through the
      production Caddy on every deploy.
  - `DATABASE_URL`, `ORIGIN=https://cfromthegroundup.com`, `PORT`, `HOST`
  - the adapter-node proxy settings (`PROTOCOL_HEADER`, `HOST_HEADER`,
    `ADDRESS_HEADER`, `XFF_DEPTH`)
  Choose the proxy settings so that `event.getClientAddress()` returns the
  visitor's real IP through Cloudflare and Caddy (Caddy `trusted_proxies`), and
  test it.
- [x] Deploy scripts, run on the server: `prepare.sh` (as `sawyer`) and
      `cutover.sh` (as root under the lock) replace the planned `deploy.sh`,
      following the host's other sites. They build a pushed commit from
      `git archive` rather than `git pull`. Original plan:
  - updates the code (`git pull` on `main`)
  - runs `npm ci` and `npm run build`
  - applies migrations
  - restarts the service and waits for `/healthz`
  - keeps the previous build directory for a quick rollback
- [x] Migrations at deploy time: `scripts/migrate.ts` (drizzle-orm's
      migrator, bookkeeping in schema `app`, `SET ROLE` to the owner) is
      bundled by `npm run build` into `build/migrate/migrate.js` with rolldown,
      so it runs without `node_modules`. `prepare.sh` checks the bundle reads
      every migration; `cutover.sh` takes a backup and runs it before the
      switch, as `cfromthegroundup_migration` in a sandboxed `systemd-run` unit
      reading `migration.env`. Rehearsed locally against roles set up exactly
      as `provision.sh` does: the tables belong to the owner, the web role can
      read and write rows but not create tables, and a second run applies
      nothing. The runbook explains forward-only, backward-compatible
      migrations.
- [x] PostgreSQL 18 setup (`site/deploy/provision.sh`; 18 was already
      installed from Ubuntu's archive):
  - install from Ubuntu's archive if it ships 18, otherwise from the PGDG apt
    repository
  - a dedicated database and role, local-only connections
  - a nightly `pg_dump` systemd timer with rotation
    (`cfromthegroundup-backup.timer`, 30 days in `/var/backups/cfromthegroundup`)
- [x] Use CSP in SvelteKit's `csp` config (nonce- or hash-based) rather than a
      static Caddy header, so inline scripts SvelteKit generates keep working.
      Done: `mode: 'hash'` in `vite.config.ts` (a `<meta>` tag on prerendered
      pages, a header on dynamic ones). The hash of the theme script in
      `app.html` is computed from the file at build time. `style-src` allows
      inline styles (Shiki token colors); `connect-src` allows
      `https://godbolt.org` for "Try it online". `csp.e2e.ts` fails on any
      violation.
- **Done when:** `https://cfromthegroundup.com` serves the site with valid TLS,
  `www` redirects, `/healthz` is green, a redeploy is one command, and a
  database backup exists.
- **Status (2026-11-20):** done. TLS, the `www` redirect, `/healthz` and a
  backup are verified live. A redeploy is two commands (prepare, then
  cutover). The `de586a7` deploy ran the migrator for the first time (backup
  first, then 1 migration applied, tables owned by `cfromthegroundup_owner`)
  and the client-IP check through the production Caddy passed.

#### W6. Accounts and synced progress (built with D7's default)

- [x] Authentication with Better Auth 1.7 and its Drizzle adapter, GitHub
      sign-in only (D7's default). Installed by hand rather than with
      `sv add better-auth`, which adds demo routes. Config in
      `src/lib/server/auth-options.ts` (sessions 30 days, GitHub tokens stored
      encrypted, rate limits, telemetry off), the instance in `auth.ts`,
      mounted under `/api/auth/` in `hooks.server.ts`. Accounts are on only
      when all four `BETTER_AUTH_*` / `GITHUB_*` variables are set.
- [x] A `lesson_progress` table (user, lesson slug, `completed_at`,
      `last_viewed_at`, primary key on user and slug), with Better Auth's
      tables, all in schema `app` (migration `0000_accounts_and_progress`).
      The progress store talks to it through `GET`/`POST`/`PUT /api/progress`
      (see the Decision log for why not remote functions), via
      `src/lib/progress/account-backend.ts`.
- [x] Merging: progress in `localStorage` is merged into the account on first
      sign-in (union of completions, newest view), and again whenever this
      browser changed completions while signed out or offline. Otherwise the
      account wins, so "not complete" on one device sticks on the others.
- [x] Rate limits: Better Auth's own (10 a minute for sign-in and callbacks,
      60 for the rest of `/api/auth/`) plus 120 writes a minute per client
      address on all of `/api/` (`src/lib/server/rate-limit.ts`).
- [x] Account page (`/account`): sign in, progress, download your data (JSON,
      no secrets), sign out, delete the account (cascades to sessions, the
      GitHub link and progress).
- [x] Privacy policy (`/privacy`): what is stored with and without an account,
      where, for how long, and how to export or delete it. Linked from the
      footer, the account page and About.
- **Done when:** progress follows a signed-in learner across devices, and
  signed-out learning still works exactly as in W4.
- **Status (2026-11-20):** done in code. `account/account.e2e.ts` signs
  browsers in with Better Auth's test helpers and covers the GitHub redirect,
  the first-sign-in merge, two browsers syncing both ways, sign-out,
  export and deletion, API validation and axe on the signed-in page; the
  W4 tests still pass with accounts on. Production needs the GitHub OAuth app
  (W0) before anyone can sign in.

#### W7. Launch and make the site the front door

- [x] SEO basics: per-page `<title>`, description, canonical URL and Open
      Graph tags (`PageMeta.svelte`); `sitemap.xml` (prerendered) and
      `robots.txt` pointing at it; `Course` JSON-LD on the landing page and
      `LearningResource` plus `BreadcrumbList` on lesson pages
      (`site/src/lib/structured-data.ts`).
- [x] Open Graph images, generated at build time: `/og/site.png` and one per
      lesson (`/og/<slug>.png`, 36 in all, 1.5 MB), prerendered by
      `src/routes/og/[name].png/` with satori and `@resvg/resvg-wasm`
      (`src/lib/server/og.ts`). Fonts come from the `@fontsource` packages
      (Inter, JetBrains Mono; OFL), so no font file is committed. `PageMeta`
      sets `og:image` and `twitter:card`.
- [x] Point everything at the site:
  - [x] set the repo homepage to `https://cfromthegroundup.com`. Done
        2026-11-20 with the maintainer's go-ahead (`gh repo edit
        --homepage`); `gh repo view --json homepageUrl` returns it.
  - [x] the site is the first link in `README.md`
  - [x] a banner in `src/index.md`, and D6's default applied to the mdBook:
        every book page has a link to the same lesson on the site
        (`book-theme/site-link.js` and `.css`, through `additional-js` in
        `book.toml`)
- [x] Map old mdBook URLs (`/c-from-the-ground-up/chapters/NN-slug.html`) to
      the new lesson URLs: with D6's default (keep the book), each chapter
      page links to `/lessons/NN-slug`. Chapter file names are the lesson
      slugs, which the site's content tests enforce. If D6 becomes "redirect",
      the same mapping can redirect instead.
- [x] Final launch check: accessibility, performance and broken-link passes on
      the production URL. Done 2026-11-20 against commit `a14e994`:
  - links: every page in `sitemap.xml` (45) returns 200, and so do all 288
    distinct same-origin links and assets on them, with every `#anchor`
    present; all 45 distinct external URLs return 200
  - accessibility: axe-core (WCAG 2.2 AA tags) on all 45 pages plus a 404, in
    both themes: no violations and no console errors
  - performance: Lighthouse 12.8 mobile on `/`, `/lessons`, lesson 1 and
    lesson 35 scores 100 for performance, accessibility, best practices and
    SEO (a cold first run of `/` scored 79 on total blocking time; three
    re-runs scored 100)
- [ ] Manual screen-reader pass (VoiceOver or NVDA) over the landing page, a
      lesson page, search and the run panel. Needs a person; automated checks
      cannot judge it.
- **Done when:** the site is the documented primary way to take the course.

#### W9. Analytics (D9: self-hosted Umami)

- [x] Umami runs on `ubuntu-vm` as its own systemd service on a local port,
      with its own database and role in the shared PostgreSQL 18, set up by a
      script in `site/deploy/` (no other site's files touched).
      Built 2026-11-20: `site/deploy/umami/install.sh` (pinned Umami v3.4.1,
      built from GitHub as a `umami` system user; role and database `umami`
      over 127.0.0.1 only; root-only `/etc/web-apps/umami/umami.env`) and
      `umami.service` on 127.0.0.1:4321 with the same hardening as the site.
      Installed 2026-11-20 with the maintainer's go-ahead: Umami v3.4.1 on
      127.0.0.1:4321 (pnpm pinned to 12.3.4, the version its `package.json`
      requires), active as `umami`, about 190 MB of memory.
- [x] The tracker reaches Umami through the site's own origin (a Caddy
      `handle` for the script and the collect endpoint), so no new DNS record
      and no new CSP origin are needed. The dashboard is reached over an SSH
      tunnel, not published. Done 2026-11-20: `@umami` in the Caddy file
      passes only `/stats/script.js` and `/stats/api/send` (prefix
      stripped); tested with a local Caddy and a stub upstream, where
      `/stats/`, `/stats/settings` and `/stats/api/auth/login` fall through
      to Node.
- [x] The site loads the tracker only when it is configured, respects Do Not
      Track, sets no cookies, and the CSP allows it; e2e tests cover both on
      and off. Done 2026-11-20: `UMAMI_WEBSITE_ID` in
      `site/src/lib/analytics.ts` (committed, not an environment variable,
      because pages are prerendered and the ID is public), with
      `data-domains="cfromthegroundup.com"` and `data-do-not-track`.
      `Analytics.svelte` adds the script after mount: a rendered `<script>`
      gets inline onload/onerror handlers from Svelte, which the CSP blocks.
      `analytics.e2e.ts` checks whichever state is committed; with a test
      ID it and `csp.e2e.ts` passed (one tracker, kept across client-side
      navigation, no CSP violations), and with the ID empty no tracker loads.
- [x] `/privacy` says what Umami records (page, referrer, browser, country;
      no cookies, no IP stored) and the runbook says how to install, back up
      and update it. Done 2026-11-20: the privacy page describes Umami only
      while the ID is set; `site/deploy/README.md`, "Analytics".
- Remaining after the install: the maintainer changes Umami's `admin` /
  `umami` password over the SSH tunnel and adds the website, then the ID is
  committed and deployed.
- **Done when:** page views from the live site show up in Umami, and the site
  works exactly as before when Umami is down or switched off.

#### W8+. Beyond parity (triage into milestones when W7 is done)

- Exercises per lesson with automated checking (see "Exercises" in Later), and
  short end-of-lesson quizzes.
- In-browser compile and run: not planned. D8 keeps the Compiler Explorer
  link-out.
- Completion certificates per part and for the whole course.
- Notes and bookmarks per lesson (needs W6).
- Self-hosted, privacy-friendly analytics: chosen by D9, now milestone W9.
- Offline support (PWA), and a printable or PDF edition generated from the same
  content.
- Translations, if the audience asks for them.

### Website decisions (maintainer)

All settled on 2026-11-20; the outcomes are in the Decision log.

- [x] **D6. Future of the mdBook on GitHub Pages:** keep it as a mirror, with
      the banner on every page linking to the site.
- [x] **D7. Sign-in methods:** GitHub OAuth only, as built in W6.
- [x] **D8. Running C in the browser:** keep linking out to Compiler Explorer
      (W4). No backend compile service.
- [x] **D9. Analytics:** self-hosted Umami, cookieless (see W9).
- [x] **D10. Cloudflare proxy and TLS:** DNS only, so Caddy's automatic HTTPS
      is used.

---

## Course content decisions (maintainer)

All settled on 2026-11-20; the outcomes are in the Decision log.

- [x] **D1. C standard:** the lessons teach `-std=c17`. The smoke check
      compiles every lesson with it and again with `-std=c23`.
- [x] **D2. Directory names:** keep the `Part N - ...` names, so external
      links keep working. The sync script stays.
- [x] **D3. Windows:** WSL is the official Windows path for the whole course.
- [x] **D4. New content:** the debugging, undefined behaviour and testing
      lessons, as a new Part 6 (lessons 36-38). The other tracks stay in
      **Content expansion** as ideas, not planned work.
- [x] **D5. `@date` headers:** keep them as the date a lesson was first
      published; do not bump them on edits.

---

## Course content track

Secondary to Phase W. These items still matter: the website is only as good as
the lessons it serves.

### Now (P1): correctness for learners

- [x] **Unchecked `scanf` made interactive lessons misbehave.** Done
      2026-11-20; see the Done log.
- [x] **EOF and hang sweep for the remaining lessons.** Done 2026-11-20: every
      lesson except 26 (needs a server) and 33 and 35 (ncurses, need a
      terminal) was run with empty stdin and with garbage input from a file
      under a 5-second limit, and lesson 25 also with a file argument and
      valid commands. All exit cleanly except lesson 29, which looped forever
      when its commands came from a file: after a failed `execvp` the child
      called `exit()`, whose stdio cleanup rewound the input it shares with
      the parent. It now calls `_exit(127)` and explains why, chapter 29 says
      so, and the smoke check feeds it unknown commands from a file (that
      check fails against the old lesson). Lessons that need arguments print
      usage and exit non-zero. 33 and 35 have run in a pseudo-terminal in the
      sanitizer check since 2026-11-20.
- [x] **Uninitialized-read detection.** Done 2026-11-20: MemorySanitizer runs
      in `scripts/sanitizer_check.sh` (see the Done log).
- [x] **Unsafe-API audit.** Done 2026-11-20; see the Done log.
- [x] **Chapter prose drift audit.** Done 2026-11-20. After the automated
      cross-check (every inline code span and snippet appears in the lesson
      sources; every "Lesson N" reference is right), each chapter's prose was
      read beside its lesson for tone and order:
  - 34 run-in UPPERCASE headings ("WHAT IS A COMPILER?") became real `##`
    headings, so they show in the site's outline and the book's sidebar;
    chapter 26's "ARGUMENTS:" labels became bold run-ins, and the
    "PROJECT: ..." banners of 27-30 became an opening sentence.
  - Prose that described code the reader could not see ("Below, we DECLARE
    a variable named `player_score`") now shows it: snippets copied from the
    lessons in chapters 1-9, 24, 28, 33 and 34. Chapter 5 ended mid-sentence
    ("to check if a grade is a B (80-89):") and now shows the check; chapter 4
    gained its missing arithmetic, relational and logical operator sections;
    chapter 9 covers `strlen`; chapter 24 says what `static` means inside a
    function and at file scope; chapter 33 explains the setup calls.
  - The generic syntax blocks in chapters 5 and 6 use the course's Allman
    braces, and chapter 6 gained the `do-while` form.
  - A script checked that every line of every added C snippet appears in the
    chapter's lesson sources (only the generic `} while (condition);` does
    not).
  - Not done: a warning in `sync_chapters.py` when a lesson changed after
    its chapter's prose. File times are meaningless in a fresh clone, and
    git history is shallow in CI, so it would warn at random; AGENTS.md's
    "update that prose too" rule stays the safeguard.

### Next (P2): tooling and quality gates

- [x] **Stricter warnings.** Done 2026-11-20; see the Done log.
- [x] **`.clang-format`** that reproduces the existing style. Done
      2026-11-20 (see the Done log).
- [x] **`.clang-tidy`** with `bugprone-*`, `clang-analyzer-*` and `cert-*`,
      tuned for teaching code. Done 2026-11-20 (see the Done log). It is
      blocking from the start, since it is clean and pinned.
- [x] **Sanitizers for every lesson.** Done 2026-11-20 (see the Done log).
      Lessons 33 and 35 run in a pseudo-terminal (`scripts/pty_run.py`);
      MemorySanitizer skips them, since ncurses is not instrumented.
- [x] **ThreadSanitizer** run for `30_multithreaded_file_analyzer.c`. Done
      2026-11-20.
- [x] **Leak checking** with LeakSanitizer for every lesson it can run,
      including the heap lessons 13, 17, 20, 25, 28 and 35's loader. Done
      2026-11-20.
- [x] **GCC `-fanalyzer`** pass in CI. Blocking since 2026-11-20: the step
      passed on every CI run since it was added, and GCC 14 (on CI), 15 and
      16 report nothing, so `continue-on-error` is gone.
- [x] **`compile_commands.json`** or a `.clangd` file. Done 2026-11-20: a
      root `.clangd` adds the smoke check's flags (without `-Werror`).
- [x] **CI upkeep.** Done 2026-11-20; see the Done log. Review the action
      versions again once a year. Since R5.6 (2026-11-30) every action is
      pinned to a commit with its version in a comment: to update one,
      resolve the new tag to its commit (`gh api
      repos/<owner>/<repo>/git/ref/tags/<tag>`, then the tag object if it
      is annotated) and replace both.
- [x] **Book link checking.** Done 2026-11-20; see the Done log.

### Later (P3): book and reader experience

- [x] **Exercises.** Done 2026-11-20: every chapter ends with a `## Try It
      Yourself` section of 3 exercises that use only what the course has
      taught by then, each checked against its lesson's code (function and
      variable names it mentions exist; the features it asks for do not
      yet). On the site it follows the run panel as ordinary prose. The
      optional hidden solutions were not written; see "Exercise solutions"
      below.
- [ ] **Exercise solutions** (from the Ideas inbox, picked up 2026-11-20).
      A worked solution for every exercise, as `exercises/<chapter-slug>/
      <n>_<name>.c`, compiled and run by the smoke and sanitizer checks and
      shown closed on each lesson page; the conventions are in AGENTS.md,
      "Exercise solutions". Part 1 is done (chapters 01-09, 27 solutions):
      each compiles warning-free under Clang and GCC in C17 and C23, is
      clean under clang-tidy and GCC's analyzer, and has output assertions
      in `run_exercise_checks`.
      Part 2 (chapters 10-15, 18 solutions) was done as R7.3 on 2026-11-30.
      Remaining: Parts 3-6, chapters 16-38 (69 solutions), not planned. Do a
      part at a time; each chapter needs its three files, its lines in
      `run_exercise_checks`, and the linking paragraph at the end of the
      chapter. Lessons 26-30 need POSIX, and 33 and 35 a terminal, so their
      solutions need the same special cases the lessons have in the checks.
- [x] **Images.** Done 2026-11-20: the 7 unused images in `assets/images/`
      were deleted at the maintainer's request (unused, and several were
      third-party artwork with no clear license). `assets/images/site/` keeps
      the README screenshots.
- [x] **Per-chapter "What you'll learn / prerequisites"** box at the top of each
      chapter. Done 2026-11-20: a blockquote right under each `# Title`
      ("What you'll learn" and "Before you start"). The site styles prose
      blockquotes as callouts (no italics or quote marks), checked in both
      themes and at phone width; the lesson description still comes from
      the first paragraph.
- [x] **Glossary page** for the UPPERCASE terms the lessons introduce. Done
      2026-11-20: `src/glossary.md` (120 terms, each linking to the
      lesson that teaches it) is a suffix chapter of the book after a `---`
      separator in `SUMMARY.md`, and the site renders the same file at
      `/glossary` (`src/lib/server/content/page.ts`, which rewrites
      `chapters/NN-slug.md` links to `/lessons/NN-slug`). Linked from the
      footer and the sitemap; covered by unit tests (every link names a real
      lesson), an e2e test, axe and the CSP test.
- [x] **Setup chapter** ("Chapter 0") for the book. Done 2026-11-20:
      `src/setup.md` ("Setting Up"), a prefix chapter after the
      introduction that mirrors the site's `/setup` page, plus a short
      "Using the Terminal" section. The book's banner script links it, and
      the glossary, to the matching site page. The site's `/setup` page
      (W3) already covers this. The mdBook is kept (D6), so add a matching
      chapter: installing a compiler on macOS, Linux and Windows (WSL), using a
      terminal, and running a lesson, teaching `-std=c17` (D1) and WSL on
      Windows (D3).

### Content expansion

D4 (2026-11-20) picked the first three items below, as Part 6, lessons 36-38.
The rest are ideas, not planned work; each needs the maintainer's go-ahead
before anyone starts it. Each new lesson follows the "Adding a new lesson"
checklist in AGENTS.md.

- [x] **Debugging lesson** (Part 6, lesson 36). Done 2026-11-20:
      `36_debugging.c` covers `-g -O0`, a gdb/lldb command table (breakpoints,
      stepping, printing, `backtrace`, `finish`, watchpoints) with a guided
      session, and reading an AddressSanitizer report. `-DSHOW_BUG` switches
      on an off-by-one read; the smoke check builds it with ASan and expects
      the `stack-buffer-overflow` report in `sum_readings` the lesson shows.
- [x] **Undefined behaviour lesson** (Part 6, lesson 37). Done 2026-11-20:
      `37_undefined_behavior.c` covers why optimizers make UB dangerous,
      signed overflow (`checked_add`), out-of-bounds access, uninitialized
      reads, shifts, strict aliasing (`memcpy`) and unsequenced changes.
      `-DSHOW_UB` adds a real overflow; the smoke check expects UBSan's
      "signed integer overflow" report, which both Clang and GCC 16 print.
- [x] **Testing in C lesson** (Part 6, lesson 38). Done 2026-11-20:
      `38_testing.c` covers `assert` and `NDEBUG`, a `CHECK` macro
      (`#condition`, `__LINE__`, `do { } while (0)`), edge cases and exit
      status (18 checks). `tests/test_linked_list.c` and
      `tests/test_hash_table.c` include lessons 20 and 28 with `main`
      renamed; the smoke check compiles and runs them with ASan and UBSan,
      and the sanitizer check runs them under every sanitizer.
- Part 6 as a whole: chapters 36-38 with boxes and exercises, `# Part 6` in
  `SUMMARY.md`, the Structure list in `src/index.md` (which the site reads),
  the README table, 17 new glossary terms, and the site's lesson counts
  (description, Open Graph card, landing grid of 3 columns for 6 parts, and
  the e2e tests). Every new file builds warning-free under Clang and GCC 16,
  in C17 and C23.
- [ ] **Modern C (C23) lesson.** Cover `nullptr`, `bool`/`true` as keywords,
      `constexpr`, `typeof`, `[[nodiscard]]`, digit separators and `#embed`. This
      D1 teaches C17, so this lesson would give the `-std=c23` command.
- [ ] **Build systems beyond Make.** A lesson on CMake with Ninja, optionally
      with a root `CMakeLists.txt` and CTest registration for all lessons.
- [ ] **Networking depth.** A `poll()`-based concurrent echo server, and a Unix
      domain socket IPC example (`AF_UNIX`).
- [ ] **libsodium track** (new dependency). Cover `crypto_secretbox` symmetric
      encryption, `crypto_pwhash` (Argon2id) password hashing, and `crypto_box`
      public-key exchange, all with `sodium_memzero`. This needs a
      `pkg-config` setup, the CI package and README build notes.
- [x] **Fuzzing.** Add libFuzzer targets for the lesson 34 data parser and the
      lesson 35 map parser in `fuzz/`, with seed corpora and a short CI run
      (`-runs=10000`). Done 2026-11-20: `fuzz/fuzz_data_parser.c` and
      `fuzz/fuzz_world_map.c` include the lessons with `main` renamed,
      seeds are the lessons' sample files and the bad maps the other checks
      use, and `scripts/fuzz_check.sh` (`make fuzz`, part of `make verify`,
      and a step of CI's `sanitizers` job) runs each for 10000 inputs with
      ASan and UBSan. 200000 inputs per target found nothing. The check
      itself was proven on scratch copies: with `%49[^,]` changed to
      `%[^,]` in lesson 34, and the direction-length guard loosened in
      lesson 35, each target reported the overflow within 10000 inputs.
      Also run on Linux (`make fuzz-linux`), where LeakSanitizer is on.
- [ ] **Cross-compilation note.** Show building lesson 1 with `zig cc -target
      x86_64-linux-musl`.

## Ideas inbox

Unsorted ideas. Triage them into a section above, with a priority, when you
pick them up.

- **Compiler Explorer compiler pin.** "Try it online" pins GCC 16.2
  (`cg162` in `site/src/lib/compiler-explorer.ts`). Checked 2026-11-20: it
  is still the newest GCC there. Check once a year that the id still exists
  on godbolt.org and move to a newer GCC.

---

## Decision log

- **2026-11-30: choices made while doing R6.**
  - **`cc` is the compiler's name in every lesson** (R6.3), as it already
    was in the chapters, the site and the setup guide. On macOS `gcc` is
    Clang, so `cc` is the honest name, and lesson 1 explains it.
  - **Pull requests: the default** from "Needs the maintainer" step 5 is
    written into `CONTRIBUTING.md` (issues for anything, small pull
    requests for corrections) until the maintainer says otherwise.
  - **Glossary entries cite the lesson that introduces the term,** which
    for POSIX is the first lesson that needs it (26), since the term has
    no UPPERCASE introduction.
- **2026-11-30: choices made while doing R5.**
  - **The book deploys after `verify`, from the commit it verified,** via
    `workflow_run`. A manual run still publishes main as it is.
  - **The weekly audit covers every site dependency** at `--audit-level
    high` (R5.7 said `--prod`, which checks nothing here). Moderate
    advisories in build tools are left alone; a high one fails the run.
  - **Actions are pinned to commits.** Updating means looking up the new
    commit, as "CI upkeep" says.
- **2026-11-30: choices made while doing R4.**
  - **`clang-analyzer-security.ArrayBound` stays off.** Turning it on
    reported an in-bounds index in lesson 30 that no plain rewrite avoids;
    the `.clang-tidy` comment now gives that as the reason. Lessons 17 and
    35 use `strchr` for the newline anyway.
  - **Lesson 17's line reader stops when `feof` or `ferror` is set,**
    because with ArrayBound's findings gone `unix.Stream` saw the path that
    reads again after the end. The behaviour is the same (`fgets` would
    return NULL); the lesson now says why.
  - **Lesson 29 keeps its quoted `echo` example** and explains it, rather
    than dropping the quotes: it shows what a real shell does.
- **2026-11-30: choices made while doing R3.**
  - **The setup page is indexed from its own HTML.** `/setup` is a Svelte
    page, not `src/setup.md`, so the search index fetches it while
    prerendering and splits it at its `<h2 id>` headings, rather than
    keeping a hand-written copy of its text that could drift.
  - **Glossary terms have anchors** (`term-<slug>`) on the site only; the
    book's glossary is unchanged.
  - **"Try it online" gives up after 15 s** for the file and the shortener
    together. If the learner closes the blank tab while waiting, nothing
    opens; if the pop-up was blocked, the current page goes to Compiler
    Explorer, as before.
  - **Print hides every button and navigation** rather than marking
    elements one by one, so a new control is hidden in print by default.
- **2026-11-30: choices made while doing R2.**
  - **The server learns the lesson list from `src/SUMMARY.md` at build
    time** through a Vite `?raw` import, parsed by the same `parseSummary`
    the content loader uses: no generated file to keep in step, and only
    the table of contents (not lesson content) goes into the server bundle.
  - **An unknown slug in a merged snapshot (`PUT`) is refused, not
    dropped.** The browser only records slugs of pages it showed, and
    lesson files keep their names (D2), so only a hand-edited localStorage
    can hold one. Such a learner's first sync fails and stays pending,
    which is safe.
  - **Read limit: 300 requests a minute per client** under `/api/`, writes
    stay at 120. A page load reads `/api/account` once; the account page
    adds `/api/progress`.
  - **IPv6 clients are counted by /64**, as Better Auth does by default.
    Better Auth's helper is not exported from `better-auth`, so
    `clientKey()` is our own (a few lines on `node:net`).
  - **`/healthz` shares its result for 2 s** and does not keep a failure
    beyond the run that produced it, so recovery shows at once.
  - **The GitHub avatar is not stored** (R2.4's default). Existing rows
    would keep theirs, but there are none: accounts have never been on.
- **2026-11-30: choices made while doing R1.**
  - **Backups are kept 28 days, not 30.** The nightly job deletes with
    `find -mtime +27`, which matches a file once it is 28 whole days old.
    The job runs once a day within a 15-minute spread, so a file is gone
    before it is about 29 days old. `-mtime +30`, as before, kept a file for
    up to 32 days, and `+28` or `+29` can still pass 30 when the timer fires
    a few minutes early one day and late the next. The promise on `/privacy`
    is "within 30 days", so the margin is on the safe side.
  - **This site's archives are root-only although the host's convention is
    `root:sawyer 0640`** (`bin/site-backup` in `ubuntu-vm-backup`). The
    contract says credentials are `0600 root:root`, an archive that holds
    them is a copy of them, and the host already makes one site's archives
    `0600` (status-dunamismax). Nothing in the host's tooling reads this
    directory as `sawyer`.
  - **Umami's admin password is set by the installer**, not left as a manual
    step, and is stored in `/etc/web-apps/umami/admin-password`, which the
    host's backup already encrypts with the rest of `/etc/web-apps/`.
  - **`cutover.sh` does not prune releases** (R1.5c dropped): the contract
    gives that job to the host's `server-disk-cleanup`.
  - **shellcheck is a required tool** for `make verify`, and the deploy
    scripts must be clean at severity `warning`.
- **2026-11-30: Phase R, the review follow-up.** After a review of the
  whole repository the maintainer asked for a phase in this file covering
  everything it found to fix or improve, "so that future AI agents can read
  the BUILD.md file and do everything found in the review that should be
  done and implement whatever strategic recommendations you found". That is
  Phase R. The course is still complete at v2.0.0: Phase R adds no lesson,
  renames nothing, adds no dependency and changes none of D1-D10. The
  request was read as the go-ahead for R7 (explaining `switch`, `typedef`,
  `const`, `snprintf` and the kinds of non-portable behaviour inside
  existing lessons, earlier pointers to the sanitizers, and Part 2's
  exercise solutions), which is more than a correction. It was **not** read
  as a go-ahead for anything on the server, for the Content expansion
  ideas, or for W8+; those still wait for an explicit yes. Two of the
  review's suggestions were replaced rather than adopted: Dependabot (it
  opens pull requests and bumps pinned versions; R5.7 audits on a schedule
  instead) and firewall settings on `umami.service` (R1.3 removes the
  default password instead).
- **2026-11-22: the project is complete at v2.0.0.** The maintainer
  declared the course finished and asked for a final release. It is
  v2.0.0, not v1.0.0: a `v1.0.0` tag and GitHub release already existed
  (2026-03-26, the move to mdBook), and published tags are not moved. The
  unfinished items stay in this file, unticked, as a record of what was not
  built; none of them is planned. Accounts and analytics stay off in
  production unless the maintainer finishes their optional steps (see
  **Now**).
- **2026-11-21: the host's web platform contract.** The maintainer adopted
  one standard for every site on the host (`docs/web-platform.md` in
  `ubuntu-vm-backup`, which wins over this file where they differ): pnpm
  12.18.0 instead of npm, Node 26.13.1 from `/opt/node-26`, exact pins at the
  baseline versions, `pg` instead of postgres.js, the host PostgreSQL cluster
  for tests too (`cfromthegroundup_test` replaces `site/compose.yaml`), and
  fix-forward deploys with a candidate check before a release takes traffic.
  Drizzle's bookkeeping moved to `drizzle.__drizzle_migrations` as the
  contract says; the old `app.__drizzle_migrations` stays, unused. This
  supersedes the 2026-11-20 choices of npm, `.nvmrc` 24, postgres.js and the
  Compose database below. The framework, features and behaviour are
  unchanged. Accounts and analytics stay off.
- **2026-11-21: no rollback.** The maintainer decided the site stays on
  SvelteKit and there are no rollbacks on any of the host's sites.
  `site/deploy/rollback.sh` is gone, and a cutover that fails stops and is
  fixed forward. Do not add rollback tooling back.
- **2026-11-20: how exercise solutions are stored and shown.** One `.c` file
  per exercise in `exercises/<chapter-slug>/`, outside `Part */` so the
  lesson rules (one marker per file, every file embedded in a chapter) do
  not apply and no lesson path changes. Every exercise gets a program that
  compiles, including the "what happens if" ones, whose answer is in the
  comments, so one check covers them all. Solutions are not embedded in
  the chapters: the book links to the directory and to the site, and the
  site reads the files at build time and shows them closed. The directory
  names follow the chapter slugs, which are already stable URLs.

- **2026-11-20: go-ahead for the Fuzzing item.** The maintainer asked in chat
  to "proceed with the BUILD.md file and do as much as you can". That was
  read as the go-ahead for the Fuzzing item under Content expansion, which
  is tooling: no new lesson, no new dependency (libFuzzer ships with
  Clang). The other Content expansion items add lessons or dependencies and
  still wait for an explicit yes.

- **2026-11-20: the maintainer settled D1-D9.**
  - D1: the lessons teach **C17**. Every `-std=c11` became `-std=c17`, lesson 1
    explains the standards, and the site's `C_STANDARD` is `c17`. The smoke
    check now compiles with `-std=c17` and, when the compiler accepts it,
    again with `-std=c23`; the sanitizer check, clang-tidy and the analyzer
    use C17.
  - D2: keep the directory names. External links matter more than shorter
    paths; the sync script stays.
  - D3: **WSL** is the official Windows path. Run lines say "On Windows
    (WSL)", not `.exe`.
  - D4: build the debugging, undefined behaviour and testing lessons as a new
    **Part 6** (lessons 36-38), appended so no published URL moves. The other
    content tracks stay as ideas.
  - D5: keep `@date` as the first-published date.
  - D6: keep the mdBook as a mirror with the banner. So the book gets a setup
    chapter too.
  - D7: GitHub sign-in only.
  - D8: keep the Compiler Explorer link-out.
  - D9: self-hosted **Umami** analytics (W9). The images in `assets/images/`
    were deleted at the same time.
- **2026-11-20: W6 uses `+server.ts` JSON endpoints, not remote functions.**
  BUILD.md planned remote functions for progress, but in SvelteKit 3.1 they
  are still experimental and need Svelte's experimental async mode across the
  app. Three small endpoints under `/api/progress` do the same job with stable
  APIs; JSON bodies cannot be sent cross-site without CORS, so they are safe
  from CSRF. Revisit when remote functions are stable.
- **2026-11-20: W6 built with D7's default (GitHub sign-in only)**, so the
  code is ready; the maintainer can still pick other methods. Accounts are off
  until the GitHub OAuth app and `accounts.env` exist.
- **2026-11-20: production deploy follows the host's conventions.** The site
  runs on `ubuntu-vm` like its other sites rather than as BUILD.md first
  sketched: port 4317 (not 3000), `/srv/www/cfromthegroundup.com/releases`
  with a `current` symlink, the shared Node 24 runtime at `/opt/node-runtime`,
  credentials in `/etc/web-apps/cfromthegroundup/`, database roles
  `_owner`/`_migration`/`_web`, and `prepare.sh` + `cutover.sh` under
  `with-deploy-lock` instead of a `git pull` deploy script. D10: DNS only, so
  Caddy's automatic HTTPS.
- **2026-11-20: site scaffold choices (W1).**
  - Postgres client: **postgres.js** (`postgres`), the `sv add drizzle`
    option for PostgreSQL. It needs no native build and Drizzle supports it
    directly (`drizzle-orm/postgres-js`).
  - Node: `.nvmrc` pins **24** (production and CI); `engines` says `>=24` so
    newer local Node versions still install with `engine-strict`.
  - Local database: `site/compose.yaml` runs `postgres:18` on
    **127.0.0.1:5434**, so it does not collide with a PostgreSQL already on 5432.
  - Migrations only: the `db:push` script from the scaffold was removed so the
    schema can only change through committed `drizzle-kit generate` migrations.
  - E2E tests run against the real adapter-node server (`node build`), not
    `vite preview`.
- **2026-11-20: the website is the primary focus.** `cfromthegroundup.com`,
  self-hosted on the maintainer's Ubuntu server. The stack is SvelteKit 3,
  Svelte 5, TypeScript, Tailwind CSS 4, PostgreSQL 18 + Drizzle,
  adapter-node and Caddy. The site lives in `site/` in this repo and reads
  course content from the existing lesson and chapter files at build time.
- **2026-11-20: book listings are generated, not hand-copied.** The `.c` files
  are the single source of truth, and chapters embed them through
  `<!-- source: ... -->` markers synced by `scripts/sync_chapters.py`. CI fails on
  drift. Chosen over `{{#include}}`, which cannot handle the directory names, and
  over renaming the directories (see D2).
- **2026-11-20: lesson sources are ASCII only.** Em-dashes became `--` and `π`
  became "Pi", matching the book prose.
- **2026-11-20: mdBook is pinned to 0.5.4 in CI**, so CI matches local builds.
- **2026-05-16: license is MIT** (briefly GPL-3.0 in April 2026, then back to
  MIT).
- **2026-03-31: C23-first verification.** The smoke check prefers `-std=c23` and
  falls back to `-std=c17`, and CI runs both Clang and GCC.
- **2026-03-26: v1.0.0.** The project was converted to an mdBook published on
  GitHub Pages.

## Done log

Newest first. One short entry per piece of work: what changed, why, and how it
was checked. The full detail belongs in the commit body.

- **2026-11-30:** Deployed `fa199a6` (R7.3) at the maintainer's request.
  `prepare.sh` passed (unit, e2e and build checks), and the cutover ran all
  eight steps with no migration to apply and the Caddy fragment unchanged.
  `/healthz` and `/version.txt` report `fa199a6`, and the lesson pages for
  chapters 10-15 show three solutions each.
- **2026-11-30:** R7.3, worked solutions for Part 2: 18 programs for the
  exercises of chapters 10-15 (pointers, arrays, structs, `malloc`, file
  I/O, `argv`), linked from each chapter and shown on the site (deployed in
  `fa199a6`). The smoke check runs them in a scratch directory, passes
  arguments, and asserts on each answer (47 new assertions). Checked with
  `make verify GCC=gcc-16`, `make analyze GCC=gcc-16`, `make smoke-linux`
  and `make sanitize-linux`. Phase R is done apart from R1.7 (maintainer).

- **2026-11-30:** Deployed Phase R's site changes. The first cutover of
  `be5afb0` stopped at step 4 (candidate): `GET /api/account` answered 500
  because the new read limit asked for the client address, which throws
  without X-Forwarded-For when `ADDRESS_HEADER` is set (see R2.2). The live
  release was untouched. Fixed forward with a test that runs the build with
  production's address settings.
- **2026-11-30:** R7.1 and R7.2, curriculum (details under each item).
  The course now explains `switch`, `const` and `typedef` where they first
  appear, shows `snprintf` as the safe way to build a string (lesson 9),
  and tells undefined, unspecified and implementation-defined behavior
  apart (lesson 37); chapters 10, 13 and 20 point to the sanitizers.
  Seven new glossary entries. Checked with `make verify GCC=gcc-16`.
  R7.3 is the open item.
- **2026-11-30:** R6, documentation (details under each item). Five
  glossary citations fixed after a scripted check of every entry; the
  setup pages name the lessons that really need POSIX (26, 29, 30) and
  ncurses (33, 35), from the metadata on the site and checked by a spec
  for the book, and install `git`; every lesson and solution says `cc`;
  `CONTRIBUTING.md`, `SECURITY.md` and two issue forms for outside
  contributors, linked from the README. Checked with
  `make verify GCC=gcc-16` and the setup e2e tests.
- **2026-11-30:** R5, checks and CI (details under each item). The
  sanitizer check fails, rather than skips, when lesson 26's server dies
  at startup (shown with a planted bug the old script passed); lesson 31
  runs under both checks; `.clangd` uses `-std=c17`; `pty_run.py` sizes
  the terminal in the child and survives a failed write (neither fault
  reproduced); the book is published only after `verify` passes, with the
  link check; every action is pinned to a commit, with job timeouts and a
  `verify` concurrency group; a weekly `audit` workflow checks the site's
  dependencies. Checked with `make verify GCC=gcc-16` and `actionlint`.
- **2026-11-30:** R4, lesson corrections (details under each item).
  Lesson 17 keeps the last record of a file with no final newline, rejects
  `nan` and `inf` GPAs and loses its dead code; lesson 25 checks `ERANGE`
  (shown on 32-bit Linux); lesson 28 copies before it frees when a key is
  updated with its own value; lesson 29 explains why its `echo` example
  prints quote marks; lesson 35 erases its status line; lesson 26's server
  can be restarted at once (`SO_REUSEADDR`) and prints with `inet_ntop`.
  New smoke-check assertions and a `tests/test_hash_table.c` case each
  failed on the old lessons (lesson 35's has no reliable check, as the
  item allowed). Chapters 17, 26 and 29 and the glossary (NaN,
  `feof`/`ferror`, `SO_REUSEADDR`, TIME_WAIT, `inet_ntop`) follow. Checked
  with `make verify GCC=gcc-16`, `make smoke-linux` and
  `make sanitize-linux`.
- **2026-11-30:** R3, site interface corrections, done in code (details
  under each item). The part count comes from the course data and the
  about page includes Part 6; "On this page" follows client-side
  navigation and has unique ids; the phone outline, the phone "On this
  page" and a "Try it online" failure reset on the next lesson; "Try it
  online" times out; lesson cards nest validly; search covers glossary
  terms and the setup guide; setup commands have copy buttons; lessons
  print cleanly. 11 new e2e tests (each shown to fail on the old code)
  and new specs; the whole e2e suite (86 tests) and
  `make verify GCC=gcc-16` pass. The setup page was checked in the
  browser at phone width in both themes, which found the double frame
  around its commands (fixed). Not deployed.
- **2026-11-30:** R2, site server hardening, done in code (details and the
  failing-first evidence under each item). `/api/progress` accepts only
  the course's lessons; the rate limiter keeps renewed windows, counts
  IPv6 by /64 and limits reads too; `/healthz` asks the database at most
  every 2 s; a partial accounts configuration stops the server at startup;
  the data download has every stored column except secrets, and the
  GitHub avatar is no longer stored; synced progress survives blocked
  localStorage, sends one request at a time and stops writing when the
  learner signs out mid-sync. 19 new unit tests and 3 new e2e tests; the
  whole e2e suite (75 tests, accounts on) and `make verify GCC=gcc-16`
  pass. Not deployed.
- **2026-11-30:** R1 applied on `ubuntu-vm` at the maintainer's request, at
  `8b6bec3` (CI green). Checked first, without printing a secret: both
  scripts parse the stored passwords and would rewrite the three env files
  byte for byte, so no password could change under the running site. Then,
  under the deploy lock: `umami/install.sh` (existing release, no rebuild)
  replaced the default admin password, and `provision.sh` made the backup
  directory and its 42 files root-only and installed the new backup script
  and unit. Verified on the server: the default Umami login answers 401
  and the generated password 200; the tracker answers through Caddy; a
  hand-started backup run succeeded in its sandbox and wrote a
  `root:root 0600` archive whose checksum verifies; the site's `/healthz`
  answered `ok` with revision `4112094` before and after. The site itself
  was not deployed or restarted. Not yet seen live: a deletion by the
  28-day pruning (first due 2026-12-19) and the two `cutover.sh` changes
  (next deploy).
- **2026-11-30:** R1, production secrets and retention, done in code
  (details and tests under each R1 item). The nightly backup and its
  directory are root-only and it prunes archives and pre-migration dumps at
  28 days; `provision.sh` and the Umami installer no longer put passwords on
  a command line; the Umami installer replaces the default `admin` / `umami`
  password; `cutover.sh` checks a new unit before installing it and always
  stops its candidate; `make check-shell` runs shellcheck in `make verify`
  and CI. The scripts cannot run on a Mac, so each change was tested in an
  Ubuntu container against the real tools, with the old code shown to fail
  where that was possible (secrets visible in `ps`, shellcheck's error).
  Nothing was run on the server: R1.1-R1.3 stay unticked until the
  maintainer applies them. Reading the host's backup docs turned up R1.7:
  its off-site copy keeps database snapshots for up to two years, which
  `/privacy` does not say. Checked with `make verify GCC=gcc-16`.
- **2026-11-30:** Wrote Phase R from the 2026-11-30 review: 7 milestones,
  41 items, each naming its files and lines, the fix and the check to add
  first. Nothing was fixed yet except this file's Tech stack table, which
  still said Node 24. Every finding was checked against `145f911` before it
  went in. Reproduced with builds: lesson 17 saving `nan` as a GPA and
  dropping a last line with no newline, lesson 28's use-after-free on a
  self-update (AddressSanitizer), lesson 29 printing the quote marks, and
  shellcheck's SC1087 in `provision.sh`. The rest were read in the code.
  Five claims did not hold and are listed under "Checked and dropped".
  **Now**, the Milestones table and AGENTS.md's status section point at
  the phase. Docs only; checked with `make verify GCC=gcc-16`.
- **2026-11-22:** Released v2.0.0, the final release. **Now** says the
  project is complete and lists the optional maintainer steps and what was
  not built; the Milestones table, AGENTS.md and the README say the same,
  and `CHANGELOG.md` records v1.0.0 and v2.0.0. Checked with `make verify`
  before tagging; CI's `verify` workflow was green on the commit before.
- **2026-11-22:** The README headline said 35 programs; the course has had
  38 lessons since Part 6 landed, and the site, the portfolio and the profile
  README all say 38. It now says 38, and so does the GitHub description. Also
  `origin` now pushes to GitHub and Codeberg over SSH, as the maintainer's
  other repositories do; the Codeberg mirror was 52 commits behind and is
  level again. AGENTS.md says so. Checked with `make verify`.
- **2026-11-21:** Umami moved to Node 26, the last process on the host's
  Node 24 runtime, so that runtime could be removed. `umami.service` now
  starts `/opt/node-26/bin/node`, and `install.sh` builds with that Node and
  the host's pnpm 12.18.0 instead of Node 24's corepack and pnpm 12.3.4
  (Umami v3.4.1 names 12.3.4 in `engines.pnpm`; 12.18.0 installs its lockfile
  unchanged). Checked before the switch: the existing v3.4.1 build started on
  Node 26 as a candidate unit on port 4471 (tracker script, heartbeat, login
  page, and a database query through the collect endpoint), and a scratch
  clone built from source on Node 26 with the new commands. Then the unit was
  installed under the deploy lock and Umami restarted: active on
  `/opt/node-v26.13.1-linux-x64/bin/node`, `/stats/script.js` 200 through
  Caddy. The release on disk is the one built on 2026-11-20; no data, role or
  password changed. `bin/web-conformance` passes for this repository.
- **2026-11-21:** tenth production deploy, commit `4112094` (the platform
  move below), with the new cutover on its first run: pre-migration dump,
  the migrator moved the one bookkeeping row to `drizzle` and applied
  nothing, the candidate passed on 127.0.0.1:4400 under the new unit, the
  switch installed the unit, `web-live` reported
  `/opt/node-v26.13.1-linux-x64/bin/node` in the new release with revision
  `4112094`, and `caddy-apply` reloaded the fragment (comment change only).
  Public checks through Caddy passed: `/healthz` with the revision, the pages,
  `/version.txt`, headers, lesson file `Content-Type`, client address, `www`.
  The old Node 24 process ignored SIGTERM for 35 s and was killed (postgres.js
  kept it alive); the new build exits in about 0.1 s after SIGTERM with its
  pool open. `4112094` itself only changed `prepare.sh` to build the release
  from a clean production install (the first attempt carried 382 MB of
  devDependencies in `node_modules/.pnpm`; now 55 MB).
- **2026-11-21:** moved the site to the host's web platform contract
  (Decision log). npm to pnpm 12.18.0 (`pnpm import` from the old lockfile,
  then `pnpm install`), Node 26.13.1 (`.node-version`, `engines`, CI, the
  unit's `ExecStart`), every dependency pinned exactly (all matched what npm
  had installed except `@types/node`, 24 to 26 with the runtime),
  postgres.js to `pg` in `getDb()`, the migrator and the e2e helpers,
  `/healthz` now reports the release's `REVISION`, and `prepare.sh` /
  `cutover.sh` follow the contract's flow (dump, migrate, candidate on a
  4400-4499 port under the new unit, switch, live check, `caddy-apply` only
  for a changed fragment). The README and About page no longer say "no
  trackers" without qualification: they describe the self-hosted, cookieless
  Umami that analytics will use, and About now follows `UMAMI_WEBSITE_ID`
  like the privacy page. Checked: `pnpm run check`, `lint`, 82 unit tests,
  the build, and all 72 e2e tests against `cfromthegroundup_test` on the host
  cluster under Node 26.13.1, twice: on a fresh database, and on a restore of
  the production dump, where the new migrator moved the one bookkeeping row,
  applied nothing and was a no-op on a second run. The C, book and fuzz parts
  of `make verify` ran on the Mac (Node 26.13.0 there is not the pinned
  26.13.1, so `site-verify` ran on the server).
- **2026-11-21:** rollback retired at the maintainer's request (Decision
  log). Deleted `site/deploy/rollback.sh`; `cutover.sh` no longer copies
  rollback tools or the previous unit and Caddy file and, on failure, stops
  and prints the live release and its record directory. The runbook and
  AGENTS.md describe fixing forward. Checked with `bash -n` on the deploy
  scripts and `git diff --check`; one comment changed in
  `site/scripts/migrate.ts`, no other application code. The next deploy is
  the first with the new cutover script.
- **2026-11-21:** ninth production deploy, commit `c7fe8d3`, at the
  maintainer's request (the monospace fix for prose snippets, the lesson 34
  fix, the fuzz check and the Part 1 solutions). CI was green first; prepare
  and cutover passed on the first try (backup taken, no new migrations).
  Checked from outside: `/version.txt`, `/healthz`, `/api/account` (off),
  every page type, a 404, the `www` redirect, a lesson file as `text/plain`,
  the lesson 6 zip with its three solutions, and chapter 34's new section.
  In a headless browser on the live lesson 6 page: a prose snippet and the
  listing are both 13px monospace, a solution opens, the chapter's link
  jumps to `#solutions`, and the console has no errors. No tracker loads
  yet. `cfromthegroundup`, its backup timer, `umami` and `caddy` are active.

- **2026-11-20:** worked solutions for Part 1's exercises, at the
  maintainer's go-ahead in chat. 27 files in `exercises/<chapter-slug>/`,
  each quoting its exercise and explaining the answer in comments, using
  only what the course has taught by that lesson. `make check-sync` fails
  when a solution's quoted exercise differs from the chapter (it caught one
  paraphrase while this was written), when an exercise has no solution, or
  when the chapter does not link to the directory. The smoke check compiles
  each one in both standards, runs it with no input and with garbage, and
  asserts on its answer (56 assertions); the sanitizer check runs them too;
  `make format`, `tidy` and `analyze` now cover `exercises/`. The site shows
  them under "Solutions" on the lesson page, closed until opened, lists the
  section in the outline, and adds them to the zip downloads. Chapters
  01-09 end with a paragraph linking to the directory and to the lesson's
  page; on the site a link to the site's own address becomes a path, so it
  jumps within the page. Chapter 1's exercise 2 asked for three lines from
  one `printf` with "two `\n`s"; it now says three.
  Also fixed here: the new fuzz check failed about 3 runs in 20 on macOS
  with a LeakSanitizer report about libFuzzer's own memory-watching thread,
  not the lessons (a `make verify` run caught it). `-rss_limit_mb=0` stops
  that thread from starting; 20 runs in a row then passed, against 17 of 20
  without the flag.

- **2026-11-20:** the fuzz check (see the ticked Fuzzing item) and a lesson
  34 fix found while writing it. A line longer than lesson 34's 256-byte
  buffer was read in pieces, and a piece that looked like a record became
  a user: 255 `x`s followed by `7,ghost,3,1` gave a user called `ghost`.
  The loop now discards the whole line with a warning (`strchr`, `feof` and
  the `fgetc` loop, all taught by Lesson 25) and stops if that line was the
  last. The lesson also says `%d` cannot report overflow and points to
  `strtol`. Chapter 34 gained a "Lines That Do Not Fit" section. Lesson 34
  had no behavioural check; `run_data_parser_check` in the smoke check now
  covers the sample file, the overlong line (it failed against the old
  lesson), the 10-record limit, a last line with no newline and a missing
  file. Both overlong inputs are fuzz seeds.

- **2026-11-20:** code snippets in lesson prose were set in the sans-serif
  font at 16px instead of the monospace font, on every lesson page since W3:
  `.prose :where(ul, ol, table, pre)` in `app.css` came after `.shiki` and
  won. Found by looking at the live site; no test saw it. `pre` is out of
  that rule, and `lessons.e2e.ts` now checks that a prose snippet and the
  full listing use the same monospace font (it failed before the fix).
  Checked in the browser against `node build`, dark at desktop width and
  light at phone width. Not deployed yet.

- **2026-11-20:** eighth production deploy, commit `ecbc570`, which moves the
  Umami route to port 4321; `/stats/script.js` then answered 503 (nothing
  there yet) instead of reaching daybyword.com. Then Umami itself, at the
  maintainer's request. The first two installs stopped at the build, with
  nothing started: Umami v3.4.1 requires exactly pnpm 12.3.4 but names no
  `packageManager`, so corepack picked the newest pnpm, first for the
  install and then for the build's own nested `pnpm` calls (`2c7556a`,
  `7999685` fix both). The third install built and started it. Checked:
  `umami.service` active as `umami` on 127.0.0.1:4321; through Caddy
  `/stats/script.js` is 200 (4.7 KB of JavaScript) and `/stats/api/send`
  answers (400 for an empty post); `/stats/`, `/stats/login`,
  `/stats/api/auth/login` and `/stats/api/websites` are 404 from the site;
  daybyword.com still owns 4318 and answers 200; the site serves `ecbc570`,
  `/healthz` is ok and no tracker loads yet.

- **2026-11-20:** seventh production deploy, commit `8a5c018` (D1-D9, the
  prose audit, lessons 25 and 35 fixes, Part 6, glossary, boxes and
  exercises, W9 code). CI was green first; prepare and cutover passed on the
  first try (backup taken, no new migrations), including the new lesson-file
  `Content-Type` check. Checked from outside: `/version.txt`, `/healthz`,
  `/api/account` (off), every page type including `/parts/6`, lessons 36-38
  and `/glossary`, an Open Graph image, the course zip, a 404, the `www`
  redirect, lesson files as `text/plain`, a sitemap with 38 lessons, lesson 5
  with its box, exercises and C17 command, and no tracker with the privacy
  page still saying "no analytics". One mistake found: `/stats/script.js`
  answered 404 from another site, because port 4318, which the Umami route
  uses, belongs to daybyword.com on this host. Harmless while analytics is
  off (nothing requests `/stats/`), but fixed at once: Umami moves to 4321
  (free on the host), `common.sh` lists the ports other sites use, and
  cutover now fails if anything but `umami.service` holds Umami's port.

- **2026-11-20:** W9 in code: Umami's installer and unit, the Caddy routes
  for its tracker, the site's tracker switch (`UMAMI_WEBSITE_ID`, empty for
  now) and the privacy text that appears with it. Tested with a test ID
  (one tracker, no CSP violations), with the ID empty (no tracker), and the
  Caddy routes with a local Caddy and a stub upstream. The page-spec glossary
  test reads `SUMMARY.md` instead of loading the whole course, which timed
  out under load.

- **2026-11-20:** Part 6 and the Later items. Lessons 36 (debugging), 37
  (undefined behavior) and 38 (testing in C) with chapters, `tests/` for
  lessons 20 and 28, and smoke and sanitizer checks that prove each lesson's
  claims (the `-DSHOW_BUG` and `-DSHOW_UB` builds produce the reports the
  comments show). Every chapter gained a "What you'll learn" box and three
  exercises; the book gained a setup chapter and a glossary (120 terms),
  which the site serves at `/glossary`. Checked with `make verify`, the site
  e2e tests (axe on `/glossary` in both themes), `make sanitize-linux` (101
  runs, MSan included) and `make smoke-linux`; the pages were checked in the
  browser in both themes and at phone width. GCC's ASan on macOS hangs while
  symbolizing, so lesson 36's ASan check runs with `symbolize=0` and looks
  for the variable name instead of the function name.

- **2026-11-20:** the chapter prose audit and three Ideas inbox fixes.
  - Prose: every chapter read beside its lesson (see the ticked item in Now
    (P1)).
  - Lesson 25 split any line longer than its 1024-byte `fgets` buffer when it
    loaded a file, so opening and saving changed the file. `read_whole_line`
    grows its buffer with `realloc` (taught where it first appears). The smoke
    check loads and saves a file with a 3000-character line and compares it;
    that check failed against the old lesson (5 lines after saving, 3
    before).
  - Lesson 35 drew its prompt and the player's typing on the bottom border of
    a 2-row input window, and read commands with echo off (`noecho()`), so
    nothing the player typed was visible; a long command also stayed behind
    a shorter one. The status and input windows are 3 rows, `ui_get_input`
    turns echo on while it reads, and `ui_draw` erases the input window.
    Checked by capturing the 80x24 screen in tmux before and after. The
    sanitizer check types `xyzzy` and expects to see it, which fails against
    the old lesson.
  - Lesson files under `/lessons/<slug>/files/` had no `Content-Type`, so
    opening one downloaded it. The Caddy site serves them from
    `build/prerendered` as `text/plain; charset=utf-8` (tested with a local
    Caddy: `.c`, `Makefile`, and a missing name falling through to Node),
    and `cutover.sh` checks the header on every deploy.

- **2026-11-20:** the maintainer settled D1-D9 and set the repo homepage.
  D1: 123 `-std=c11` commands became `-std=c17` (lessons, chapters, lesson
  31's Makefile, the site's `C_STANDARD` and its tests), lesson 1 explains the
  C standards, and the README and book intro teach C17. The smoke check now
  requires `-std=c17` and compiles all 37 source files again with
  `-std=c23`; the sanitizer check, clang-tidy and the analyzer use C17. D3:
  the 28 "On Windows: `x.exe`" lines say "On Windows (WSL): `./x`". D5 is
  written into AGENTS.md. The 7 unused images were deleted, and the GCC
  analyzer step is blocking (it passed on every CI run). Checked with `make
  verify`.

- **2026-11-20:** sixth production deploy, commit `25146a8`, which brings the
  site up to date with the lessons (stricter-warning edits, lesson 21's
  integer promotion, lesson 35's checked `fseek`, chapter prose fixes).
  Prepare and cutover passed first time (backup taken, no new migrations).
  Checked from outside: `/version.txt`, `/healthz`, `/api/account` (off), a
  spoofed `X-Forwarded-For` ignored, the `www` redirect, a runtime 404, the
  new text on lessons 18, 21 and 35 and in a file download, the search index,
  sitemap, course zip and an Open Graph image. The launch-check link crawl
  (45 pages, 289 internal and 45 external URLs) and axe in both themes (92
  runs) were clean again.

- **2026-11-20:** static analysis. `.clang-tidy` turns on `bugprone-*`,
  `clang-analyzer-*` and `cert-*`; of 147 findings, all but one came from
  seven checks that flag what the course teaches on purpose or a safe idiom
  (unchecked `printf` returns, `strcpy`/`memcpy`, `1 << 7` masks, `scanf`
  conversions, `void *` conversions, `buf[strcspn(...)]`), which are off with
  the reason written next to each. The one real finding: lesson 35 used
  `rewind`, which cannot report failure; it now uses a checked
  `fseek(file, 0, SEEK_SET)` as lesson 30 does. `make tidy` (in `make
  verify`) and the new `analyze` CI job run clang-tidy 23 (pinned from PyPI)
  and fail on any finding; `make analyze` runs GCC's `-fanalyzer`, clean
  with GCC 15 and 16, and non-blocking in CI for now. Both were checked to
  fail on a planted null dereference.

- **2026-11-20:** `.clang-format` and `.clangd`. The format (LLVM base,
  4-space indents, Allman braces, right-hand pointers, no column limit, no
  comment reflow, includes left in order) differed from the lessons in only
  12 lines, all trailing-comment alignment in lessons 25, 30 and 35, which
  were reformatted. `make format` applies it, `make check-format` is part of
  `make verify`, and the mdbook CI job checks it with clang-format 23.1.5
  from PyPI. `.clangd` gives editors the smoke check's warning flags.

- **2026-11-20:** sanitizer coverage for the lessons.
  `scripts/sanitizer_check.sh` (`make sanitize`, part of `make verify`, and a
  `sanitizers` CI job with `SANITIZERS_REQUIRED=1`) builds every lesson but
  33 with ASan, UBSan and LeakSanitizer and runs each with canned valid and
  bad input (lesson 26 as a server and client pair; 33 and 35 in an 80x24
  pseudo-terminal through `scripts/pty_run.py`, which types their keys),
  repeats the non-terminal runs under MemorySanitizer, and runs lesson 30
  under ThreadSanitizer. A harness also loads lesson 35's world from a good
  map, two bad ones and a missing file and frees it. Every lesson is clean
  (90 runs on Linux with Clang 19; macOS skips MSan). The terminal run was
  checked to catch an injected heap overflow in lesson 35's `look`. Checked that it fails on
  an injected leak (LeakSanitizer names `create_node` in lesson 20) and on an
  injected uninitialized read (MemorySanitizer names the line and the
  allocation). `make sanitize-linux` runs it in Docker; MSan needs
  `--security-opt seccomp=unconfined` there, and the CI job lowers
  `vm.mmap_rnd_bits` so MSan and TSan can map their shadow memory.

- **2026-11-20:** stricter warnings, CI upkeep, book link checking, a Linux
  smoke target, and the automated part of the W7 launch check.
  - Stricter warnings: `-Wshadow -Wconversion -Wsign-conversion
    -Wmissing-prototypes` are in `BASE_CFLAGS`. The 33 Clang warnings (plus
    GCC's `htons` ones) are fixed: lessons 16, 18-21, 23-25 and 28-30 gained
    a `// --- Function Prototypes (Lesson 7) ---` block, and each narrowing
    conversion is a cast with a comment saying why the value fits (13, 17,
    21, 26, 28, 35). Lesson 21 now teaches INTEGER PROMOTION where `~a` and
    `c << 2` need a cast back to `uint8_t`, and chapter 21 has a matching
    section (its operator list, which rendered as one paragraph, is a real
    list now). The lesson 35 harness declares its renamed `main`. Checked
    with Clang and GCC 16 on macOS and GCC 15 and Clang on Linux.
  - `make smoke-linux` runs the smoke check under glibc in Docker (`gcc:15`
    with Clang added), from the Ideas inbox.
  - CI: `actions/checkout@v7`, `setup-node@v7`, `configure-pages@v6`,
    `upload-pages-artifact@v5`, `deploy-pages@v5` (all Node 24; the only
    breaking change that touches us is upload-pages-artifact dropping
    dotfiles since v4, and the book's one dotfile, `.nojekyll`, is not
    needed for an Actions deploy). `deploy.yml` checks the listings before
    publishing and can be run by hand (`workflow_dispatch`).
  - `scripts/check_book_links.py` checks every internal link, asset and
    `#anchor` in the built book (1049 links in 37 pages, all fine), runs in
    `make book` and CI, and was checked to fail on a missing file and on
    missing anchors. No mdBook 0.5 link-check preprocessor is maintained.
  - W7 launch check on production: links, axe and Lighthouse all clean (see
    W7). Only a manual screen-reader pass is left.
  - The Caddy e2e test (`healthz/address/address.e2e.ts`) could fail with
    ENOTEMPTY when it deleted Caddy's data directory while Caddy was still
    exiting; it now waits for the exit (20 repeated runs pass).

- **2026-11-20:** fifth production deploy, commit `a14e994` (chapter 6's
  opening `printf` example in a code fence). Prepare and cutover passed on
  the first try with the fixed checks (backup taken, no new migrations).
  Checked from outside: `/version.txt`, `/healthz`, `/api/account` (off),
  the spoofed `X-Forwarded-For`, the `www` redirect, every page type, the
  search index, sitemap, zip, an Open Graph image, a runtime 404, chapter 6
  rendering its example as a code block, and no console errors. The book's
  Pages deploy for `a14e994` failed in GitHub (see CI upkeep); this record's
  push publishes it.

- **2026-11-20:** fourth production deploy, commit `9412c1b` (the lesson
  correctness fixes from `46208f2`). The first attempt, at `46208f2`, failed
  cutover's home-page check and rolled itself back to `de586a7` with the site
  up throughout: the check piped curl into `grep -q` under `pipefail`, so
  when grep exited at the match curl failed writing (error 23) and
  `local_get` retried until it gave up. `9412c1b` fetches pages in full before
  matching (`cutover.sh` and `prepare.sh`). Its prepare and cutover passed,
  including all of cutover's checks (no new migrations; backup taken).
  Checked from outside: `/version.txt`, `/healthz`, `/api/account` (off), the
  client address with a spoofed `X-Forwarded-For`, the `www` redirect, every
  page type, the search index, sitemap, zip and file downloads, an Open Graph
  image, a runtime 404, the new lesson text, and no console errors on a
  lesson page.

- **2026-11-20:** lesson correctness review of all 35 lessons, and the
  unsafe-API audit.
  - Bugs fixed: lesson 25 parsed bytes past the end of the text for an empty
    line or a bare command, ran the rest of an overlong line as a command, and
    accepted "pq" and "d abc"; lesson 26 printed unterminated buffers when a
    full 2000 bytes arrived, never validated the client's IP or port, and left
    `sockaddr_in` padding uninitialized; lesson 28 did not check `malloc`;
    lesson 30 joined threads that `pthread_create` failed to start; lesson 33
    kept drawing after `endwin()` when colors were missing and used `attron`
    on the wrong window; lesson 35 acted on an unfilled buffer when
    `wgetnstr` failed, drew wrapped log messages over each other, and did not
    check `newwin`. Lessons 14, 17 and 25 now check `fclose` after writing.
  - Wrong comments fixed in lessons 4 (`a / 3`; "no boolean type"), 11
    (`scanf` with a string in Lesson 3), 13 (the `malloc` cast is required),
    16 (`10 plus 5` gives the usage message), 20, 22 and 31 (`"..."` includes
    search the current directory), 23, 26 ("this lesson and the next"), 28
    (the hash "sums" characters; which keys collide), 30, 32 (`-lm` on
    macOS), 33 (`exit` not taught yet) and 35 ("sscanf is used").
  - Unsafe APIs: `atoi`/`atof` replaced by `strtol`/`strtod` with checks in
    15, 16, 25 and the 26 client (lesson 15 now teaches why); every remaining
    `strcpy`/`strcat` (9, 12, 17, 25, 28, 35) has a comment showing the
    destination is big enough; 34's `strtok` example is bounded. No lesson uses
    `sprintf`, `gets` or an unbounded `%s` read.
  - New smoke checks for lessons 15, 16, 25, 26 (client arguments) and 28;
    each was verified to fail against the old lesson. Smoke check run on macOS
    (Clang, GCC 16) and on Linux in `gcc:15` (GCC 15, Clang).

- **2026-11-20:** third production deploy, commit `de586a7` (W5's migrator
  and client-IP check, W6, W7's Open Graph images). `prepare.sh` passed,
  including the migrator's `--check`; cutover took a backup, applied
  `0000_accounts_and_progress`, and its checks passed (`/version.txt`,
  `/healthz`, `/api/account`, `/healthz/address` with a spoofed
  `X-Forwarded-For`, the `www` redirect). Checked from outside: a spoofed
  `X-Forwarded-For` is ignored and the app sees the real client address;
  `/account` and `/privacy` render; `/api/account` says accounts are off;
  `/api/progress` is 401 without a session; the Open Graph images are served;
  no console errors on a lesson or the account page. The book on GitHub Pages
  shows the link to the site.

- **2026-11-20:** most of W7: Open Graph images for every page and lesson,
  the site first in `README.md`, a banner in `src/index.md`, and a link on
  every book page to the same lesson on the site (D6's default).

- **2026-11-20:** W5 finished in code and W6 built.
  - W5: `/healthz/address` and its tests (adapter-node behind the unit's proxy
    settings, and behind a real Caddy); the bundled migrator, run by
    `cutover.sh` after a backup; `prepare.sh` checks it.
  - W6: Better Auth with GitHub, schema `app` with Better Auth's tables and
    `lesson_progress`, `/api/account` (state, export, delete),
    `/api/progress`, synced progress with merge on sign-in, rate limits,
    `/account` and `/privacy`, an optional `accounts.env` in the unit, and the
    runbook's "Migrations" and "Accounts" sections. 19 new unit tests (sync,
    merging, rate limits, config) and 8 account e2e tests; the whole suite
    (63 e2e tests) is green with accounts on.

- **2026-11-20:** second production deploy, commit `ae2d9cf` (the course site:
  W2-W4, CSP, sitemap and structured data, lesson 29 fix). Prepare and cutover
  ran cleanly. Checked live: `/version.txt`, `/healthz` (database ok), every
  page type, the search index, sitemap, robots.txt, zip and file downloads,
  Brotli on pages, the CSP `<meta>`, runtime 404s, the `www` redirect, and no
  console errors on a lesson page.

- **2026-11-20:** EOF and hang sweep of the lessons (see Now). Fixed lesson
  29's infinite loop on file input (`_exit` after a failed `execvp`) and
  added a smoke-check regression for it.

- **2026-11-20:** milestone W4, learner experience.
  - Progress: `site/src/lib/progress/` (pure snapshot logic and a
    `localStorage` backend that syncs across tabs, behind `ProgressBackend`),
    a reactive store connected in the root layout, "Mark complete" on each
    lesson, checkmarks and per-part bars in the sidebar, progress bars on the
    overview and part pages, and "Continue where you left off" / "Up next" on
    the landing page and overview.
  - Search: `/search-index.json` (MiniSearch) over prose sections and source
    comments; a modal combobox dialog opened by the header button, `/` or
    Ctrl/Cmd+K, with arrow-key selection.
  - "Try it online": `site/src/lib/compiler-explorer.ts` builds Compiler
    Explorer client state and posts it to the shortener on click; lesson
    metadata gained `usesFiles` and `online`.
  - `j`/`k` and arrow keys move between lessons (`site/src/lib/shortcuts.ts`
    keeps them away from text fields, code blocks and tabs).
  - Zip downloads per lesson and for the whole course.
  - Tests: unit tests for progress, search, comments, zips and the Compiler
    Explorer client; e2e for each feature (Compiler Explorer is intercepted),
    and axe checks on the open search dialog and on progress UI in both
    themes. 39 e2e tests in all.

- **2026-11-20:** milestone W3, design system and core pages (Lighthouse
  measurement still open).
  - Tokens in `site/src/app.css`; components in `site/src/lib/components/`
    (header, footer, theme toggle, course sidebar, code block, copy button,
    run panel, table of contents, prev/next, badges, lesson card, page meta).
  - Routes: `/`, `/lessons`, `/lessons/[slug]`, `/lessons/[slug]/files/[name]`,
    `/parts/[n]`, `/setup`, `/about` and `+error.svelte`, all prerendered. An
    unknown lesson or part at runtime is a clean 404 (checked against a copy of
    the build outside the repository, as production runs it).
  - Shiki uses `github-dark-default`, whose comment color passes AA contrast on
    the code background.
  - e2e: landing, header navigation, theme persistence, skip link, 404, lesson
    page (listing, run panel, sidebar, prev/next), keyboard tabs, table of
    contents, downloads, mobile outline, part page, and axe-core in both
    themes (30 tests).
  - Chapters 15, 16, 25, 26, 27, 30 and 34 now show run commands with the
    arguments their programs need, and a test keeps them in step with the
    site's metadata.

- **2026-11-20:** milestone W2, course content pipeline.
  - `site/src/lib/server/content/`: `summary.ts` parses `src/SUMMARY.md`,
    `chapter.ts` renders a chapter with unified (remark-gfm, rehype-slug,
    rehype-autolink-headings) and splits it into HTML, listing and run
    segments, `highlight.ts` runs Shiki at build time (`c`, `makefile`, `sh`;
    `github-light` / `github-dark` as CSS variables), and `index.ts`
    (`getCourse()`, `getLesson()`) assembles the typed `Course`.
  - Listings are read from the lesson files themselves, not the chapter copy.
  - `metadata.ts` holds link flags, platform, interactivity and example
    arguments, and generates the compile and run commands.
  - Tests: summary parsing, chapter rendering, the whole real course (35
    lessons, every lesson file embedded once and in sync, TOC ids, prev/next),
    and agreement with `compile_lesson()` in the smoke check.

- **2026-11-20:** first production deploy (most of W5). `site/deploy/` holds
  the Caddy site, the hardened systemd unit, `provision.sh` (database, roles,
  `pg_hba`, credentials, backup timer), `prepare.sh`, `cutover.sh`,
  `rollback.sh` and the runbook. https://cfromthegroundup.com is live with a
  Let's Encrypt certificate, the `www` redirect, a healthy `/healthz` and a
  verified first backup; the other sites on the host were unaffected.
- **2026-11-20:** lesson 32 compiles on Linux again. `M_PI` is not ISO C, and
  glibc hides it under `-std=c23`, so CI's smoke check had failed on both
  compilers since at least the relicense commit, although macOS passed. The
  lesson now defines `M_PI` behind an `#ifndef` guard and explains why, and its
  wrong "defined in <math.h>" comment is fixed. Verified with GCC 15 and Clang
  on Linux.
- **2026-11-20:** milestone W1, site scaffold.
  - `site/` created with `sv create` (minimal, TypeScript) and the prettier,
    eslint, vitest, playwright, tailwindcss (typography), adapter-node and
    drizzle (PostgreSQL, postgres.js) add-ons. It uses the SvelteKit 3
    layout: config in `sveltekit({...})` in `vite.config.ts`, `#lib` subpath
    imports, and env vars in `src/env.ts`.
  - The scaffold's demo table and example tests were removed. `schema.ts` is
    empty until W6.
  - `site/compose.yaml` (PostgreSQL 18), `.env.example`, `.nvmrc`, and the npm
    scripts `dev`/`build`/`preview`/`start`/`check`/`lint`/`format`/`test`/
    `test:e2e`/`db:*`.
  - `GET /healthz` returns 200 `{"status":"ok","database":"ok"}` after a
    `select 1`, and 503 when the database is down or slower than 3 s. Unit
    tests cover the check; a Playwright test hits it on `node build`.
  - `DATABASE_URL` is optional at build time, so builds and CI need no database,
    and required and validated when the server starts.
  - Root `.gitignore`, `make site-verify` (part of `make verify`), `make
    site-e2e`, a `site` CI job on Node 24 with a `postgres:18` service, and the
    AGENTS.md "The website" section.
- **2026-11-20:** input robustness.
  - Lesson 3 now teaches that `scanf` returns the number of items read,
    covering `1`, `0` and `EOF`, and it checks every read. Variables are
    initialized.
  - Lesson 5 explains that check now that `if` has been taught.
  - Lesson 6 recovers from non-numeric input by discarding the line with
    `getchar`, and stops on EOF instead of looping forever.
  - Lesson 13 no longer passes an uninitialized count toward `malloc`.
  - Chapters 3 and 6 gained matching prose sections.
  - `run_input_checks` in the smoke check feeds those lessons valid input,
    garbage and EOF under a timeout and an output cap. Verified that it fails
    against the old lessons 3 and 6.
- **2026-11-20:** maintainability pass.
  - Added `AGENTS.md`, this roadmap, a root `Makefile` (`make verify` / `sync` /
    `serve`), `scripts/sync_chapters.py` and `.editorconfig`.
  - Added the listing check to CI and pinned mdBook.
  - Fixed lesson 1's compile command, which referenced a nonexistent
    `HelloWorld.c`.
  - Fixed chapter 7's broken list rendering.
  - Synced lesson 32's listing.
- **2026-03-31:** C23 smoke-check baseline with c17 fallback, GCC plus Clang CI
  matrix, ASan/UBSan regressions for lessons 30 and 35, and behavioural checks
  for lessons 17, 26, 29 and 30.
- **2026-03-26:** mdBook conversion with 35 chapters and a GitHub Pages deploy.
- **2025 to early 2026:** lessons 1-35 written (originally tracked here as Phases
  1-5).
