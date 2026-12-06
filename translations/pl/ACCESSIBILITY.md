<!-- translation: ACCESSIBILITY.md aa57179b2ffeab7f -->
# Dostępność

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · **Polski** · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> To tłumaczenie powstało z pomocą AI. Obowiązujący jest [angielski oryginał](../../ACCESSIBILITY.md).

Display Warden ma być dostępny dla jak największej liczby osób. Ta strona opisuje, co obsługuje dziś, jakie
ma znane ograniczenia i jak zgłosić barierę.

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
- **Instalacja bez okna:** `DisplayWarden-setup.exe --quiet` instaluje z ustawieniami domyślnymi,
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

Jeśli coś jest dla ciebie trudne lub niemożliwe w obsłudze, otwórz proszę
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) i opisz, co próbujesz zrobić i jakiej
technologii wspomagającej używasz. Zgłoszenia dotyczące dostępności traktujemy jak błędy.
