# Changelog

## 0.0.3
- `build.sh` works on Windows with [WinLibs](https://winlibs.com/) (its `bin` folder in `PATH`, for
  example in Git Bash): it checks `gcc` and `windres` each on its own, because WinLibs has the long
  name `x86_64-w64-mingw32-...` only for `gcc`
- A local build with WinLibs no longer gets a second manifest: WinLibs links its own default manifest
  into every program, so the exe had two and Windows might have taken the wrong one (without
  per-monitor DPI awareness and the modern controls). The releases built by GitHub were not affected

## 0.0.2
- The program, the docs and the wiki now speak 16 languages: English, Simplified Chinese, Hindi, Spanish,
  Arabic, French, Bengali, Portuguese, Russian, Indonesian, Urdu, German, Japanese, Italian, Polish and
  Dutch. The program takes the language of Windows, `--lang <code>` picks another one. The translations
  were made with AI help, English stays the main version
- In Chinese, Japanese, Hindi, Bengali, Arabic and Urdu the menu letters are Latin letters in brackets at
  the end of each entry, for example `(&S)`, as Windows itself does it in these languages
- German menu: **Layout jetzt wiederherstellen** and **Mit Windows starten** no longer share the menu
  letter W (it is now J for the first one)
- The language bars list the languages by number of speakers, as in the other projects of the maintainer
- `check.py` and the statistics also read language codes with capital letters such as `zh-Hans`; before,
  such a block would have been skipped without a word

## 0.0.1
- First version on GitHub. It grew out of a little tool called *Bildschirm-Wächter*: same idea, rebuilt
  so that it can be tested and released properly
- Saves the display layout (which screens are on, which ones mirror which, positions, resolutions,
  refresh rates, rotation) and sets it again as soon as every saved screen is back, about 3 seconds
  after it was switched on
- Waits and changes nothing while a saved screen is missing; tries a layout that does not stick at most
  3 times, so the screen never flickers in a loop
- Recognizes graphics cards by their device path, so a saved layout still works after a restart
- If Windows refuses the full layout, it sets which screens are on and mirrored first, then tries the
  full layout once more
- Tray menu: save, restore now (also by double-click), restore automatically, notifications, start
  with Windows, log file, data folder; usable with the keyboard
- Command line: `--save`, `--restore`, `--lang`
- English and German
- Automatic checks on every push and pull request, tests on Linux (with AddressSanitizer) and on Windows,
  releases with SHA256 checksums
- Every merged pull request becomes a release, an npm package on GitHub Packages and a deployment, and
  its version must be higher than the one on `main`
