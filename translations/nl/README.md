<!-- translation: README.md f2afd3d2c1f3562e -->
<img src="../../res/app.ico" width="64" alt="Display Warden-pictogram">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · [Italiano](../it/README.md) · [Polski](../pl/README.md) · **Nederlands**
<!-- /languages -->

> [!NOTE]
> Deze vertaling is met behulp van AI gemaakt. Het [Engelse origineel](../../README.md) is leidend.

**Version 0.2.2** · MIT-licentie · [Changelog](../../CHANGELOG.md) · [Beveiliging](SECURITY.md) · [Meewerken](CONTRIBUTING.md) · [Toegankelijkheid](ACCESSIBILITY.md) · [Wiki](../../wiki/nl/Home-nl.md)

Een klein programma voor het systeemvak van Windows dat de indeling van je beeldschermen onthoudt,
spiegeling inbegrepen, en die terugzet zodra een monitor of tv die was uitgezet weer aangaat.

<img src="../../docs/window.png" width="480" alt="Het venster van Display Warden: de opgeslagen indeling als kleine kaart van de schermen, de status, drie schakelaars en de knoppen Opnieuw opslaan en Nu herstellen">

> [!NOTE]
> **Vroege versie.** De logica wordt gedekt door automatische tests, maar tot nu toe is het pas op een paar
> echte opstellingen uitgeprobeerd. Als er op de jouwe iets niet werkt, [open dan een issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)
> met de regels uit het logbestand.

## Het probleem

Je hebt een monitor die naar een tv wordt gespiegeld, en misschien een tweede monitor ernaast. Je zet de
monitor uit om op de tv te gamen, of de tv om aan je bureau te werken. Op het moment dat een scherm uitgaat,
haalt het zijn *hot-plug*-signaal weg, denkt Windows dat het is losgekoppeld en rangschikt het bureaublad
opnieuw: spiegeling uit, ander hoofdscherm, vensters verplaatst. Zet je het scherm weer aan, dan blijft de
indeling kapot.

Geen enkel programma kan Windows ervan weerhouden te reageren, want het scherm zelf zegt "Ik ben weg".
Display Warden ruimt achteraf op: zodra elk scherm van de opgeslagen indeling weer terug is, zet het de
opgeslagen indeling opnieuw in. Wil je dat Windows het helemaal niet merkt, zie dan
[Helemaal zonder software](#helemaal-zonder-software).

## Zo gebruik je het

1. Download `DisplayWarden-<version>-setup.exe` uit de [nieuwste release](https://github.com/Rheinwolf/display-warden/releases/latest).
   Windows SmartScreen waarschuwt misschien, omdat het programma niet is ondertekend: kies
   **Meer informatie → Toch uitvoeren**. In de release staan de SHA256-controlesommen, zodat je kunt
   nagaan of je download degene is die uit deze repository is gebouwd (zie [SECURITY.md](SECURITY.md)).
2. De setup laat zien waar hij installeert (alleen voor je eigen Windows-account: geen beheerdersrechten,
   geen .NET, geen internet) en drie schakelaars: **Starten met Windows**, **Item in het Startmenu** en
   **Snelkoppeling op het bureaublad**. Klik op **Installeren** en daarna op **Display Warden starten**.
3. Het venster van Display Warden gaat open, en rechtsonder in het systeemvak verschijnt een pictogram met
   twee schermen (misschien achter **^**).
4. Zet alle schermen aan en stel ze in de Windows-beeldscherminstellingen in zoals je ze wilt hebben.
5. Klik in het venster op **Indeling opslaan**.

<img src="../../docs/setup.png" width="480" alt="De setup: de installatiemap, de schakelaars Starten met Windows, Item in het Startmenu en Snelkoppeling op het bureaublad, en de knop Installeren">

Je kunt de setup ook overslaan: `DisplayWarden-<version>-portable.exe` uit dezelfde release is het programma op zichzelf. Zet
het in een map die blijft, bijvoorbeeld `C:\Tools`, en start het; **Starten met Windows** is dan een
schakelaar in het venster.

Vanaf dan geldt:

- Een scherm gaat uit: Display Warden wacht en verandert niets zolang een scherm van de opgeslagen indeling ontbreekt.
- Het scherm gaat weer aan: ongeveer 3 seconden later is de opgeslagen indeling weer ingesteld. Even flikkeren is normaal.
- Je verandert de indeling zelf terwijl alle schermen aan zijn (een scherm draaien, een andere resolutie, Win+P):
  ook dat wordt teruggezet, en een melding zegt dat. Klik erop om je wijziging met één klik te behouden, of om
  Display Warden te pauzeren terwijl je meer verandert.
- Je hebt de indeling veranderd terwijl Display Warden niet draaide: bij de volgende start wordt de opgeslagen
  indeling teruggezet, en de melding biedt je net zo aan om de jouwe te houden.
- Een game in exclusief volledig scherm verandert de resolutie: Display Warden laat dat met rust tot de game is afgelopen.

## Het venster

Een klik op het pictogram of op een van zijn meldingen opent het venster; Display Warden een tweede keer
starten doet hetzelfde. Het toont:

- **De opgeslagen indeling** als kleine kaart van de schermen, met wanneer ze is opgeslagen en
  **Opnieuw opslaan**.
- **De status:** alles zoals opgeslagen, wachten op een scherm, iets wijkt af, gepauzeerd of een fout.
  Berichten als "Beeldschermindeling hersteld" verschijnen hier zolang het venster openstaat.
- **Drie schakelaars:** automatisch herstellen, meldingen weergeven, starten met Windows.
- **Logbestand openen**, **Nu herstellen**, een taalmenu (wordt onthouden voor de volgende keer) en een link
  naar deze pagina.
- Nadat een wijziging van jou ongedaan is gemaakt: **Wijziging behouden** stelt die opnieuw in en slaat haar op;
  **Pauzeren** stopt het opletten terwijl je meer verandert, daarna slaat **Nieuwe indeling opslaan** alles op
  en begint het opletten opnieuw, of zet **Annuleren** de opgeslagen indeling terug.

Het venster sluiten (**×**, Esc of Alt+F4) verbergt het alleen: Display Warden blijft opletten in het
systeemvak. Afsluiten doe je met rechtsklik op het pictogram → **Afsluiten**.

## Het menu

Klik met de rechtermuisknop op het pictogram (of selecteer het met het toetsenbord en druk op Shift+F10 of de menutoets).

| Item | Wat het doet |
|---|---|
| **Display Warden openen** | Opent het venster. Een klik op het pictogram doet hetzelfde. |
| **Huidige indeling opslaan** | Onthoudt de indeling zoals die nu is en vervangt de oude. |
| **Indeling nu herstellen** | Zet de opgeslagen indeling meteen terug. Dubbelklikken op het pictogram doet hetzelfde. |
| **Automatisch herstellen** | Uit = gepauzeerd. Handig als je een tijdje een andere indeling wilt. |
| **Meldingen weergeven** | De kleine meldingen "Beeldschermindeling hersteld" aan of uit. Fouten worden altijd getoond. |
| **Starten met Windows** | Start Display Warden als je je aanmeldt (alleen voor jouw gebruiker). |
| **Logbestand openen** | Wat Display Warden zag en deed, met tijd. Voeg het graag toe aan foutmeldingen. |
| **Gegevensmap openen** | `%APPDATA%\DisplayWarden`, met de opgeslagen indeling en het log. |

Zolang automatisch herstellen aan staat en alle schermen er zijn, wordt **elke** wijziging van de
indeling ongedaan gemaakt, ook je eigen: Display Warden kan niet weten wie ze heeft gemaakt. Het meldt het
wel; klik op de melding en kies **Wijziging behouden**. Of maak de wijziging en kies daarna opnieuw
**Huidige indeling opslaan**.

## Wat het opslaat en herstelt

Welke schermen aan staan, welke welke spiegelen, de positie van elk scherm, resolutie, vernieuwingsfrequentie,
rotatie en het hoofdscherm. HDR, kleurinstellingen, schaling (DPI) en de plek van je vensters laat het
**met rust**.

Schermen worden herkend aan de grafische kaart en de poort waarop ze zijn aangesloten, niet aan hun naam. Een
scherm dat naar een andere poort is verplaatst, telt als een ander scherm: sla de indeling opnieuw op na het
omsteken.

## Opdrachtregel

| Opdracht | Wat het doet |
|---|---|
| `DisplayWarden.exe --save` | Slaat de huidige indeling op en sluit af. |
| `DisplayWarden.exe --restore` | Zet de opgeslagen indeling één keer terug en sluit af (afsluitcode 0 = klaar). |
| `DisplayWarden.exe --lang de` | Start in een andere taal dan die van Windows (of die in het venster is gekozen). |
| `DisplayWarden.exe --autostart` | Start in het systeemvak zonder het venster te openen. **Starten met Windows** gebruikt dit. |
| `DisplayWarden-<version>-setup.exe --quiet` | Installeert zonder venster (afsluitcode 0 = klaar). Voeg zo nodig `--dir <map>`, `--no-startup`, `--no-menu`, `--desktop` of `--lang <code>` toe. |
| `uninstall.exe --uninstall --quiet` | In de installatiemap: verwijdert Display Warden zonder venster. Voeg `--purge` toe om ook de opgeslagen indeling en het log te verwijderen. |

## Helemaal zonder software

Je kunt Windows niet vertellen dat het een scherm dat uitgaat moet negeren, maar het scherm zelf of een
kleine adapter kan het hot-plug-signaal in leven houden:

- **Het menu van het scherm zelf:** veel monitoren hebben een optie als *Deep Sleep*, *Auto standby* of
  *DP/HDMI power saving*. **Uitzetten** daarvan zorgt er vaak voor dat Windows het scherm ook in uitgeschakelde
  toestand blijft zien.
- **Een EDID-emulator** (ook wel *HDMI-dummy* of *hot-plug-blocker* genoemd): een kleine adapter tussen de pc
  en het scherm die de pc altijd meldt "hier is een scherm". Dan rangschikt Windows nooit iets opnieuw.

Display Warden werkt prima samen met beide.

## Vergelijkbare tools

| Tool | Herstelt zelf | Spiegeling |
|---|---|---|
| [MonitorAnchor](https://github.com/guscatalano/MonitorAnchor) | ja | nee |
| [DisplayMagician](https://github.com/terrymacdonald/DisplayMagician) | nee, via snelkoppeling | ja |
| [Monitor Profile Switcher](https://monitorswitcher.sourceforge.io/) | nee, met een klik | niet vermeld |
| [NirSoft MultiMonitorTool](https://www.nirsoft.net/utils/multi_monitor_tool.html) | nee, via opdracht | nee |
| [DisplayFusion](https://www.displayfusion.com/) (betaald) | met triggers | ja |

Display Warden bestaat omdat geen van deze tools beide kon voor de opstelling waarvoor het is geschreven.

## Privacy

Display Warden stuurt nergens iets naartoe en maakt geen netwerkverbindingen, en de setup ook niet. Het leest
de beeldschermindeling van Windows en schrijft twee bestanden naar `%APPDATA%\DisplayWarden`: de opgeslagen
indeling en een log. De instellingen, ook de in het venster gekozen taal, staan in het register onder
`HKEY_CURRENT_USER\Software\DisplayWarden`, het autostart-item onder `...\CurrentVersion\Run`.

De setup zet het programma en `uninstall.exe` in `%LOCALAPPDATA%\Programs\Display Warden` (of de map die je
koos), de gekozen snelkoppelingen in je Startmenu en op je bureaublad, en het item voor
**Instellingen → Apps** onder `HKEY_CURRENT_USER\...\CurrentVersion\Uninstall\DisplayWarden`. Alles hoort
alleen bij je eigen Windows-account.

## Verwijderen

**Geïnstalleerd met de setup:** Instellingen → Apps → Geïnstalleerde apps → Display Warden →
**Verwijderen**. Het verwijderprogramma haalt het programma, de snelkoppelingen en het autostart-item weg;
vink **Ook de opgeslagen indeling en het logbestand verwijderen** aan om niets achter te laten.

**Alleen de exe:** rechtsklik → zet **Starten met Windows** uit → **Afsluiten**. Verwijder daarna de exe en
de map `%APPDATA%\DisplayWarden`. Het enige wat overblijft is de hierboven genoemde instellingensleutel,
die je met de Register-editor kunt verwijderen.

## Projectstatistieken

Hoe groot Display Warden is geworden, staat in de [Engelse README](../../README.md#project-statistics)
(de cijfers worden daar automatisch bijgehouden).

## Zelf bouwen

Zie [CONTRIBUTING.md](CONTRIBUTING.md#bouwen). Kort: `sh build.sh` met MinGW-w64.
