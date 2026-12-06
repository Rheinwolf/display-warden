<!-- translation: SECURITY.md cb1d2cc008419ec7 -->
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
| 0.2.x | ja |
| ältere | nein, bitte aktualisieren |

## Ein Problem melden

Bitte melde Sicherheitsprobleme **privat**, nicht in einem öffentlichen Issue: über
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) im Reiter
Security. Du bekommst so bald wie möglich eine Antwort; es ist ein Hobbyprojekt, es kann also ein paar Tage dauern.

## Was Display Warden auf deinem PC tut

Es ist eine einzige exe, die mit deinen normalen Benutzerrechten läuft. Es fragt nie nach Adminrechten, das Setup auch nicht.

- Es liest und setzt die Bildschirmanordnung mit den Windows-Funktionen `QueryDisplayConfig`,
  `SetDisplayConfig` und `DisplayConfigGetDeviceInfo`, denselben, die auch die Windows-Anzeigeeinstellungen benutzen.
- Es schreibt zwei Dateien nach `%APPDATA%\DisplayWarden`: `layout.dat` (die gespeicherte Anordnung) und
  `log.txt` (höchstens 1 MB, dann beginnt es ein neues und behält das letzte als `log.txt.old`).
- Es speichert seine Einstellungen unter `HKEY_CURRENT_USER\Software\DisplayWarden` und, nur wenn du es
  einschaltest, einen Autostart-Eintrag unter `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- Es baut **keine Netzwerkverbindungen** auf und startet keine anderen Programme, außer dass
  **Logdatei öffnen** und **Datenordner öffnen** Windows bitten, die Datei oder den Ordner mit deinem
  üblichen Programm zu öffnen, und der Link im Fenster die Seite dieses Projekts in deinem Browser öffnet.

## Was das Setup tut

`DisplayWarden-<version>-setup.exe` trägt das Programm in sich und installiert es nur für dein Windows-Konto:

- Es kopiert `DisplayWarden.exe` und sich selbst als `uninstall.exe` nach `%LOCALAPPDATA%\Programs\Display Warden`
  oder in den Ordner, den du wählst (ein Ordner auf einem Laufwerk mit Buchstaben; Netzwerkpfade, `..` und
  seltsame Zeichen werden abgelehnt). Ein laufendes Display Warden wird zuerst beendet, und das neue
  Programm wird neben das alte geschrieben und übernimmt dann dessen Namen, sodass ein fehlgeschlagenes
  Update nie ein halbes Programm zurücklässt.
- Es schreibt den Eintrag für **Einstellungen → Apps** unter
  `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Uninstall\DisplayWarden`, den
  Autostart-Eintrag, wenn du ihn willst, und die gewählten Verknüpfungen. Nichts außerhalb deiner eigenen
  Benutzerordner und deiner Registry.
- Das Deinstallationsprogramm löscht nur die Dateien, die das Setup dort angelegt hat, und den
  Autostart-Eintrag nur, wenn er in den Installationsordner zeigt. Mit **Auch das gespeicherte Layout und
  die Logdatei löschen** löscht es auch `%APPDATA%\DisplayWarden` und die Einstellungen. Weil sich ein
  laufendes Programm nicht selbst löschen kann, löscht ein verstecktes `cmd.exe` zwei Sekunden später
  `uninstall.exe` und den leeren Ordner.
- Es baut keine Netzwerkverbindungen auf und lädt nichts herunter.

## Wie es sich schützt

- **Keine untergeschobenen DLLs:** Windows-DLLs werden nur aus `System32` geladen, nie aus dem Ordner,
  in den die exe heruntergeladen wurde. Die Programme importieren nur DLLs, die Windows immer aus `System32`
  nimmt (die „Known DLLs“), und die Common Controls, die das Manifest aus dem Side-by-Side-Speicher von
  Windows nimmt; jede andere DLL wird später und nur aus `System32` geladen. GitHub prüft bei jedem Push
  die Importliste beider Programme.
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
- **Getestete Installation:** Bei jedem Push installiert GitHub das Setup still auf einem echten
  Windows-Rechner, prüft jede Datei, jeden Registry-Wert und jede Verknüpfung, deinstalliert es und prüft,
  dass nichts übrig bleibt.
- **Gehärteter Build:** Beide Programme werden mit ASLR (auch High Entropy), DEP, Stack-Schutz und
  `_FORTIFY_SOURCE` gebaut, Warnungen zählen als Fehler, und die GitHub Actions sind auf volle Commits festgelegt.

## Die Programme sind nicht signiert

Code-Signierung kostet jedes Jahr Geld, darum sind weder das Setup noch die exe signiert und Windows
SmartScreen warnt eventuell. Jedes Release nennt die SHA256-Prüfsummen des Setups und der portablen exe,
gebaut von GitHub Actions aus dem Code in diesem Repository. Um deinen Download zu prüfen, in PowerShell:

```powershell
Get-FileHash .\DisplayWarden-*-setup.exe -Algorithm SHA256
```

Das Ergebnis muss mit der Zeile für `DisplayWarden-<version>-setup.exe` im Release übereinstimmen (für die exe
allein: `DisplayWarden-<version>-portable.exe`).

## Was im Log steht

Uhrzeiten, die Namen deiner Bildschirme (so, wie die Bildschirme sie melden), die Gerätepfade deiner
Grafikkarten und die Anordnung als Zahlen. Kein Benutzername, keine Ordnerpfade, nichts über deine
Dateien oder Fenster.
