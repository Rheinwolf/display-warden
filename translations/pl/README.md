<!-- translation: README.md b92deb6755f372ac -->
<img src="../../res/app.ico" width="64" alt="Ikona Display Warden">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · [Italiano](../it/README.md) · **Polski** · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> To tłumaczenie powstało z pomocą AI. Obowiązujący jest [angielski oryginał](../../README.md).

**Version 0.0.2** · licencja MIT · [Dziennik zmian](../../CHANGELOG.md) · [Bezpieczeństwo](SECURITY.md) · [Współpraca](CONTRIBUTING.md) · [Dostępność](ACCESSIBILITY.md) · [Wiki](../../wiki/pl/Home-pl.md)

Mały program dla obszaru powiadomień Windows, który zapamiętuje układ twoich ekranów, razem z duplikowaniem,
i przywraca go, gdy wyłączony wcześniej monitor lub telewizor znów się włączy.

> [!NOTE]
> **Wczesna wersja.** Logika jest objęta automatycznymi testami, ale na prawdziwych zestawach sprzętu
> sprawdzono ją na razie tylko w kilku. Jeśli coś nie działa u ciebie, [otwórz issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)
> i dołącz linijki z pliku dziennika.

## Problem

Masz monitor zduplikowany na telewizor i może jeszcze drugi monitor obok. Wyłączasz monitor, żeby grać na
telewizorze, albo telewizor, żeby pracować przy biurku. W chwili, gdy ekran się wyłącza, przestaje wysyłać
sygnał *hot-plug*, Windows uznaje, że został odłączony, i przestawia pulpit: duplikowanie wyłączone, inny
ekran główny, okna przesunięte. Włączasz ekran z powrotem, a układ pozostaje zepsuty.

Żaden program nie może powstrzymać Windows przed reakcją, bo sam ekran mówi „mnie już nie ma”.
Display Warden sprząta po fakcie: gdy tylko wrócą wszystkie ekrany zapisanego układu, ustawia zapisany układ
ponownie. Jeśli chcesz, żeby Windows w ogóle niczego nie zauważył, zobacz
[Zupełnie bez oprogramowania](#zupełnie-bez-oprogramowania).

## Jak z tego korzystać

1. Pobierz `DisplayWarden.exe` z [najnowszego wydania](https://github.com/Rheinwolf/display-warden/releases/latest)
   i umieść go w folderze, który zostanie na miejscu, na przykład `C:\Tools`. Bez instalacji, bez .NET,
   bez uprawnień administratora.
2. Uruchom go. Windows SmartScreen może ostrzec, bo plik exe nie ma podpisu kodu: wybierz
   **Więcej informacji → Uruchom mimo to**. W wydaniu podana jest suma kontrolna SHA256 pliku exe, więc możesz
   sprawdzić, że pobrany plik jest tym zbudowanym z tego repozytorium (zobacz [SECURITY.md](SECURITY.md)).
3. W obszarze powiadomień w prawym dolnym rogu pojawi się ikona z dwoma ekranami (być może za przyciskiem **^**).
4. Włącz wszystkie ekrany i ustaw je w ustawieniach ekranu Windows tak, jak chcesz.
5. Kliknij ikonę prawym przyciskiem myszy → **Zapisz bieżący układ**.
6. Prawy przycisk → **Uruchamiaj z Windows**, jeśli tego chcesz.

Od tej chwili:

- Ekran się wyłącza: Display Warden czeka i niczego nie zmienia, dopóki brakuje ekranu z zapisanego układu.
- Ekran znów się włącza: po około 3 sekundach zapisany układ jest ustawiany ponownie. Krótkie mignięcie jest normalne.
- Coś innego się różni, gdy wszystkie ekrany są na miejscu (na przykład gra zmieniła układ): to też zostaje przywrócone.

## Menu

| Pozycja | Co robi |
|---|---|
| **Zapisz bieżący układ** | Zapamiętuje układ taki, jaki jest teraz, i zastępuje stary. |
| **Przywróć układ teraz** | Od razu ustawia zapisany układ. Dwukrotne kliknięcie ikony robi to samo. |
| **Przywracaj automatycznie** | Wyłączone = pauza. Przydatne, gdy chcesz przez jakiś czas mieć inny układ. |
| **Pokazuj powiadomienia** | Małe komunikaty „Układ ekranów został przywrócony” włączone lub wyłączone. Błędy są zawsze pokazywane. |
| **Uruchamiaj z Windows** | Uruchamia Display Warden przy logowaniu (tylko dla twojego użytkownika). |
| **Otwórz plik dziennika** | Co Display Warden zobaczył i zrobił, z godziną. Dołączaj go proszę do zgłoszeń błędów. |
| **Otwórz folder danych** | `%APPDATA%\DisplayWarden`, z zapisanym układem i dziennikiem. |

Gdy automatyczne przywracanie jest włączone i wszystkie ekrany są na miejscu, **każda** zmiana układu jest
cofana, także twoja własna. Aby zachować zmianę: wprowadź ją, a potem znów wybierz
**Zapisz bieżący układ**.

## Co jest zapisywane i przywracane

Które ekrany są włączone, który duplikuje który, położenie każdego ekranu, rozdzielczość,
częstotliwość odświeżania, obrót i ekran główny. HDR, ustawień kolorów, skalowania (DPI) ani położenia
twoich okien program **nie** rusza.

Ekrany są rozpoznawane po karcie graficznej i porcie, do którego są podłączone, a nie po nazwie. Ekran
przełożony do innego portu liczy się jako inny ekran: po przepięciu kabli zapisz układ ponownie.

## Wiersz polecenia

| Polecenie | Co robi |
|---|---|
| `DisplayWarden.exe --save` | Zapisuje bieżący układ i kończy działanie. |
| `DisplayWarden.exe --restore` | Raz ustawia zapisany układ i kończy działanie (kod wyjścia 0 = gotowe). |
| `DisplayWarden.exe --lang de` | Uruchamia się w innym języku niż język Windows. |

## Zupełnie bez oprogramowania

Nie da się kazać Windows ignorować wyłączającego się ekranu, ale sam ekran albo mały adapter może
podtrzymywać sygnał hot-plug:

- **Własne menu ekranu:** wiele monitorów ma opcję w rodzaju *Deep Sleep*, *Auto standby* lub
  *DP/HDMI power saving*. **Wyłączenie** jej często sprawia, że Windows nadal widzi ekran, gdy ten jest
  wyłączony.
- **Emulator EDID** (zwany też *HDMI dummy* lub *blokadą hot-plug*): mały adapter między komputerem a
  ekranem, który zawsze mówi komputerowi „ekran jest”. Wtedy Windows niczego nie przestawia.

Display Warden świetnie współpracuje z jednym i drugim.

## Podobne narzędzia

| Narzędzie | Przywraca samo | Duplikowanie |
|---|---|---|
| [MonitorAnchor](https://github.com/guscatalano/MonitorAnchor) | tak | nie |
| [DisplayMagician](https://github.com/terrymacdonald/DisplayMagician) | nie, przez skrót | tak |
| [Monitor Profile Switcher](https://monitorswitcher.sourceforge.io/) | nie, przez kliknięcie | nie wspomniano |
| [NirSoft MultiMonitorTool](https://www.nirsoft.net/utils/multi_monitor_tool.html) | nie, przez polecenie | nie |
| [DisplayFusion](https://www.displayfusion.com/) (płatne) | z wyzwalaczami | tak |

Display Warden powstał, bo żadne z nich nie potrafiło jednego i drugiego dla zestawu, dla którego go napisano.

## Prywatność

Display Warden niczego nigdzie nie wysyła i nie nawiązuje połączeń sieciowych. Odczytuje układ ekranów
z Windows i zapisuje dwa pliki w `%APPDATA%\DisplayWarden`: zapisany układ i dziennik. Jego ustawienia
są w rejestrze w `HKEY_CURRENT_USER\Software\DisplayWarden`, wpis autostartu w `...\CurrentVersion\Run`.

## Usuwanie

Kliknij prawym przyciskiem myszy → wyłącz **Uruchamiaj z Windows** → **Zakończ**. Potem usuń plik exe i
folder `%APPDATA%\DisplayWarden`. Zostanie tylko klucz ustawień wspomniany wyżej, który możesz usunąć
w Edytorze rejestru.

## Statystyki projektu

To, jak duży stał się Display Warden, jest opisane w [angielskim README](../../README.md#project-statistics)
(liczby są tam aktualizowane automatycznie).

## Budowanie

Zobacz [CONTRIBUTING.md](CONTRIBUTING.md#budowanie). W skrócie: `sh build.sh` z MinGW-w64.
