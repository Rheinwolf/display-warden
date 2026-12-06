<!-- translation: ACCESSIBILITY.md 612d6b4b7deaa52f -->
# Toegankelijkheid

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · **Nederlands**
<!-- /languages -->

> [!NOTE]
> Deze vertaling is met behulp van AI gemaakt. Het [Engelse origineel](../../ACCESSIBILITY.md) is leidend.

Display Warden moet door iedereen te gebruiken zijn, ook met alleen het toetsenbord, met een schermlezer,
bij hoge schaling of in een taal die van rechts naar links wordt geschreven. Deze pagina zegt wat het nu
ondersteunt, waar de beperkingen liggen, hoe je een barrière meldt en wat er dan gebeurt.

## Onze belofte

- Alles wat Display Warden doet, kan met alleen het toetsenbord, en je ziet altijd waar je bent.
- Elke knop, schakelaar en tekst heeft een naam die schermlezers kunnen voorlezen, en elke status wordt in
  woorden gezegd, nooit alleen met kleur.
- Een barrière is een bug. Barrières die je beletten Display Warden te gebruiken, worden opgelost vóór
  nieuwe functies.
- Wie een barrière meldt, hoeft geen diagnose of iets anders persoonlijks uit te leggen.

Als richtlijn gebruiken we WCAG 2.2 Level AA, voor zover dat voor een desktopprogramma geldt. Dat is ons
doel, geen gecontroleerde verklaring van conformiteit.

## Ondersteunde omgevingen

- **Windows 10 en Windows 11**, 64-bits. Display Warden wordt ontwikkeld en getest op Windows 11.
- **Schaling** van 100 % tot 300 % en meer, per beeldscherm.
- **Schermlezers:** Verteller en NVDA zouden moeten werken, omdat alle besturingselementen onder hun
  tekening standaard Windows-besturingselementen zijn. Ze worden nog niet regelmatig getest; JAWS wordt
  niet getest. Meldingen helpen enorm.
- **Talen:** alle 16 talen van het programma; Arabisch en Urdu van rechts naar links.

## Wat het doet

- **Het venster en de setup werken met het toetsenbord:** **Tab** en **Shift + Tab** gaan in een vaste
  volgorde langs elke knop, schakelaar en link, **Spatiebalk** of **Enter** drukt of schakelt, **Alt** plus de
  onderstreepte letter werkt zoals in elk Windows-dialoogvenster, en **Esc** sluit. Een koperkleurig kader
  laat zien waar je bent zodra je het toetsenbord gebruikt.
- **Schermlezers:** de knoppen, schakelaars en teksten van het venster en de setup zijn onder hun tekening
  echte Windows-besturingselementen, dus Verteller of NVDA lezen hun namen voor, of een schakelaar aan of uit
  staat, en de statustekst.
- **Het eigen menu en de eigen meldingen van Windows:** het menu in het systeemvak en de berichten zijn
  standaardonderdelen van Windows, dus schermlezers lezen ze voor, en ze volgen de tekstgrootte en de
  contrastthema's van Windows. (Het menu van het pictogram blijft in de donkere modus licht, zoals veel
  klassieke Windows-menu's.)
- **Het pictogram bereiken:** druk op **Win + B**, kies het pictogram met de pijltjestoetsen (open de
  verborgen pictogrammen zo nodig met **Enter**), dan opent **Enter** het venster, en **Shift + F10** of de
  menutoets het menu. Elk menu-item heeft een onderstreepte letter.
- **Tekst, niet alleen kleur:** de status in het venster heeft altijd een kop in woorden ("Wachten op een
  scherm"), de kleur van het label herhaalt die alleen. Het menu zegt in woorden wat is opgeslagen
  ("Opgeslagen: Monitor = TV (gespiegeld)"), en een vinkje wordt ook voorgelezen als "ingeschakeld".
- **Scherp op elke grootte:** het venster en de setup volgen de schaling van elk beeldscherm (100 % tot
  300 % en meer) en blijven scherp als je ze naar een beeldscherm met een andere schaling sleept.
- **Van rechts naar links:** in het Arabisch en Urdu zijn het venster en de setup gespiegeld, zoals Windows dat doet.
- **Geen beweging als je dat niet wilt:** met **Animatie-effecten** uit in de Windows-instellingen
  (Toegankelijkheid → Visuele effecten) verschijnt het venster zonder te vervagen.
- **Geen tijdsdruk:** niets vraagt om een snelle reactie. Berichten verdwijnen vanzelf, maar wat
  Display Warden heeft gedaan, wordt ook in het logbestand geschreven.
- **Minder verrassingen:** met **Meldingen weergeven** uit werkt Display Warden stil en laat het alleen van zich
  horen als er iets misgaat.
- **Opdrachtregel:** `--save` en `--restore` kunnen op een snelkoppeling, een sneltoets of een macrotoets worden gezet,
  zodat het pictogram in het systeemvak helemaal niet nodig is.
- **Talen:** het programma volgt de weergavetaal van Windows; het taalmenu in het venster of `--lang` kiest
  een andere.
- **Installeren zonder venster:** `DisplayWarden-<version>-setup.exe --quiet` installeert met de standaardinstellingen,
  `uninstall.exe --uninstall --quiet` verwijdert het (zie de README).

## Bekende beperkingen

- Het venster en de setup hebben hun eigen donkere kleuren: ze schakelen **niet** over naar een
  Windows-contrastthema, en hun tekst groeit mee met de schaling van het beeldscherm maar niet met de
  aparte Windows-instelling **Tekstgrootte**. Het menu van het pictogram en de meldingen doen allebei,
  en alles wat het venster kan, kan daar ook, behalve de taal kiezen (daarvoor is er `--lang`).
- Het pictogram in het systeemvak zelf is klein en toont alleen een plaatje; houd de muis erboven voor de naam en de status.
- Bij het herstellen van een indeling worden de schermen even zwart, zoals bij elke wijziging in de
  beeldscherminstellingen. Dat is niet te vermijden; zet **Automatisch herstellen** uit als het je stoort en gebruik
  **Indeling nu herstellen** wanneer het je uitkomt.

## Een barrière melden

Als iets voor jou moeilijk of onmogelijk te gebruiken is, open dan een issue met het formulier
[Accessibility barrier](https://github.com/Rheinwolf/display-warden/issues/new?template=accessibility.yml)
(barrière melden). Je mag in je eigen taal schrijven. Vertel ons als je kunt:

- wat je wilde doen, wat je hebt geprobeerd en wat er gebeurde,
- welk onderdeel: het pictogram in het systeemvak en zijn menu, het venster, de setup of het
  verwijderprogramma,
- je Windows-versie, je schaling en je hulptechnologie met haar versie,
- hoe ernstig het voor je is:
  - **Critical (kritiek):** je kunt Display Warden niet gebruiken voor zijn hoofdtaak (de indeling opslaan
    of herstellen, het installeren of verwijderen).
  - **Serious (ernstig):** het werkt, maar alleen met veel moeite of een omweg.
  - **Moderate (matig):** het is vervelend of werkt op verschillende plekken anders.
  - **Minor (klein):** het heeft weinig effect.

## Wat er dan gebeurt

- Je krijgt binnen een paar dagen antwoord. Display Warden is een hobbyproject, dus het kunnen geen uren
  zijn.
- Kritieke en ernstige barrières worden vóór nieuwe functies opgelost, in de regel in de volgende versie.
  Lukt dat niet, dan krijg je de reden en een omweg (vaak het menu van het pictogram of de opdrachtregel).
- Je wordt misschien gevraagd de oplossing uit te proberen voordat het issue wordt gesloten.
- Je wordt bedankt, niet ondervraagd: meldingen over barrières zijn expertise, geen klachten.

## Voor bijdragers

Voordat een wijziging aan het venster of de setup wordt samengevoegd:

- één ronde met alleen het toetsenbord: elk besturingselement is met **Tab** in een zinnige volgorde te
  bereiken, het focuskader is zichtbaar, **Esc** sluit;
- elk besturingselement heeft een tekst die zegt wat het doet, in alle talen van [`src/strings.c`](../../src/strings.c);
- geen enkele status wordt alleen met kleur getoond;
- de plaatjes zien er goed uit bij 100 % en bij 200 % (`build/preview.exe build\preview 2`), en de echte
  vensters zien eruit als de plaatjes (`build/preview.exe --live`, ook door GitHub uitgevoerd bij elke push).
