<!-- translation: ACCESSIBILITY.md 05662709cde6a27b -->
# Dostępność

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · **Polski** · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> To tłumaczenie powstało z pomocą AI. Obowiązujący jest [angielski oryginał](../../ACCESSIBILITY.md).

Display Warden ma być dostępny dla jak największej liczby osób. Ta strona opisuje, co obsługuje dziś, jakie
ma znane ograniczenia i jak zgłosić barierę.

## Co potrafi

- **Własne menu i powiadomienia Windows:** menu w obszarze powiadomień i komunikaty to standardowe elementy
  Windows, więc czytniki ekranu, takie jak Narrator czy NVDA, je odczytują, a one same
  podążają za rozmiarem tekstu Windows i motywami kontrastu. (W trybie ciemnym menu pozostaje jasne, jak
  wiele klasycznych menu Windows.)
- **Klawiatura:** każda pozycja menu ma podkreśloną literę. Aby dotrzeć do ikony bez myszy, naciśnij
  **Win + B**, wybierz ikonę klawiszami strzałek (w razie potrzeby otwórz ukryte ikony klawiszem **Enter**)
  i naciśnij **Enter**, **Shift + F10** lub klawisz menu.
- **Tekst, nie tylko symbole:** menu mówi słowami, co jest zapisane („Zapisano: Monitor = TV
  (duplikowany)”), a znacznik wyboru obok pozycji jest odczytywany także jako „zaznaczone”.
- **Bez presji czasu:** nic nie wymaga szybkiej reakcji. Komunikaty znikają same, ale to, co zrobił
  Display Warden, jest też zapisane w pliku dziennika.
- **Mniej niespodzianek:** gdy **Pokazuj powiadomienia** jest wyłączone, Display Warden działa po cichu i
  odzywa się tylko wtedy, gdy coś pójdzie nie tak.
- **Wiersz polecenia:** `--save` i `--restore` można przypisać do skrótu, klawisza skrótu lub klawisza
  makra, więc ikona w obszarze powiadomień nie jest w ogóle potrzebna.
- **Języki:** program podąża za językiem wyświetlania Windows; `--lang` wybiera inny.

## Znane ograniczenia

- Sama ikona w obszarze powiadomień jest mała i pokazuje tylko obrazek; najedź na nią myszą, aby zobaczyć jej
  nazwę i stan.
- Przywracanie układu na chwilę zaciemnia ekrany, jak każda zmiana w ustawieniach ekranu.
  Nie da się tego uniknąć; wyłącz **Przywracaj automatycznie**, jeśli ci to przeszkadza, i używaj
  **Przywróć układ teraz**, kiedy ci pasuje.

## Zgłaszanie bariery

Jeśli coś jest dla ciebie trudne lub niemożliwe w obsłudze, otwórz proszę
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) i opisz, co próbujesz zrobić i jakiej
technologii wspomagającej używasz. Zgłoszenia dotyczące dostępności traktujemy jak błędy.
