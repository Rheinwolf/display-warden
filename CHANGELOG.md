# Changelog

## 0.2.2
- **A layout changed while Display Warden was not running is no longer put back without a word.** Up to
  0.2.1, a difference found at the start counted as made by Windows: the saved layout was set again
  silently. Whoever had quit Display Warden, rotated a screen and started it again saw the screen turn
  back without being asked. Now such a difference counts as made by hand: the saved layout is still put
  back, but the notification (or the window, when it is open) says "Layout put back at the start" and
  offers **Keep my change** and **Pause**, as for a change made while it was running
- When Display Warden starts with **Restore automatically** off and it is switched on later, a difference
  counts as made by hand as well, with the usual heading "Your change was undone"; up to 0.2.1 it was put
  back silently
- If a screen of the saved layout is missing at the start, nothing changes: Display Warden waits, and
  when the screen comes back, the difference counts as made by Windows, as before
- 1 new text in all 16 languages; README and FAQ describe it
- `build/preview.exe` draws the window with the new heading in every language

## 0.2.1
- **Two downloads with clear names:** every release now carries `DisplayWarden-<version>-setup.exe`
  (installs) and `DisplayWarden-<version>-portable.exe` (the program on its own, nothing installed),
  plus `SHA256SUMS.txt`. At the top of the release notes a short table says what each file does. Up to
  0.2.0 they were called `DisplayWarden-setup.exe` and `DisplayWarden.exe`; the zip with the exe and the
  docs is gone, because the portable exe is the same program and the docs are here on GitHub. Older
  releases keep their files as they are
- **An update keeps your choices.** Up to 0.2.0 the setup always started with its defaults (start with
  Windows on, Start menu entry on, desktop shortcut off), also when it updated an installation: whoever
  had chosen otherwise lost a desktop shortcut or got the autostart back. Now the setup window and
  `--quiet` take over what the installed version has; the options `--no-startup`, `--no-menu` and
  `--desktop` still win. GitHub tests this on every push
- The README, SECURITY.md, ACCESSIBILITY.md, CONTRIBUTING.md (all 16 languages) and the bug report form
  use the new file names; `Get-FileHash .\DisplayWarden-*-setup.exe` checks the setup of any version
- The installed program keeps its name `DisplayWarden.exe`, so the autostart entry and the shortcuts do
  not change

## 0.2.0
- **Display Warden tells you when it undid a change of yours, and lets you keep it.** When the layout
  changes while all screens are on the whole time (a screen rotated, another resolution, Win+P), the user
  most probably did it, not Windows. The saved layout is still put back, as before, but now a notification
  says "Your change was undone". A click on it opens the window, which offers:
  - **Keep my change**: sets the change once more and saves it as the new layout. If that does not work,
    Display Warden pauses instead and says so
  - **Pause**: no restoring while you change more. Then **Save new layout** saves what you set up and
    watching starts again, or **Cancel** brings the saved layout back. The pause is not saved: after a
    restart Display Warden watches again, so a forgotten pause does not last
- After a screen was switched on or off, plugged in or out, or the PC woke up or was unlocked, a
  difference counts as made by Windows, and the layout is put back as before, with the usual notification
- A click on any notification of Display Warden now opens the window
- **Older games in exclusive full screen are left alone.** Such a game sets its own resolution;
  Display Warden used to set the saved one again after 3 seconds, which could throw the game out. Now it
  waits until the game ends (the log says so once); Windows then sets the old resolution again by itself
- While paused for changes, the window hides **Save again** next to the layout, because **Save new
  layout** does the same
- 9 new texts in all 16 languages; README and FAQ describe the new behaviour
- `build/preview.exe` draws the two new states of the window in every language, so long translations
  can be checked

## 0.1.3
- **Fixed: the window could become huge after the screens changed.** When screens are switched on or
  off or rearranged, Windows moves the open and hidden windows around and may give them another size
  on the way, for example while a screen with another scale is the only one left, or when it puts the
  windows back afterwards. The window and the setup took that size: the window then filled a large part
  of the screen, with its content in normal size in the top left corner. Now they keep their own size
  for each scale, whatever Windows asks for
- When the screens change, the window and the setup check the scale of the screen they are on and move
  back inside that screen if they stick out. The window does the same each time it is opened again from
  the notification area
- `build/preview.exe --live` also plays what Windows does when the screens change: a far too big size
  from outside, a screen with twice the scale and back. The windows must keep their size and still look
  like the drawn pictures; with the mistake of 0.1.2 the test fails

## 0.1.2
- **Accessibility statement** in [ACCESSIBILITY.md](ACCESSIBILITY.md), laid out as GitHub recommends it:
  a commitment, the supported environments (Windows 10 and 11, scaling, screen readers, languages),
  what Display Warden does, its known limits, how to report a barrier with a severity, what happens
  then, and checks for contributors. Honest about screen readers: they should work, but are not yet
  tested regularly
- **New issue form "Accessibility barrier"**, with the part of the program, the assistive technology
  and how serious it is
- **The other issue forms know the window and the setup:** the bug report asks how Display Warden is
  used (setup or exe on its own) and where the problem is, finds the version and the log in the window,
  and asks for a screenshot when something looks wrong; the translation form names the window and the
  setup
- **Every form says in all 16 languages that you can write in your own language**
- The issue chooser links to Discussions for questions and ideas
- CONTRIBUTING: how to report bugs with the window and the setup, where barriers go, `preview.exe --live`
  in the tests; the pull request template asks for the accessibility checks for changes to the windows
- All of it translated into the 15 other languages

## 0.1.1
- **Fixed: the buttons and switches were invisible.** In 0.1.0 the window and the setup showed only
  their background where the buttons, switches and the link should be; they worked when clicked, but
  could not be seen. Windows asks a button twice whether to paint it itself, first for the background,
  then for the button. Display Warden already said "I do it" the first time, and Windows then skipped
  the second question, so the buttons were never painted. The pictures in `docs/` and of the tests drew
  the buttons by hand and so looked right
- New test: `build/preview.exe --live` shows the real window and the real setup outside the screen,
  lets Windows paint them, takes a picture and compares it pixel by pixel with the drawn one. GitHub
  runs it on every push; with the mistake of 0.1.0 it fails
- `preview.exe` now carries the program's manifest, so its windows get the same Windows controls as the
  real programs

## 0.1.0
- **A window.** A click on the tray icon opens it: the saved layout as a small map of the screens with
  the date it was saved, the state (everything in place, waiting for a screen, layout changed, paused,
  error) with a coloured badge, switches for restore automatically, notifications and start with
  Windows, and the buttons **Save layout** / **Save again**, **Restore now** and **Open log file**.
  Dark, with brass accents, drawn with GDI+ (part of Windows, nothing to install), sharp on every
  scaling level and on every monitor, mirrored for Arabic and Urdu, fully usable with the keyboard
  and screen readers
- **A setup**, `DisplayWarden-setup.exe`, in the same look: installs for the current Windows account
  only (no admin rights) into `%LOCALAPPDATA%\Programs\Display Warden`, with switches for start with
  Windows, a Start menu entry and a desktop shortcut. It recognises an installed version and offers
  **Update**, **Install again** or **Remove**, closes a running Display Warden first, and adds Display
  Warden to **Settings → Apps**, where **Uninstall** opens the same window as an uninstaller (optionally
  also deleting the saved layout and the log). `--quiet` and the other options make it usable from
  scripts. `DisplayWarden.exe` on its own stays available for everyone who prefers no installation
- A single click on the tray icon (or Enter on it) now opens the window; the menu opens with a right
  click, Shift+F10 or the menu key. A double click still restores the layout right away
- The tray menu has a new first entry, **Open Display Warden**, in bold
- Starting Display Warden while it is already running opens the window of the running one instead of
  showing a message
- New command line option `--autostart`: starts in the notification area without opening the window.
  **Start with Windows** now writes the autostart entry with it; an entry written by an older version
  gets it at the next start of Display Warden (and the setup writes it right away)
- While the window is open, notifications appear in it instead of as a Windows message; the headings of
  the Windows messages now say what happened ("Waiting for a screen", "Partly restored", ...) instead of
  always "Display Warden"
- Closing the window only hides it; the first time, a message says that Display Warden keeps running in
  the notification area
- The language chosen in the window is remembered (`HKEY_CURRENT_USER\Software\DisplayWarden`,
  value `Language`); `--lang` still wins for one start
- 66 new texts in all 16 languages, for the window, the setup and the uninstaller
- Tests: the map of the screens (which screens make up the layout, which are missing, how they fit into
  the picture) is covered by the automatic tests; `build/preview.exe` draws both windows in all their
  states as pictures, without installing anything
- On GitHub the setup is tested on every push: a quiet install into a temporary folder, a check of
  every file, registry value and shortcut, then a quiet uninstall and a check that nothing is left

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
