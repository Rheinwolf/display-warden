# Security policy

<!-- languages -->
**English** · [简体中文](translations/zh-Hans/SECURITY.md) · [हिन्दी](translations/hi/SECURITY.md) · [Español](translations/es/SECURITY.md) · [العربية](translations/ar/SECURITY.md) · [Français](translations/fr/SECURITY.md) · [বাংলা](translations/bn/SECURITY.md) · [Português](translations/pt/SECURITY.md) · [Русский](translations/ru/SECURITY.md) · [Bahasa Indonesia](translations/id/SECURITY.md) · [اردو](translations/ur/SECURITY.md) · [Deutsch](translations/de/SECURITY.md) · [日本語](translations/ja/SECURITY.md) · [Italiano](translations/it/SECURITY.md) · [Polski](translations/pl/SECURITY.md) · [Nederlands](translations/nl/SECURITY.md)
<!-- /languages -->

## Supported versions

Only the latest release gets fixes.

| Version | Supported |
|---|---|
| 0.0.x | yes |
| older | no, please update |

## Reporting a problem

Please report security problems **privately**, not in a public issue: use
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) on the
Security tab. You get an answer as soon as possible; this is a hobby project, so it may take a few days.

## What Display Warden does on your PC

It is one exe that runs with your normal user rights. It never asks for admin rights.

- It reads and sets the display layout with the Windows functions `QueryDisplayConfig`,
  `SetDisplayConfig` and `DisplayConfigGetDeviceInfo`, the same ones the Windows display settings use.
- It writes two files into `%APPDATA%\DisplayWarden`: `layout.dat` (the saved layout) and `log.txt`
  (at most 1 MB, then it starts a new one and keeps the last one as `log.txt.old`).
- It keeps its settings under `HKEY_CURRENT_USER\Software\DisplayWarden` and, only if you turn it on,
  an autostart entry under `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- It makes **no network connections** and starts no other programs, except that **Open log file** and
  **Open data folder** ask Windows to open the file or folder with your usual program.

## How it protects itself

- **No DLL planting:** Windows DLLs are loaded only from `System32`, never from the folder the exe was
  downloaded to.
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
- **Hardened build:** the exe is built with ASLR (also high entropy), DEP, stack protection and
  `_FORTIFY_SOURCE`, warnings count as errors, and the GitHub Actions are pinned to full commits.

## The exe is not code-signed

Code signing costs money every year, so the exe is not signed and Windows SmartScreen may warn you.
Every release lists the SHA256 checksum of the exe and of the zip, built by GitHub Actions from the code
in this repository. To check your download, in PowerShell:

```powershell
Get-FileHash .\DisplayWarden.exe -Algorithm SHA256
```

The result must be the same as the line for `DisplayWarden.exe` in the release.

## What the log contains

Times, the names of your screens (as the screens report them), the device paths of your graphics cards
and the layout as numbers. No user name, no folder paths, nothing about your files or windows.
