<!-- translation: FAQ.md a1041899bc1b3f73 -->
# FAQ

<!-- languages -->
[English](FAQ) · [简体中文](FAQ-zh-Hans) · [हिन्दी](FAQ-hi) · [Español](FAQ-es) · [العربية](FAQ-ar) · [Français](FAQ-fr) · [বাংলা](FAQ-bn) · [Português](FAQ-pt) · [Русский](FAQ-ru) · [Bahasa Indonesia](FAQ-id) · [اردو](FAQ-ur) · [Deutsch](FAQ-de) · [日本語](FAQ-ja) · [Italiano](FAQ-it) · [Polski](FAQ-pl) · **Nederlands**
<!-- /languages -->

> [!NOTE]
> Deze vertaling is met behulp van AI gemaakt. Het [Engelse origineel](FAQ) is leidend.

## Waarom kan Display Warden Windows niet meteen van het herschikken afhouden?

Omdat het scherm zelf aan Windows meldt dat het weg is. Een scherm dat is uitgezet, haalt zijn
*hot-plug*-signaal weg (bij HDMI is dat één enkele pin, pin 19), en voor Windows ziet dat er precies zo uit
als een uitgetrokken kabel. Er is geen Windows-instelling of registersleutel om dat te negeren. Wat helpt, is
het signaal in leven houden: zet *Deep Sleep* of iets dergelijks uit in het menu van het scherm zelf, of gebruik
een EDID-emulator. Zie het onderdeel "Helemaal zonder software" in de README.

## Een van mijn schermen kan zonder problemen worden uitgezet, een ander niet. Hoe komt dat?

Schermen verschillen in hoe "uit" ze echt zijn. Sommige houden hun elektronica wakker en blijven zichtbaar voor
Windows, andere melden zich helemaal af. Een monitor achter een AV-receiver kan zelfs zichtbaar blijven als de
monitor uit is, omdat de receiver namens hem antwoordt.

## Verandert het mijn indeling terwijl een scherm uit is?

Nee. Zolang een scherm van de opgeslagen indeling ontbreekt, wacht Display Warden en verandert het niets.
De eigen indeling van Windows blijft staan tot het scherm weer terug is.

## Ik heb mijn indeling met opzet veranderd en Display Warden heeft die teruggezet.

Daar is het ook voor: het kan niet weten of jij of Windows de indeling heeft veranderd. Maar het meldt het wel.
Klik op de melding; **Wijziging behouden** stelt je wijziging dan opnieuw in en slaat haar op. Voor meerdere
wijzigingen achter elkaar kies je **Pauzeren**, stel je alles in en klik je daarna op **Nieuwe indeling opslaan**.
Je kunt de nieuwe indeling ook via het menu opslaan (rechtsklik → **Huidige indeling opslaan**), of
**Automatisch herstellen** een tijdje uitzetten.
Hetzelfde aanbod krijg je als Display Warden start en een indeling vindt die je hebt veranderd terwijl het
niet draaide.

## Kan ik verschillende indelingen hebben, bijvoorbeeld een om op de tv te gamen?

Nog niet; dat is een goed idee voor een latere versie. Tot die tijd: `DisplayWarden.exe --save` en
`--restore` op snelkoppelingen, of een tweede tool zoals DisplayMagician voor profielen per game.

## Heeft het beheerdersrechten of internet nodig?

Nee en nee.

## Werkt het ook met AMD- en Intel-graphics, niet alleen met NVIDIA?

Het gebruikt alleen de eigen weergavefuncties van Windows, die voor elke grafische kaart hetzelfde werken. Tot nu
toe is het vooral met NVIDIA uitgeprobeerd.

## Vertraagt het mijn pc of games?

Nee. Het slaapt tot Windows een weergavewijziging meldt, en kijkt als vangnet elke 15 seconden naar de
indeling, wat een fractie van een milliseconde duurt.
