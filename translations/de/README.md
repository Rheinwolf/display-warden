<!-- translation: README.md b92deb6755f372ac -->
<img src="../../res/app.ico" width="64" alt="Display-Warden-Symbol">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · **Deutsch** · [日本語](../ja/README.md) · [Italiano](../it/README.md) · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> Diese Übersetzung wurde mit Hilfe von KI erstellt. Maßgeblich ist das [englische Original](../../README.md).

**Version 0.0.2** · MIT-Lizenz · [Changelog](../../CHANGELOG.md) · [Sicherheit](SECURITY.md) · [Mitmachen](CONTRIBUTING.md) · [Barrierefreiheit](ACCESSIBILITY.md) · [Wiki](../../wiki/de/Home-de.md)

Ein kleines Programm für den Infobereich von Windows, das sich deine Bildschirmanordnung merkt,
Spiegelung inklusive, und sie zurückbaut, sobald ein ausgeschalteter Monitor oder Fernseher wieder an ist.

> [!NOTE]
> **Frühe Version.** Die Logik ist durch automatische Tests abgedeckt, auf echten Setups wurde es bisher
> aber erst wenig ausprobiert. Wenn etwas bei dir nicht klappt, [öffne bitte ein Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)
> mit den Zeilen aus der Logdatei.

## Das Problem

Du hast einen Monitor, der auf einen Fernseher gespiegelt wird, und vielleicht einen zweiten Monitor
daneben. Du schaltest den Monitor aus, um am Fernseher zu spielen, oder den Fernseher, um am Schreibtisch
zu arbeiten. In dem Moment, in dem ein Bildschirm ausgeht, nimmt er sein *Hot-Plug*-Signal weg, Windows
hält ihn für abgesteckt und ordnet den Desktop neu: Spiegelung aus, anderer Hauptbildschirm, Fenster
verschoben. Schaltest du den Bildschirm wieder ein, bleibt die Anordnung kaputt.

Kein Programm kann Windows davon abhalten, darauf zu reagieren, denn der Bildschirm selbst sagt „Ich bin
weg“. Display Warden räumt hinterher auf: Sobald jeder Bildschirm der gespeicherten Anordnung wieder da
ist, stellt es die gespeicherte Anordnung wieder ein. Wenn Windows es gar nicht erst merken soll, siehe
[Ganz ohne Software](#ganz-ohne-software).

## So benutzt du es

1. Lade `DisplayWarden.exe` aus dem [neuesten Release](https://github.com/Rheinwolf/display-warden/releases/latest)
   herunter und leg es in einen Ordner, der bleibt, zum Beispiel `C:\Tools`. Keine Installation, kein .NET,
   keine Adminrechte.
2. Starte es. Windows SmartScreen warnt eventuell, weil die exe nicht signiert ist: wähle
   **Weitere Informationen → Trotzdem ausführen**. Im Release steht die SHA256-Prüfsumme der exe, damit
   du prüfen kannst, dass dein Download der aus diesem Repository gebaute ist (siehe [SECURITY.md](SECURITY.md)).
3. Unten rechts im Infobereich erscheint ein Symbol mit zwei Bildschirmen (eventuell hinter **^**).
4. Schalte alle Bildschirme ein und richte sie in den Windows-Anzeigeeinstellungen so ein, wie du sie willst.
5. Rechtsklick aufs Symbol → **Aktuelles Layout speichern**.
6. Rechtsklick → **Mit Windows starten**, wenn du das möchtest.

Ab dann gilt:

- Ein Bildschirm geht aus: Display Warden wartet und ändert nichts, solange ein Bildschirm der gespeicherten Anordnung fehlt.
- Der Bildschirm geht wieder an: etwa 3 Sekunden später ist die gespeicherte Anordnung wieder eingestellt. Ein kurzes Flackern ist normal.
- Etwas anderes weicht ab, während alle Bildschirme da sind (zum Beispiel hat ein Spiel die Anordnung geändert): Auch das wird zurückgestellt.

## Das Menü

| Eintrag | Was er tut |
|---|---|
| **Aktuelles Layout speichern** | Merkt sich die Anordnung, wie sie jetzt ist, und ersetzt die alte. |
| **Layout jetzt wiederherstellen** | Stellt die gespeicherte Anordnung sofort ein. Ein Doppelklick aufs Symbol tut dasselbe. |
| **Automatisch wiederherstellen** | Aus = Pause. Praktisch, wenn du eine Zeit lang eine andere Anordnung willst. |
| **Benachrichtigungen anzeigen** | Die kleinen „Bildschirm-Layout wiederhergestellt“-Meldungen an oder aus. Fehler werden immer angezeigt. |
| **Mit Windows starten** | Startet Display Warden, wenn du dich anmeldest (nur für deinen Benutzer). |
| **Logdatei öffnen** | Was Display Warden gesehen und getan hat, mit Uhrzeit. Bitte bei Fehlerberichten mitschicken. |
| **Datenordner öffnen** | `%APPDATA%\DisplayWarden`, mit der gespeicherten Anordnung und dem Log. |

Solange automatisches Wiederherstellen an ist und alle Bildschirme da sind, wird **jede** Änderung an
der Anordnung zurückgedreht, auch deine eigenen. Um eine Änderung zu behalten: ändern, dann wieder
**Aktuelles Layout speichern**.

## Was gespeichert und wiederhergestellt wird

Welche Bildschirme an sind, welche welche spiegeln, die Position jedes Bildschirms, Auflösung,
Bildwiederholrate, Drehung und der Hauptbildschirm. HDR, Farbeinstellungen, Skalierung (DPI) und die
Position deiner Fenster fasst es **nicht** an.

Bildschirme werden an der Grafikkarte und dem Anschluss erkannt, an dem sie stecken, nicht an ihrem
Namen. Ein Bildschirm an einem anderen Anschluss zählt als anderer Bildschirm: Speichere die Anordnung
nach dem Umstecken neu.

## Kommandozeile

| Befehl | Was er tut |
|---|---|
| `DisplayWarden.exe --save` | Speichert die aktuelle Anordnung und beendet sich. |
| `DisplayWarden.exe --restore` | Stellt die gespeicherte Anordnung einmal ein und beendet sich (Exit-Code 0 = erledigt). |
| `DisplayWarden.exe --lang de` | Startet in einer anderen Sprache als der von Windows. |

## Ganz ohne Software

Man kann Windows nicht sagen, einen ausgehenden Bildschirm zu ignorieren, aber der Bildschirm oder ein
kleiner Adapter kann das Hot-Plug-Signal am Leben halten:

- **Das Menü des Bildschirms:** Viele Monitore haben eine Option wie *Deep Sleep*, *Auto-Standby* oder
  *DP/HDMI-Energiesparen*. Sie **auszuschalten** sorgt oft dafür, dass Windows den Bildschirm auch im
  ausgeschalteten Zustand weiter sieht.
- **Ein EDID-Emulator** (auch *HDMI-Dummy* oder *Hot-Plug-Blocker*): ein kleiner Adapter zwischen PC und
  Bildschirm, der dem PC immer „hier ist ein Bildschirm“ meldet. Dann ordnet Windows nie etwas neu.

Display Warden verträgt sich mit beidem.

## Ähnliche Tools

| Tool | Stellt selbst wieder her | Spiegelung |
|---|---|---|
| [MonitorAnchor](https://github.com/guscatalano/MonitorAnchor) | ja | nein |
| [DisplayMagician](https://github.com/terrymacdonald/DisplayMagician) | nein, per Verknüpfung | ja |
| [Monitor Profile Switcher](https://monitorswitcher.sourceforge.io/) | nein, per Klick | nicht erwähnt |
| [NirSoft MultiMonitorTool](https://www.nirsoft.net/utils/multi_monitor_tool.html) | nein, per Befehl | nein |
| [DisplayFusion](https://www.displayfusion.com/) (kostenpflichtig) | mit Triggern | ja |

Display Warden gibt es, weil keins davon für das Setup, für das es geschrieben wurde, beides konnte.

## Datenschutz

Display Warden sendet nichts irgendwohin und baut keine Netzwerkverbindungen auf. Es liest die
Bildschirmanordnung von Windows und schreibt zwei Dateien nach `%APPDATA%\DisplayWarden`: die gespeicherte
Anordnung und ein Log. Seine Einstellungen liegen in der Registry unter
`HKEY_CURRENT_USER\Software\DisplayWarden`, der Autostart-Eintrag unter `...\CurrentVersion\Run`.

## Entfernen

Rechtsklick → **Mit Windows starten** ausschalten → **Beenden**. Dann die exe und den Ordner
`%APPDATA%\DisplayWarden` löschen. Übrig bleibt nur der oben genannte Einstellungsschlüssel, den du mit
dem Registrierungs-Editor löschen kannst.

## Projektstatistik

Wie groß Display Warden geworden ist, steht in der [englischen README](../../README.md#project-statistics)
(die Zahlen werden dort automatisch aktuell gehalten).

## Selbst bauen

Siehe [CONTRIBUTING.md](CONTRIBUTING.md#bauen). Kurz: `sh build.sh` mit MinGW-w64.
