<!-- translation: SECURITY.md cb1d2cc008419ec7 -->
# Beveiligingsbeleid

<!-- languages -->
[English](../../SECURITY.md) · [简体中文](../zh-Hans/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Español](../es/SECURITY.md) · [العربية](../ar/SECURITY.md) · [Français](../fr/SECURITY.md) · [বাংলা](../bn/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [اردو](../ur/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [日本語](../ja/SECURITY.md) · [Italiano](../it/SECURITY.md) · [Polski](../pl/SECURITY.md) · **Nederlands**
<!-- /languages -->

> [!NOTE]
> Deze vertaling is met behulp van AI gemaakt. Het [Engelse origineel](../../SECURITY.md) is leidend.

## Ondersteunde versies

Alleen de nieuwste release krijgt oplossingen.

| Versie | Ondersteund |
|---|---|
| 0.2.x | ja |
| ouder | nee, werk alsjeblieft bij |

## Een probleem melden

Meld beveiligingsproblemen alsjeblieft **privé**, niet in een openbaar issue: gebruik
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) op het tabblad
Security. Je krijgt zo snel mogelijk antwoord; dit is een hobbyproject, dus het kan een paar dagen duren.

## Wat Display Warden op je pc doet

Het is één exe die met je gewone gebruikersrechten draait. Het vraagt nooit om beheerdersrechten, en de setup ook niet.

- Het leest en stelt de beeldschermindeling in met de Windows-functies `QueryDisplayConfig`,
  `SetDisplayConfig` en `DisplayConfigGetDeviceInfo`, dezelfde die de Windows-beeldscherminstellingen gebruiken.
- Het schrijft twee bestanden naar `%APPDATA%\DisplayWarden`: `layout.dat` (de opgeslagen indeling) en
  `log.txt` (maximaal 1 MB, daarna begint het een nieuw log en bewaart het vorige als `log.txt.old`).
- Het bewaart zijn instellingen onder `HKEY_CURRENT_USER\Software\DisplayWarden` en, alleen als je het
  inschakelt, een autostart-item onder `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- Het maakt **geen netwerkverbindingen** en start geen andere programma's, behalve dat
  **Logbestand openen** en **Gegevensmap openen** Windows vragen het bestand of de map met je gebruikelijke
  programma te openen, en de link in het venster opent de pagina van dit project in je browser.

## Wat de setup doet

`DisplayWarden-<version>-setup.exe` draagt het programma in zich en installeert het alleen voor je eigen Windows-account:

- Het kopieert `DisplayWarden.exe` en zichzelf als `uninstall.exe` naar `%LOCALAPPDATA%\Programs\Display Warden`
  of de map die je kiest (een map op een schijf met een letter; netwerkpaden, `..` en vreemde tekens worden
  geweigerd). Een draaiende Display Warden wordt eerst gesloten, en het nieuwe programma wordt naast het
  oude geschreven en neemt dan de naam over, zodat een mislukte update nooit een half programma achterlaat.
- Het schrijft het item voor **Instellingen → Apps** onder
  `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Uninstall\DisplayWarden`, het
  autostart-item als je dat wilt en de snelkoppelingen die je koos. Niets buiten je eigen gebruikersmappen
  en register.
- Het verwijderprogramma verwijdert alleen de bestanden die de setup daar neerzette, en het autostart-item
  alleen als dat naar de installatiemap wijst. Met **Ook de opgeslagen indeling en het logbestand
  verwijderen** verwijdert het ook `%APPDATA%\DisplayWarden` en de instellingen. Omdat een draaiend
  programma zichzelf niet kan verwijderen, verwijdert een verborgen `cmd.exe` twee seconden later
  `uninstall.exe` en de lege map.
- Het maakt geen netwerkverbindingen en downloadt niets.

## Hoe het zichzelf beschermt

- **Geen DLL-planting:** Windows-DLL's worden alleen uit `System32` geladen, nooit uit de map waarin de exe
  is gedownload. De programma's importeren alleen DLL's die Windows altijd uit `System32` haalt (de "known
  DLL's") en de common controls, die het manifest uit de side-by-side-opslag van Windows haalt; elke andere
  DLL wordt later en alleen uit `System32` geladen. GitHub controleert bij elke push de importlijst van
  beide programma's.
- **De opgeslagen indeling wordt vóór gebruik gecontroleerd:** `layout.dat` wordt alleen gelezen als
  grootte, versie en structuurgroottes precies kloppen, elke verwijzing erin naar een geldige plek wijst
  en elke naam een einde heeft. Een kapot of ondergeschoven bestand wordt genegeerd en nooit half gebruikt.
  De tests in `tests/` voeren het met opzet kapotte bestanden.
- **Geen verkeerde indeling voor je hardware:** de indeling wordt alleen naar Windows gestuurd als elke
  grafische kaart erin via het apparaatpad weer wordt gevonden. Anders doet Display Warden niets en schrijft het
  in het log waarom.
- **Geen flikkerlus:** een indeling die niet blijft staan, wordt hooguit 3 keer geprobeerd, daarna wacht
  Display Warden tot de aangesloten schermen veranderen.
- **Veilig opslaan:** een nieuwe indeling wordt naar een nieuw bestand geschreven dat daarna de naam
  overneemt, zodat een crash tijdens het opslaan nooit een half geschreven indeling achterlaat.
- **Geteste installatie:** bij elke push installeert GitHub de setup op de achtergrond op een echte
  Windows-machine, controleert elk bestand, elke registerwaarde en elke snelkoppeling, verwijdert hem en
  controleert dat er niets overblijft.
- **Verharde build:** beide programma's worden gebouwd met ASLR (ook high entropy), DEP, stackbescherming en
  `_FORTIFY_SOURCE`, waarschuwingen tellen als fouten, en de GitHub Actions zijn vastgezet op volledige commits.

## De programma's zijn niet ondertekend

Code signing kost elk jaar geld, dus noch de setup noch de exe is ondertekend en Windows SmartScreen
waarschuwt je misschien. Elke release vermeldt de SHA256-controlesommen van de setup en de portable exe,
gebouwd door GitHub Actions uit de code in deze repository. Om je download te controleren, in PowerShell:

```powershell
Get-FileHash .\DisplayWarden-*-setup.exe -Algorithm SHA256
```

Het resultaat moet gelijk zijn aan de regel voor `DisplayWarden-<version>-setup.exe` in de release (voor de exe
alleen: `DisplayWarden-<version>-portable.exe`).

## Wat er in het log staat

Tijden, de namen van je schermen (zoals de schermen ze zelf melden), de apparaatpaden van je grafische
kaarten en de indeling als getallen. Geen gebruikersnaam, geen mappaden, niets over je bestanden of vensters.
