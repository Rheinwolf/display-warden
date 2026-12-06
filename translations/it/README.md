<!-- translation: README.md f2afd3d2c1f3562e -->
<img src="../../res/app.ico" width="64" alt="Icona di Display Warden">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · **Italiano** · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> Questa traduzione è stata realizzata con l'aiuto dell'IA. Fa fede l'[originale inglese](../../README.md).

**Version 0.2.2** · Licenza MIT · [Changelog](../../CHANGELOG.md) · [Sicurezza](SECURITY.md) · [Contribuire](CONTRIBUTING.md) · [Accessibilità](ACCESSIBILITY.md) · [Wiki](../../wiki/it/Home-it.md)

Un piccolo programma per l'area di notifica di Windows che ricorda la disposizione dei tuoi schermi,
duplicazione compresa, e la rimette a posto quando un monitor o un televisore spento torna acceso.

<img src="../../docs/window.png" width="480" alt="La finestra di Display Warden: la disposizione salvata come piccola mappa degli schermi, lo stato, tre interruttori e i pulsanti Salva di nuovo e Ripristina ora">

> [!NOTE]
> **Versione iniziale.** La logica è coperta da test automatici, ma finora il programma è stato provato
> solo su pochi sistemi reali. Se qualcosa non funziona sul tuo, [apri una segnalazione](https://github.com/Rheinwolf/display-warden/issues/new/choose)
> con le righe del file di log.

## Il problema

Hai un monitor duplicato su un televisore, e magari un secondo monitor accanto. Spegni il monitor per
giocare sul televisore, oppure il televisore per lavorare alla scrivania. Nel momento in cui uno schermo si
spegne, interrompe il suo segnale *hot-plug*, Windows pensa che sia stato scollegato e riorganizza il
desktop: duplicazione disattivata, un altro schermo principale, finestre spostate. Se riaccendi lo schermo,
la disposizione resta rovinata.

Nessun programma può impedire a Windows di reagire, perché lo schermo stesso dice «Non ci sono più».
Display Warden mette in ordine dopo: appena tutti gli schermi della disposizione salvata sono tornati,
imposta di nuovo la disposizione salvata. Se vuoi che Windows non se ne accorga proprio, vedi
[Senza alcun software](#senza-alcun-software).

## Come si usa

1. Scarica `DisplayWarden-<version>-setup.exe` dall'[ultima release](https://github.com/Rheinwolf/display-warden/releases/latest).
   Windows SmartScreen potrebbe avvisarti perché il programma non è firmato: scegli
   **Ulteriori informazioni → Esegui comunque**. La release riporta i checksum SHA256, così puoi
   verificare che il tuo download sia quello costruito da questo repository (vedi [SECURITY.md](SECURITY.md)).
2. Il setup mostra dove si installerà (solo per il tuo account Windows: nessun diritto di amministratore,
   niente .NET, niente internet) e tre interruttori: **Avvia con Windows**, **Voce nel menu Start** e
   **Collegamento sul desktop**. Fai clic su **Installa**, poi su **Avvia Display Warden**.
3. Si apre la finestra di Display Warden e in basso a destra, nell'area di notifica, compare un'icona con
   due schermi (forse dietro **^**).
4. Accendi tutti gli schermi e impostali come vuoi nelle impostazioni dello schermo di Windows.
5. Fai clic su **Salva la disposizione** nella finestra.

<img src="../../docs/setup.png" width="480" alt="Il setup: la cartella di installazione, gli interruttori Avvia con Windows, Voce nel menu Start e Collegamento sul desktop, e il pulsante Installa">

Puoi anche saltare il setup: `DisplayWarden-<version>-portable.exe` della stessa release è il programma da solo. Mettilo in
una cartella che resta dov'è, per esempio `C:\Tools`, e avvialo; **Avvia con Windows** è allora un
interruttore nella finestra.

Da quel momento:

- Uno schermo si spegne: Display Warden aspetta e non cambia nulla finché manca uno schermo della disposizione salvata.
- Lo schermo si riaccende: circa 3 secondi dopo la disposizione salvata viene impostata di nuovo. Un breve sfarfallio è normale.
- Cambi tu la disposizione mentre tutti gli schermi sono accesi (ruoti uno schermo, un'altra risoluzione, Win+P):
  anche in questo caso viene rimessa la disposizione salvata, e una notifica te lo dice. Fai clic sulla notifica
  per mantenere la tua modifica con un clic, oppure per mettere in pausa Display Warden mentre cambi altro.
- Hai cambiato la disposizione mentre Display Warden non era in esecuzione: al suo prossimo avvio la
  disposizione salvata viene rimessa, e la notifica ti offre allo stesso modo di mantenere la tua.
- Un gioco a schermo intero esclusivo cambia la risoluzione: Display Warden lo lascia stare finché il gioco non finisce.

## La finestra

Un clic sull'icona o su una delle sue notifiche apre la finestra; avviare Display Warden una seconda volta fa
lo stesso. Mostra:

- **La disposizione salvata** come piccola mappa degli schermi, con quando è stata salvata e
  **Salva di nuovo**.
- **Lo stato:** tutto come salvato, in attesa di uno schermo, qualcosa è diverso, in pausa oppure un errore.
  Messaggi come «Disposizione degli schermi ripristinata» compaiono qui finché la finestra è aperta.
- **Tre interruttori:** ripristina automaticamente, mostra notifiche, avvia con Windows.
- **Apri il file di log**, **Ripristina ora**, un menu delle lingue (ricordata per la volta dopo) e un
  link a questa pagina.
- Dopo che una tua modifica è stata annullata: **Mantieni la modifica** la reimposta e la salva; **Pausa**
  smette di sorvegliare mentre cambi altro, poi **Salva la nuova disposizione** la salva e la sorveglianza
  riprende, oppure **Annulla** riporta la disposizione salvata.

Chiudere la finestra (**×**, Esc o Alt+F4) la nasconde soltanto: Display Warden continua a sorvegliare
nell'area di notifica. Per uscire: clic destro sull'icona → **Esci**.

## Il menu

Clic destro sull'icona (oppure selezionala con la tastiera e premi Maiusc+F10 o il tasto Menu).

| Voce | Cosa fa |
|---|---|
| **Apri Display Warden** | Apre la finestra. Un clic sull'icona fa lo stesso. |
| **Salva la disposizione attuale** | Ricorda la disposizione com'è adesso, sostituendo la vecchia. |
| **Ripristina ora la disposizione** | Imposta subito la disposizione salvata. Un doppio clic sull'icona fa lo stesso. |
| **Ripristina automaticamente** | Disattivato = pausa. Utile se per un po' vuoi una disposizione diversa. |
| **Mostra notifiche** | Attiva o disattiva i piccoli messaggi «Disposizione degli schermi ripristinata». Gli errori vengono sempre mostrati. |
| **Avvia con Windows** | Avvia Display Warden quando accedi (solo per il tuo utente). |
| **Apri il file di log** | Cosa Display Warden ha visto e fatto, con l'ora. Allegalo alle segnalazioni di errore. |
| **Apri la cartella dei dati** | `%APPDATA%\DisplayWarden`, con la disposizione salvata e il log. |

Finché il ripristino automatico è attivo e tutti gli schermi ci sono, **ogni** modifica alla disposizione
viene annullata, anche le tue: Display Warden non può sapere chi l'ha fatta. Però te lo dice con una
notifica; fai clic sulla notifica e scegli **Mantieni la modifica**. Oppure fai la modifica, poi usa di nuovo
**Salva la disposizione attuale**.

## Cosa viene salvato e ripristinato

Quali schermi sono accesi, quali duplicano quali, la posizione di ogni schermo, la risoluzione, la
frequenza di aggiornamento, la rotazione e lo schermo principale. **Non** tocca HDR, impostazioni dei
colori, ridimensionamento (DPI) né la posizione delle tue finestre.

Gli schermi vengono riconosciuti dalla scheda grafica e dalla porta a cui sono collegati, non dal loro
nome. Uno schermo spostato su un'altra porta conta come uno schermo diverso: salva di nuovo la disposizione
dopo aver cambiato i collegamenti.

## Riga di comando

| Comando | Cosa fa |
|---|---|
| `DisplayWarden.exe --save` | Salva la disposizione attuale ed esce. |
| `DisplayWarden.exe --restore` | Imposta una volta la disposizione salvata ed esce (codice di uscita 0 = fatto). |
| `DisplayWarden.exe --lang de` | Si avvia in una lingua diversa da quella di Windows (o da quella scelta nella finestra). |
| `DisplayWarden.exe --autostart` | Si avvia nell'area di notifica senza aprire la finestra. **Avvia con Windows** usa questo. |
| `DisplayWarden-<version>-setup.exe --quiet` | Installa senza finestra (codice di uscita 0 = fatto). Aggiungi `--dir <cartella>`, `--no-startup`, `--no-menu`, `--desktop` o `--lang <codice>` se serve. |
| `uninstall.exe --uninstall --quiet` | Nella cartella di installazione: rimuove Display Warden senza finestra. Aggiungi `--purge` per eliminare anche la disposizione salvata e il log. |

## Senza alcun software

Non si può dire a Windows di ignorare uno schermo che si spegne, ma lo schermo o un piccolo adattatore può
tenere vivo il segnale hot-plug:

- **Il menu dello schermo stesso:** molti monitor hanno un'opzione come *Deep Sleep*, *Auto standby* o
  *DP/HDMI power saving*. **Disattivarla** spesso fa sì che Windows continui a vedere lo schermo anche
  quando è spento.
- **Un emulatore EDID** (detto anche *HDMI dummy* o *hot-plug blocker*): un piccolo adattatore tra il PC e
  lo schermo che dice sempre al PC «qui c'è uno schermo». Così Windows non riorganizza mai nulla.

Display Warden va d'accordo con entrambe le soluzioni.

## Strumenti simili

| Strumento | Ripristina da solo | Duplicazione |
|---|---|---|
| [MonitorAnchor](https://github.com/guscatalano/MonitorAnchor) | sì | no |
| [DisplayMagician](https://github.com/terrymacdonald/DisplayMagician) | no, tramite collegamento | sì |
| [Monitor Profile Switcher](https://monitorswitcher.sourceforge.io/) | no, con un clic | non menzionata |
| [NirSoft MultiMonitorTool](https://www.nirsoft.net/utils/multi_monitor_tool.html) | no, tramite comando | no |
| [DisplayFusion](https://www.displayfusion.com/) (a pagamento) | con trigger | sì |

Display Warden esiste perché nessuno di questi faceva entrambe le cose per il sistema per cui è stato scritto.

## Privacy

Display Warden non invia nulla da nessuna parte e non apre connessioni di rete, e nemmeno il setup. Legge la
disposizione degli schermi da Windows e scrive due file in `%APPDATA%\DisplayWarden`: la disposizione
salvata e un log. Le sue impostazioni, compresa la lingua scelta nella finestra, sono nel registro in
`HKEY_CURRENT_USER\Software\DisplayWarden`, la voce di avvio automatico in `...\CurrentVersion\Run`.

Il setup mette il programma e `uninstall.exe` in `%LOCALAPPDATA%\Programs\Display Warden` (o nella cartella
che hai scelto), i collegamenti che hai scelto nel tuo menu Start e sul tuo desktop, e la voce per
**Impostazioni → App** in `HKEY_CURRENT_USER\...\CurrentVersion\Uninstall\DisplayWarden`. Tutto appartiene
solo al tuo account Windows.

## Rimozione

**Installato con il setup:** Impostazioni → App → App installate → Display Warden → **Disinstalla**.
Il programma di disinstallazione rimuove il programma, i suoi collegamenti e la sua voce di avvio
automatico; seleziona **Elimina anche la disposizione salvata e il file di log** per non lasciare nulla.

**Solo l'exe:** clic destro → disattiva **Avvia con Windows** → **Esci**. Poi elimina l'exe e la cartella
`%APPDATA%\DisplayWarden`. Resta solo la chiave delle impostazioni citata sopra, che puoi eliminare con
l'Editor del Registro di sistema.

## Statistiche del progetto

Quanto è cresciuto Display Warden si trova nel [README inglese](../../README.md#project-statistics)
(i numeri vi vengono aggiornati automaticamente).

## Compilare da soli

Vedi [CONTRIBUTING.md](CONTRIBUTING.md#compilare). In breve: `sh build.sh` con MinGW-w64.
