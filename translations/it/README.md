<!-- translation: README.md b92deb6755f372ac -->
<img src="../../res/app.ico" width="64" alt="Icona di Display Warden">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · **Italiano** · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> Questa traduzione è stata realizzata con l'aiuto dell'IA. Fa fede l'[originale inglese](../../README.md).

**Version 0.0.2** · Licenza MIT · [Changelog](../../CHANGELOG.md) · [Sicurezza](SECURITY.md) · [Contribuire](CONTRIBUTING.md) · [Accessibilità](ACCESSIBILITY.md) · [Wiki](../../wiki/it/Home-it.md)

Un piccolo programma per l'area di notifica di Windows che ricorda la disposizione dei tuoi schermi,
duplicazione compresa, e la rimette a posto quando un monitor o un televisore spento torna acceso.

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

1. Scarica `DisplayWarden.exe` dall'[ultima release](https://github.com/Rheinwolf/display-warden/releases/latest)
   e mettilo in una cartella che resta dov'è, per esempio `C:\Tools`. Nessuna installazione, niente .NET,
   nessun diritto di amministratore.
2. Avvialo. Windows SmartScreen potrebbe avvisarti perché l'exe non è firmato: scegli
   **Ulteriori informazioni → Esegui comunque**. La release riporta il checksum SHA256 dell'exe, così puoi
   verificare che il tuo download sia quello costruito da questo repository (vedi [SECURITY.md](SECURITY.md)).
3. In basso a destra, nell'area di notifica, compare un'icona con due schermi (forse dietro **^**).
4. Accendi tutti gli schermi e impostali come vuoi nelle impostazioni dello schermo di Windows.
5. Clic con il pulsante destro sull'icona → **Salva la disposizione attuale**.
6. Clic destro → **Avvia con Windows**, se lo vuoi.

Da quel momento:

- Uno schermo si spegne: Display Warden aspetta e non cambia nulla finché manca uno schermo della disposizione salvata.
- Lo schermo si riaccende: circa 3 secondi dopo la disposizione salvata viene impostata di nuovo. Un breve sfarfallio è normale.
- Qualcos'altro è diverso mentre tutti gli schermi ci sono (per esempio un gioco ha cambiato la disposizione): anche questo viene rimesso a posto.

## Il menu

| Voce | Cosa fa |
|---|---|
| **Salva la disposizione attuale** | Ricorda la disposizione com'è adesso, sostituendo la vecchia. |
| **Ripristina ora la disposizione** | Imposta subito la disposizione salvata. Un doppio clic sull'icona fa lo stesso. |
| **Ripristina automaticamente** | Disattivato = pausa. Utile se per un po' vuoi una disposizione diversa. |
| **Mostra notifiche** | Attiva o disattiva i piccoli messaggi «Disposizione degli schermi ripristinata». Gli errori vengono sempre mostrati. |
| **Avvia con Windows** | Avvia Display Warden quando accedi (solo per il tuo utente). |
| **Apri il file di log** | Cosa Display Warden ha visto e fatto, con l'ora. Allegalo alle segnalazioni di errore. |
| **Apri la cartella dei dati** | `%APPDATA%\DisplayWarden`, con la disposizione salvata e il log. |

Finché il ripristino automatico è attivo e tutti gli schermi ci sono, **ogni** modifica alla disposizione
viene annullata, anche le tue. Per mantenere una modifica: falla, poi usa di nuovo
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
| `DisplayWarden.exe --lang de` | Si avvia in una lingua diversa da quella di Windows. |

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

Display Warden non invia nulla da nessuna parte e non apre connessioni di rete. Legge la disposizione degli
schermi da Windows e scrive due file in `%APPDATA%\DisplayWarden`: la disposizione salvata e un log. Le sue
impostazioni sono nel registro in `HKEY_CURRENT_USER\Software\DisplayWarden`, la voce di avvio automatico
in `...\CurrentVersion\Run`.

## Rimozione

Clic destro → disattiva **Avvia con Windows** → **Esci**. Poi elimina l'exe e la cartella
`%APPDATA%\DisplayWarden`. Resta solo la chiave delle impostazioni citata sopra, che puoi eliminare con
l'Editor del Registro di sistema.

## Statistiche del progetto

Quanto è cresciuto Display Warden si trova nel [README inglese](../../README.md#project-statistics)
(i numeri vi vengono aggiornati automaticamente).

## Compilare da soli

Vedi [CONTRIBUTING.md](CONTRIBUTING.md#compilare). In breve: `sh build.sh` con MinGW-w64.
