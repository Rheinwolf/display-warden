<!-- translation: Troubleshooting.md 3a3e48b7be534697 -->
# Rozwiązywanie problemów

<!-- languages -->
[English](Troubleshooting) · [简体中文](Troubleshooting-zh-Hans) · [हिन्दी](Troubleshooting-hi) · [Español](Troubleshooting-es) · [العربية](Troubleshooting-ar) · [Français](Troubleshooting-fr) · [বাংলা](Troubleshooting-bn) · [Português](Troubleshooting-pt) · [Русский](Troubleshooting-ru) · [Bahasa Indonesia](Troubleshooting-id) · [اردو](Troubleshooting-ur) · [Deutsch](Troubleshooting-de) · [日本語](Troubleshooting-ja) · [Italiano](Troubleshooting-it) · **Polski** · [Nederlands](Troubleshooting-nl)
<!-- /languages -->

> [!NOTE]
> To tłumaczenie powstało z pomocą AI. Obowiązujący jest [angielski oryginał](Troubleshooting).

Większość odpowiedzi jest w dzienniku: kliknij ikonę w obszarze powiadomień prawym przyciskiem myszy →
**Otwórz plik dziennika**. Każda linijka zaczyna się od godziny, więc szukaj momentu, w którym to się stało.

## Nic się nie dzieje, gdy ekran znów się włącza

- Czy ikona jest na miejscu i czy po najechaniu na nią widać *Monitorowanie*? *Wstrzymano* oznacza, że
  **Przywracaj automatycznie** jest wyłączone.
- Czy w dzienniku o tej godzinie jest `Event: display changed`? Jeśli nie, Windows nie zgłosił zmiany.
  Spróbuj **Przywróć układ teraz**.
- W dzienniku jest `Layout differs (attempt 3)` i potem nic: trzy próby się nie utrzymały, więc Display
  Warden czeka na następną zmianę podłączonych ekranów. Linijki `is:` i `should be:` pokazują, co jest
  inaczej, a `SetDisplayConfig:` pokazuje, co odpowiedział Windows.

## „Nie wszystkie ekrany są dostępne”

Windows nie widzi ekranu z zapisanego układu. Jeśli pośrodku jest amplituner AV, może mu to zająć kilka
sekund dłużej niż telewizorowi. Jeśli ekran naprawdę jest włączony, a mimo to brakuje, zapisz układ
ponownie: może być podłączony do innego portu niż wcześniej.

## „Przywracanie się nie powiodło”

Znajdź w dzienniku linijkę `SetDisplayConfig:`. Częste odpowiedzi:

| Liczba | Znaczenie | Co zrobić |
|---|---|---|
| 87 | Windows nie przyjmuje układu w takiej postaci | Zapisz układ ponownie przy włączonych wszystkich ekranach |
| 31 | Sterownik grafiki odmówił | Zaktualizuj sterownik, potem zapisz ponownie |
| 5 | Odmowa dostępu | Zdarza się na ekranie blokady lub w sesji pulpitu zdalnego; próba jest ponawiana, gdy wrócisz |

`A graphics card of the saved layout is not there` oznacza, że kartę graficzną wymieniono lub przełożono do
innego gniazda: zapisz układ ponownie.

## Ekran miga przy przywracaniu układu

To normalne, to samo dzieje się, gdy zmieniasz układ w ustawieniach Windows. Zdarza się raz na
przywrócenie, najwyżej 3 razy z rzędu.

## Windows SmartScreen lub mój program antywirusowy ostrzega przed plikiem exe

Plik exe nie ma podpisu kodu, więc Windows jeszcze go nie zna. Porównaj sumę kontrolną SHA256 z wydaniem
(zobacz SECURITY.md) i wybierz **Więcej informacji → Uruchom mimo to**.

## Nadal nie wiesz, co robić?

Otwórz [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) z formularzem zgłoszenia
błędu i wklej linijki z dziennika.
