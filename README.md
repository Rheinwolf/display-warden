<img src="res/app.ico" width="64" alt="Display Warden icon">

# Display Warden

<!-- languages -->
**English** · [简体中文](translations/zh-Hans/README.md) · [हिन्दी](translations/hi/README.md) · [Español](translations/es/README.md) · [العربية](translations/ar/README.md) · [Français](translations/fr/README.md) · [বাংলা](translations/bn/README.md) · [Português](translations/pt/README.md) · [Русский](translations/ru/README.md) · [Bahasa Indonesia](translations/id/README.md) · [اردو](translations/ur/README.md) · [Deutsch](translations/de/README.md) · [日本語](translations/ja/README.md) · [Italiano](translations/it/README.md) · [Polski](translations/pl/README.md) · [Nederlands](translations/nl/README.md)
<!-- /languages -->

**Version 0.0.3** · MIT license · [Changelog](CHANGELOG.md) · [Security](SECURITY.md) · [Contributing](CONTRIBUTING.md) · [Accessibility](ACCESSIBILITY.md) · [Wiki](wiki/Home.md)

A small tray program for Windows that remembers your display layout, mirroring included, and puts it
back when a monitor or TV that was switched off comes back on.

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

1. Download `DisplayWarden.exe` from the [latest release](https://github.com/Rheinwolf/display-warden/releases/latest)
   and put it in a folder that stays, for example `C:\Tools`. No installation, no .NET, no admin rights.
2. Start it. Windows SmartScreen may warn you because the exe is not code-signed: choose
   **More info → Run anyway**. The release lists the SHA256 checksum of the exe, so you can check that
   your download is the one built from this repository (see [SECURITY.md](SECURITY.md)).
3. An icon with two screens appears in the notification area at the bottom right (maybe behind **^**).
4. Switch on every screen and set them up the way you want them in the Windows display settings.
5. Right-click the icon → **Save current layout**.
6. Right-click → **Start with Windows**, if you want that.

From then on:

- A screen goes off: Display Warden waits and changes nothing while a screen of the saved layout is missing.
- The screen comes back on: about 3 seconds later the saved layout is set again. A short flicker is normal.
- Something else differs while all screens are there (for example a game changed the layout): it is put back as well.

## The menu

| Entry | What it does |
|---|---|
| **Save current layout** | Remembers the layout as it is now, replacing the old one. |
| **Restore layout now** | Sets the saved layout right away. A double-click on the icon does the same. |
| **Restore automatically** | Off = paused. Useful if you want a different layout for a while. |
| **Show notifications** | The small "Display layout restored" messages on or off. Errors are always shown. |
| **Start with Windows** | Starts Display Warden when you log in (only for your user). |
| **Open log file** | What Display Warden saw and did, with time. Please add it to bug reports. |
| **Open data folder** | `%APPDATA%\DisplayWarden`, with the saved layout and the log. |

While automatic restoring is on and all screens are there, **every** change to the layout is undone,
your own ones too. To keep a change: make it, then **Save current layout** again.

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
| `DisplayWarden.exe --lang de` | Starts in another language than the one of Windows. |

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

Display Warden sends nothing anywhere and makes no network connections. It reads the display layout
from Windows and writes two files to `%APPDATA%\DisplayWarden`: the saved layout and a log. Its settings
are in the registry under `HKEY_CURRENT_USER\Software\DisplayWarden`, the autostart entry under
`...\CurrentVersion\Run`.

## Removing it

Right-click → turn off **Start with Windows** → **Exit**. Then delete the exe and the folder
`%APPDATA%\DisplayWarden`. The only thing left is the settings key mentioned above, which you can
delete with the registry editor.

## Project statistics

How big Display Warden has grown, counted from the files in this repository.

<!-- stats -->
| | |
|---|---|
| **Program** | 1,279 lines of C in 4 files: 1,165 lines of code in 42 functions, 41 lines of comments and 73 blank lines, plus 121 lines in 4 headers |
| **Texts** | 16 languages with 23 texts each, 368 in all |
| **Tests** | 32 checks in 344 lines, run on Linux (with AddressSanitizer) and on Windows |
| **Checks** | what GitHub runs on every push, the same as [`.github/check.py`](.github/check.py) on a PC: 752 lines in 5 files |
| **Documentation** | 701 lines in 14 files, forms and wiki pages (the README alone has 1,215 words); also in 15 more languages (8,047 lines in 120 files) |
| **Repository** | 157 files, 780 KB |

*As of v0.0.3. Counted by [`.github/project-stats.py`](.github/project-stats.py).*
<!-- /stats -->

## Building it yourself

See [CONTRIBUTING.md](CONTRIBUTING.md#building). In short: `sh build.sh` with MinGW-w64.
