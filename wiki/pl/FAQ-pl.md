<!-- translation: FAQ.md a1041899bc1b3f73 -->
# FAQ

<!-- languages -->
[English](FAQ) · [简体中文](FAQ-zh-Hans) · [हिन्दी](FAQ-hi) · [Español](FAQ-es) · [العربية](FAQ-ar) · [Français](FAQ-fr) · [বাংলা](FAQ-bn) · [Português](FAQ-pt) · [Русский](FAQ-ru) · [Bahasa Indonesia](FAQ-id) · [اردو](FAQ-ur) · [Deutsch](FAQ-de) · [日本語](FAQ-ja) · [Italiano](FAQ-it) · **Polski** · [Nederlands](FAQ-nl)
<!-- /languages -->

> [!NOTE]
> To tłumaczenie powstało z pomocą AI. Obowiązujący jest [angielski oryginał](FAQ).

## Dlaczego Display Warden nie może po prostu powstrzymać Windows przed przestawianiem?

Bo ekran mówi Windows, że go nie ma. Wyłączony ekran przestaje wysyłać sygnał *hot-plug*
(w HDMI to jeden pin, pin 19), a dla Windows wygląda to dokładnie tak, jak wyciągnięcie kabla. Nie ma
ustawienia Windows ani klucza rejestru, który by to ignorował. Pomaga podtrzymanie sygnału: wyłącz
*Deep Sleep* lub coś podobnego w menu samego ekranu albo użyj emulatora EDID. Zobacz sekcję „Zupełnie bez
oprogramowania” w README.

## Jeden z moich ekranów można bez problemu wyłączyć, a inny nie. Dlaczego?

Ekrany różnią się tym, jak bardzo „wyłączone” naprawdę są. Niektóre trzymają elektronikę w gotowości i
pozostają widoczne dla Windows, inne znikają całkowicie. Monitor za amplitunerem AV może nawet pozostać
widoczny, gdy jest wyłączony, bo odpowiada za niego amplituner.

## Czy zmienia mój układ, gdy ekran jest wyłączony?

Nie. Dopóki brakuje ekranu z zapisanego układu, Display Warden czeka i niczego nie zmienia.
Układ ustawiony przez Windows zostaje, aż ekran wróci.

## Zmieniłem układ celowo, a Display Warden go cofnął.

Właśnie do tego służy: nie wie, czy zmiana pochodzi od ciebie, czy od Windows. Informuje jednak o tym
w powiadomieniu. Kliknij je, a wtedy **Zachowaj moją zmianę** ustawi twoją zmianę ponownie i ją zapisze. Przy
kilku zmianach z rzędu wybierz **Wstrzymaj**, ustaw wszystko, a potem **Zapisz nowy układ**. Możesz też zapisać
nowy układ z menu (kliknij prawym przyciskiem myszy → **Zapisz bieżący układ**) albo na jakiś czas wyłączyć
**Przywracaj automatycznie**.
Tak samo jest, gdy Display Warden przy starcie zastanie układ zmieniony w czasie, gdy nie działał.

## Czy mogę mieć różne układy, na przykład jeden do grania na telewizorze?

Jeszcze nie; to dobry pomysł na przyszłą wersję. Do tego czasu: `DisplayWarden.exe --save` i
`--restore` na skrótach albo drugie narzędzie, takie jak DisplayMagician, do profili dla poszczególnych gier.

## Czy potrzebuje uprawnień administratora lub internetu?

Nie i nie.

## Czy działa z grafiką AMD i Intel, a nie tylko z NVIDIA?

Używa tylko własnych funkcji ekranu Windows, które działają tak samo dla każdej karty graficznej. Do tej
pory było wypróbowywane głównie z NVIDIA.

## Czy spowalnia mój komputer lub gry?

Nie. Śpi, dopóki Windows nie zgłosi zmiany ekranu, a dla bezpieczeństwa raz na 15 sekund sprawdza układ, co
zajmuje ułamek milisekundy.
