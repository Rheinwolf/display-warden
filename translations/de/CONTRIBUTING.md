<!-- translation: CONTRIBUTING.md 6dc0f0f6e7b44021 -->
# Mitmachen

<!-- languages -->
[English](../../CONTRIBUTING.md) · [简体中文](../zh-Hans/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [বাংলা](../bn/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [اردو](../ur/CONTRIBUTING.md) · **Deutsch** · [日本語](../ja/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md)
<!-- /languages -->

> [!NOTE]
> Diese Übersetzung wurde mit Hilfe von KI erstellt. Maßgeblich ist das [englische Original](../../CONTRIBUTING.md).

Danke, dass du helfen willst! Display Warden ist ein kleines Hobbyprojekt, also ist jeder Fehlerbericht,
jede Übersetzungskorrektur und jede Idee willkommen.

Bitte halte dich in Issues, Diskussionen und Pull Requests an den [Verhaltenskodex](CODE_OF_CONDUCT.md).

## Fehler melden

Öffne ein [Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) mit dem Formular
**Bug report** und gib an:

- die Version von Display Warden (neben dem Titel im Fenster, oder Maus über das Symbol im Infobereich halten),
- ob du es mit dem Setup installiert hast oder `DisplayWarden-<version>-portable.exe` allein benutzt,
- deine Windows-Version und Grafikkarte,
- deine Bildschirme und wie sie angeschlossen sind (zum Beispiel „4K-Monitor über DisplayPort, Fernseher über einen AV-Receiver per HDMI“),
- was du getan hast, was passiert ist und was du erwartet hast; ein Screenshot hilft, wenn etwas falsch aussieht,
- die Zeilen aus der Logdatei (**Logdatei öffnen** im Fenster, oder Rechtsklick aufs Symbol → **Logdatei öffnen**).

Was schwer oder gar nicht zu benutzen ist, zum Beispiel mit der Tastatur oder einem Bildschirmleser, gehört
in das Formular **Accessibility barrier** (Barriere melden); siehe [ACCESSIBILITY.md](ACCESSIBILITY.md). Alle
Formulare dürfen in deiner eigenen Sprache ausgefüllt werden.

> [!NOTE]
> Das Log enthält die Namen deiner Bildschirme und die Gerätepfade deiner Grafikkarte, nichts
> Persönliches. Schau trotzdem kurz drüber, bevor du es postest.

Sicherheitsprobleme gehen über den privaten Weg in [SECURITY.md](SECURITY.md), nicht über ein öffentliches Issue.

## Übersetzungen

Das Programm spricht die Sprache von Windows, mit Englisch als Rückfall. Alle seine Texte stehen in
[`src/strings.c`](../../src/strings.c), ein Block pro Sprache, mit Englisch zuerst als Vorlage:

- Behalte jeden Text. Ein fehlender fällt auf Englisch zurück, und die Prüfung unten schlägt fehl.
- Behalte die Platzhalter (`%s`) genau so, in derselben Reihenfolge.
- Behalte das `&`, das den Menübuchstaben markiert, und wähle einen Buchstaben, der im Menü nur einmal vorkommt.
- Schreib Buchstaben außerhalb von ASCII als `\x`-Escapes (`\x00e4` für ä), damit die Datei reines ASCII
  bleibt. Ein Buchstabe oder eine Ziffer direkt nach einem Escape muss ein neues Stringstück beginnen:
  `L"\x00e4" L"hle"`.
- Nimm die Wörter, die Windows selbst in seinen Anzeigeeinstellungen in deiner Sprache benutzt.

### Die Dokumentation

Die README, diese Datei, [SECURITY.md](SECURITY.md), [ACCESSIBILITY.md](ACCESSIBILITY.md),
[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) und die Wiki-Seiten in [`wiki/`](../../wiki) sind übersetzt. Die
Übersetzungen entstanden mit Hilfe von KI, und Englisch bleibt die Hauptversion. Die Übersetzungen der
Dokumente liegen in [`translations/`](..), ein Ordner pro Sprache, mit denselben Dateinamen wie auf
Englisch. Die Wiki-Seiten einer Sprache liegen in `wiki/<code>/` und enden auf ihren Code, zum Beispiel
`FAQ-de.md`.

- Korrigiere eine Übersetzung mit einem Pull Request, der nur diese Datei ändert.
- Lass die erste Zeile (`<!-- translation: ... -->`), die Sprachleiste und die Links, wie sie sind.
- Die erste Zeile enthält eine Prüfsumme des englischen Texts, aus dem die Übersetzung gemacht wurde.
  Ändert sich der englische Text, schlägt die Prüfung unten fehl, bis jede Übersetzung nachgezogen ist,
  so können sie nicht zurückbleiben. Wenn du ein englisches Dokument änderst, sag es in deinem Pull
  Request; übersetzen musst du es nicht selbst.
- Issues, Diskussionen und Pull Requests dürfen in deiner eigenen Sprache geschrieben sein.

## Code

Das ganze Programm ist reines C mit der Windows-API, ohne Frameworks und ohne weitere Bibliotheken. Die Fenster werden mit GDI+ gezeichnet, das zu Windows gehört:

| Datei | Was drinsteht |
|---|---|
| [`src/topology.c`](../../src/topology.c) | Die Anordnung als Daten: vergleichen, beschreiben, prüfen, welche Bildschirme da sind, in eine Datei speichern und zurücklesen, und die Bildschirme als kleine Karte für das Fenster. Keine Windows-Aufrufe, darum überall testbar. |
| [`src/display.c`](../../src/display.c) | Das Gespräch mit Windows: `QueryDisplayConfig`, `SetDisplayConfig`, `DisplayConfigGetDeviceInfo`. |
| [`src/main.c`](../../src/main.c) | Das Symbol, das Menü, die Ereignisse (`WM_DISPLAYCHANGE`, Monitor an und ab, Aufwachen, Entsperren), das Log, die Einstellungen. |
| [`src/window.c`](../../src/window.c) | Das Display-Warden-Fenster: zeigt, was `main.c` ihm gibt, und sagt `main.c`, was angeklickt wurde. |
| [`src/setup.c`](../../src/setup.c) | Das Setup und das Deinstallationsprogramm (`DisplayWarden-setup.exe`, das `DisplayWarden.exe` in sich trägt, siehe [`res/setup.rc`](../../res/setup.rc)). |
| [`src/ui.c`](../../src/ui.c) | Das Aussehen, das beide Fenster teilen: Farben, Schriften, die gezeichneten Knöpfe und Schalter über echten Windows-Elementen, Skalierung, Rechts-nach-links. |
| [`src/strings.c`](../../src/strings.c) | Alle Texte des Programms und des Setups, pro Sprache. |
| [`tests/test_topology.c`](../../tests/test_topology.c) | Tests für `topology.c` mit ausgedachten Anordnungen. |
| [`tests/preview.c`](../../tests/preview.c) | Zeichnet beide Fenster in allen Zuständen als Bilder (`build/preview.exe <Ordner> [Skalierung]`), ohne etwas zu installieren. |

Regeln, auf die es ankommt:

- **Reine Logik gehört in `topology.c`**, damit sie ohne echte Bildschirme getestet werden kann.
- **Kein Netzwerkzugriff, keine neuen Programme, keine Adminrechte.** Alles andere braucht einen sehr
  guten Grund und eine Aktualisierung des Datenschutz-Abschnitts der README und von SECURITY.md.
- **Schick Windows nie eine Anordnung, die nicht zur Hardware passt.** Im Zweifel nichts tun und ins Log
  schreiben, warum.
- Code-Kommentare, Log-Zeilen, Commit-Nachrichten und Doku sind auf **Englisch**. Quelldateien sind reines ASCII.

### Bauen

Mit [MinGW-w64](https://www.mingw-w64.org/), unter Linux (`sudo apt install gcc-mingw-w64-x86-64`) oder
unter Windows in einer [MSYS2](https://www.msys2.org/)-MinGW64-Shell (`pacman -S mingw-w64-x86_64-gcc`) oder mit
[WinLibs](https://winlibs.com/) (sein `bin`-Ordner im `PATH`, zum Beispiel in Git Bash):

```sh
sh build.sh
```

Das baut `build/DisplayWarden.exe`, dann `build/DisplayWarden-setup.exe` mit diesem Programm darin,
`build/test_topology.exe` und `build/preview.exe`. Warnungen zählen als Fehler. Die Releases werden
genauso von GitHub Actions gebaut.

### Testen

Alle Prüfungen, im Ordner des Repositorys:

```sh
python3 .github/check.py      # Repository, Versionen, Texte, Übersetzungen
sh tests/run.sh               # Logiktests mit AddressSanitizer (Linux oder macOS)
build/test_topology.exe       # dieselben Tests unter Windows, nach build.sh
build/preview.exe pictures    # beide Fenster in allen Zuständen als PNG-Dateien, um eine Designänderung anzusehen
build/preview.exe --live      # die echten Fenster, von Windows gezeichnet, müssen wie diese Bilder aussehen
```

`check.py` endet mit „All good“ oder nennt, was fehlgeschlagen ist. `python3 .github/check.py --fix-bars`
schreibt die Sprachleisten neu, wenn eine Sprache dazukam. GitHub führt alle bei jedem Push und Pull
Request aus (siehe [`.github/workflows/check.yml`](../../.github/workflows/check.yml)), die Windows-Tests
auf einem echten Windows-Rechner. Dort installiert GitHub auch das Setup still, prüft jede Datei, jeden
Registry-Wert und jede Verknüpfung, deinstalliert es wieder, vergleicht die echten Fenster mit den Bildern
und hebt alle Bilder eine Woche lang auf (Artefakt `pictures`).

Was die automatischen Tests nicht können, ist echte Bildschirme aus- und einschalten. Sag darum bei einer
Änderung in `display.c` oder `main.c` im Pull Request, mit welchen Bildschirmen du es ausprobiert hast. Bei
einer Änderung am Fenster oder am Setup mach bitte die Prüfungen in [ACCESSIBILITY.md](ACCESSIBILITY.md).

### Versionen

Jeder Commit auf `main` ist eine neue Version, und jede Version bekommt all das automatisch von GitHub
Actions ([`release.yml`](../../.github/workflows/release.yml)):

- **Release:** die Prüfungen laufen, die Programme werden gebaut, der Tag `vX.Y.Z` und das Release werden mit
  dem Abschnitt dieser Version aus `CHANGELOG.md` als Notizen angelegt, mit
  `DisplayWarden-X.Y.Z-setup.exe`, `DisplayWarden-X.Y.Z-portable.exe` und deren SHA256-Prüfsummen.
  Ein fehlender Changelog-Abschnitt lässt das Release scheitern.
- **Package:** Version X.Y.Z des npm-Pakets `@rheinwolf/display-warden` auf GitHub Packages, mit dem
  Quelltext dieses Tags sowie der exe und dem Setup seines Release. Fehlende Versionen werden ergänzt, entfernt wird nie
  etwas.
- **Deployment:** der Release-Lauf ist ein Deployment in die Umgebung `release`, verlinkt mit der
  Release-Seite, sodass die Liste *Deployments* des Repositorys jede Version zeigt.
- **Projekteintrag:** der Pull Request landet über den eingebauten Ablauf *Auto-add to project* im
  GitHub-Projekt *Display Warden*.

Dependabot hält die GitHub Actions aktuell.

Jedes Release ändert die Version an all diesen Stellen, und `check.py` sorgt dafür, dass sie übereinstimmen:

- `src/version.h` (vier Zeilen)
- die Zeile `**Version x.y.z**` in `README.md` und in `translations/*/README.md`
- die unterstützte Version in der Tabelle von `SECURITY.md` und ihren Übersetzungen
- ein neuer Eintrag oben in `CHANGELOG.md`

Weil jeder gemergte Pull Request ein Release ist, schlägt die Prüfung eines Pull Requests fehl, solange
seine Version nicht höher ist als die auf `main`. Wenn du nicht sicher bist, welche Nummer passt, lass
sie: der Maintainer setzt sie vor dem Merge.

## Pull Requests

Halte sie klein und auf eine Sache beschränkt, beschreib, was sich geändert hat und warum, und füll die
Checkliste in der Vorlage aus.

Jede Änderung, auch die des Maintainers, kommt per Pull Request als genau ein Commit auf `main`, und jeder
gemergte Pull Request wird ein Release mit eigener Versionsnummer.

Mit deinem Beitrag stimmst du zu, dass deine Arbeit unter der [MIT-Lizenz](../../LICENSE) des Projekts
veröffentlicht wird, und du hältst dich an den [Verhaltenskodex](CODE_OF_CONDUCT.md).
