<!-- translation: ACCESSIBILITY.md 612d6b4b7deaa52f -->
# Accessibilità

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · **Italiano** · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Questa traduzione è stata realizzata con l'aiuto dell'IA. Fa fede l'[originale inglese](../../ACCESSIBILITY.md).

Display Warden dovrebbe poter essere usato da tutti, anche solo con la tastiera, con uno screen reader, con
un ridimensionamento elevato o in una lingua scritta da destra a sinistra. Questa pagina dice cosa
supporta oggi, dove sono i suoi limiti, come segnalare una barriera e cosa succede dopo.

## Il nostro impegno

- Tutto ciò che fa Display Warden si può fare anche solo con la tastiera, e vedi sempre dove ti trovi.
- Ogni pulsante, interruttore e testo ha un nome che gli screen reader possono leggere, e ogni stato è
  detto a parole, mai solo con il colore.
- Una barriera è un errore. Le barriere che ti impediscono di usare Display Warden vengono corrette prima
  delle nuove funzioni.
- Chi segnala una barriera non deve spiegare una diagnosi né altro di personale.

Come riferimento usiamo WCAG 2.2 Level AA, per quanto si applica a un programma desktop. È il nostro
obiettivo, non una dichiarazione di conformità verificata.

## Ambienti supportati

- **Windows 10 e Windows 11**, a 64 bit. Display Warden è sviluppato e testato su Windows 11.
- **Ridimensionamento** dal 100 % al 300 % e oltre, per ogni monitor.
- **Screen reader:** l'Assistente vocale e NVDA dovrebbero funzionare, perché tutti i controlli sotto il
  loro disegno sono controlli standard di Windows. Non sono ancora testati regolarmente; JAWS non è
  testato. Le segnalazioni aiutano molto.
- **Lingue:** tutte le 16 lingue del programma; arabo e urdu da destra a sinistra.

## Cosa fa

- **La finestra e il setup funzionano con la tastiera:** **Tab** e **Maiusc + Tab** passano in un ordine
  fisso per ogni pulsante, interruttore e link, **Barra spaziatrice** o **Invio** preme o commuta,
  **Alt** più la lettera sottolineata funziona come in ogni finestra di dialogo di Windows, e **Esc**
  chiude. Una cornice color ottone mostra dove sei non appena usi la tastiera.
- **Screen reader:** i pulsanti, gli interruttori e i testi della finestra e del setup sono veri controlli
  di Windows sotto il loro disegno, quindi l'Assistente vocale o NVDA ne leggono i nomi, se un
  interruttore è attivo o disattivo, e il testo dello stato.
- **Menu e notifiche proprie di Windows:** il menu dell'area di notifica e i messaggi sono elementi
  standard di Windows, quindi gli screen reader li leggono, e seguono la dimensione del testo di Windows e
  i temi a contrasto. (Il menu dell'icona resta chiaro in modalità scura, come molti menu classici di
  Windows.)
- **Raggiungere l'icona:** premi **Win + B**, scegli l'icona con i tasti freccia (apri le icone nascoste
  con **Invio** se serve), poi **Invio** apre la finestra, **Maiusc + F10** o il tasto Menu il menu. Ogni
  voce del menu ha una lettera sottolineata.
- **Testo, non solo colore:** lo stato nella finestra ha sempre un titolo a parole («In attesa di uno
  schermo»), il colore del suo badge lo ripete soltanto. Il menu dice a parole cosa è salvato («Salvata:
  Monitor = TV (duplicato)»), e un segno di spunta viene letto anche come «selezionato».
- **Nitido a ogni dimensione:** la finestra e il setup seguono il ridimensionamento di ogni monitor (dal
  100 % al 300 % e oltre) e restano nitidi quando vengono spostati su un monitor con un altro
  ridimensionamento.
- **Da destra a sinistra:** in arabo e in urdu la finestra e il setup sono rispecchiati, come fa Windows.
- **Nessun movimento se non lo vuoi:** con **Effetti di animazione** disattivati nelle impostazioni di
  Windows (Accessibilità → Effetti visivi), la finestra appare senza dissolvenza.
- **Nessuna fretta:** niente richiede una reazione rapida. I messaggi scompaiono da soli, ma quello che
  Display Warden ha fatto è scritto anche nel file di log.
- **Meno sorprese:** con **Mostra notifiche** disattivato, Display Warden lavora in silenzio e si fa
  sentire solo quando qualcosa va storto.
- **Riga di comando:** `--save` e `--restore` si possono mettere su un collegamento, una scorciatoia da
  tastiera o un tasto macro, così l'icona nell'area di notifica non serve affatto.
- **Lingue:** il programma segue la lingua di visualizzazione di Windows; il menu delle lingue nella
  finestra o `--lang` ne sceglie un'altra.
- **Installare senza finestra:** `DisplayWarden-<version>-setup.exe --quiet` installa con le impostazioni predefinite,
  `uninstall.exe --uninstall --quiet` lo rimuove (vedi il README).

## Limiti noti

- La finestra e il setup hanno i propri colori scuri: **non** passano a un tema a contrasto di Windows, e il
  loro testo cresce con il ridimensionamento del monitor ma non con l'impostazione separata **Dimensioni
  testo** di Windows. Il menu dell'icona e i messaggi fanno entrambe le cose, e tutto ciò che fa la finestra
  si può fare anche lì, tranne scegliere la lingua (per quello c'è `--lang`).
- L'icona stessa è piccola e mostra solo un'immagine; tieni il mouse sopra per vedere il nome e lo stato.
- Ripristinare una disposizione fa diventare neri gli schermi per un istante, come ogni modifica nelle
  impostazioni dello schermo. Non si può evitare; disattiva **Ripristina automaticamente** se ti dà
  fastidio e usa **Ripristina ora la disposizione** quando ti fa comodo.

## Segnalare una barriera

Se qualcosa è difficile o impossibile da usare per te, apri per favore una segnalazione con il modulo
[Accessibility barrier](https://github.com/Rheinwolf/display-warden/issues/new?template=accessibility.yml)
(segnala una barriera). Puoi scrivere nella tua lingua. Se puoi, dicci:

- cosa volevi fare, cosa hai provato e cosa è successo,
- quale parte: l'icona nell'area di notifica e il suo menu, la finestra, il setup o il programma di
  disinstallazione,
- la tua versione di Windows, il tuo ridimensionamento e la tua tecnologia assistiva con la sua versione,
- quanto è grave per te:
  - **Critical (critica):** non puoi usare Display Warden per il suo compito principale (salvare o
    ripristinare la disposizione, installarlo o rimuoverlo).
  - **Serious (seria):** funziona, ma solo con molta fatica o con un rimedio.
  - **Moderate (moderata):** è fastidioso o funziona in modo diverso in punti diversi.
  - **Minor (lieve):** ha poco effetto.

## Cosa succede dopo

- Ricevi una risposta entro pochi giorni. Display Warden è un progetto per hobby, quindi non possono essere
  ore.
- Le barriere critiche e serie vengono corrette prima delle nuove funzioni, di norma nella versione
  successiva. Se non è possibile, ricevi il motivo e un rimedio (spesso il menu dell'icona o la riga di
  comando).
- Potrebbe esserti chiesto di provare la correzione prima che la segnalazione venga chiusa.
- Ti ringraziamo, non ti interroghiamo: le segnalazioni sulle barriere sono competenza, non lamentele.

## Per chi contribuisce

Prima che una modifica alla finestra o al setup venga integrata:

- un passaggio solo con la tastiera: ogni controllo si raggiunge con **Tab** in un ordine sensato, la
  cornice del focus è visibile, **Esc** chiude;
- ogni controllo ha un testo che dice cosa fa, in tutte le lingue di [`src/strings.c`](../../src/strings.c);
- nessuno stato è mostrato solo con il colore;
- le immagini sono corrette al 100 % e al 200 % (`build/preview.exe build\preview 2`), e le finestre
  vere sono uguali alle immagini (`build/preview.exe --live`, eseguito anche da GitHub a ogni push).
