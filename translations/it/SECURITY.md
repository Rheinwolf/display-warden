<!-- translation: SECURITY.md 81516e1f855e91f8 -->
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
| 0.0.x | sì |
| precedenti | no, aggiorna per favore |

## Segnalare un problema

Segnala i problemi di sicurezza **in privato**, non in una segnalazione pubblica: usa
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) nella scheda
Security. Ricevi una risposta il prima possibile; è un progetto per hobby, quindi può volerci qualche giorno.

## Cosa fa Display Warden sul tuo PC

È un solo exe che gira con i tuoi normali diritti utente. Non chiede mai diritti di amministratore.

- Legge e imposta la disposizione degli schermi con le funzioni di Windows `QueryDisplayConfig`,
  `SetDisplayConfig` e `DisplayConfigGetDeviceInfo`, le stesse usate dalle impostazioni dello schermo di Windows.
- Scrive due file in `%APPDATA%\DisplayWarden`: `layout.dat` (la disposizione salvata) e `log.txt`
  (al massimo 1 MB, poi ne inizia uno nuovo e tiene l'ultimo come `log.txt.old`).
- Conserva le sue impostazioni in `HKEY_CURRENT_USER\Software\DisplayWarden` e, solo se lo attivi, una
  voce di avvio automatico in `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- **Non apre connessioni di rete** e non avvia altri programmi, tranne che **Apri il file di log** e
  **Apri la cartella dei dati** chiedono a Windows di aprire il file o la cartella con il tuo programma abituale.

## Come si protegge

- **Nessuna DLL piazzata di nascosto:** le DLL di Windows vengono caricate solo da `System32`, mai dalla
  cartella in cui è stato scaricato l'exe.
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
- **Build rinforzata:** l'exe è costruito con ASLR (anche ad alta entropia), DEP, protezione dello stack e
  `_FORTIFY_SOURCE`, gli avvisi contano come errori e le GitHub Actions sono bloccate su commit completi.

## L'exe non è firmato

La firma del codice costa denaro ogni anno, quindi l'exe non è firmato e Windows SmartScreen potrebbe
avvisarti. Ogni release riporta il checksum SHA256 dell'exe e dello zip, costruiti da GitHub Actions dal
codice di questo repository. Per verificare il tuo download, in PowerShell:

```powershell
Get-FileHash .\DisplayWarden.exe -Algorithm SHA256
```

Il risultato deve essere uguale alla riga di `DisplayWarden.exe` nella release.

## Cosa contiene il log

Orari, i nomi dei tuoi schermi (come li comunicano gli schermi stessi), i percorsi del dispositivo delle
tue schede grafiche e la disposizione sotto forma di numeri. Nessun nome utente, nessun percorso di
cartelle, niente sui tuoi file o sulle tue finestre.
