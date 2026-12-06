# Accessibility

<!-- languages -->
**English** · [简体中文](translations/zh-Hans/ACCESSIBILITY.md) · [हिन्दी](translations/hi/ACCESSIBILITY.md) · [Español](translations/es/ACCESSIBILITY.md) · [العربية](translations/ar/ACCESSIBILITY.md) · [Français](translations/fr/ACCESSIBILITY.md) · [বাংলা](translations/bn/ACCESSIBILITY.md) · [Português](translations/pt/ACCESSIBILITY.md) · [Русский](translations/ru/ACCESSIBILITY.md) · [Bahasa Indonesia](translations/id/ACCESSIBILITY.md) · [اردو](translations/ur/ACCESSIBILITY.md) · [Deutsch](translations/de/ACCESSIBILITY.md) · [日本語](translations/ja/ACCESSIBILITY.md) · [Italiano](translations/it/ACCESSIBILITY.md) · [Polski](translations/pl/ACCESSIBILITY.md) · [Nederlands](translations/nl/ACCESSIBILITY.md)
<!-- /languages -->

Display Warden should be usable by as many people as possible. This page describes what it supports
today, what its known limits are and how to report a barrier.

## What it does

- **The window and the setup work with the keyboard:** **Tab** and **Shift + Tab** go through every
  button, switch and link in a fixed order, **Space** or **Enter** presses or switches, **Alt** plus the
  underlined letter works as in any Windows dialog, and **Esc** closes. A brass frame shows where you are
  as soon as you use the keyboard.
- **Screen readers:** the buttons, switches and texts of the window and the setup are real Windows
  controls under their drawing, so Narrator or NVDA read their names, whether a switch is on or off,
  and the state text.
- **Windows' own menu and notifications:** the tray menu and the messages are standard Windows
  controls, so screen readers read them, and they follow the Windows text size and contrast themes.
  (The menu of the icon stays light in dark mode, like many classic Windows menus.)
- **Reaching the icon:** press **Win + B**, pick the icon with the arrow keys (open the hidden icons with
  **Enter** if needed), then **Enter** opens the window, **Shift + F10** or the menu key the menu. Every
  menu entry has an underlined letter.
- **Text, not only colour:** the state in the window always has a heading in words ("Waiting for a
  screen"), the colour of its badge only repeats it. The menu says in words what is saved
  ("Saved: Monitor = TV (mirrored)"), and a check mark is also read out as "checked".
- **Sharp at every size:** the window and the setup follow the scaling of each monitor (100 % to 300 %
  and more) and stay sharp when moved to a monitor with another scaling.
- **Right-to-left:** in Arabic and Urdu the window and the setup are mirrored, as Windows does it.
- **No motion if you don't want it:** with **Animation effects** off in the Windows settings
  (Accessibility → Visual effects), the window appears without fading in.
- **No time pressure:** nothing needs a quick reaction. Messages disappear by themselves, but what
  Display Warden did is also written to the log file.
- **Fewer surprises:** with **Show notifications** off, Display Warden works silently and only speaks up
  when something goes wrong.
- **Command line:** `--save` and `--restore` can be put on a shortcut, a hotkey or a macro key, so the
  tray icon is not needed at all.
- **Languages:** the program follows the Windows display language; the language menu in the window or
  `--lang` picks another one.
- **Installing without the window:** `DisplayWarden-setup.exe --quiet` installs with the default
  settings, `uninstall.exe --uninstall --quiet` removes it (see the README).

## Known limits

- The window and the setup have their own dark colours: they do **not** switch to a Windows contrast
  theme, and their text grows with the monitor scaling but not with the separate Windows **Text size**
  setting. The tray menu and the messages do both, and everything the window does can also be done
  there, except choosing the language (for that there is `--lang`).
- The tray icon itself is small and only shows a picture; hover over it for its name and state.
- Restoring a layout makes the screens go black for a moment, like any change in the display settings.
  This can't be avoided; turn off **Restore automatically** if it bothers you and use
  **Restore layout now** when it suits you.

## Reporting a barrier

If something is hard or impossible to use for you, please open an
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) and describe what you tried and
what assistive technology you use. Accessibility reports are treated like bugs.
