<!-- translation: SECURITY.md 81516e1f855e91f8 -->
# Sicherheitsrichtlinie

<!-- languages -->
[English](../../SECURITY.md) · [简体中文](../zh-Hans/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Español](../es/SECURITY.md) · [العربية](../ar/SECURITY.md) · [Français](../fr/SECURITY.md) · [বাংলা](../bn/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [اردو](../ur/SECURITY.md) · **Deutsch** · [日本語](../ja/SECURITY.md) · [Italiano](../it/SECURITY.md) · [Polski](../pl/SECURITY.md) · [Nederlands](../nl/SECURITY.md)
<!-- /languages -->

> [!NOTE]
> Diese Übersetzung wurde mit Hilfe von KI erstellt. Maßgeblich ist das [englische Original](../../SECURITY.md).

## Unterstützte Versionen

Nur das neueste Release bekommt Korrekturen.

| Version | Unterstützt |
|---|---|
| 0.0.x | ja |
| ältere | nein, bitte aktualisieren |

## Ein Problem melden

Bitte melde Sicherheitsprobleme **privat**, nicht in einem öffentlichen Issue: über
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) im Reiter
Security. Du bekommst so bald wie möglich eine Antwort; es ist ein Hobbyprojekt, es kann also ein paar Tage dauern.

## Was Display Warden auf deinem PC tut

Es ist eine einzige exe, die mit deinen normalen Benutzerrechten läuft. Es fragt nie nach Adminrechten.

- Es liest und setzt die Bildschirmanordnung mit den Windows-Funktionen `QueryDisplayConfig`,
  `SetDisplayConfig` und `DisplayConfigGetDeviceInfo`, denselben, die auch die Windows-Anzeigeeinstellungen benutzen.
- Es schreibt zwei Dateien nach `%APPDATA%\DisplayWarden`: `layout.dat` (die gespeicherte Anordnung) und
  `log.txt` (höchstens 1 MB, dann beginnt es ein neues und behält das letzte als `log.txt.old`).
- Es speichert seine Einstellungen unter `HKEY_CURRENT_USER\Software\DisplayWarden` und, nur wenn du es
  einschaltest, einen Autostart-Eintrag unter `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- Es baut **keine Netzwerkverbindungen** auf und startet keine anderen Programme, außer dass
  **Logdatei öffnen** und **Datenordner öffnen** Windows bitten, die Datei oder den Ordner mit deinem
  üblichen Programm zu öffnen.

## Wie es sich schützt

- **Keine untergeschobenen DLLs:** Windows-DLLs werden nur aus `System32` geladen, nie aus dem Ordner,
  in den die exe heruntergeladen wurde.
- **Die gespeicherte Anordnung wird vor der Benutzung geprüft:** `layout.dat` wird nur gelesen, wenn
  Größe, Version und Strukturgrößen genau stimmen, jeder Verweis darin auf eine gültige Stelle zeigt und
  jeder Name ein Ende hat. Eine kaputte oder untergeschobene Datei wird ignoriert, nie halb benutzt. Die
  Tests in `tests/` füttern es absichtlich mit kaputten Dateien.
- **Keine falsche Anordnung für deine Hardware:** Die Anordnung geht nur an Windows, wenn jede
  Grafikkarte darin über ihren Gerätepfad wiedergefunden wird. Sonst tut Display Warden nichts und
  schreibt ins Log, warum.
- **Keine Flacker-Schleife:** Eine Anordnung, die nicht hält, wird höchstens 3-mal versucht, dann wartet
  Display Warden, bis sich die angeschlossenen Bildschirme ändern.
- **Sicheres Speichern:** Eine neue Anordnung wird in eine neue Datei geschrieben, die dann den Namen
  übernimmt, so bleibt bei einem Absturz während des Speicherns nie eine halb geschriebene Anordnung zurück.
- **Gehärteter Build:** Die exe wird mit ASLR (auch High Entropy), DEP, Stack-Schutz und
  `_FORTIFY_SOURCE` gebaut, Warnungen zählen als Fehler, und die GitHub Actions sind auf volle Commits festgelegt.

## Die exe ist nicht signiert

Code-Signierung kostet jedes Jahr Geld, darum ist die exe nicht signiert und Windows SmartScreen warnt
eventuell. Jedes Release nennt die SHA256-Prüfsumme der exe und des Zips, gebaut von GitHub Actions aus
dem Code in diesem Repository. Um deinen Download zu prüfen, in PowerShell:

```powershell
Get-FileHash .\DisplayWarden.exe -Algorithm SHA256
```

Das Ergebnis muss mit der Zeile für `DisplayWarden.exe` im Release übereinstimmen.

## Was im Log steht

Uhrzeiten, die Namen deiner Bildschirme (so, wie die Bildschirme sie melden), die Gerätepfade deiner
Grafikkarten und die Anordnung als Zahlen. Kein Benutzername, keine Ordnerpfade, nichts über deine
Dateien oder Fenster.
