<!-- translation: SECURITY.md 81516e1f855e91f8 -->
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
| 0.0.x | tak |
| starsze | nie, zaktualizuj proszę |

## Zgłaszanie problemu

Zgłaszaj problemy z bezpieczeństwem **prywatnie**, a nie w publicznym issue: użyj
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) na karcie
Security. Odpowiedź dostaniesz jak najszybciej; to projekt hobbystyczny, więc może to potrwać kilka dni.

## Co Display Warden robi na twoim komputerze

To jeden plik exe, który działa z twoimi zwykłymi uprawnieniami użytkownika. Nigdy nie prosi o uprawnienia administratora.

- Odczytuje i ustawia układ ekranów funkcjami Windows `QueryDisplayConfig`,
  `SetDisplayConfig` i `DisplayConfigGetDeviceInfo`, tymi samymi, których używają ustawienia ekranu Windows.
- Zapisuje dwa pliki w `%APPDATA%\DisplayWarden`: `layout.dat` (zapisany układ) i
  `log.txt` (najwyżej 1 MB, potem zaczyna nowy, a ostatni zachowuje jako `log.txt.old`).
- Trzyma swoje ustawienia w `HKEY_CURRENT_USER\Software\DisplayWarden` i, tylko jeśli to włączysz,
  wpis autostartu w `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- **Nie nawiązuje żadnych połączeń sieciowych** i nie uruchamia innych programów, poza tym, że
  **Otwórz plik dziennika** i **Otwórz folder danych** proszą Windows o otwarcie pliku lub folderu twoim
  zwykłym programem.

## Jak chroni samego siebie

- **Żadnego podkładania DLL:** biblioteki DLL Windows są ładowane tylko z `System32`, nigdy z folderu, do
  którego pobrano plik exe.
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
- **Utwardzona kompilacja:** plik exe jest budowany z ASLR (także high entropy), DEP, ochroną stosu i
  `_FORTIFY_SOURCE`, ostrzeżenia traktowane są jak błędy, a GitHub Actions są przypięte do pełnych commitów.

## Plik exe nie ma podpisu kodu

Podpisywanie kodu kosztuje co roku pieniądze, więc plik exe nie jest podpisany i Windows SmartScreen może
ostrzegać. Każde wydanie podaje sumę kontrolną SHA256 pliku exe i archiwum zip, zbudowanych przez GitHub
Actions z kodu w tym repozytorium. Aby sprawdzić swoje pobranie, w PowerShell:

```powershell
Get-FileHash .\DisplayWarden.exe -Algorithm SHA256
```

Wynik musi być taki sam jak linijka dla `DisplayWarden.exe` w wydaniu.

## Co zawiera dziennik

Godziny, nazwy twoich ekranów (tak, jak zgłaszają je same ekrany), ścieżki urządzeń twoich kart graficznych
i układ w postaci liczb. Żadnej nazwy użytkownika, żadnych ścieżek folderów, nic o twoich plikach ani oknach.
