<!-- translation: ACCESSIBILITY.md 05662709cde6a27b -->
# Barrierefreiheit

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · **Deutsch** · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Diese Übersetzung wurde mit Hilfe von KI erstellt. Maßgeblich ist das [englische Original](../../ACCESSIBILITY.md).

Display Warden soll von möglichst vielen Menschen benutzt werden können. Diese Seite beschreibt, was es
heute unterstützt, wo seine bekannten Grenzen liegen und wie du eine Barriere meldest.

## Was es tut

- **Windows' eigenes Menü und eigene Meldungen:** Das Menü und die Meldungen sind normale
  Windows-Elemente, darum lesen Bildschirmleser wie die Sprachausgabe oder NVDA sie vor, und sie folgen
  der Windows-Textgröße und den Kontrastdesigns. (Das Menü bleibt im dunklen Modus hell, wie viele
  klassische Windows-Menüs.)
- **Tastatur:** Jeder Menüeintrag hat einen unterstrichenen Buchstaben. Um das Symbol ohne Maus zu
  erreichen, drück **Win + B**, wähle das Symbol mit den Pfeiltasten (öffne die ausgeblendeten Symbole
  bei Bedarf mit **Enter**) und drück **Enter**, **Umschalt + F10** oder die Menütaste.
- **Text, nicht nur Symbole:** Das Menü sagt in Worten, was gespeichert ist („Gespeichert: Monitor = TV
  (gespiegelt)“), und ein Häkchen neben einem Eintrag wird auch als „aktiviert“ vorgelesen.
- **Kein Zeitdruck:** Nichts braucht eine schnelle Reaktion. Meldungen verschwinden von selbst, aber was
  Display Warden getan hat, steht auch in der Logdatei.
- **Weniger Überraschungen:** Mit **Benachrichtigungen anzeigen** aus arbeitet Display Warden still und
  meldet sich nur, wenn etwas schiefgeht.
- **Kommandozeile:** `--save` und `--restore` lassen sich auf eine Verknüpfung, ein Tastenkürzel oder
  eine Makrotaste legen, dann braucht man das Symbol gar nicht.
- **Sprachen:** Das Programm folgt der Anzeigesprache von Windows; `--lang` wählt eine andere.

## Bekannte Grenzen

- Das Symbol selbst ist klein und zeigt nur ein Bild; halte die Maus darüber für Namen und Zustand.
- Beim Wiederherstellen einer Anordnung werden die Bildschirme kurz schwarz, wie bei jeder Änderung in
  den Anzeigeeinstellungen. Das lässt sich nicht vermeiden; schalte **Automatisch wiederherstellen** aus,
  wenn es dich stört, und nimm **Layout jetzt wiederherstellen**, wenn es dir passt.

## Eine Barriere melden

Wenn etwas für dich schwer oder gar nicht zu benutzen ist, öffne bitte ein
[Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) und beschreib, was du versucht hast
und welche Hilfstechnik du benutzt. Meldungen zur Barrierefreiheit werden wie Fehler behandelt.
