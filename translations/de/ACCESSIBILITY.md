<!-- translation: ACCESSIBILITY.md aa57179b2ffeab7f -->
# Barrierefreiheit

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · **Deutsch** · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Diese Übersetzung wurde mit Hilfe von KI erstellt. Maßgeblich ist das [englische Original](../../ACCESSIBILITY.md).

Display Warden soll von möglichst vielen Menschen benutzt werden können. Diese Seite beschreibt, was es
heute unterstützt, wo seine bekannten Grenzen liegen und wie du eine Barriere meldest.

## Was es tut

- **Das Fenster und das Setup lassen sich mit der Tastatur bedienen:** **Tab** und **Umschalt + Tab** gehen
  in fester Reihenfolge durch jeden Knopf, Schalter und Link, **Leertaste** oder **Enter** drückt oder
  schaltet, **Alt** plus der unterstrichene Buchstabe funktioniert wie in jedem Windows-Dialog, und **Esc**
  schließt. Ein Messingrahmen zeigt, wo du bist, sobald du die Tastatur benutzt.
- **Bildschirmleser:** Die Knöpfe, Schalter und Texte des Fensters und des Setups sind unter ihrer
  Zeichnung echte Windows-Elemente, darum lesen die Sprachausgabe oder NVDA ihre Namen, ob ein Schalter an
  oder aus ist, und den Zustandstext vor.
- **Windows' eigenes Menü und eigene Meldungen:** Das Menü und die Meldungen sind normale
  Windows-Elemente, darum lesen Bildschirmleser sie vor, und sie folgen der Windows-Textgröße und den
  Kontrastdesigns. (Das Menü des Symbols bleibt im dunklen Modus hell, wie viele klassische Windows-Menüs.)
- **Das Symbol erreichen:** Drück **Win + B**, wähle das Symbol mit den Pfeiltasten (öffne die
  ausgeblendeten Symbole bei Bedarf mit **Enter**), dann öffnet **Enter** das Fenster, **Umschalt + F10**
  oder die Menütaste das Menü. Jeder Menüeintrag hat einen unterstrichenen Buchstaben.
- **Text, nicht nur Farbe:** Der Zustand im Fenster hat immer eine Überschrift in Worten („Warte auf einen
  Bildschirm“), die Farbe seines Abzeichens wiederholt sie nur. Das Menü sagt in Worten, was gespeichert
  ist („Gespeichert: Monitor = TV (gespiegelt)“), und ein Häkchen wird auch als „aktiviert“ vorgelesen.
- **Scharf in jeder Größe:** Das Fenster und das Setup folgen der Skalierung jedes Monitors (100 % bis
  300 % und mehr) und bleiben scharf, wenn man sie auf einen Monitor mit anderer Skalierung zieht.
- **Rechts-nach-links:** In Arabisch und Urdu sind das Fenster und das Setup gespiegelt, wie Windows es macht.
- **Keine Bewegung, wenn du sie nicht willst:** Ist **Animationseffekte** in den Windows-Einstellungen aus
  (Barrierefreiheit → Visuelle Effekte), erscheint das Fenster ohne Einblenden.
- **Kein Zeitdruck:** Nichts braucht eine schnelle Reaktion. Meldungen verschwinden von selbst, aber was
  Display Warden getan hat, steht auch in der Logdatei.
- **Weniger Überraschungen:** Mit **Benachrichtigungen anzeigen** aus arbeitet Display Warden still und
  meldet sich nur, wenn etwas schiefgeht.
- **Kommandozeile:** `--save` und `--restore` lassen sich auf eine Verknüpfung, ein Tastenkürzel oder
  eine Makrotaste legen, dann braucht man das Symbol gar nicht.
- **Sprachen:** Das Programm folgt der Anzeigesprache von Windows; das Sprachmenü im Fenster oder `--lang`
  wählt eine andere.
- **Installieren ohne Fenster:** `DisplayWarden-setup.exe --quiet` installiert mit den Standardeinstellungen,
  `uninstall.exe --uninstall --quiet` entfernt es (siehe die README).

## Bekannte Grenzen

- Das Fenster und das Setup haben ihre eigenen dunklen Farben: Sie wechseln **nicht** in ein
  Windows-Kontrastdesign, und ihr Text wächst mit der Monitorskalierung, aber nicht mit der getrennten
  Windows-Einstellung **Textgröße**. Das Menü des Symbols und die Meldungen tun beides, und alles, was das
  Fenster kann, geht auch dort, außer die Sprache zu wählen (dafür gibt es `--lang`).
- Das Symbol selbst ist klein und zeigt nur ein Bild; halte die Maus darüber für Namen und Zustand.
- Beim Wiederherstellen einer Anordnung werden die Bildschirme kurz schwarz, wie bei jeder Änderung in
  den Anzeigeeinstellungen. Das lässt sich nicht vermeiden; schalte **Automatisch wiederherstellen** aus,
  wenn es dich stört, und nimm **Layout jetzt wiederherstellen**, wenn es dir passt.

## Eine Barriere melden

Wenn etwas für dich schwer oder gar nicht zu benutzen ist, öffne bitte ein
[Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) und beschreib, was du versucht hast
und welche Hilfstechnik du benutzt. Meldungen zur Barrierefreiheit werden wie Fehler behandelt.
