<!-- translation: ACCESSIBILITY.md 05662709cde6a27b -->
# Accessibilità

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · **Italiano** · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Questa traduzione è stata realizzata con l'aiuto dell'IA. Fa fede l'[originale inglese](../../ACCESSIBILITY.md).

Display Warden dovrebbe poter essere usato dal maggior numero possibile di persone. Questa pagina descrive
cosa supporta oggi, quali sono i suoi limiti noti e come segnalare una barriera.

## Cosa fa

- **Menu e notifiche proprie di Windows:** il menu dell'area di notifica e i messaggi sono elementi
  standard di Windows, quindi gli screen reader come l'Assistente vocale o NVDA li leggono, e seguono la
  dimensione del testo di Windows e i temi a contrasto. (Il menu resta chiaro in modalità scura, come molti
  menu classici di Windows.)
- **Tastiera:** ogni voce del menu ha una lettera sottolineata. Per raggiungere l'icona senza mouse,
  premi **Win + B**, scegli l'icona con i tasti freccia (apri le icone nascoste con **Invio** se serve) e
  premi **Invio**, **Maiusc + F10** o il tasto Menu.
- **Testo, non solo simboli:** il menu dice a parole cosa è salvato («Salvata: Monitor = TV (duplicato)»),
  e un segno di spunta accanto a una voce viene letto anche come «selezionato».
- **Nessuna fretta:** niente richiede una reazione rapida. I messaggi scompaiono da soli, ma quello che
  Display Warden ha fatto è scritto anche nel file di log.
- **Meno sorprese:** con **Mostra notifiche** disattivato, Display Warden lavora in silenzio e si fa
  sentire solo quando qualcosa va storto.
- **Riga di comando:** `--save` e `--restore` si possono mettere su un collegamento, una scorciatoia da
  tastiera o un tasto macro, così l'icona nell'area di notifica non serve affatto.
- **Lingue:** il programma segue la lingua di visualizzazione di Windows; `--lang` ne sceglie un'altra.

## Limiti noti

- L'icona stessa è piccola e mostra solo un'immagine; tieni il mouse sopra per vedere il nome e lo stato.
- Ripristinare una disposizione fa diventare neri gli schermi per un istante, come ogni modifica nelle
  impostazioni dello schermo. Non si può evitare; disattiva **Ripristina automaticamente** se ti dà
  fastidio e usa **Ripristina ora la disposizione** quando ti fa comodo.

## Segnalare una barriera

Se qualcosa è difficile o impossibile da usare per te, apri per favore una
[segnalazione](https://github.com/Rheinwolf/display-warden/issues/new/choose) e descrivi cosa hai provato
e quale tecnologia assistiva usi. Le segnalazioni di accessibilità vengono trattate come errori.
