# Accessibility

<!-- languages -->
**English** · [简体中文](translations/zh-Hans/ACCESSIBILITY.md) · [हिन्दी](translations/hi/ACCESSIBILITY.md) · [Español](translations/es/ACCESSIBILITY.md) · [العربية](translations/ar/ACCESSIBILITY.md) · [Français](translations/fr/ACCESSIBILITY.md) · [বাংলা](translations/bn/ACCESSIBILITY.md) · [Português](translations/pt/ACCESSIBILITY.md) · [Русский](translations/ru/ACCESSIBILITY.md) · [Bahasa Indonesia](translations/id/ACCESSIBILITY.md) · [اردو](translations/ur/ACCESSIBILITY.md) · [Deutsch](translations/de/ACCESSIBILITY.md) · [日本語](translations/ja/ACCESSIBILITY.md) · [Italiano](translations/it/ACCESSIBILITY.md) · [Polski](translations/pl/ACCESSIBILITY.md) · [Nederlands](translations/nl/ACCESSIBILITY.md)
<!-- /languages -->

Display Warden should be usable by as many people as possible. This page describes what it supports
today, what its known limits are and how to report a barrier.

## What it does

- **Windows' own menu and notifications:** the tray menu and the messages are standard Windows
  controls, so screen readers like Narrator or NVDA read them, and they follow the Windows text size
  and contrast themes. (The menu stays light in dark mode, like many classic Windows menus.)
- **Keyboard:** every menu entry has an underlined letter. To reach the icon without a mouse, press
  **Win + B**, pick the icon with the arrow keys (open the hidden icons with **Enter** if needed) and
  press **Enter**, **Shift + F10** or the menu key.
- **Text, not only symbols:** the menu says in words what is saved ("Saved: Monitor = TV (mirrored)"),
  and a check mark next to an entry is also read out as "checked".
- **No time pressure:** nothing needs a quick reaction. Messages disappear by themselves, but what
  Display Warden did is also written to the log file.
- **Fewer surprises:** with **Show notifications** off, Display Warden works silently and only speaks up
  when something goes wrong.
- **Command line:** `--save` and `--restore` can be put on a shortcut, a hotkey or a macro key, so the
  tray icon is not needed at all.
- **Languages:** the program follows the Windows display language; `--lang` picks another one.

## Known limits

- The tray icon itself is small and only shows a picture; hover over it for its name and state.
- Restoring a layout makes the screens go black for a moment, like any change in the display settings.
  This can't be avoided; turn off **Restore automatically** if it bothers you and use
  **Restore layout now** when it suits you.

## Reporting a barrier

If something is hard or impossible to use for you, please open an
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) and describe what you tried and
what assistive technology you use. Accessibility reports are treated like bugs.
