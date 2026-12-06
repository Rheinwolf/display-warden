# Accessibility

<!-- languages -->
**English** · [简体中文](translations/zh-Hans/ACCESSIBILITY.md) · [हिन्दी](translations/hi/ACCESSIBILITY.md) · [Español](translations/es/ACCESSIBILITY.md) · [العربية](translations/ar/ACCESSIBILITY.md) · [Français](translations/fr/ACCESSIBILITY.md) · [বাংলা](translations/bn/ACCESSIBILITY.md) · [Português](translations/pt/ACCESSIBILITY.md) · [Русский](translations/ru/ACCESSIBILITY.md) · [Bahasa Indonesia](translations/id/ACCESSIBILITY.md) · [اردو](translations/ur/ACCESSIBILITY.md) · [Deutsch](translations/de/ACCESSIBILITY.md) · [日本語](translations/ja/ACCESSIBILITY.md) · [Italiano](translations/it/ACCESSIBILITY.md) · [Polski](translations/pl/ACCESSIBILITY.md) · [Nederlands](translations/nl/ACCESSIBILITY.md)
<!-- /languages -->

Display Warden should be usable by everyone, also with the keyboard alone, with a screen reader, at high
scaling or in a right-to-left language. This page says what it supports today, where its limits are,
how to report a barrier and what happens then.

## Our commitment

- Everything Display Warden does can be done with the keyboard alone, and you always see where you are.
- Every button, switch and text has a name that screen readers can read, and every state is said in
  words, never only by colour.
- A barrier is a bug. Barriers that keep you from using Display Warden are fixed before new features.
- Nobody who reports a barrier has to explain a diagnosis or anything else personal.

As a guide we use WCAG 2.2 Level AA where it applies to a desktop program. That is our goal, not a
checked claim of conformance.

## Supported environments

- **Windows 10 and Windows 11**, 64-bit. Display Warden is developed and tested on Windows 11.
- **Scaling** from 100 % to 300 % and more, per monitor.
- **Screen readers:** Narrator and NVDA should work, because all controls are standard Windows controls
  under their drawing. They are not yet tested regularly; JAWS is not tested. Reports help a lot.
- **Languages:** all 16 languages of the program; Arabic and Urdu right-to-left.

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
- **Installing without the window:** `DisplayWarden-<version>-setup.exe --quiet` installs with the default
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

If something is hard or impossible to use for you, please open an issue with the
[Accessibility barrier](https://github.com/Rheinwolf/display-warden/issues/new?template=accessibility.yml)
form. You can write in your own language. If you can, tell us:

- what you wanted to do, what you tried and what happened,
- which part: the tray icon and its menu, the window, the setup or the uninstaller,
- your Windows version, your scaling and your assistive technology with its version,
- how serious it is for you:
  - **Critical:** you can't use Display Warden for its main job (saving or restoring the layout,
    installing or removing it).
  - **Serious:** it works, but only with a lot of effort or a workaround.
  - **Moderate:** it is annoying or works differently in different places.
  - **Minor:** it has little effect.

## What happens then

- You get an answer within a few days. Display Warden is a hobby project, so it can't be hours.
- Critical and serious barriers are fixed before new features, as a rule in the next version. If that
  is not possible, you get the reason and a workaround (often the tray menu or the command line).
- You may be asked to try the fix before the issue is closed.
- You are thanked, not questioned: reports about barriers are expertise, not complaints.

## For contributors

Before a change to the window or the setup is merged:

- one pass with the keyboard alone: every control can be reached with **Tab** in a sensible order, the
  focus frame is visible, **Esc** closes;
- every control has a text that says what it does, in all languages of [`src/strings.c`](src/strings.c);
- no state is shown by colour only;
- the pictures look right at 100 % and at 200 % (`build/preview.exe build\preview 2`), and the real
  windows look like the pictures (`build/preview.exe --live`, also run by GitHub on every push).
