<!-- translation: ACCESSIBILITY.md 05662709cde6a27b -->
# Toegankelijkheid

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · **Nederlands**
<!-- /languages -->

> [!NOTE]
> Deze vertaling is met behulp van AI gemaakt. Het [Engelse origineel](../../ACCESSIBILITY.md) is leidend.

Display Warden moet door zo veel mogelijk mensen te gebruiken zijn. Deze pagina beschrijft wat het nu
ondersteunt, wat de bekende beperkingen zijn en hoe je een barrière meldt.

## Wat het doet

- **Het eigen menu en de eigen meldingen van Windows:** het menu in het systeemvak en de berichten zijn
  standaardonderdelen van Windows, dus schermlezers zoals Verteller of NVDA lezen ze voor, en ze volgen de
  tekstgrootte en de contrastthema's van Windows. (Het menu blijft in de donkere modus licht, zoals veel
  klassieke Windows-menu's.)
- **Toetsenbord:** elk menu-item heeft een onderstreepte letter. Om het pictogram zonder muis te bereiken, druk je op
  **Win + B**, kies je het pictogram met de pijltjestoetsen (open de verborgen pictogrammen zo nodig met **Enter**) en
  druk je op **Enter**, **Shift + F10** of de menutoets.
- **Tekst, niet alleen symbolen:** het menu zegt in woorden wat is opgeslagen ("Opgeslagen: Monitor = TV
  (gespiegeld)"), en een vinkje naast een item wordt ook voorgelezen als "ingeschakeld".
- **Geen tijdsdruk:** niets vraagt om een snelle reactie. Berichten verdwijnen vanzelf, maar wat
  Display Warden heeft gedaan, wordt ook in het logbestand geschreven.
- **Minder verrassingen:** met **Meldingen weergeven** uit werkt Display Warden stil en laat het alleen van zich
  horen als er iets misgaat.
- **Opdrachtregel:** `--save` en `--restore` kunnen op een snelkoppeling, een sneltoets of een macrotoets worden gezet,
  zodat het pictogram in het systeemvak helemaal niet nodig is.
- **Talen:** het programma volgt de weergavetaal van Windows; `--lang` kiest een andere.

## Bekende beperkingen

- Het pictogram in het systeemvak zelf is klein en toont alleen een plaatje; houd de muis erboven voor de naam en de status.
- Bij het herstellen van een indeling worden de schermen even zwart, zoals bij elke wijziging in de
  beeldscherminstellingen. Dat is niet te vermijden; zet **Automatisch herstellen** uit als het je stoort en gebruik
  **Indeling nu herstellen** wanneer het je uitkomt.

## Een barrière melden

Als iets voor jou moeilijk of onmogelijk te gebruiken is, open dan een
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) en beschrijf wat je hebt geprobeerd en
welke hulptechnologie je gebruikt. Meldingen over toegankelijkheid worden behandeld als fouten.
