<!-- translation: SECURITY.md cb1d2cc008419ec7 -->
# Polityka bezpieczeństwa

<!-- languages -->
[English](../../SECURITY.md) · [简体中文](../zh-Hans/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Español](../es/SECURITY.md) · [العربية](../ar/SECURITY.md) · [Français](../fr/SECURITY.md) · [বাংলা](../bn/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [اردو](../ur/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [日本語](../ja/SECURITY.md) · [Italiano](../it/SECURITY.md) · **Polski** · [Nederlands](../nl/SECURITY.md)
<!-- /languages -->

> [!NOTE]
> To tłumaczenie powstało z pomocą AI. Obowiązujący jest [angielski oryginał](../../SECURITY.md).

## Obsługiwane wersje

Poprawki dostaje tylko najnowsze wydanie.

| Wersja | Obsługiwana |
|---|---|
| 0.2.x | tak |
| starsze | nie, zaktualizuj proszę |

## Zgłaszanie problemu

Zgłaszaj problemy z bezpieczeństwem **prywatnie**, a nie w publicznym issue: użyj
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) na karcie
Security. Odpowiedź dostaniesz jak najszybciej; to projekt hobbystyczny, więc może to potrwać kilka dni.

## Co Display Warden robi na twoim komputerze

To jeden plik exe, który działa z twoimi zwykłymi uprawnieniami użytkownika. Nigdy nie prosi o uprawnienia administratora, instalator też nie.

- Odczytuje i ustawia układ ekranów funkcjami Windows `QueryDisplayConfig`,
  `SetDisplayConfig` i `DisplayConfigGetDeviceInfo`, tymi samymi, których używają ustawienia ekranu Windows.
- Zapisuje dwa pliki w `%APPDATA%\DisplayWarden`: `layout.dat` (zapisany układ) i
  `log.txt` (najwyżej 1 MB, potem zaczyna nowy, a ostatni zachowuje jako `log.txt.old`).
- Trzyma swoje ustawienia w `HKEY_CURRENT_USER\Software\DisplayWarden` i, tylko jeśli to włączysz,
  wpis autostartu w `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- **Nie nawiązuje żadnych połączeń sieciowych** i nie uruchamia innych programów, poza tym, że
  **Otwórz plik dziennika** i **Otwórz folder danych** proszą Windows o otwarcie pliku lub folderu twoim
  zwykłym programem, a link w oknie otwiera w przeglądarce stronę tego projektu.

## Co robi instalator

`DisplayWarden-<version>-setup.exe` nosi program w sobie i instaluje go tylko dla twojego konta Windows:

- Kopiuje `DisplayWarden.exe` oraz siebie jako `uninstall.exe` do `%LOCALAPPDATA%\Programs\Display Warden`
  lub do wybranego przez ciebie folderu (folder na dysku z literą; ścieżki sieciowe, `..` i dziwne znaki
  są odrzucane). Uruchomiony Display Warden jest najpierw zamykany, a nowy program jest zapisywany obok
  starego i dopiero potem przejmuje jego nazwę, więc nieudana aktualizacja nigdy nie zostawia połowy
  programu.
- Zapisuje wpis dla **Ustawienia → Aplikacje** w
  `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Uninstall\DisplayWarden`, wpis autostartu,
  jeśli tego chcesz, i wybrane skróty. Nic poza twoimi własnymi folderami użytkownika i rejestrem.
- Program odinstalowujący usuwa tylko pliki, które tam umieścił instalator, a wpis autostartu tylko wtedy,
  gdy wskazuje na folder instalacji. Z opcją **Usuń też zapisany układ i plik dziennika** usuwa także
  `%APPDATA%\DisplayWarden` i ustawienia. Ponieważ działający program nie może usunąć sam siebie, ukryty
  `cmd.exe` usuwa `uninstall.exe` i pusty folder dwie sekundy później.
- Nie nawiązuje połączeń sieciowych i niczego nie pobiera.

## Jak chroni samego siebie

- **Żadnego podkładania DLL:** biblioteki DLL Windows są ładowane tylko z `System32`, nigdy z folderu, do
  którego pobrano plik exe. Programy importują tylko biblioteki DLL, które Windows zawsze bierze z
  `System32` („known DLLs”), oraz common controls, które manifest bierze z magazynu side-by-side
  Windows; każda inna biblioteka DLL jest ładowana później i tylko z `System32`. GitHub sprawdza przy
  każdym pushu listę importów obu programów.
- **Zapisany układ jest sprawdzany przed użyciem:** `layout.dat` jest odczytywany tylko wtedy, gdy jego
  rozmiar, wersja i rozmiary struktur dokładnie się zgadzają, każde odwołanie w nim wskazuje poprawne
  miejsce, a każda nazwa ma koniec. Uszkodzony lub podrzucony plik jest ignorowany, nigdy używany do połowy.
  Testy w `tests/` celowo podsuwają mu uszkodzone pliki.
- **Żadnego układu niepasującego do twojego sprzętu:** układ jest wysyłany do Windows tylko wtedy, gdy każda
  karta graficzna w nim zapisana zostanie ponownie znaleziona po ścieżce urządzenia. W przeciwnym razie
  Display Warden nic nie robi i zapisuje w dzienniku, dlaczego.
- **Żadnej pętli migotania:** układ, który się nie utrzymuje, jest próbowany najwyżej 3 razy, a potem
  Display Warden czeka, aż zmienią się podłączone ekrany.
- **Bezpieczny zapis:** nowy układ jest zapisywany do nowego pliku, który dopiero potem przejmuje nazwę,
  więc awaria w trakcie zapisu nigdy nie zostawia na wpół zapisanego układu.
- **Przetestowana instalacja:** przy każdym pushu GitHub instaluje po cichu instalator na prawdziwej
  maszynie z Windows, sprawdza każdy plik, każdą wartość rejestru i każdy skrót, odinstalowuje go i
  sprawdza, że nic nie zostało.
- **Utwardzona kompilacja:** oba programy są budowane z ASLR (także high entropy), DEP, ochroną stosu i
  `_FORTIFY_SOURCE`, ostrzeżenia traktowane są jak błędy, a GitHub Actions są przypięte do pełnych commitów.

## Programy nie mają podpisu kodu

Podpisywanie kodu kosztuje co roku pieniądze, więc ani instalator, ani plik exe nie są podpisane i Windows
SmartScreen może ostrzegać. Każde wydanie podaje sumy kontrolne SHA256 instalatora i przenośnego
pliku exe, zbudowanych przez GitHub Actions z kodu w tym repozytorium. Aby sprawdzić swoje pobranie, w PowerShell:

```powershell
Get-FileHash .\DisplayWarden-*-setup.exe -Algorithm SHA256
```

Wynik musi być taki sam jak linijka dla `DisplayWarden-<version>-setup.exe` w wydaniu (dla samego pliku exe:
`DisplayWarden-<version>-portable.exe`).

## Co zawiera dziennik

Godziny, nazwy twoich ekranów (tak, jak zgłaszają je same ekrany), ścieżki urządzeń twoich kart graficznych
i układ w postaci liczb. Żadnej nazwy użytkownika, żadnych ścieżek folderów, nic o twoich plikach ani oknach.
