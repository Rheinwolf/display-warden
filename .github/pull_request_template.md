## What changes, and why

<!-- One or two sentences. Link the issue if there is one: "Fixes #12" -->

## Tested with

<!-- For changes in display.c or main.c: which screens, how connected, which Windows version. -->

## Checklist

- [ ] `python3 .github/check.py` says "All good"
- [ ] `sh tests/run.sh` (or `build/test_topology.exe` on Windows) passes, and `sh build.sh` builds without warnings
- [ ] The version is raised (`src/version.h`, README, CHANGELOG, SECURITY), or I leave that to the maintainer
- [ ] New logic is in `src/topology.c` and has a test in `tests/test_topology.c`
- [ ] No network access, no new programs, no admin rights (or the README Privacy section and SECURITY.md are updated)
- [ ] New texts are in all languages of `src/strings.c`, or I noted which are missing
- [ ] If I changed an English doc or wiki page, I said so above (its translations follow; `check.py` fails until they do)
- [ ] Code comments, log lines and docs are in English
- [ ] I follow the [Code of Conduct](../CODE_OF_CONDUCT.md)
