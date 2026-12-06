<!-- translation: CONTRIBUTING.md 6dc0f0f6e7b44021 -->
# Meewerken

<!-- languages -->
[English](../../CONTRIBUTING.md) · [简体中文](../zh-Hans/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [বাংলা](../bn/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [اردو](../ur/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · **Nederlands**
<!-- /languages -->

> [!NOTE]
> Deze vertaling is met behulp van AI gemaakt. Het [Engelse origineel](../../CONTRIBUTING.md) is leidend.

Fijn dat je wilt helpen! Display Warden is een klein hobbyproject, dus elke foutmelding,
vertaalcorrectie en elk idee is welkom.

Houd je in issues, discussies en pull requests aan de [Gedragscode](CODE_OF_CONDUCT.md).

## Fouten melden

Open een [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) met het formulier
**Bug report** en vermeld:

- de versie van Display Warden (naast de titel in het venster, of houd de muis boven het pictogram in het systeemvak),
- of je het met de setup hebt geïnstalleerd of `DisplayWarden-<version>-portable.exe` los gebruikt,
- je Windows-versie en grafische kaart,
- je schermen en hoe ze zijn aangesloten (bijvoorbeeld "4K-monitor via DisplayPort, tv via een AV-receiver over HDMI"),
- wat je deed, wat er gebeurde en wat je verwachtte; een screenshot helpt als iets er verkeerd uitziet,
- de regels uit het logbestand (**Logbestand openen** in het venster, of rechtsklik op het pictogram → **Logbestand openen**).

Iets wat moeilijk of onmogelijk te gebruiken is, bijvoorbeeld met het toetsenbord of een schermlezer, hoort
in het formulier **Accessibility barrier** (barrière melden); zie [ACCESSIBILITY.md](ACCESSIBILITY.md). Alle
formulieren mogen in je eigen taal worden ingevuld.

> [!NOTE]
> Het log bevat de namen van je schermen en de apparaatpaden van je grafische kaart, niets
> persoonlijks. Kijk er toch even naar voordat je het plaatst.

Beveiligingsproblemen gaan via de privéroute in [SECURITY.md](SECURITY.md), niet via een openbaar issue.

## Vertalingen

Het programma spreekt de taal van Windows, met Engels als terugval. Alle teksten staan in
[`src/strings.c`](../../src/strings.c), één blok per taal, met Engels eerst als voorbeeld:

- Behoud elke tekst. Een ontbrekende valt terug op Engels, en de controle hieronder mislukt.
- Behoud de plaatsaanduidingen (`%s`) precies zoals ze zijn, in dezelfde volgorde.
- Behoud de `&` die de menuletter markeert, en kies een letter die binnen het menu uniek is.
- Schrijf letters buiten ASCII als `\x`-escapes (`\x00e4` voor ä), zodat het bestand gewoon ASCII
  blijft. Een letter of cijfer direct na een escape moet een nieuw stringstuk beginnen: `L"\x00e4" L"hle"`.
- Gebruik de woorden die Windows zelf in zijn beeldscherminstellingen in jouw taal gebruikt.

### De documentatie

De README, dit bestand, [SECURITY.md](SECURITY.md), [ACCESSIBILITY.md](ACCESSIBILITY.md),
[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) en de wikipagina's in [`wiki/`](../../wiki) zijn vertaald. De
vertalingen zijn met behulp van AI gemaakt, en Engels blijft de hoofdversie. De vertalingen van de
documenten staan in [`translations/`](..), één map per taal, met dezelfde bestandsnamen als in het Engels.
De wikipagina's van een taal staan in `wiki/<code>/` en eindigen op de code ervan, bijvoorbeeld `FAQ-de.md`.

- Corrigeer een vertaling met een pull request die alleen dat bestand wijzigt.
- Laat de eerste regel (`<!-- translation: ... -->`), de taalbalk en de links zoals ze zijn.
- De eerste regel bevat een controlesom van de Engelse tekst waaruit de vertaling is gemaakt. Verandert de
  Engelse tekst, dan mislukt de controle hieronder totdat elke vertaling is bijgewerkt, zodat ze niet
  kunnen achterblijven. Als je een Engels document wijzigt, zeg dat dan in je pull request; je hoeft het
  niet zelf te vertalen.
- Issues, discussies en pull requests mogen in je eigen taal geschreven zijn.

## Code

Het hele programma is gewone C met de Windows-API, zonder frameworks en zonder andere bibliotheken. De vensters worden getekend met GDI+, dat bij Windows hoort:

| Bestand | Wat erin staat |
|---|---|
| [`src/topology.c`](../../src/topology.c) | De indeling als gegevens: vergelijken, beschrijven, nagaan welke schermen er zijn, opslaan in een bestand en weer inlezen, en de schermen als kleine kaart voor het venster. Geen Windows-aanroepen, dus overal te testen. |
| [`src/display.c`](../../src/display.c) | Het gesprek met Windows: `QueryDisplayConfig`, `SetDisplayConfig`, `DisplayConfigGetDeviceInfo`. |
| [`src/main.c`](../../src/main.c) | Het pictogram in het systeemvak, het menu, de gebeurtenissen (`WM_DISPLAYCHANGE`, monitor erbij en eraf, ontwaken, ontgrendelen), het log, de instellingen. |
| [`src/window.c`](../../src/window.c) | Het venster van Display Warden: toont wat `main.c` het geeft en vertelt `main.c` waarop is geklikt. |
| [`src/setup.c`](../../src/setup.c) | De setup en het verwijderprogramma (`DisplayWarden-setup.exe`, dat `DisplayWarden.exe` in zich draagt, zie [`res/setup.rc`](../../res/setup.rc)). |
| [`src/ui.c`](../../src/ui.c) | Het uiterlijk dat beide vensters delen: kleuren, lettertypen, de getekende knoppen en schakelaars bovenop echte Windows-besturingselementen, schaling, van rechts naar links. |
| [`src/strings.c`](../../src/strings.c) | Alle teksten van het programma en de setup, per taal. |
| [`tests/test_topology.c`](../../tests/test_topology.c) | Tests voor `topology.c` met verzonnen indelingen. |
| [`tests/preview.c`](../../tests/preview.c) | Tekent beide vensters in al hun toestanden als plaatjes (`build/preview.exe <map> [schaal]`), zonder iets te installeren. |

Regels die ertoe doen:

- **Pure logica hoort in `topology.c`**, zodat ze zonder echte schermen getest kan worden.
- **Geen netwerktoegang, geen nieuwe programma's, geen beheerdersrechten.** Al het andere vraagt een heel
  goede reden en een aanpassing van het onderdeel Privacy in de README en van SECURITY.md.
- **Stuur Windows nooit een indeling die niet bij de hardware past.** Doe bij twijfel niets en schrijf in het log
  waarom.
- Codecommentaar, logregels, commitberichten en documentatie zijn in het **Engels**. Bronbestanden zijn gewone ASCII.

### Bouwen

Met [MinGW-w64](https://www.mingw-w64.org/), op Linux (`sudo apt install gcc-mingw-w64-x86-64`) of op
Windows in een [MSYS2](https://www.msys2.org/)-MinGW64-shell (`pacman -S mingw-w64-x86_64-gcc`) of met
[WinLibs](https://winlibs.com/) (de map `bin` ervan in `PATH`, bijvoorbeeld in Git Bash):

```sh
sh build.sh
```

Dit bouwt `build/DisplayWarden.exe`, daarna `build/DisplayWarden-setup.exe` met dat programma erin,
`build/test_topology.exe` en `build/preview.exe`. Waarschuwingen tellen als fouten. De releases worden op
dezelfde manier door GitHub Actions gebouwd.

### Testen

Alle controles, in de map van de repository:

```sh
python3 .github/check.py      # repository, versies, teksten, vertalingen
sh tests/run.sh               # logicatests met AddressSanitizer (Linux of macOS)
build/test_topology.exe       # dezelfde tests op Windows, na build.sh
build/preview.exe pictures    # beide vensters in alle toestanden als PNG-bestanden, om een ontwerpwijziging te bekijken
build/preview.exe --live      # de echte vensters, getekend door Windows, moeten eruitzien als die plaatjes
```

`check.py` eindigt met "All good" of noemt wat is mislukt. `python3 .github/check.py --fix-bars`
schrijft de taalbalken opnieuw als er een taal bij is gekomen. GitHub voert ze allemaal uit bij elke push
en pull request (zie [`.github/workflows/check.yml`](../../.github/workflows/check.yml)), de Windows-tests
op een echte Windows-machine. Daar installeert GitHub ook de setup op de achtergrond, controleert elk
bestand, elke registerwaarde en elke snelkoppeling, verwijdert hem weer, vergelijkt de echte vensters met de
plaatjes en bewaart alle plaatjes een week (artefact `pictures`).

Wat de automatische tests niet kunnen, is echte schermen uit- en aanzetten. Zeg daarom bij een wijziging in
`display.c` of `main.c` in de pull request met welke schermen je het hebt uitgeprobeerd. Doe bij een
wijziging aan het venster of de setup alsjeblieft de controles in [ACCESSIBILITY.md](ACCESSIBILITY.md).

### Versies

Elke commit op `main` is een nieuwe versie, en elke versie krijgt dit allemaal automatisch van GitHub
Actions ([`release.yml`](../../.github/workflows/release.yml)):

- **Release:** de controles draaien, de programma's worden gebouwd, de tag `vX.Y.Z` en de release worden aangemaakt
  met het onderdeel van die versie uit `CHANGELOG.md` als notities, met
  `DisplayWarden-X.Y.Z-setup.exe`, `DisplayWarden-X.Y.Z-portable.exe` en hun SHA256-controlesommen.
  Een ontbrekend changelog-onderdeel laat de release mislukken.
- **Package:** versie X.Y.Z van het npm-pakket `@rheinwolf/display-warden` op GitHub Packages, met de
  broncode van die tag en de exe en de setup van de bijbehorende release. Ontbrekende versies worden aangevuld, er wordt
  nooit iets verwijderd.
- **Deployment:** de release-run is een deployment naar de omgeving `release`, gekoppeld aan de
  releasepagina, zodat de lijst *Deployments* van de repository elke versie toont.
- **Projectitem:** de pull request komt in het GitHub-project *Display Warden* via de ingebouwde
  werkstroom *Auto-add to project* van het project.

Dependabot houdt de GitHub Actions up-to-date.

Elke release wijzigt de versie op al deze plekken, en `check.py` zorgt ervoor dat ze overeenkomen:

- `src/version.h` (vier regels)
- de regel `**Version x.y.z**` in `README.md` en in `translations/*/README.md`
- de ondersteunde versie in de tabel van `SECURITY.md` en de vertalingen ervan
- een nieuw item bovenaan `CHANGELOG.md`

Omdat elke samengevoegde pull request een release is, mislukt de controle van een pull request zolang de
versie niet hoger is dan die op `main`. Als je niet zeker weet welk nummer je moet nemen, laat het dan staan:
de maintainer stelt het in vóór het samenvoegen.

## Pull requests

Houd ze klein en gericht op één ding, beschrijf wat er is veranderd en waarom, en vul de checklist in de
sjabloon in.

Elke wijziging, ook die van de maintainer, komt via een pull request als precies één commit in `main`, en
elke samengevoegde pull request wordt een release met een eigen versienummer.

Door bij te dragen ga je ermee akkoord dat je werk wordt gepubliceerd onder de [MIT-licentie](../../LICENSE) van
het project, en houd je je aan de [Gedragscode](CODE_OF_CONDUCT.md).
