<!-- translation: ACCESSIBILITY.md 612d6b4b7deaa52f -->
# Dostępność

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · **Polski** · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> To tłumaczenie powstało z pomocą AI. Obowiązujący jest [angielski oryginał](../../ACCESSIBILITY.md).

Display Warden ma być dostępny dla wszystkich, także tylko z klawiaturą, z czytnikiem ekranu, przy dużym
skalowaniu lub w języku pisanym od prawej do lewej. Ta strona mówi, co obsługuje dziś, gdzie są jego
ograniczenia, jak zgłosić barierę i co dzieje się potem.

## Nasze zobowiązanie

- Wszystko, co robi Display Warden, można zrobić samą klawiaturą i zawsze widać, gdzie jesteś.
- Każdy przycisk, przełącznik i tekst ma nazwę, którą czytniki ekranu mogą odczytać, a każdy stan jest
  podany słowami, nigdy tylko kolorem.
- Bariera to błąd. Bariery, które uniemożliwiają korzystanie z Display Warden, naprawiamy przed nowymi
  funkcjami.
- Nikt, kto zgłasza barierę, nie musi tłumaczyć diagnozy ani niczego innego osobistego.

Jako wskazówki używamy WCAG 2.2 Level AA, w zakresie, w jakim dotyczy programu na komputer. To nasz cel, a
nie sprawdzone oświadczenie o zgodności.

## Obsługiwane środowiska

- **Windows 10 i Windows 11**, 64-bitowe. Display Warden jest tworzony i testowany w Windows 11.
- **Skalowanie** od 100 % do 300 % i więcej, osobno dla każdego monitora.
- **Czytniki ekranu:** Narrator i NVDA powinny działać, bo wszystkie kontrolki pod swoim rysunkiem są
  standardowymi kontrolkami Windows. Nie są jeszcze regularnie testowane; JAWS nie jest testowany.
  Zgłoszenia bardzo pomagają.
- **Języki:** wszystkie 16 języków programu; arabski i urdu od prawej do lewej.

## Co potrafi

- **Okno i instalator działają z klawiaturą:** **Tab** i **Shift + Tab** przechodzą w stałej kolejności
  przez każdy przycisk, przełącznik i link, **Spacja** lub **Enter** naciska albo przełącza, **Alt** z
  podkreśloną literą działa jak w każdym oknie dialogowym Windows, a **Esc** zamyka. Mosiężna ramka pokazuje,
  gdzie jesteś, gdy tylko użyjesz klawiatury.
- **Czytniki ekranu:** przyciski, przełączniki i teksty okna oraz instalatora są pod swoim rysunkiem
  prawdziwymi kontrolkami Windows, więc Narrator lub NVDA odczytują ich nazwy, informację, czy przełącznik
  jest włączony, i tekst stanu.
- **Własne menu i powiadomienia Windows:** menu w obszarze powiadomień i komunikaty to standardowe elementy
  Windows, więc czytniki ekranu je odczytują, a one same podążają za rozmiarem tekstu Windows i motywami
  kontrastu. (Menu ikony w trybie ciemnym pozostaje jasne, jak wiele klasycznych menu Windows.)
- **Dotarcie do ikony:** naciśnij **Win + B**, wybierz ikonę klawiszami strzałek (w razie potrzeby otwórz
  ukryte ikony klawiszem **Enter**), potem **Enter** otwiera okno, a **Shift + F10** lub klawisz menu
  otwiera menu. Każda pozycja menu ma podkreśloną literę.
- **Tekst, nie tylko kolor:** stan w oknie zawsze ma nagłówek słowami („Czekam na ekran”), kolor jego
  plakietki tylko go powtarza. Menu mówi słowami, co jest zapisane („Zapisano: Monitor = TV
  (duplikowany)”), a znacznik wyboru jest odczytywany także jako „zaznaczone”.
- **Ostre w każdym rozmiarze:** okno i instalator podążają za skalowaniem każdego monitora (od 100 % do
  300 % i więcej) i pozostają ostre po przeniesieniu na monitor z innym skalowaniem.
- **Od prawej do lewej:** po arabsku i w urdu okno i instalator są odbite lustrzanie, tak jak robi to Windows.
- **Bez ruchu, jeśli go nie chcesz:** gdy **Efekty animacji** są wyłączone w ustawieniach Windows
  (Ułatwienia dostępu → Efekty wizualne), okno pojawia się bez płynnego wyłaniania.
- **Bez presji czasu:** nic nie wymaga szybkiej reakcji. Komunikaty znikają same, ale to, co zrobił
  Display Warden, jest też zapisane w pliku dziennika.
- **Mniej niespodzianek:** gdy **Pokazuj powiadomienia** jest wyłączone, Display Warden działa po cichu i
  odzywa się tylko wtedy, gdy coś pójdzie nie tak.
- **Wiersz polecenia:** `--save` i `--restore` można przypisać do skrótu, klawisza skrótu lub klawisza
  makra, więc ikona w obszarze powiadomień nie jest w ogóle potrzebna.
- **Języki:** program podąża za językiem wyświetlania Windows; menu języków w oknie lub `--lang` wybiera
  inny.
- **Instalacja bez okna:** `DisplayWarden-<version>-setup.exe --quiet` instaluje z ustawieniami domyślnymi,
  `uninstall.exe --uninstall --quiet` usuwa program (zobacz README).

## Znane ograniczenia

- Okno i instalator mają własne ciemne kolory: **nie** przełączają się na motyw kontrastu Windows, a ich
  tekst rośnie wraz ze skalowaniem monitora, ale nie z osobnym ustawieniem Windows **Rozmiar tekstu**.
  Menu ikony i komunikaty robią jedno i drugie, a wszystko, co potrafi okno, można zrobić także tam, poza
  wyborem języka (do tego służy `--lang`).
- Sama ikona w obszarze powiadomień jest mała i pokazuje tylko obrazek; najedź na nią myszą, aby zobaczyć jej
  nazwę i stan.
- Przywracanie układu na chwilę zaciemnia ekrany, jak każda zmiana w ustawieniach ekranu.
  Nie da się tego uniknąć; wyłącz **Przywracaj automatycznie**, jeśli ci to przeszkadza, i używaj
  **Przywróć układ teraz**, kiedy ci pasuje.

## Zgłaszanie bariery

Jeśli coś jest dla ciebie trudne lub niemożliwe w obsłudze, otwórz proszę issue z formularzem
[Accessibility barrier](https://github.com/Rheinwolf/display-warden/issues/new?template=accessibility.yml)
(zgłoś barierę). Możesz pisać w swoim języku. Jeśli możesz, napisz nam:

- co chciałeś zrobić, co próbowałeś i co się stało,
- której części to dotyczy: ikony w obszarze powiadomień i jej menu, okna, instalatora czy programu
  odinstalowującego,
- wersję Windows, swoje skalowanie i używaną technologię wspomagającą wraz z jej wersją,
- jak poważne jest to dla ciebie:
  - **Critical (krytyczna):** nie możesz używać Display Warden do jego głównego zadania (zapisywanie lub
    przywracanie układu, instalowanie lub usuwanie).
  - **Serious (poważna):** działa, ale tylko z dużym wysiłkiem lub obejściem.
  - **Moderate (umiarkowana):** jest irytujące albo działa inaczej w różnych miejscach.
  - **Minor (drobna):** ma niewielki wpływ.

## Co dzieje się potem

- Odpowiedź dostajesz w ciągu kilku dni. Display Warden to projekt hobbystyczny, więc nie mogą to być
  godziny.
- Bariery krytyczne i poważne naprawiamy przed nowymi funkcjami, z reguły w następnej wersji. Jeśli to
  niemożliwe, dostajesz powód i obejście (często menu ikony lub wiersz polecenia).
- Możemy cię poprosić o wypróbowanie poprawki, zanim issue zostanie zamknięte.
- Dziękujemy ci, nie przesłuchujemy: zgłoszenia o barierach to fachowa wiedza, a nie skargi.

## Dla współtwórców

Zanim zmiana w oknie lub instalatorze zostanie włączona:

- jeden przebieg samą klawiaturą: do każdej kontrolki można dotrzeć klawiszem **Tab** w sensownej
  kolejności, ramka fokusu jest widoczna, **Esc** zamyka;
- każda kontrolka ma tekst mówiący, co robi, we wszystkich językach z [`src/strings.c`](../../src/strings.c);
- żaden stan nie jest pokazywany samym kolorem;
- obrazy wyglądają dobrze przy 100 % i przy 200 % (`build/preview.exe build\preview 2`), a prawdziwe okna
  wyglądają jak obrazy (`build/preview.exe --live`, uruchamiane też przez GitHub przy każdym pushu).
