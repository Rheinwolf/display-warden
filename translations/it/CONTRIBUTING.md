<!-- translation: CONTRIBUTING.md 6dc0f0f6e7b44021 -->
# Contribuire

<!-- languages -->
[English](../../CONTRIBUTING.md) · [简体中文](../zh-Hans/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [বাংলা](../bn/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [اردو](../ur/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · **Italiano** · [Polski](../pl/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md)
<!-- /languages -->

> [!NOTE]
> Questa traduzione è stata realizzata con l'aiuto dell'IA. Fa fede l'[originale inglese](../../CONTRIBUTING.md).

Grazie per voler aiutare! Display Warden è un piccolo progetto per hobby, quindi ogni segnalazione di
errore, correzione di traduzione e idea è benvenuta.

Rispetta il [Codice di condotta](CODE_OF_CONDUCT.md) nelle segnalazioni (Issues), nelle discussioni e nelle Pull request.

## Segnalare errori

Apri una [segnalazione](https://github.com/Rheinwolf/display-warden/issues/new/choose) (Issue) con il modulo
**Bug report** e indica:

- la versione di Display Warden (accanto al titolo nella finestra, oppure tieni il mouse sull'icona nell'area di notifica),
- se l'hai installato con il setup o usi `DisplayWarden-<version>-portable.exe` da solo,
- la tua versione di Windows e la scheda grafica,
- i tuoi schermi e come sono collegati (per esempio «monitor 4K via DisplayPort, TV tramite un ricevitore AV via HDMI»),
- cosa hai fatto, cosa è successo e cosa ti aspettavi; uno screenshot aiuta quando qualcosa sembra sbagliato,
- le righe del file di log (**Apri il file di log** nella finestra, oppure clic destro sull'icona → **Apri il file di log**).

Qualcosa di difficile o impossibile da usare, per esempio con la tastiera o con uno screen reader, va nel
modulo **Accessibility barrier** (segnala una barriera); vedi [ACCESSIBILITY.md](ACCESSIBILITY.md). Tutti i
moduli si possono compilare nella tua lingua.

> [!NOTE]
> Il log contiene i nomi dei tuoi schermi e i percorsi del dispositivo della tua scheda grafica, niente di
> personale. Dagli comunque un'occhiata prima di pubblicarlo.

I problemi di sicurezza passano dalla via privata descritta in [SECURITY.md](SECURITY.md), non da una segnalazione pubblica.

## Traduzioni

Il programma parla la lingua di Windows, con l'inglese come ripiego. Tutti i suoi testi sono in
[`src/strings.c`](../../src/strings.c), un blocco per lingua, con l'inglese per primo come riferimento:

- Mantieni ogni testo. Uno mancante ricade sull'inglese, e il controllo qui sotto fallisce.
- Mantieni i segnaposto (`%s`) esattamente così, nello stesso ordine.
- Mantieni la `&` che segna la lettera del menu e scegli una lettera unica all'interno del menu.
- Scrivi le lettere fuori da ASCII come escape `\x` (`\x00e4` per ä), così il file resta ASCII puro. Una
  lettera o una cifra subito dopo un escape deve iniziare un nuovo pezzo di stringa: `L"\x00e4" L"hle"`.
- Usa le parole che Windows stesso usa nelle sue impostazioni dello schermo nella tua lingua.

### La documentazione

Il README, questo file, [SECURITY.md](SECURITY.md), [ACCESSIBILITY.md](ACCESSIBILITY.md),
[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) e le pagine del wiki in [`wiki/`](../../wiki) sono tradotti. Le
traduzioni sono state fatte con l'aiuto dell'IA, e l'inglese resta la versione principale. Le traduzioni
dei documenti si trovano in [`translations/`](..), una cartella per lingua, con gli stessi nomi di file
dell'inglese. Le pagine del wiki di una lingua si trovano in `wiki/<code>/` e finiscono con il suo codice,
per esempio `FAQ-de.md`.

- Correggi una traduzione con una Pull request che modifica solo quel file.
- Lascia com'è la prima riga (`<!-- translation: ... -->`), la barra delle lingue e i link.
- La prima riga contiene un checksum del testo inglese da cui è stata fatta la traduzione. Quando il testo
  inglese cambia, il controllo qui sotto fallisce finché ogni traduzione non si è adeguata, così non
  possono restare indietro. Se modifichi un documento inglese, dillo nella tua Pull request; non devi
  tradurlo tu.
- Segnalazioni, discussioni e Pull request possono essere scritte nella tua lingua.

## Codice

L'intero programma è C puro con l'API di Windows, senza framework e senza altre librerie. Le finestre sono disegnate con GDI+, che fa parte di Windows:

| File | Cosa contiene |
|---|---|
| [`src/topology.c`](../../src/topology.c) | La disposizione come dati: confrontare, descrivere, verificare quali schermi ci sono, salvare in un file e rileggere, e gli schermi come piccola mappa per la finestra. Nessuna chiamata a Windows, quindi testabile ovunque. |
| [`src/display.c`](../../src/display.c) | Il dialogo con Windows: `QueryDisplayConfig`, `SetDisplayConfig`, `DisplayConfigGetDeviceInfo`. |
| [`src/main.c`](../../src/main.c) | L'icona nell'area di notifica, il menu, gli eventi (`WM_DISPLAYCHANGE`, arrivo e rimozione di un monitor, ripresa dalla sospensione, sblocco), il log, le impostazioni. |
| [`src/window.c`](../../src/window.c) | La finestra di Display Warden: mostra quello che le passa `main.c` e dice a `main.c` cosa è stato cliccato. |
| [`src/setup.c`](../../src/setup.c) | Il setup e il programma di disinstallazione (`DisplayWarden-setup.exe`, che porta dentro `DisplayWarden.exe`, vedi [`res/setup.rc`](../../res/setup.rc)). |
| [`src/ui.c`](../../src/ui.c) | L'aspetto che le due finestre condividono: colori, caratteri, i pulsanti e gli interruttori disegnati sopra veri controlli di Windows, ridimensionamento, da destra a sinistra. |
| [`src/strings.c`](../../src/strings.c) | Tutti i testi del programma e del setup, per lingua. |
| [`tests/test_topology.c`](../../tests/test_topology.c) | Test per `topology.c` con disposizioni inventate. |
| [`tests/preview.c`](../../tests/preview.c) | Disegna le due finestre in tutti i loro stati come immagini (`build/preview.exe <cartella> [scala]`), senza installare nulla. |

Regole importanti:

- **La logica pura va in `topology.c`**, così si può testare senza schermi veri.
- **Nessun accesso alla rete, nessun nuovo programma, nessun diritto di amministratore.** Qualsiasi altra
  cosa richiede un ottimo motivo e un aggiornamento della sezione Privacy del README e di SECURITY.md.
- **Non mandare mai a Windows una disposizione che non si adatta all'hardware.** Nel dubbio, non fare nulla
  e scrivi nel log perché.
- Commenti nel codice, righe di log, messaggi di commit e documentazione sono in **inglese**. I file sorgente sono ASCII puro.

### Compilare

Con [MinGW-w64](https://www.mingw-w64.org/), su Linux (`sudo apt install gcc-mingw-w64-x86-64`) o su
Windows in una shell MinGW64 di [MSYS2](https://www.msys2.org/) (`pacman -S mingw-w64-x86_64-gcc`) o con
[WinLibs](https://winlibs.com/) (la sua cartella `bin` nel `PATH`, per esempio in Git Bash):

```sh
sh build.sh
```

Questo costruisce `build/DisplayWarden.exe`, poi `build/DisplayWarden-setup.exe` con quel programma dentro,
`build/test_topology.exe` e `build/preview.exe`. Gli avvisi contano come errori. Le release vengono
costruite allo stesso modo da GitHub Actions.

### Testare

Tutti i controlli, nella cartella del repository:

```sh
python3 .github/check.py      # repository, versioni, testi, traduzioni
sh tests/run.sh               # test della logica con AddressSanitizer (Linux o macOS)
build/test_topology.exe       # gli stessi test su Windows, dopo build.sh
build/preview.exe pictures    # le due finestre in tutti gli stati come file PNG, per vedere una modifica al design
build/preview.exe --live      # le finestre vere, disegnate da Windows, devono essere uguali a quelle immagini
```

`check.py` finisce con «All good» oppure indica cosa è fallito. `python3 .github/check.py --fix-bars`
riscrive le barre delle lingue quando è stata aggiunta una lingua. GitHub li esegue tutti a ogni push e a
ogni Pull request (vedi [`.github/workflows/check.yml`](../../.github/workflows/check.yml)), i test Windows
su una vera macchina Windows. Lì GitHub installa anche il setup in modo silenzioso, controlla ogni file,
ogni valore del registro e ogni collegamento, lo disinstalla di nuovo, confronta le finestre vere con le
immagini e conserva tutte le immagini per una settimana (artefatto `pictures`).

Quello che i test automatici non possono fare è spegnere e accendere schermi veri. Quindi, per una modifica
a `display.c` o `main.c`, indica nella Pull request con quali schermi l'hai provata. Per una modifica alla
finestra o al setup, fai per favore i controlli in [ACCESSIBILITY.md](ACCESSIBILITY.md).

### Versioni

Ogni commit su `main` è una nuova versione, e ogni versione riceve tutto questo automaticamente da GitHub
Actions ([`release.yml`](../../.github/workflows/release.yml)):

- **Release:** vengono eseguiti i controlli, vengono costruiti i programmi, vengono creati il tag `vX.Y.Z` e la
  release con la sezione di quella versione del `CHANGELOG.md` come note, con
  `DisplayWarden-X.Y.Z-setup.exe`, `DisplayWarden-X.Y.Z-portable.exe` e i loro checksum SHA256.
  Una sezione mancante nel changelog fa fallire la release.
- **Package:** la versione X.Y.Z del pacchetto npm `@rheinwolf/display-warden` su GitHub Packages, con il
  sorgente di quel tag e l'exe e il setup della sua release. Le versioni mancanti vengono aggiunte, non viene mai
  rimosso nulla.
- **Deployment:** l'esecuzione della release è un deployment nell'ambiente `release`, collegato alla pagina
  della release, così l'elenco *Deployments* del repository mostra ogni versione.
- **Voce di progetto:** la Pull request finisce nel progetto GitHub *Display Warden* grazie al workflow
  integrato del progetto *Auto-add to project*.

Dependabot mantiene aggiornate le GitHub Actions.

Ogni release cambia la versione in tutti questi punti, e `check.py` si assicura che coincidano:

- `src/version.h` (quattro righe)
- la riga `**Version x.y.z**` in `README.md` e in `translations/*/README.md`
- la versione supportata nella tabella di `SECURITY.md` e delle sue traduzioni
- una nuova voce in cima a `CHANGELOG.md`

Poiché ogni Pull request integrata è una release, il controllo di una Pull request fallisce finché la sua
versione non è superiore a quella su `main`. Se non sei sicuro di quale numero scegliere, lascialo: il
maintainer lo imposta prima dell'integrazione.

## Pull request

Tienile piccole e concentrate su una cosa sola, descrivi cosa è cambiato e perché, e compila la checklist
del modello.

Ogni modifica, anche quella del maintainer, entra in `main` tramite una Pull request come esattamente un
commit, e ogni Pull request integrata diventa una release con un proprio numero di versione.

Contribuendo, accetti che il tuo lavoro venga pubblicato con la [licenza MIT](../../LICENSE) del progetto e
rispetti il [Codice di condotta](CODE_OF_CONDUCT.md).
