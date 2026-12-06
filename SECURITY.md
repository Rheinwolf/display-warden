# Security policy

<!-- languages -->
**English** · [简体中文](translations/zh-Hans/SECURITY.md) · [हिन्दी](translations/hi/SECURITY.md) · [Español](translations/es/SECURITY.md) · [العربية](translations/ar/SECURITY.md) · [Français](translations/fr/SECURITY.md) · [বাংলা](translations/bn/SECURITY.md) · [Português](translations/pt/SECURITY.md) · [Русский](translations/ru/SECURITY.md) · [Bahasa Indonesia](translations/id/SECURITY.md) · [اردو](translations/ur/SECURITY.md) · [Deutsch](translations/de/SECURITY.md) · [日本語](translations/ja/SECURITY.md) · [Italiano](translations/it/SECURITY.md) · [Polski](translations/pl/SECURITY.md) · [Nederlands](translations/nl/SECURITY.md)
<!-- /languages -->

## Supported versions

Only the latest release gets fixes.

| Version | Supported |
|---|---|
| 0.2.x | yes |
| older | no, please update |

## Reporting a problem

Please report security problems **privately**, not in a public issue: use
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) on the
Security tab. You get an answer as soon as possible; this is a hobby project, so it may take a few days.

## What Display Warden does on your PC

It is one exe that runs with your normal user rights. It never asks for admin rights, and neither does
the setup.

- It reads and sets the display layout with the Windows functions `QueryDisplayConfig`,
  `SetDisplayConfig` and `DisplayConfigGetDeviceInfo`, the same ones the Windows display settings use.
- It writes two files into `%APPDATA%\DisplayWarden`: `layout.dat` (the saved layout) and `log.txt`
  (at most 1 MB, then it starts a new one and keeps the last one as `log.txt.old`).
- It keeps its settings under `HKEY_CURRENT_USER\Software\DisplayWarden` and, only if you turn it on,
  an autostart entry under `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- It makes **no network connections** and starts no other programs, except that **Open log file** and
  **Open data folder** ask Windows to open the file or folder with your usual program, and the link in
  the window opens this project's page in your browser.

## What the setup does

`DisplayWarden-<version>-setup.exe` carries the program inside and installs it for your Windows account only:

- It copies `DisplayWarden.exe` and itself as `uninstall.exe` into `%LOCALAPPDATA%\Programs\Display Warden`
  or the folder you choose (a folder on a drive with a letter; network paths, `..` and odd characters are
  refused). A running Display Warden is closed first, and the new program is written next to the old one
  and then takes its name, so a failed update never leaves half a program behind.
- It writes the entry for **Settings → Apps** under
  `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Uninstall\DisplayWarden`, the autostart
  entry if you want it, and the shortcuts you chose. Nothing outside your own user folders and registry.
- The uninstaller deletes only the files the setup put there, and the autostart entry only if it points
  into the install folder. With **Also delete the saved layout and the log file** it also deletes
  `%APPDATA%\DisplayWarden` and the settings. Because a running program cannot delete itself, a hidden
  `cmd.exe` deletes `uninstall.exe` and the empty folder two seconds later.
- It makes no network connections and downloads nothing.

## How it protects itself

- **No DLL planting:** Windows DLLs are loaded only from `System32`, never from the folder the exe was
  downloaded to. The programs import only DLLs that Windows always takes from `System32` (the "known
  DLLs") and the common controls, which the manifest takes from the Windows side-by-side store; every
  other DLL is loaded later and from `System32` only. GitHub checks the import list of both programs on
  every push.
- **The saved layout is checked before use:** `layout.dat` is read only if its size, version and
  structure sizes are exactly right, every reference inside it points to a valid place, and every name
  has an end. A broken or planted file is ignored, never half used. The tests in `tests/` feed it
  broken files on purpose.
- **No wrong layout for your hardware:** the layout is only sent to Windows when every graphics card in
  it is found again by its device path. Otherwise Display Warden does nothing and writes why into the log.
- **No flicker loop:** a layout that does not stick is tried at most 3 times, then Display Warden waits
  until the connected screens change.
- **Safe saving:** a new layout is written to a new file that then takes the name, so a crash while
  saving never leaves a half-written layout behind.
- **Tested installation:** on every push GitHub installs the setup quietly on a real Windows machine,
  checks every file, registry value and shortcut, uninstalls it and checks that nothing is left.
- **Hardened build:** both programs are built with ASLR (also high entropy), DEP, stack protection and
  `_FORTIFY_SOURCE`, warnings count as errors, and the GitHub Actions are pinned to full commits.

## The programs are not code-signed

Code signing costs money every year, so neither the setup nor the exe is signed and Windows SmartScreen
may warn you. Every release lists the SHA256 checksums of the setup and the portable exe, built by GitHub
Actions from the code in this repository. To check your download, in PowerShell:

```powershell
Get-FileHash .\DisplayWarden-*-setup.exe -Algorithm SHA256
```

The result must be the same as the line for `DisplayWarden-<version>-setup.exe` in the release (for the
exe on its own: `DisplayWarden-<version>-portable.exe`).

## What the log contains

Times, the names of your screens (as the screens report them), the device paths of your graphics cards
and the layout as numbers. No user name, no folder paths, nothing about your files or windows.
