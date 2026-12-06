<!-- translation: ACCESSIBILITY.md aa57179b2ffeab7f -->
# Toegankelijkheid

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · **Nederlands**
<!-- /languages -->

> [!NOTE]
> Deze vertaling is met behulp van AI gemaakt. Het [Engelse origineel](../../ACCESSIBILITY.md) is leidend.

Display Warden moet door zo veel mogelijk mensen te gebruiken zijn. Deze pagina beschrijft wat het nu
ondersteunt, wat de bekende beperkingen zijn en hoe je een barrière meldt.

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
- **Installeren zonder venster:** `DisplayWarden-setup.exe --quiet` installeert met de standaardinstellingen,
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

Als iets voor jou moeilijk of onmogelijk te gebruiken is, open dan een
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) en beschrijf wat je hebt geprobeerd en
welke hulptechnologie je gebruikt. Meldingen over toegankelijkheid worden behandeld als fouten.
