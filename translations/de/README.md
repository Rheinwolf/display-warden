<!-- translation: README.md f2afd3d2c1f3562e -->
<img src="../../res/app.ico" width="64" alt="Display-Warden-Symbol">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · **Deutsch** · [日本語](../ja/README.md) · [Italiano](../it/README.md) · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> Diese Übersetzung wurde mit Hilfe von KI erstellt. Maßgeblich ist das [englische Original](../../README.md).

**Version 0.2.2** · MIT-Lizenz · [Changelog](../../CHANGELOG.md) · [Sicherheit](SECURITY.md) · [Mitmachen](CONTRIBUTING.md) · [Barrierefreiheit](ACCESSIBILITY.md) · [Wiki](../../wiki/de/Home-de.md)

Ein kleines Programm für den Infobereich von Windows, das sich deine Bildschirmanordnung merkt,
Spiegelung inklusive, und sie zurückbaut, sobald ein ausgeschalteter Monitor oder Fernseher wieder an ist.

<img src="../../docs/window.png" width="480" alt="Das Display-Warden-Fenster: die gespeicherte Anordnung als kleine Karte der Bildschirme, der Zustand, drei Schalter und die Knöpfe Neu speichern und Jetzt wiederherstellen">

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

1. Lade `DisplayWarden-<version>-setup.exe` aus dem [neuesten Release](https://github.com/Rheinwolf/display-warden/releases/latest)
   herunter. Windows SmartScreen warnt eventuell, weil das Programm nicht signiert ist: wähle
   **Weitere Informationen → Trotzdem ausführen**. Im Release stehen die SHA256-Prüfsummen, damit du
   prüfen kannst, dass dein Download der aus diesem Repository gebaute ist (siehe [SECURITY.md](SECURITY.md)).
2. Das Setup zeigt, wohin es installiert (nur für dein Windows-Konto: keine Adminrechte, kein .NET, kein
   Internet), und drei Schalter: **Mit Windows starten**, **Eintrag im Startmenü** und
   **Verknüpfung auf dem Desktop**. Klicke auf **Installieren**, dann auf **Display Warden starten**.
3. Das Display-Warden-Fenster öffnet sich, und unten rechts im Infobereich erscheint ein Symbol mit zwei
   Bildschirmen (eventuell hinter **^**).
4. Schalte alle Bildschirme ein und richte sie in den Windows-Anzeigeeinstellungen so ein, wie du sie willst.
5. Klicke im Fenster auf **Layout speichern**.

<img src="../../docs/setup.png" width="480" alt="Das Setup: der Installationsordner, die Schalter Mit Windows starten, Eintrag im Startmenü und Verknüpfung auf dem Desktop, und der Knopf Installieren">

Du kannst das Setup auch überspringen: `DisplayWarden-<version>-portable.exe` aus demselben Release ist das Programm für sich
allein. Leg es in einen Ordner, der bleibt, zum Beispiel `C:\Tools`, und starte es; **Mit Windows starten**
ist dann ein Schalter im Fenster.

Ab dann gilt:

- Ein Bildschirm geht aus: Display Warden wartet und ändert nichts, solange ein Bildschirm der gespeicherten Anordnung fehlt.
- Der Bildschirm geht wieder an: etwa 3 Sekunden später ist die gespeicherte Anordnung wieder eingestellt. Ein kurzes Flackern ist normal.
- Du änderst die Anordnung selbst, während alle Bildschirme an sind (einen Bildschirm drehen, eine andere
  Auflösung, Win+P): Auch das wird zurückgestellt, und eine Benachrichtigung sagt es dir. Ein Klick darauf,
  und du behältst deine Änderung mit einem Klick oder pausierst Display Warden, während du weiter umstellst.
- Du hast das Layout geändert, während Display Warden nicht lief: Beim nächsten Start wird das gespeicherte
  Layout zurückgestellt, und die Benachrichtigung bietet dir genauso an, deins zu behalten.
- Ein Spiel im exklusiven Vollbild ändert die Auflösung: Display Warden lässt es in Ruhe, bis das Spiel endet.

## Das Fenster

Ein Klick aufs Symbol oder auf eine seiner Benachrichtigungen öffnet das Fenster; Display Warden ein
zweites Mal zu starten tut dasselbe. Es zeigt:

- **Die gespeicherte Anordnung** als kleine Karte der Bildschirme, mit dem Zeitpunkt des Speicherns und
  **Neu speichern**.
- **Den Zustand:** alles wie gespeichert, Warten auf einen Bildschirm, etwas weicht ab, Pause oder ein
  Fehler. Meldungen wie „Bildschirm-Layout wiederhergestellt“ erscheinen hier, solange das Fenster offen ist.
- **Drei Schalter:** automatisch wiederherstellen, Benachrichtigungen anzeigen, mit Windows starten.
- **Logdatei öffnen**, **Jetzt wiederherstellen**, ein Sprachmenü (wird für das nächste Mal gemerkt) und
  einen Link zu dieser Seite.
- Nachdem eine Änderung von dir zurückgesetzt wurde: **Änderung behalten** stellt sie wieder ein und
  speichert sie; **Pausieren** hört auf aufzupassen, während du weiter umstellst. Danach speichert
  **Neues Layout speichern** die neue Anordnung und Display Warden passt wieder auf, oder **Abbrechen**
  holt die gespeicherte Anordnung zurück.

Das Fenster zu schließen (**×**, Esc oder Alt+F4) versteckt es nur: Display Warden passt weiter im
Infobereich auf. Zum Beenden: Rechtsklick aufs Symbol → **Beenden**.

## Das Menü

Rechtsklick aufs Symbol (oder mit der Tastatur auswählen und Umschalt+F10 oder die Menütaste drücken).

| Eintrag | Was er tut |
|---|---|
| **Display Warden öffnen** | Öffnet das Fenster. Ein Klick aufs Symbol tut dasselbe. |
| **Aktuelles Layout speichern** | Merkt sich die Anordnung, wie sie jetzt ist, und ersetzt die alte. |
| **Layout jetzt wiederherstellen** | Stellt die gespeicherte Anordnung sofort ein. Ein Doppelklick aufs Symbol tut dasselbe. |
| **Automatisch wiederherstellen** | Aus = Pause. Praktisch, wenn du eine Zeit lang eine andere Anordnung willst. |
| **Benachrichtigungen anzeigen** | Die kleinen „Bildschirm-Layout wiederhergestellt“-Meldungen an oder aus. Fehler werden immer angezeigt. |
| **Mit Windows starten** | Startet Display Warden, wenn du dich anmeldest (nur für deinen Benutzer). |
| **Logdatei öffnen** | Was Display Warden gesehen und getan hat, mit Uhrzeit. Bitte bei Fehlerberichten mitschicken. |
| **Datenordner öffnen** | `%APPDATA%\DisplayWarden`, mit der gespeicherten Anordnung und dem Log. |

Solange automatisches Wiederherstellen an ist und alle Bildschirme da sind, wird **jede** Änderung an
der Anordnung zurückgedreht, auch deine eigenen: Display Warden kann nicht wissen, wer sie gemacht hat.
Es sagt es dir aber in einer Benachrichtigung; klick darauf und wähle **Änderung behalten**. Oder:
ändern, dann wieder **Aktuelles Layout speichern**.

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
| `DisplayWarden.exe --lang de` | Startet in einer anderen Sprache als der von Windows (oder der im Fenster gewählten). |
| `DisplayWarden.exe --autostart` | Startet im Infobereich, ohne das Fenster zu öffnen. **Mit Windows starten** nutzt das. |
| `DisplayWarden-<version>-setup.exe --quiet` | Installiert ohne Fenster (Exit-Code 0 = erledigt). Je nach Bedarf `--dir <Ordner>`, `--no-startup`, `--no-menu`, `--desktop` oder `--lang <Code>` dazu. |
| `uninstall.exe --uninstall --quiet` | Im Installationsordner: entfernt Display Warden ohne Fenster. Mit `--purge` werden auch die gespeicherte Anordnung und das Log gelöscht. |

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

Display Warden sendet nichts irgendwohin und baut keine Netzwerkverbindungen auf, das Setup auch nicht. Es
liest die Bildschirmanordnung von Windows und schreibt zwei Dateien nach `%APPDATA%\DisplayWarden`: die
gespeicherte Anordnung und ein Log. Seine Einstellungen, auch die im Fenster gewählte Sprache, liegen in
der Registry unter `HKEY_CURRENT_USER\Software\DisplayWarden`, der Autostart-Eintrag unter
`...\CurrentVersion\Run`.

Das Setup legt das Programm und `uninstall.exe` in `%LOCALAPPDATA%\Programs\Display Warden` (oder den
Ordner, den du gewählt hast), die gewählten Verknüpfungen in dein Startmenü und auf deinen Desktop und den
Eintrag für **Einstellungen → Apps** unter `HKEY_CURRENT_USER\...\CurrentVersion\Uninstall\DisplayWarden`.
Alles gehört nur zu deinem Windows-Konto.

## Entfernen

**Mit dem Setup installiert:** Einstellungen → Apps → Installierte Apps → Display Warden → **Deinstallieren**.
Das Deinstallationsprogramm entfernt das Programm, seine Verknüpfungen und seinen Autostart-Eintrag; hake
**Auch das gespeicherte Layout und die Logdatei löschen** an, damit nichts zurückbleibt.

**Nur die exe:** Rechtsklick → **Mit Windows starten** ausschalten → **Beenden**. Dann die exe und den
Ordner `%APPDATA%\DisplayWarden` löschen. Übrig bleibt nur der oben genannte Einstellungsschlüssel, den du
mit dem Registrierungs-Editor löschen kannst.

## Projektstatistik

Wie groß Display Warden geworden ist, steht in der [englischen README](../../README.md#project-statistics)
(die Zahlen werden dort automatisch aktuell gehalten).

## Selbst bauen

Siehe [CONTRIBUTING.md](CONTRIBUTING.md#bauen). Kurz: `sh build.sh` mit MinGW-w64.
