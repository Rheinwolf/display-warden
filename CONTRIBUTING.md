# Contributing

<!-- languages -->
**English** · [简体中文](translations/zh-Hans/CONTRIBUTING.md) · [हिन्दी](translations/hi/CONTRIBUTING.md) · [Español](translations/es/CONTRIBUTING.md) · [العربية](translations/ar/CONTRIBUTING.md) · [Français](translations/fr/CONTRIBUTING.md) · [বাংলা](translations/bn/CONTRIBUTING.md) · [Português](translations/pt/CONTRIBUTING.md) · [Русский](translations/ru/CONTRIBUTING.md) · [Bahasa Indonesia](translations/id/CONTRIBUTING.md) · [اردو](translations/ur/CONTRIBUTING.md) · [Deutsch](translations/de/CONTRIBUTING.md) · [日本語](translations/ja/CONTRIBUTING.md) · [Italiano](translations/it/CONTRIBUTING.md) · [Polski](translations/pl/CONTRIBUTING.md) · [Nederlands](translations/nl/CONTRIBUTING.md)
<!-- /languages -->

Thanks for wanting to help! Display Warden is a small hobby project, so every bug report, translation
fix and idea is welcome.

Please follow the [Code of Conduct](CODE_OF_CONDUCT.md) in issues, discussions and pull requests.

## Reporting bugs

Open an [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) with the **Bug report**
form and include:

- the Display Warden version (next to the title in the window, or hover over the tray icon),
- whether you installed it with the setup or use `DisplayWarden-<version>-portable.exe` on its own,
- your Windows version and graphics card,
- your screens and how they are connected (for example "4K monitor via DisplayPort, TV via an AV receiver over HDMI"),
- what you did, what happened and what you expected; a screenshot helps when something looks wrong,
- the lines from the log file (**Open log file** in the window, or right-click the icon → **Open log file**).

Something that is hard or impossible to use, for example with the keyboard or a screen reader, goes into
the **Accessibility barrier** form; see [ACCESSIBILITY.md](ACCESSIBILITY.md#reporting-a-barrier). All
forms may be filled in in your own language.

> [!NOTE]
> The log contains the names of your screens and the device paths of your graphics card, nothing
> personal. Still, have a look before you post it.

Security problems go through the private route in [SECURITY.md](SECURITY.md), not a public issue.

## Translations

The program speaks the language of Windows, with English as the fallback. All its texts are in
[`src/strings.c`](src/strings.c), one block per language, with English first as the reference:

- Keep every text. A missing one falls back to English, and the check below fails.
- Keep the placeholders (`%s`) exactly as they are, in the same order.
- Keep the `&` that marks the menu letter, and pick a letter that is unique within the menu.
- Write letters outside ASCII as `\x` escapes (`\x00e4` for ä), so the file stays plain ASCII. A letter
  or digit right after an escape must start a new string piece: `L"\x00e4" L"hle"`.
- Use the words Windows itself uses in its display settings in your language.

### The documentation

The README, this file, [SECURITY.md](SECURITY.md), [ACCESSIBILITY.md](ACCESSIBILITY.md),
[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) and the wiki pages in [`wiki/`](wiki) are translated. The
translations were made with AI help, and English stays the main version. The translations of the docs
are in [`translations/`](translations), one folder per language, with the same file names as in English.
The wiki pages of a language are in `wiki/<code>/` and end with its code, for example `FAQ-de.md`.

- Fix a translation with a pull request that changes only that file.
- Keep the first line (`<!-- translation: ... -->`), the language bar and the links as they are.
- The first line holds a checksum of the English text the translation was made from. When the English
  text changes, the check below fails until every translation follows, so they cannot fall behind. If
  you change an English doc, say so in your pull request; you don't have to translate it yourself.
- Issues, discussions and pull requests may be written in your own language.

## Code

The whole program is plain C with the Windows API, no frameworks and no other libraries. The windows
are drawn with GDI+, which is part of Windows:

| File | What is in it |
|---|---|
| [`src/topology.c`](src/topology.c) | The layout as data: compare, describe, check which screens are there, save to a file and read back, and the screens as a little map for the window. No Windows calls, so it can be tested anywhere. |
| [`src/display.c`](src/display.c) | Talking to Windows: `QueryDisplayConfig`, `SetDisplayConfig`, `DisplayConfigGetDeviceInfo`. |
| [`src/main.c`](src/main.c) | The tray icon, the menu, the events (`WM_DISPLAYCHANGE`, monitor arrival and removal, resume, unlock), the log, the settings. |
| [`src/window.c`](src/window.c) | The Display Warden window: shows what `main.c` hands it and tells `main.c` what was clicked. |
| [`src/setup.c`](src/setup.c) | The setup and uninstaller (`DisplayWarden-setup.exe`, which carries `DisplayWarden.exe` inside, see [`res/setup.rc`](res/setup.rc)). |
| [`src/ui.c`](src/ui.c) | The look both windows share: colours, fonts, the drawn buttons and switches on top of real Windows controls, scaling, right-to-left. |
| [`src/strings.c`](src/strings.c) | All texts of the program and the setup, per language. |
| [`tests/test_topology.c`](tests/test_topology.c) | Tests for `topology.c` with made-up layouts. |
| [`tests/preview.c`](tests/preview.c) | Draws both windows in all their states as pictures (`build/preview.exe <folder> [scale]`), without installing anything. |

Rules that matter:

- **Pure logic goes in `topology.c`**, so it can be tested without real screens.
- **No network access, no new programs, no admin rights.** Anything else needs a very good reason and
  an update to the Privacy section of the README and to SECURITY.md.
- **Never send Windows a layout that does not fit the hardware.** When in doubt, do nothing and write
  why into the log.
- Code comments, log lines, commit messages and docs are in **English**. Source files are plain ASCII.

### Building

With [MinGW-w64](https://www.mingw-w64.org/), on Linux (`sudo apt install gcc-mingw-w64-x86-64`) or on
Windows in an [MSYS2](https://www.msys2.org/) MinGW64 shell (`pacman -S mingw-w64-x86_64-gcc`) or with
[WinLibs](https://winlibs.com/) (its `bin` folder in `PATH`, for example in Git Bash):

```sh
sh build.sh
```

This builds `build/DisplayWarden.exe`, then `build/DisplayWarden-setup.exe` with that program inside,
`build/test_topology.exe` and `build/preview.exe`. Warnings count as errors. The releases are built the
same way by GitHub Actions.

### Testing

All checks, in the repository folder:

```sh
python3 .github/check.py      # repository, versions, texts, translations
sh tests/run.sh               # logic tests with AddressSanitizer (Linux or macOS)
build/test_topology.exe       # the same tests on Windows, after build.sh
build/preview.exe pictures    # both windows in all states as PNG files, to look at a design change
build/preview.exe --live      # the real windows, painted by Windows, must look like those pictures
```

`check.py` ends with "All good" or names what failed. `python3 .github/check.py --fix-bars` rewrites
the language bars when a language was added. GitHub runs all of them for every push and pull request
(see [`.github/workflows/check.yml`](.github/workflows/check.yml)), the Windows tests on a real Windows
machine. There GitHub also installs the setup quietly, checks every file, registry value and shortcut,
uninstalls it again, compares the real windows with the pictures, and keeps all the pictures for a week
(artifact `pictures`).

What the automatic tests can't do is switch real screens off and on. So for a change in `display.c` or
`main.c`, please say in the pull request which screens you tried it with. For a change to the window or
the setup, please do the checks in [ACCESSIBILITY.md](ACCESSIBILITY.md#for-contributors).

### Versions

Every commit on `main` is a new version, and every version gets all of this automatically from GitHub
Actions ([`release.yml`](.github/workflows/release.yml)):

- **Release:** the checks run, the programs are built, the tag `vX.Y.Z` and the release are created with
  that version's section from `CHANGELOG.md` as notes, with
  `DisplayWarden-X.Y.Z-setup.exe`, `DisplayWarden-X.Y.Z-portable.exe` and their SHA256 checksums.
  A missing changelog section fails the release.
- **Package:** version X.Y.Z of the npm package `@rheinwolf/display-warden` on GitHub Packages, with the
  source of that tag and the exe and setup of its release. Versions that are missing there are added, nothing is
  ever removed.
- **Deployment:** the release run is a deployment to the environment `release`, linked to the release
  page, so the repository's *Deployments* list shows every version.
- **Project entry:** the pull request lands on the GitHub project *Display Warden* by the project's
  built-in *Auto-add to project* workflow.

Dependabot keeps the GitHub Actions up to date.

Every release changes the version in all of these, and `check.py` makes sure they match:

- `src/version.h` (four lines)
- the `**Version x.y.z**` line in `README.md` and in `translations/*/README.md`
- the supported version in the table of `SECURITY.md` and its translations
- a new entry at the top of `CHANGELOG.md`

Because every merged pull request is a release, the check of a pull request fails while its version is
not higher than the one on `main`. If you are not sure which number to take, leave it: the maintainer
sets it before merging.

## Pull requests

Keep them small and focused on one thing, describe what changed and why, and fill in the checklist in
the template.

Every change, the maintainer's too, goes into `main` through a pull request as exactly one commit, and
every merged pull request becomes a release with its own version number.

By contributing, you agree that your work is published under the project's [MIT license](LICENSE), and
you follow the [Code of Conduct](CODE_OF_CONDUCT.md).
