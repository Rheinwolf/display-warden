<!-- translation: SECURITY.md 81516e1f855e91f8 -->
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
| 0.0.x | ja |
| ouder | nee, werk alsjeblieft bij |

## Een probleem melden

Meld beveiligingsproblemen alsjeblieft **privé**, niet in een openbaar issue: gebruik
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) op het tabblad
Security. Je krijgt zo snel mogelijk antwoord; dit is een hobbyproject, dus het kan een paar dagen duren.

## Wat Display Warden op je pc doet

Het is één exe die met je gewone gebruikersrechten draait. Het vraagt nooit om beheerdersrechten.

- Het leest en stelt de beeldschermindeling in met de Windows-functies `QueryDisplayConfig`,
  `SetDisplayConfig` en `DisplayConfigGetDeviceInfo`, dezelfde die de Windows-beeldscherminstellingen gebruiken.
- Het schrijft twee bestanden naar `%APPDATA%\DisplayWarden`: `layout.dat` (de opgeslagen indeling) en
  `log.txt` (maximaal 1 MB, daarna begint het een nieuw log en bewaart het vorige als `log.txt.old`).
- Het bewaart zijn instellingen onder `HKEY_CURRENT_USER\Software\DisplayWarden` en, alleen als je het
  inschakelt, een autostart-item onder `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- Het maakt **geen netwerkverbindingen** en start geen andere programma's, behalve dat
  **Logbestand openen** en **Gegevensmap openen** Windows vragen het bestand of de map met je gebruikelijke
  programma te openen.

## Hoe het zichzelf beschermt

- **Geen DLL-planting:** Windows-DLL's worden alleen uit `System32` geladen, nooit uit de map waarin de exe
  is gedownload.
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
- **Verharde build:** de exe wordt gebouwd met ASLR (ook high entropy), DEP, stackbescherming en
  `_FORTIFY_SOURCE`, waarschuwingen tellen als fouten, en de GitHub Actions zijn vastgezet op volledige commits.

## De exe is niet ondertekend

Code signing kost elk jaar geld, dus de exe is niet ondertekend en Windows SmartScreen waarschuwt je
misschien. Elke release vermeldt de SHA256-controlesom van de exe en van de zip, gebouwd door GitHub Actions
uit de code in deze repository. Om je download te controleren, in PowerShell:

```powershell
Get-FileHash .\DisplayWarden.exe -Algorithm SHA256
```

Het resultaat moet gelijk zijn aan de regel voor `DisplayWarden.exe` in de release.

## Wat er in het log staat

Tijden, de namen van je schermen (zoals de schermen ze zelf melden), de apparaatpaden van je grafische
kaarten en de indeling als getallen. Geen gebruikersnaam, geen mappaden, niets over je bestanden of vensters.
