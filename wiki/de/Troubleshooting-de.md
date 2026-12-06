<!-- translation: Troubleshooting.md 3a3e48b7be534697 -->
# Fehlersuche

<!-- languages -->
[English](Troubleshooting) · [简体中文](Troubleshooting-zh-Hans) · [हिन्दी](Troubleshooting-hi) · [Español](Troubleshooting-es) · [العربية](Troubleshooting-ar) · [Français](Troubleshooting-fr) · [বাংলা](Troubleshooting-bn) · [Português](Troubleshooting-pt) · [Русский](Troubleshooting-ru) · [Bahasa Indonesia](Troubleshooting-id) · [اردو](Troubleshooting-ur) · **Deutsch** · [日本語](Troubleshooting-ja) · [Italiano](Troubleshooting-it) · [Polski](Troubleshooting-pl) · [Nederlands](Troubleshooting-nl)
<!-- /languages -->

> [!NOTE]
> Diese Übersetzung wurde mit Hilfe von KI erstellt. Maßgeblich ist das [englische Original](Troubleshooting).

Die meisten Antworten stehen im Log: Rechtsklick aufs Symbol → **Logdatei öffnen**. Jede Zeile beginnt
mit der Uhrzeit, such also nach dem Moment, in dem es passiert ist.

## Nichts passiert, wenn der Bildschirm wieder an ist

- Ist das Symbol da und steht *Überwacht* dran, wenn du die Maus darüber hältst? *Pausiert* heißt,
  **Automatisch wiederherstellen** ist aus.
- Steht zu der Zeit `Event: display changed` im Log? Wenn nicht, hat Windows keine Änderung gemeldet.
  Probier **Layout jetzt wiederherstellen**.
- Im Log steht `Layout differs (attempt 3)` und danach nichts mehr: Drei Versuche haben nicht gehalten,
  darum wartet Display Warden auf die nächste Änderung der angeschlossenen Bildschirme. Die Zeilen `is:`
  und `should be:` zeigen, was anders ist, und `SetDisplayConfig:` zeigt, was Windows geantwortet hat.

## „Nicht alle Bildschirme sind da“

Windows sieht einen Bildschirm der gespeicherten Anordnung nicht. Mit einem AV-Receiver dazwischen
braucht der Receiver eventuell ein paar Sekunden länger als der Fernseher. Wenn der Bildschirm wirklich
an ist und trotzdem fehlt, speichere die Anordnung neu: Er steckt vielleicht an einem anderen Anschluss als vorher.

## „Wiederherstellen hat nicht geklappt“

Such die Zeile `SetDisplayConfig:` im Log. Häufige Antworten:

| Zahl | Bedeutung | Was tun |
|---|---|---|
| 87 | Windows nimmt die Anordnung so nicht an | Anordnung mit allen Bildschirmen an neu speichern |
| 31 | Der Grafiktreiber hat abgelehnt | Treiber aktualisieren, dann neu speichern |
| 5 | Zugriff verweigert | Passiert auf dem Sperrbildschirm oder in einer Remotedesktop-Sitzung; wird wieder versucht, wenn du zurück bist |

`A graphics card of the saved layout is not there` heißt, die Grafikkarte wurde getauscht oder steckt in
einem anderen Steckplatz: Speichere die Anordnung neu.

## Der Bildschirm flackert beim Wiederherstellen

Das ist normal, dasselbe passiert, wenn du die Anordnung in den Windows-Einstellungen änderst. Es passiert
einmal pro Wiederherstellung, höchstens 3-mal hintereinander.

## Windows SmartScreen oder mein Virenscanner warnt vor der exe

Die exe ist nicht signiert, darum kennt Windows sie noch nicht. Prüf die SHA256-Prüfsumme gegen das
Release (siehe SECURITY.md) und wähle **Weitere Informationen → Trotzdem ausführen**.

## Immer noch nicht weiter?

Öffne ein [Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) mit dem Formular für
Fehlerberichte und füge die Log-Zeilen ein.
