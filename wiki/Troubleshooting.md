# Troubleshooting

<!-- languages -->
**English** · [简体中文](Troubleshooting-zh-Hans) · [हिन्दी](Troubleshooting-hi) · [Español](Troubleshooting-es) · [العربية](Troubleshooting-ar) · [Français](Troubleshooting-fr) · [বাংলা](Troubleshooting-bn) · [Português](Troubleshooting-pt) · [Русский](Troubleshooting-ru) · [Bahasa Indonesia](Troubleshooting-id) · [اردو](Troubleshooting-ur) · [Deutsch](Troubleshooting-de) · [日本語](Troubleshooting-ja) · [Italiano](Troubleshooting-it) · [Polski](Troubleshooting-pl) · [Nederlands](Troubleshooting-nl)
<!-- /languages -->

Most answers are in the log: right-click the tray icon → **Open log file**. Every line starts with the
time, so look for the moment it happened.

## Nothing happens when the screen comes back

- Is the icon there and does it say *Watching* when you hover over it? *Paused* means
  **Restore automatically** is off.
- Does the log show `Event: display changed` at that time? If not, Windows did not report a change.
  Try **Restore layout now**.
- The log says `Layout differs (attempt 3)` and then nothing: three tries did not stick, so Display
  Warden waits for the next change of connected screens. The lines `is:` and `should be:` show what is
  different, and `SetDisplayConfig:` shows what Windows answered.

## "Not all screens are there"

A screen of the saved layout is not seen by Windows. With an AV receiver in between, the receiver may
need a few seconds longer than the TV. If the screen is really on and still missing, save the layout
again: it may be plugged into another port than before.

## "Restoring did not work"

Look for the `SetDisplayConfig:` line in the log. Common answers:

| Number | Meaning | What to do |
|---|---|---|
| 87 | Windows does not accept the layout as it is | Save the layout again with all screens on |
| 31 | The graphics driver refused it | Update the driver, then save again |
| 5 | Access denied | Happens on the lock screen or in a remote desktop session; it is tried again when you are back |

`A graphics card of the saved layout is not there` means the graphics card was replaced or moved to
another slot: save the layout again.

## The screen flickers when the layout is restored

That is normal, the same happens when you change the layout in the Windows settings. It happens once per
restore, at most 3 times in a row.

## Windows SmartScreen or my antivirus warns about the exe

The exe is not code-signed, so Windows does not know it yet. Check the SHA256 checksum against the
release (see SECURITY.md) and choose **More info → Run anyway**.

## Still stuck?

Open an [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) with the bug report form
and paste the log lines.
