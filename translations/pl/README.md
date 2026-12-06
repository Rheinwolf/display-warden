<!-- translation: README.md f2afd3d2c1f3562e -->
<img src="../../res/app.ico" width="64" alt="Ikona Display Warden">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · [Italiano](../it/README.md) · **Polski** · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> To tłumaczenie powstało z pomocą AI. Obowiązujący jest [angielski oryginał](../../README.md).

**Version 0.2.2** · licencja MIT · [Dziennik zmian](../../CHANGELOG.md) · [Bezpieczeństwo](SECURITY.md) · [Współpraca](CONTRIBUTING.md) · [Dostępność](ACCESSIBILITY.md) · [Wiki](../../wiki/pl/Home-pl.md)

Mały program dla obszaru powiadomień Windows, który zapamiętuje układ twoich ekranów, razem z duplikowaniem,
i przywraca go, gdy wyłączony wcześniej monitor lub telewizor znów się włączy.

<img src="../../docs/window.png" width="480" alt="Okno Display Warden: zapisany układ jako mała mapa ekranów, stan, trzy przełączniki oraz przyciski Zapisz jeszcze raz i Przywróć teraz">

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

1. Pobierz `DisplayWarden-<version>-setup.exe` z [najnowszego wydania](https://github.com/Rheinwolf/display-warden/releases/latest).
   Windows SmartScreen może ostrzec, bo program nie ma podpisu kodu: wybierz
   **Więcej informacji → Uruchom mimo to**. W wydaniu podane są sumy kontrolne SHA256, więc możesz
   sprawdzić, że pobrany plik jest tym zbudowanym z tego repozytorium (zobacz [SECURITY.md](SECURITY.md)).
2. Instalator pokazuje, gdzie się zainstaluje (tylko dla twojego konta Windows: bez uprawnień
   administratora, bez .NET, bez internetu) i trzy przełączniki: **Uruchamiaj z Windows**,
   **Skrót w menu Start** i **Skrót na pulpicie**. Kliknij **Instaluj**, potem **Uruchom Display Warden**.
3. Otworzy się okno Display Warden, a w obszarze powiadomień w prawym dolnym rogu pojawi się ikona z dwoma
   ekranami (być może za przyciskiem **^**).
4. Włącz wszystkie ekrany i ustaw je w ustawieniach ekranu Windows tak, jak chcesz.
5. Kliknij w oknie **Zapisz układ**.

<img src="../../docs/setup.png" width="480" alt="Instalator: folder instalacji, przełączniki Uruchamiaj z Windows, Skrót w menu Start i Skrót na pulpicie oraz przycisk Instaluj">

Możesz też pominąć instalator: `DisplayWarden-<version>-portable.exe` z tego samego wydania to sam program. Umieść go w
folderze, który zostanie na miejscu, na przykład `C:\Tools`, i uruchom; **Uruchamiaj z Windows** jest
wtedy przełącznikiem w oknie.

Od tej chwili:

- Ekran się wyłącza: Display Warden czeka i niczego nie zmienia, dopóki brakuje ekranu z zapisanego układu.
- Ekran znów się włącza: po około 3 sekundach zapisany układ jest ustawiany ponownie. Krótkie mignięcie jest normalne.
- Sam zmieniasz układ, gdy wszystkie ekrany są włączone (obrót ekranu, inna rozdzielczość, Win+P): ta zmiana
  też zostaje cofnięta, a powiadomienie o tym informuje. Kliknij je, aby jednym kliknięciem zachować zmianę
  albo wstrzymać Display Warden na czas dalszych zmian.
- Zmieniasz układ, gdy Display Warden nie działa: przy następnym starcie zapisany układ zostaje przywrócony,
  a powiadomienie tak samo pozwala zachować twoją zmianę.
- Gra w wyłącznym trybie pełnoekranowym zmienia rozdzielczość: Display Warden nie rusza jej, dopóki gra się nie zakończy.

## Okno

Kliknięcie ikony lub jednego z jej powiadomień otwiera okno; ponowne uruchomienie Display Warden robi to
samo. Okno pokazuje:

- **Zapisany układ** jako małą mapę ekranów, z informacją, kiedy został zapisany, oraz przycisk
  **Zapisz jeszcze raz**.
- **Stan:** wszystko jak zapisano, czekanie na ekran, coś się różni, pauza albo błąd. Komunikaty takie jak
  „Układ ekranów został przywrócony” pojawiają się tutaj, dopóki okno jest otwarte.
- **Trzy przełączniki:** przywracaj automatycznie, pokazuj powiadomienia, uruchamiaj z Windows.
- **Otwórz plik dziennika**, **Przywróć teraz**, menu języków (zapamiętywane na następny raz) i link do
  tej strony.
- Po cofnięciu twojej zmiany: **Zachowaj moją zmianę** ustawia ją ponownie i zapisuje; **Wstrzymaj** przerywa
  pilnowanie na czas dalszych zmian, a potem **Zapisz nowy układ** zapisuje zmiany i znów włącza pilnowanie,
  albo **Anuluj** przywraca zapisany układ.

Zamknięcie okna (**×**, Esc lub Alt+F4) tylko je ukrywa: Display Warden nadal czuwa w obszarze
powiadomień. Aby zakończyć: kliknij ikonę prawym przyciskiem myszy → **Zakończ**.

## Menu

Kliknij ikonę prawym przyciskiem myszy (albo zaznacz ją klawiaturą i naciśnij Shift+F10 lub klawisz menu).

| Pozycja | Co robi |
|---|---|
| **Otwórz Display Warden** | Otwiera okno. Kliknięcie ikony robi to samo. |
| **Zapisz bieżący układ** | Zapamiętuje układ taki, jaki jest teraz, i zastępuje stary. |
| **Przywróć układ teraz** | Od razu ustawia zapisany układ. Dwukrotne kliknięcie ikony robi to samo. |
| **Przywracaj automatycznie** | Wyłączone = pauza. Przydatne, gdy chcesz przez jakiś czas mieć inny układ. |
| **Pokazuj powiadomienia** | Małe komunikaty „Układ ekranów został przywrócony” włączone lub wyłączone. Błędy są zawsze pokazywane. |
| **Uruchamiaj z Windows** | Uruchamia Display Warden przy logowaniu (tylko dla twojego użytkownika). |
| **Otwórz plik dziennika** | Co Display Warden zobaczył i zrobił, z godziną. Dołączaj go proszę do zgłoszeń błędów. |
| **Otwórz folder danych** | `%APPDATA%\DisplayWarden`, z zapisanym układem i dziennikiem. |

Gdy automatyczne przywracanie jest włączone i wszystkie ekrany są na miejscu, **każda** zmiana układu jest
cofana, także twoja własna: Display Warden nie może wiedzieć, kto ją wprowadził. Informuje jednak o tym
w powiadomieniu; kliknij je i wybierz **Zachowaj moją zmianę**. Albo wprowadź zmianę, a potem znów wybierz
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
| `DisplayWarden.exe --lang de` | Uruchamia się w innym języku niż język Windows (lub wybrany w oknie). |
| `DisplayWarden.exe --autostart` | Uruchamia się w obszarze powiadomień bez otwierania okna. Używa tego **Uruchamiaj z Windows**. |
| `DisplayWarden-<version>-setup.exe --quiet` | Instaluje bez okna (kod wyjścia 0 = gotowe). W razie potrzeby dodaj `--dir <folder>`, `--no-startup`, `--no-menu`, `--desktop` lub `--lang <kod>`. |
| `uninstall.exe --uninstall --quiet` | W folderze instalacji: usuwa Display Warden bez okna. Dodaj `--purge`, aby usunąć także zapisany układ i dziennik. |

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

Display Warden niczego nigdzie nie wysyła i nie nawiązuje połączeń sieciowych, instalator też nie.
Odczytuje układ ekranów z Windows i zapisuje dwa pliki w `%APPDATA%\DisplayWarden`: zapisany układ i
dziennik. Jego ustawienia, także język wybrany w oknie, są w rejestrze w
`HKEY_CURRENT_USER\Software\DisplayWarden`, wpis autostartu w `...\CurrentVersion\Run`.

Instalator umieszcza program i `uninstall.exe` w `%LOCALAPPDATA%\Programs\Display Warden` (lub w
wybranym przez ciebie folderze), wybrane skróty w twoim menu Start i na pulpicie oraz wpis dla
**Ustawienia → Aplikacje** w `HKEY_CURRENT_USER\...\CurrentVersion\Uninstall\DisplayWarden`. Wszystko
należy tylko do twojego konta Windows.

## Usuwanie

**Zainstalowano instalatorem:** Ustawienia → Aplikacje → Zainstalowane aplikacje → Display Warden →
**Odinstaluj**. Program odinstalowujący usuwa program, jego skróty i wpis autostartu; zaznacz **Usuń też
zapisany układ i plik dziennika**, aby nic nie zostało.

**Tylko plik exe:** kliknij prawym przyciskiem myszy → wyłącz **Uruchamiaj z Windows** → **Zakończ**.
Potem usuń plik exe i folder `%APPDATA%\DisplayWarden`. Zostanie tylko klucz ustawień wspomniany wyżej,
który możesz usunąć w Edytorze rejestru.

## Statystyki projektu

To, jak duży stał się Display Warden, jest opisane w [angielskim README](../../README.md#project-statistics)
(liczby są tam aktualizowane automatycznie).

## Budowanie

Zobacz [CONTRIBUTING.md](CONTRIBUTING.md#budowanie). W skrócie: `sh build.sh` z MinGW-w64.
