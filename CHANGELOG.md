# Changelog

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
