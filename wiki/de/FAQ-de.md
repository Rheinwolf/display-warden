<!-- translation: FAQ.md a1041899bc1b3f73 -->
# FAQ

<!-- languages -->
[English](FAQ) · [简体中文](FAQ-zh-Hans) · [हिन्दी](FAQ-hi) · [Español](FAQ-es) · [العربية](FAQ-ar) · [Français](FAQ-fr) · [বাংলা](FAQ-bn) · [Português](FAQ-pt) · [Русский](FAQ-ru) · [Bahasa Indonesia](FAQ-id) · [اردو](FAQ-ur) · **Deutsch** · [日本語](FAQ-ja) · [Italiano](FAQ-it) · [Polski](FAQ-pl) · [Nederlands](FAQ-nl)
<!-- /languages -->

> [!NOTE]
> Diese Übersetzung wurde mit Hilfe von KI erstellt. Maßgeblich ist das [englische Original](FAQ).

## Warum kann Display Warden Windows nicht gleich vom Umräumen abhalten?

Weil der Bildschirm Windows sagt, dass er weg ist. Ein ausgeschalteter Bildschirm nimmt sein
*Hot-Plug*-Signal weg (bei HDMI ist das ein einziger Pin, Pin 19), und für Windows sieht das genauso aus
wie ein gezogenes Kabel. Es gibt keine Windows-Einstellung und keinen Registry-Schlüssel, um das zu
ignorieren. Was hilft, ist das Signal am Leben zu halten: *Deep Sleep* oder Ähnliches im Menü des
Bildschirms ausschalten oder einen EDID-Emulator benutzen. Siehe den Abschnitt „Ganz ohne Software“ in der README.

## Einen meiner Bildschirme kann ich problemlos ausschalten, einen anderen nicht. Warum?

Bildschirme unterscheiden sich darin, wie „aus“ sie wirklich sind. Manche halten ihre Elektronik wach und
bleiben für Windows sichtbar, andere melden sich komplett ab. Ein Monitor hinter einem AV-Receiver kann
sogar sichtbar bleiben, wenn er aus ist, weil der Receiver für ihn antwortet.

## Ändert es meine Anordnung, während ein Bildschirm aus ist?

Nein. Solange ein Bildschirm der gespeicherten Anordnung fehlt, wartet Display Warden und ändert nichts.
Windows' eigene Anordnung bleibt, bis der Bildschirm wieder da ist.

## Ich habe meine Anordnung absichtlich geändert, und Display Warden hat sie zurückgedreht.

Genau dafür ist es da: Es kann nicht wissen, ob du oder Windows sie geändert hat. Es sagt es dir aber in
einer Benachrichtigung. Klick darauf, dann stellt **Änderung behalten** deine Änderung wieder ein und
speichert sie. Für mehrere Änderungen hintereinander wähle **Pausieren**, stell alles ein, dann **Neues
Layout speichern**. Du kannst die neue Anordnung auch über das Menü speichern (Rechtsklick → **Aktuelles
Layout speichern**) oder **Automatisch wiederherstellen** eine Weile ausschalten.
Dasselbe Angebot kommt, wenn Display Warden beim Start ein Layout vorfindet, das du geändert hast, während
es nicht lief.

## Kann ich verschiedene Anordnungen haben, zum Beispiel eine zum Spielen am Fernseher?

Noch nicht; das ist eine gute Idee für eine spätere Version. Bis dahin: `DisplayWarden.exe --save` und
`--restore` auf Verknüpfungen, oder ein zweites Tool wie DisplayMagician für Profile pro Spiel.

## Braucht es Adminrechte oder Internet?

Nein und nein.

## Funktioniert es auch mit AMD- und Intel-Grafik, nicht nur mit NVIDIA?

Es benutzt nur Windows' eigene Anzeigefunktionen, die für jede Grafikkarte gleich funktionieren. Bisher
wurde es vor allem mit NVIDIA ausprobiert.

## Bremst es meinen PC oder Spiele aus?

Nein. Es schläft, bis Windows eine Änderung der Anzeige meldet, und schaut als Sicherheitsnetz alle
15 Sekunden auf die Anordnung, was einen Bruchteil einer Millisekunde dauert.
