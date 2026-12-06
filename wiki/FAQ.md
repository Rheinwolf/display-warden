# FAQ

<!-- languages -->
**English** · [简体中文](FAQ-zh-Hans) · [हिन्दी](FAQ-hi) · [Español](FAQ-es) · [العربية](FAQ-ar) · [Français](FAQ-fr) · [বাংলা](FAQ-bn) · [Português](FAQ-pt) · [Русский](FAQ-ru) · [Bahasa Indonesia](FAQ-id) · [اردو](FAQ-ur) · [Deutsch](FAQ-de) · [日本語](FAQ-ja) · [Italiano](FAQ-it) · [Polski](FAQ-pl) · [Nederlands](FAQ-nl)
<!-- /languages -->

## Why can't Display Warden stop Windows from rearranging in the first place?

Because the screen tells Windows it is gone. A screen that is switched off drops its *hot-plug* signal
(on HDMI that is a single pin, pin 19), and to Windows that looks exactly like pulling the cable. There
is no Windows setting or registry key to ignore it. What helps is keeping the signal alive: switch off
*Deep Sleep* or similar in the screen's own menu, or use an EDID emulator. See the README section
"Without any software".

## One of my screens can be switched off without any trouble, another one can't. Why?

Screens differ in how "off" they really are. Some keep their electronics awake and stay visible to
Windows, others drop off completely. A monitor behind an AV receiver may even stay visible when the
monitor is off, because the receiver answers for it.

## Does it change my layout while a screen is off?

No. While a screen of the saved layout is missing, Display Warden waits and changes nothing. Windows'
own arrangement stays until the screen is back.

## I changed my layout on purpose and Display Warden turned it back.

That is what it is for: it cannot know whether you or Windows changed it. But it tells you in a
notification. Click it, then **Keep my change** sets your change again and saves it. For several changes
in a row, choose **Pause**, set everything up, then **Save new layout**. You can also save the new
layout from the menu (right-click → **Save current layout**) or turn off **Restore automatically** for
a while.
The same offer comes when Display Warden starts and finds a layout you changed while it was not running.

## Can I have different layouts, for example one for playing on the TV?

Not yet; that is a good idea for a later version. Until then: `DisplayWarden.exe --save` and
`--restore` on shortcuts, or a second tool such as DisplayMagician for per-game profiles.

## Does it need admin rights or the internet?

No and no.

## Does it work with AMD and Intel graphics, not only NVIDIA?

It uses only Windows' own display functions, which work the same for every graphics card. It has mostly
been tried with NVIDIA so far.

## Does it slow down my PC or games?

No. It sleeps until Windows reports a display change, and looks at the layout once every 15 seconds as a
safety net, which takes a fraction of a millisecond.
