<!-- translation: SECURITY.md cb1d2cc008419ec7 -->
# Politica di sicurezza

<!-- languages -->
[English](../../SECURITY.md) · [简体中文](../zh-Hans/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Español](../es/SECURITY.md) · [العربية](../ar/SECURITY.md) · [Français](../fr/SECURITY.md) · [বাংলা](../bn/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [اردو](../ur/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [日本語](../ja/SECURITY.md) · **Italiano** · [Polski](../pl/SECURITY.md) · [Nederlands](../nl/SECURITY.md)
<!-- /languages -->

> [!NOTE]
> Questa traduzione è stata realizzata con l'aiuto dell'IA. Fa fede l'[originale inglese](../../SECURITY.md).

## Versioni supportate

Solo l'ultima release riceve correzioni.

| Versione | Supportata |
|---|---|
| 0.2.x | sì |
| precedenti | no, aggiorna per favore |

## Segnalare un problema

Segnala i problemi di sicurezza **in privato**, non in una segnalazione pubblica: usa
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) nella scheda
Security. Ricevi una risposta il prima possibile; è un progetto per hobby, quindi può volerci qualche giorno.

## Cosa fa Display Warden sul tuo PC

È un solo exe che gira con i tuoi normali diritti utente. Non chiede mai diritti di amministratore, e nemmeno il setup.

- Legge e imposta la disposizione degli schermi con le funzioni di Windows `QueryDisplayConfig`,
  `SetDisplayConfig` e `DisplayConfigGetDeviceInfo`, le stesse usate dalle impostazioni dello schermo di Windows.
- Scrive due file in `%APPDATA%\DisplayWarden`: `layout.dat` (la disposizione salvata) e `log.txt`
  (al massimo 1 MB, poi ne inizia uno nuovo e tiene l'ultimo come `log.txt.old`).
- Conserva le sue impostazioni in `HKEY_CURRENT_USER\Software\DisplayWarden` e, solo se lo attivi, una
  voce di avvio automatico in `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- **Non apre connessioni di rete** e non avvia altri programmi, tranne che **Apri il file di log** e
  **Apri la cartella dei dati** chiedono a Windows di aprire il file o la cartella con il tuo programma abituale, e il link nella finestra apre la pagina di questo progetto nel tuo browser.

## Cosa fa il setup

`DisplayWarden-<version>-setup.exe` porta il programma dentro di sé e lo installa solo per il tuo account Windows:

- Copia `DisplayWarden.exe` e se stesso come `uninstall.exe` in `%LOCALAPPDATA%\Programs\Display Warden`
  o nella cartella che scegli (una cartella su un'unità con lettera; percorsi di rete, `..` e caratteri
  strani vengono rifiutati). Un Display Warden in esecuzione viene chiuso prima, e il nuovo programma viene
  scritto accanto al vecchio e poi ne prende il nome, così un aggiornamento fallito non lascia mai un
  programma a metà.
- Scrive la voce per **Impostazioni → App** in
  `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Uninstall\DisplayWarden`, la voce di avvio
  automatico se la vuoi e i collegamenti che hai scelto. Niente al di fuori delle tue cartelle utente e del
  tuo registro.
- Il programma di disinstallazione elimina solo i file che il setup ha messo lì, e la voce di avvio
  automatico solo se punta nella cartella di installazione. Con **Elimina anche la disposizione salvata e il
  file di log** elimina anche `%APPDATA%\DisplayWarden` e le impostazioni. Poiché un programma in esecuzione
  non può eliminare se stesso, un `cmd.exe` nascosto elimina `uninstall.exe` e la cartella vuota due secondi
  dopo.
- Non apre connessioni di rete e non scarica nulla.

## Come si protegge

- **Nessuna DLL piazzata di nascosto:** le DLL di Windows vengono caricate solo da `System32`, mai dalla
  cartella in cui è stato scaricato l'exe. I programmi importano solo DLL che Windows prende sempre da
  `System32` (le «known DLL») e i controlli comuni, che il manifest prende dall'archivio side-by-side di
  Windows; ogni altra DLL viene caricata più tardi e solo da `System32`. GitHub controlla a ogni push
  l'elenco delle importazioni di entrambi i programmi.
- **La disposizione salvata viene controllata prima dell'uso:** `layout.dat` viene letto solo se dimensione,
  versione e dimensioni delle strutture sono esattamente giuste, ogni riferimento al suo interno punta a un
  posto valido e ogni nome ha una fine. Un file rotto o infilato di nascosto viene ignorato, mai usato a
  metà. I test in `tests/` gli danno di proposito file rotti.
- **Nessuna disposizione sbagliata per il tuo hardware:** la disposizione viene mandata a Windows solo se
  ogni scheda grafica che contiene viene ritrovata tramite il suo percorso del dispositivo. Altrimenti
  Display Warden non fa nulla e scrive nel log perché.
- **Nessun ciclo di sfarfallio:** una disposizione che non tiene viene provata al massimo 3 volte, poi
  Display Warden aspetta che gli schermi collegati cambino.
- **Salvataggio sicuro:** una nuova disposizione viene scritta in un nuovo file che poi prende il nome,
  così un arresto anomalo durante il salvataggio non lascia mai una disposizione scritta a metà.
- **Installazione testata:** a ogni push GitHub installa il setup in modo silenzioso su una vera macchina
  Windows, controlla ogni file, ogni valore del registro e ogni collegamento, lo disinstalla e verifica che
  non resti nulla.
- **Build rinforzata:** entrambi i programmi sono costruiti con ASLR (anche ad alta entropia), DEP, protezione dello stack e
  `_FORTIFY_SOURCE`, gli avvisi contano come errori e le GitHub Actions sono bloccate su commit completi.

## I programmi non sono firmati

La firma del codice costa denaro ogni anno, quindi né il setup né l'exe sono firmati e Windows SmartScreen
potrebbe avvisarti. Ogni release riporta i checksum SHA256 del setup e dell'exe portable, costruiti da
GitHub Actions dal codice di questo repository. Per verificare il tuo download, in PowerShell:

```powershell
Get-FileHash .\DisplayWarden-*-setup.exe -Algorithm SHA256
```

Il risultato deve essere uguale alla riga di `DisplayWarden-<version>-setup.exe` nella release (per l'exe da solo:
`DisplayWarden-<version>-portable.exe`).

## Cosa contiene il log

Orari, i nomi dei tuoi schermi (come li comunicano gli schermi stessi), i percorsi del dispositivo delle
tue schede grafiche e la disposizione sotto forma di numeri. Nessun nome utente, nessun percorso di
cartelle, niente sui tuoi file o sulle tue finestre.
