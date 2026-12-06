<!-- translation: Troubleshooting.md 3a3e48b7be534697 -->
# Risoluzione dei problemi

<!-- languages -->
[English](Troubleshooting) · [简体中文](Troubleshooting-zh-Hans) · [हिन्दी](Troubleshooting-hi) · [Español](Troubleshooting-es) · [العربية](Troubleshooting-ar) · [Français](Troubleshooting-fr) · [বাংলা](Troubleshooting-bn) · [Português](Troubleshooting-pt) · [Русский](Troubleshooting-ru) · [Bahasa Indonesia](Troubleshooting-id) · [اردو](Troubleshooting-ur) · [Deutsch](Troubleshooting-de) · [日本語](Troubleshooting-ja) · **Italiano** · [Polski](Troubleshooting-pl) · [Nederlands](Troubleshooting-nl)
<!-- /languages -->

> [!NOTE]
> Questa traduzione è stata realizzata con l'aiuto dell'IA. Fa fede l'[originale inglese](Troubleshooting).

La maggior parte delle risposte è nel log: clic destro sull'icona nell'area di notifica →
**Apri il file di log**. Ogni riga inizia con l'ora, quindi cerca il momento in cui è successo.

## Non succede nulla quando lo schermo torna acceso

- L'icona c'è e dice *Monitoraggio attivo* quando ci passi sopra con il mouse? *In pausa* significa che
  **Ripristina automaticamente** è disattivato.
- Il log mostra `Event: display changed` in quel momento? Se no, Windows non ha segnalato alcuna modifica.
  Prova **Ripristina ora la disposizione**.
- Il log dice `Layout differs (attempt 3)` e poi più nulla: tre tentativi non hanno tenuto, quindi Display
  Warden aspetta la prossima modifica degli schermi collegati. Le righe `is:` e `should be:` mostrano cosa
  è diverso, e `SetDisplayConfig:` mostra cosa ha risposto Windows.

## «Non tutti gli schermi sono presenti»

Windows non vede uno schermo della disposizione salvata. Con un ricevitore AV in mezzo, il ricevitore può
aver bisogno di qualche secondo in più del televisore. Se lo schermo è davvero acceso ma continua a
mancare, salva di nuovo la disposizione: potrebbe essere collegato a una porta diversa da prima.

## «Ripristino non riuscito»

Cerca la riga `SetDisplayConfig:` nel log. Risposte comuni:

| Numero | Significato | Cosa fare |
|---|---|---|
| 87 | Windows non accetta la disposizione così com'è | Salva di nuovo la disposizione con tutti gli schermi accesi |
| 31 | Il driver grafico l'ha rifiutata | Aggiorna il driver, poi salva di nuovo |
| 5 | Accesso negato | Succede nella schermata di blocco o in una sessione Desktop remoto; viene riprovato quando torni |

`A graphics card of the saved layout is not there` significa che la scheda grafica è stata sostituita o
spostata in un altro slot: salva di nuovo la disposizione.

## Lo schermo sfarfalla quando la disposizione viene ripristinata

È normale, la stessa cosa succede quando cambi la disposizione nelle impostazioni di Windows. Succede una
volta per ripristino, al massimo 3 volte di fila.

## Windows SmartScreen o il mio antivirus mi avvisa riguardo all'exe

L'exe non è firmato, quindi Windows non lo conosce ancora. Controlla il checksum SHA256 con quello della
release (vedi SECURITY.md) e scegli **Ulteriori informazioni → Esegui comunque**.

## Ancora bloccato?

Apri una [segnalazione](https://github.com/Rheinwolf/display-warden/issues/new/choose) con il modulo per i
bug e incolla le righe del log.
