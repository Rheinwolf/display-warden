<!-- translation: CONTRIBUTING.md 6dc0f0f6e7b44021 -->
# Współpraca

<!-- languages -->
[English](../../CONTRIBUTING.md) · [简体中文](../zh-Hans/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [বাংলা](../bn/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [اردو](../ur/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · **Polski** · [Nederlands](../nl/CONTRIBUTING.md)
<!-- /languages -->

> [!NOTE]
> To tłumaczenie powstało z pomocą AI. Obowiązujący jest [angielski oryginał](../../CONTRIBUTING.md).

Dzięki, że chcesz pomóc! Display Warden to mały projekt hobbystyczny, więc mile widziane jest każde zgłoszenie
błędu, każda poprawka tłumaczenia i każdy pomysł.

Przestrzegaj proszę [Kodeksu postępowania](CODE_OF_CONDUCT.md) w issues, dyskusjach i pull requestach.

## Zgłaszanie błędów

Otwórz [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) z formularzem
**Bug report** i podaj:

- wersję Display Warden (obok tytułu w oknie albo najedź myszą na ikonę w obszarze powiadomień),
- czy zainstalowano go instalatorem, czy używasz samego `DisplayWarden-<version>-portable.exe`,
- wersję Windows i kartę graficzną,
- swoje ekrany i sposób ich podłączenia (na przykład „monitor 4K przez DisplayPort, telewizor przez amplituner AV po HDMI”),
- co zostało zrobione, co się stało i czego oczekiwano; zrzut ekranu pomaga, gdy coś źle wygląda,
- linijki z pliku dziennika (**Otwórz plik dziennika** w oknie albo kliknij ikonę prawym przyciskiem myszy → **Otwórz plik dziennika**).

Coś, co jest trudne lub niemożliwe w obsłudze, na przykład z klawiaturą lub czytnikiem ekranu, trafia do
formularza **Accessibility barrier** (zgłoś barierę); zobacz [ACCESSIBILITY.md](ACCESSIBILITY.md). Wszystkie
formularze można wypełniać w swoim języku.

> [!NOTE]
> Dziennik zawiera nazwy twoich ekranów i ścieżki urządzeń twojej karty graficznej, nic osobistego.
> Mimo to rzuć na niego okiem, zanim go opublikujesz.

Problemy z bezpieczeństwem zgłaszaj prywatną drogą opisaną w [SECURITY.md](SECURITY.md), a nie w publicznym issue.

## Tłumaczenia

Program mówi językiem Windows, a językiem zapasowym jest angielski. Wszystkie jego teksty są w
[`src/strings.c`](../../src/strings.c), po jednym bloku na język, z angielskim na początku jako wzorcem:

- Zachowaj każdy tekst. Brakujący wraca do angielskiego, a poniższa kontrola kończy się błędem.
- Zachowaj symbole zastępcze (`%s`) dokładnie takie, w tej samej kolejności.
- Zachowaj `&`, który oznacza literę menu, i wybierz literę, która w menu występuje tylko raz.
- Litery spoza ASCII zapisuj jako sekwencje `\x` (`\x00e4` dla ä), żeby plik pozostał czystym ASCII.
  Litera lub cyfra tuż po takiej sekwencji musi zaczynać nowy fragment łańcucha: `L"\x00e4" L"hle"`.
- Używaj słów, których sam Windows używa w swoich ustawieniach ekranu w twoim języku.

### Dokumentacja

README, ten plik, [SECURITY.md](SECURITY.md), [ACCESSIBILITY.md](ACCESSIBILITY.md),
[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) i strony wiki w [`wiki/`](../../wiki) są przetłumaczone. Tłumaczenia
powstały z pomocą AI, a główną wersją pozostaje angielska. Tłumaczenia dokumentów leżą w
[`translations/`](..), po jednym folderze na język, z takimi samymi nazwami plików jak po angielsku. Strony
wiki danego języka leżą w `wiki/<code>/` i kończą się jego kodem, na przykład `FAQ-de.md`.

- Poprawiaj tłumaczenie pull requestem, który zmienia tylko ten plik.
- Zostaw pierwszą linię (`<!-- translation: ... -->`), pasek języków i linki bez zmian.
- Pierwsza linia zawiera sumę kontrolną angielskiego tekstu, z którego powstało tłumaczenie. Gdy angielski
  tekst się zmieni, poniższa kontrola kończy się błędem, dopóki każde tłumaczenie nie zostanie
  dostosowane, więc nie mogą zostać w tyle. Jeśli zmieniasz angielski dokument, napisz o tym w pull
  requeście; nie musisz go tłumaczyć samodzielnie.
- Issues, dyskusje i pull requesty mogą być pisane w twoim własnym języku.

## Kod

Cały program to czysty C z API Windows, bez frameworków i bez innych bibliotek. Okna są rysowane za pomocą GDI+, które jest częścią Windows:

| Plik | Co w nim jest |
|---|---|
| [`src/topology.c`](../../src/topology.c) | Układ jako dane: porównywanie, opisywanie, sprawdzanie, które ekrany są obecne, zapis do pliku i odczyt z powrotem oraz ekrany jako mała mapa dla okna. Żadnych wywołań Windows, więc można to testować wszędzie. |
| [`src/display.c`](../../src/display.c) | Rozmowa z Windows: `QueryDisplayConfig`, `SetDisplayConfig`, `DisplayConfigGetDeviceInfo`. |
| [`src/main.c`](../../src/main.c) | Ikona w obszarze powiadomień, menu, zdarzenia (`WM_DISPLAYCHANGE`, podłączenie i odłączenie monitora, wznowienie, odblokowanie), dziennik, ustawienia. |
| [`src/window.c`](../../src/window.c) | Okno Display Warden: pokazuje to, co poda mu `main.c`, i mówi `main.c`, co kliknięto. |
| [`src/setup.c`](../../src/setup.c) | Instalator i program odinstalowujący (`DisplayWarden-setup.exe`, który nosi w sobie `DisplayWarden.exe`, zobacz [`res/setup.rc`](../../res/setup.rc)). |
| [`src/ui.c`](../../src/ui.c) | Wygląd wspólny dla obu okien: kolory, czcionki, rysowane przyciski i przełączniki na prawdziwych kontrolkach Windows, skalowanie, kierunek od prawej do lewej. |
| [`src/strings.c`](../../src/strings.c) | Wszystkie teksty programu i instalatora, według języków. |
| [`tests/test_topology.c`](../../tests/test_topology.c) | Testy dla `topology.c` z wymyślonymi układami. |
| [`tests/preview.c`](../../tests/preview.c) | Rysuje oba okna we wszystkich stanach jako obrazy (`build/preview.exe <folder> [skala]`), bez instalowania czegokolwiek. |

Ważne zasady:

- **Czysta logika należy do `topology.c`**, żeby można ją było testować bez prawdziwych ekranów.
- **Żadnego dostępu do sieci, żadnych nowych programów, żadnych uprawnień administratora.** Wszystko inne
  wymaga bardzo dobrego powodu i aktualizacji sekcji o prywatności w README oraz pliku SECURITY.md.
- **Nigdy nie wysyłaj do Windows układu, który nie pasuje do sprzętu.** W razie wątpliwości nic nie rób i
  zapisz w dzienniku, dlaczego.
- Komentarze w kodzie, linijki dziennika, komunikaty commitów i dokumentacja są **po angielsku**. Pliki
  źródłowe to czysty ASCII.

### Budowanie

Za pomocą [MinGW-w64](https://www.mingw-w64.org/), w Linuksie (`sudo apt install gcc-mingw-w64-x86-64`) lub
w Windows w powłoce [MSYS2](https://www.msys2.org/) MinGW64 (`pacman -S mingw-w64-x86_64-gcc`) albo za pomocą
[WinLibs](https://winlibs.com/) (jego folder `bin` w `PATH`, na przykład w Git Bash):

```sh
sh build.sh
```

To buduje `build/DisplayWarden.exe`, potem `build/DisplayWarden-setup.exe` z tym programem w środku,
`build/test_topology.exe` i `build/preview.exe`. Ostrzeżenia traktowane są jak błędy. Wydania są budowane
tak samo przez GitHub Actions.

### Testowanie

Wszystkie kontrole, w folderze repozytorium:

```sh
python3 .github/check.py      # repozytorium, wersje, teksty, tłumaczenia
sh tests/run.sh               # testy logiki z AddressSanitizer (Linux lub macOS)
build/test_topology.exe       # te same testy w Windows, po build.sh
build/preview.exe pictures    # oba okna we wszystkich stanach jako pliki PNG, żeby obejrzeć zmianę wyglądu
build/preview.exe --live      # prawdziwe okna, narysowane przez Windows, muszą wyglądać jak te obrazy
```

`check.py` kończy się komunikatem „All good” albo wskazuje, co się nie powiodło. `python3 .github/check.py --fix-bars`
przepisuje paski języków, gdy doda się nowy język. GitHub uruchamia wszystkie przy każdym pushu i
pull requeście (zobacz [`.github/workflows/check.yml`](../../.github/workflows/check.yml)), testy dla Windows
na prawdziwej maszynie z Windows. GitHub instaluje tam też po cichu instalator, sprawdza każdy plik,
każdą wartość rejestru i każdy skrót, odinstalowuje go z powrotem, porównuje prawdziwe okna z obrazami i przechowuje wszystkie obrazy przez
tydzień (artefakt `pictures`).

Czego automatyczne testy nie potrafią, to wyłączać i włączać prawdziwych ekranów. Dlatego przy zmianie w
`display.c` lub `main.c` napisz w pull requeście, na jakich ekranach to wypróbowano. Przy zmianie okna lub
instalatora wykonaj proszę kontrole z [ACCESSIBILITY.md](ACCESSIBILITY.md).

### Wersje

Każdy commit na `main` to nowa wersja, a każda wersja dostaje to wszystko automatycznie od GitHub
Actions ([`release.yml`](../../.github/workflows/release.yml)):

- **Release:** uruchamiane są kontrole, budowane są programy, tworzone są tag `vX.Y.Z` i wydanie, z sekcją
  tej wersji z `CHANGELOG.md` jako opisem, z plikami
  `DisplayWarden-X.Y.Z-setup.exe` i `DisplayWarden-X.Y.Z-portable.exe` oraz ich sumami kontrolnymi SHA256.
  Brakująca sekcja w dzienniku zmian powoduje, że wydanie się nie powiedzie.
- **Package:** wersja X.Y.Z pakietu npm `@rheinwolf/display-warden` w GitHub Packages, z kodem źródłowym
  tego tagu oraz plikiem exe i instalatorem jego wydania. Brakujące tam wersje są dodawane, nigdy nic nie jest usuwane.
- **Deployment:** uruchomienie wydania jest wdrożeniem do środowiska `release`, powiązanym ze stroną
  wydania, więc lista *Deployments* repozytorium pokazuje każdą wersję.
- **Wpis w projekcie:** pull request trafia do projektu GitHub *Display Warden* dzięki wbudowanemu
  przepływowi projektu *Auto-add to project*.

Dependabot dba o aktualność GitHub Actions.

Każde wydanie zmienia wersję we wszystkich tych miejscach, a `check.py` pilnuje, żeby się zgadzały:

- `src/version.h` (cztery linie)
- linia `**Version x.y.z**` w `README.md` i w `translations/*/README.md`
- obsługiwana wersja w tabeli w `SECURITY.md` i w jego tłumaczeniach
- nowy wpis na początku `CHANGELOG.md`

Ponieważ każdy scalony pull request jest wydaniem, kontrola pull requesta kończy się błędem, dopóki jego
wersja nie jest wyższa niż ta na `main`. Jeśli nie wiesz, jaki numer wybrać, zostaw go: maintainer
ustawi go przed scaleniem.

## Pull requesty

Utrzymuj je małe i skupione na jednej sprawie, opisz, co się zmieniło i dlaczego, i wypełnij listę
kontrolną w szablonie.

Każda zmiana, także maintainera, trafia do `main` przez pull request jako dokładnie jeden commit, a każdy
scalony pull request staje się wydaniem z własnym numerem wersji.

Wnosząc swój wkład, zgadzasz się, że twoja praca jest publikowana na [licencji MIT](../../LICENSE) projektu,
i przestrzegasz [Kodeksu postępowania](CODE_OF_CONDUCT.md).
