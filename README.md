<img src="res/app.ico" width="64" alt="Display Warden icon">

# Display Warden

<!-- languages -->
**English** · [简体中文](translations/zh-Hans/README.md) · [हिन्दी](translations/hi/README.md) · [Español](translations/es/README.md) · [العربية](translations/ar/README.md) · [Français](translations/fr/README.md) · [বাংলা](translations/bn/README.md) · [Português](translations/pt/README.md) · [Русский](translations/ru/README.md) · [Bahasa Indonesia](translations/id/README.md) · [اردو](translations/ur/README.md) · [Deutsch](translations/de/README.md) · [日本語](translations/ja/README.md) · [Italiano](translations/it/README.md) · [Polski](translations/pl/README.md) · [Nederlands](translations/nl/README.md)
<!-- /languages -->

**Version 0.2.2** · MIT license · [Changelog](CHANGELOG.md) · [Security](SECURITY.md) · [Contributing](CONTRIBUTING.md) · [Accessibility](ACCESSIBILITY.md) · [Wiki](wiki/Home.md)

A small tray program for Windows that remembers your display layout, mirroring included, and puts it
back when a monitor or TV that was switched off comes back on.

<img src="docs/window.png" width="480" alt="The Display Warden window: the saved layout as a small map of the screens, the state, three switches and the buttons Save again and Restore now">

> [!NOTE]
> **Early version.** The logic is covered by automatic tests, but so far it has only been tried on a few
> real setups. If something does not work on yours, please [open an issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)
> with the lines from the log file.

## The problem

You have a monitor that is mirrored to a TV, and maybe a second monitor next to it. You switch the
monitor off to play on the TV, or the TV off to work at the desk. The moment a screen goes off, it drops
its *hot-plug* signal, Windows thinks it was unplugged and rearranges the desktop: mirroring off, other
main screen, windows moved. Switch the screen on again, and the layout stays broken.

No program can stop Windows from reacting, because the screen itself says "I'm gone". Display Warden
cleans up afterwards: as soon as every screen of the saved layout is back, it sets the saved layout again.
If you want Windows to never notice at all, see [Without any software](#without-any-software).

## How to use it

1. Download `DisplayWarden-<version>-setup.exe` from the [latest release](https://github.com/Rheinwolf/display-warden/releases/latest).
   Windows SmartScreen may warn you because the program is not code-signed: choose
   **More info → Run anyway**. The release lists the SHA256 checksums, so you can check that your
   download is the one built from this repository (see [SECURITY.md](SECURITY.md)).
2. The setup shows where it will install (for your Windows account only: no admin rights, no .NET, no
   internet) and three switches: **Start with Windows**, **Start menu entry** and **Desktop shortcut**.
   Click **Install**, then **Start Display Warden**.
3. The Display Warden window opens, and an icon with two screens appears in the notification area at
   the bottom right (maybe behind **^**).
4. Switch on every screen and set them up the way you want them in the Windows display settings.
5. Click **Save layout** in the window.

<img src="docs/setup.png" width="480" alt="The setup: the install folder, the switches Start with Windows, Start menu entry and Desktop shortcut, and the Install button">

You can also skip the setup: `DisplayWarden-<version>-portable.exe` from the same release is the program
on its own. Put it in a folder that stays, for example `C:\Tools`, and start it; **Start with Windows** is
then a switch in the window.

From then on:

- A screen goes off: Display Warden waits and changes nothing while a screen of the saved layout is missing.
- The screen comes back on: about 3 seconds later the saved layout is set again. A short flicker is normal.
- You change the layout yourself while all screens are on (rotate a screen, another resolution, Win+P): it
  is put back as well, and a notification says so. Click it to keep your change with one click, or to
  pause Display Warden while you change more.
- You changed the layout while Display Warden was not running: at its next start the saved layout is put
  back, and the notification offers to keep yours in the same way.
- A game in exclusive full screen changes the resolution: Display Warden leaves it alone until the game ends.

## The window

A click on the icon or on one of its notifications opens the window; starting Display Warden a second
time does the same. It shows:

- **The saved layout** as a small map of the screens, with when it was saved and **Save again**.
- **The state:** everything as saved, waiting for a screen, something differs, paused, or an error.
  Messages like "Display layout restored" appear here while the window is open.
- **Three switches:** restore automatically, show notifications, start with Windows.
- **Open log file**, **Restore now**, a language menu (remembered for next time) and a link to this page.
- After a change of yours was undone: **Keep my change** sets it again and saves it; **Pause** stops
  watching while you change more, then **Save new layout** saves it and watching starts again, or
  **Cancel** brings the saved layout back.

Closing the window (**×**, Esc or Alt+F4) only hides it: Display Warden keeps watching in the
notification area. To quit, right-click the icon → **Exit**.

## The menu

Right-click the icon (or select it with the keyboard and press Shift+F10 or the menu key).

| Entry | What it does |
|---|---|
| **Open Display Warden** | Opens the window. A click on the icon does the same. |
| **Save current layout** | Remembers the layout as it is now, replacing the old one. |
| **Restore layout now** | Sets the saved layout right away. A double-click on the icon does the same. |
| **Restore automatically** | Off = paused. Useful if you want a different layout for a while. |
| **Show notifications** | The small "Display layout restored" messages on or off. Errors are always shown. |
| **Start with Windows** | Starts Display Warden when you log in (only for your user). |
| **Open log file** | What Display Warden saw and did, with time. Please add it to bug reports. |
| **Open data folder** | `%APPDATA%\DisplayWarden`, with the saved layout and the log. |

While automatic restoring is on and all screens are there, **every** change to the layout is undone,
your own ones too: Display Warden cannot know who made it. It says so in a notification, though; click
it and choose **Keep my change**. Or make the change, then **Save current layout** again.

## What it saves and restores

Which screens are on, which ones mirror which, the position of each screen, resolution, refresh rate,
rotation and the main screen. It does **not** touch HDR, color settings, scaling (DPI) or where your
windows are.

Screens are recognized by the graphics card and the port they are plugged into, not by their name. A
screen moved to another port counts as a different screen: save the layout again after rewiring.

## Command line

| Command | What it does |
|---|---|
| `DisplayWarden.exe --save` | Saves the current layout and quits. |
| `DisplayWarden.exe --restore` | Sets the saved layout once and quits (exit code 0 = done). |
| `DisplayWarden.exe --lang de` | Starts in another language than the one of Windows (or the one chosen in the window). |
| `DisplayWarden.exe --autostart` | Starts in the notification area without opening the window. **Start with Windows** uses this. |
| `DisplayWarden-<version>-setup.exe --quiet` | Installs without a window (exit code 0 = done). Add `--dir <folder>`, `--no-startup`, `--no-menu`, `--desktop` or `--lang <code>` as needed. |
| `uninstall.exe --uninstall --quiet` | In the install folder: removes Display Warden without a window. Add `--purge` to delete the saved layout and the log as well. |

## Without any software

Windows can't be told to ignore a screen that goes off, but the screen or a small adapter can keep the
hot-plug signal alive:

- **The screen's own menu:** many monitors have an option like *Deep Sleep*, *Auto standby* or
  *DP/HDMI power saving*. Switching it **off** often keeps the screen visible to Windows while it is off.
- **An EDID emulator** (also called *HDMI dummy* or *hot-plug blocker*): a small adapter between the PC
  and the screen that always tells the PC "a screen is here". Then Windows never rearranges anything.

Display Warden and these two work together fine.

## Similar tools

| Tool | Restores by itself | Mirroring |
|---|---|---|
| [MonitorAnchor](https://github.com/guscatalano/MonitorAnchor) | yes | no |
| [DisplayMagician](https://github.com/terrymacdonald/DisplayMagician) | no, per shortcut | yes |
| [Monitor Profile Switcher](https://monitorswitcher.sourceforge.io/) | no, per click | not mentioned |
| [NirSoft MultiMonitorTool](https://www.nirsoft.net/utils/multi_monitor_tool.html) | no, per command | no |
| [DisplayFusion](https://www.displayfusion.com/) (paid) | with triggers | yes |

Display Warden exists because none of them did both for the setup it was written for.

## Privacy

Display Warden sends nothing anywhere and makes no network connections, and neither does the setup. It
reads the display layout from Windows and writes two files to `%APPDATA%\DisplayWarden`: the saved layout
and a log. Its settings, including the language chosen in the window, are in the registry under
`HKEY_CURRENT_USER\Software\DisplayWarden`, the autostart entry under `...\CurrentVersion\Run`.

The setup puts the program and `uninstall.exe` into `%LOCALAPPDATA%\Programs\Display Warden` (or the
folder you chose), the shortcuts you chose into your Start menu and onto your desktop, and the entry for
**Settings → Apps** under `HKEY_CURRENT_USER\...\CurrentVersion\Uninstall\DisplayWarden`. All of it
belongs to your Windows account only.

## Removing it

**Installed with the setup:** Settings → Apps → Installed apps → Display Warden → **Uninstall**. The
uninstaller removes the program, its shortcuts and its autostart entry; tick **Also delete the saved
layout and the log file** to leave nothing behind.

**Only the exe:** right-click → turn off **Start with Windows** → **Exit**. Then delete the exe and the
folder `%APPDATA%\DisplayWarden`. The only thing left is the settings key mentioned above, which you can
delete with the registry editor.

## Project statistics

How big Display Warden has grown, counted from the files in this repository.

<!-- stats -->
| | |
|---|---|
| **Program** | 5,648 lines of C in 7 files: 5,220 lines of code in 211 functions, 148 lines of comments and 280 blank lines, plus 404 lines in 7 headers |
| **Texts** | 16 languages with 98 texts each, 1568 in all |
| **Tests** | 42 checks in 713 lines, run on Linux (with AddressSanitizer) and on Windows |
| **Checks** | what GitHub runs on every push, the same as [`.github/check.py`](.github/check.py) on a PC: 869 lines in 5 files |
| **Documentation** | 1,096 lines in 15 files, forms and wiki pages (the README alone has 1,799 words); also in 15 more languages (10,274 lines in 120 files) |
| **Repository** | 169 files, 1,940 KB |

*As of v0.2.2. Counted by [`.github/project-stats.py`](.github/project-stats.py).*
<!-- /stats -->

## Building it yourself

See [CONTRIBUTING.md](CONTRIBUTING.md#building). In short: `sh build.sh` with MinGW-w64.
