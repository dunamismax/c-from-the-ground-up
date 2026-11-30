# Contributing

Thank you for helping. C From The Ground Up is complete (v2.0.0 is the final
release), so the changes it takes now are corrections: a wrong comment, a
lesson that does not compile on a new compiler, a broken link, a bug on
[cfromthegroundup.com](https://cfromthegroundup.com). New lessons and new
site features are not planned.

## Report a problem

[Open an issue](https://github.com/dunamismax/c-from-the-ground-up/issues/new/choose).
There are two forms:

- **Lesson correction**: a comment that is wrong or confusing, code that does
  not do what its comments say, a compile error or warning, an exercise that
  needs something the course has not taught yet. A wrong comment is a bug.
- **Site problem**: something broken or hard to use on the website.

Say which lesson or page, what you expected and what happened. For a compile
problem, include your operating system, the compiler and its version
(`cc --version`) and the exact command and output.

A security problem with the site is different: please do not open a public
issue. See [SECURITY.md](SECURITY.md).

## Pull requests

Issues are welcome for anything. Small pull requests are welcome for
corrections: one fix per pull request, with the check described below. For
anything larger, open an issue first so we can agree on it before you spend
time on it.

## How the repository works

- **The `.c` files are the only copy of the code.** Each chapter in
  `src/chapters/` embeds its lesson's source. Edit the lesson file under
  `Part */`, then run `make sync` to update the chapter; never edit the code
  inside a chapter by hand. The prose above `## Full Source` in a chapter is
  written by hand: if you change what a lesson teaches, change it too.
- **Lessons are ASCII, C17 and warning-free.** They compile with
  `-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow
  -Wstrict-prototypes -Wmissing-prototypes -Werror` under GCC and Clang. Run
  `make format` after editing one.
- **Each lesson uses only what earlier lessons taught,** or explains the new
  thing where it first appears.
- **Files keep their names.** People link to lessons and book pages, so
  lessons, chapters and folders are never renamed or moved.
- **A fix comes with a check.** When you fix a bug, add a check that fails
  without your fix: an assertion in `scripts/smoke_check.sh`, a case in
  `tests/`, or a test in `site/`.

[AGENTS.md](AGENTS.md) has the full conventions and the layout. It is written
for the maintainer's own sessions, so its rules about committing straight to
`main` and never opening pull requests are not meant for you: work on a branch
in your fork as usual.

## Run the checks

One command runs everything CI runs:

```sh
make verify
```

It needs a C compiler, `make`, Python 3, mdBook 0.5.4, clang-format and
clang-tidy 23, the ncurses headers, and, for the website, Node 26.13.1 with
pnpm 12.18.0. [AGENTS.md](AGENTS.md#verification) lists how to install them.
If you only changed a lesson, these are quicker and usually enough:

```sh
make sync
make check-format
make smoke
make sanitize
```

The website's own checks are `make site-verify` and, with a PostgreSQL
database, `make site-e2e` (see [site/README.md](site/README.md)).

## License

By contributing you agree that your contribution is released under the
project's [MIT License](LICENSE).
