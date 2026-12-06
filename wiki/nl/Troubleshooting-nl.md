<!-- translation: Troubleshooting.md 3a3e48b7be534697 -->
# Problemen oplossen

<!-- languages -->
[English](Troubleshooting) · [简体中文](Troubleshooting-zh-Hans) · [हिन्दी](Troubleshooting-hi) · [Español](Troubleshooting-es) · [العربية](Troubleshooting-ar) · [Français](Troubleshooting-fr) · [বাংলা](Troubleshooting-bn) · [Português](Troubleshooting-pt) · [Русский](Troubleshooting-ru) · [Bahasa Indonesia](Troubleshooting-id) · [اردو](Troubleshooting-ur) · [Deutsch](Troubleshooting-de) · [日本語](Troubleshooting-ja) · [Italiano](Troubleshooting-it) · [Polski](Troubleshooting-pl) · **Nederlands**
<!-- /languages -->

> [!NOTE]
> Deze vertaling is met behulp van AI gemaakt. Het [Engelse origineel](Troubleshooting) is leidend.

De meeste antwoorden staan in het log: rechtsklik op het pictogram in het systeemvak → **Logbestand openen**.
Elke regel begint met de tijd, zoek dus naar het moment waarop het gebeurde.

## Er gebeurt niets als het scherm weer aangaat

- Is het pictogram er en staat er *Bewaakt* bij als je de muis erboven houdt? *Gepauzeerd* betekent dat
  **Automatisch herstellen** uit staat.
- Staat `Event: display changed` op dat moment in het log? Zo niet, dan heeft Windows geen wijziging gemeld.
  Probeer **Indeling nu herstellen**.
- Het log zegt `Layout differs (attempt 3)` en daarna niets meer: drie pogingen bleven niet staan, dus
  wacht Display Warden op de volgende wijziging van de aangesloten schermen. De regels `is:` en `should be:`
  laten zien wat er anders is, en `SetDisplayConfig:` laat zien wat Windows antwoordde.

## “Niet alle beeldschermen zijn er”

Windows ziet een scherm van de opgeslagen indeling niet. Met een AV-receiver ertussen kan de receiver
een paar seconden langer nodig hebben dan de tv. Als het scherm echt aan staat en toch ontbreekt, sla de indeling
dan opnieuw op: het zit misschien op een andere poort dan eerst.

## “Herstellen is niet gelukt”

Zoek de regel `SetDisplayConfig:` in het log. Veelvoorkomende antwoorden:

| Getal | Betekenis | Wat te doen |
|---|---|---|
| 87 | Windows accepteert de indeling zoals ze is niet | Sla de indeling opnieuw op met alle schermen aan |
| 31 | Het grafische stuurprogramma weigerde het | Werk het stuurprogramma bij en sla daarna opnieuw op |
| 5 | Toegang geweigerd | Gebeurt op het vergrendelingsscherm of in een externe-bureaubladsessie; er wordt opnieuw geprobeerd als je terug bent |

`A graphics card of the saved layout is not there` betekent dat de grafische kaart is vervangen of naar een
andere sleuf is verplaatst: sla de indeling opnieuw op.

## Het scherm flikkert als de indeling wordt hersteld

Dat is normaal, hetzelfde gebeurt als je de indeling in de Windows-instellingen wijzigt. Het gebeurt één keer per
herstelactie, hooguit 3 keer achter elkaar.

## Windows SmartScreen of mijn antivirus waarschuwt voor de exe

De exe is niet ondertekend, dus Windows kent hem nog niet. Controleer de SHA256-controlesom aan de hand van de
release (zie SECURITY.md) en kies **Meer informatie → Toch uitvoeren**.

## Nog steeds vast?

Open een [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) met het formulier voor foutmeldingen
en plak de logregels erin.
