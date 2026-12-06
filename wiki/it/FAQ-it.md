<!-- translation: FAQ.md a1041899bc1b3f73 -->
# FAQ

<!-- languages -->
[English](FAQ) · [简体中文](FAQ-zh-Hans) · [हिन्दी](FAQ-hi) · [Español](FAQ-es) · [العربية](FAQ-ar) · [Français](FAQ-fr) · [বাংলা](FAQ-bn) · [Português](FAQ-pt) · [Русский](FAQ-ru) · [Bahasa Indonesia](FAQ-id) · [اردو](FAQ-ur) · [Deutsch](FAQ-de) · [日本語](FAQ-ja) · **Italiano** · [Polski](FAQ-pl) · [Nederlands](FAQ-nl)
<!-- /languages -->

> [!NOTE]
> Questa traduzione è stata realizzata con l'aiuto dell'IA. Fa fede l'[originale inglese](FAQ).

## Perché Display Warden non può impedire a Windows di riorganizzare tutto fin dall'inizio?

Perché è lo schermo a dire a Windows che non c'è più. Uno schermo spento interrompe il suo segnale
*hot-plug* (su HDMI è un solo pin, il pin 19), e per Windows questo equivale esattamente a staccare il
cavo. Non esiste alcuna impostazione di Windows né chiave di registro per ignorarlo. Quello che aiuta è
tenere vivo il segnale: disattiva *Deep Sleep* o simili nel menu dello schermo, oppure usa un emulatore
EDID. Vedi la sezione «Senza alcun software» del README.

## Uno dei miei schermi si può spegnere senza problemi, un altro no. Perché?

Gli schermi differiscono per quanto siano davvero «spenti». Alcuni tengono sveglia l'elettronica e restano
visibili a Windows, altri si staccano del tutto. Un monitor dietro un ricevitore AV può persino restare
visibile quando è spento, perché il ricevitore risponde al suo posto.

## Cambia la mia disposizione mentre uno schermo è spento?

No. Finché manca uno schermo della disposizione salvata, Display Warden aspetta e non cambia nulla. La
disposizione di Windows resta com'è finché lo schermo non torna.

## Ho cambiato la disposizione di proposito e Display Warden l'ha rimessa com'era.

È proprio per questo che esiste: non può sapere se la disposizione l'hai cambiata tu o Windows. Però te lo
dice con una notifica. Fai clic sulla notifica, poi **Mantieni la modifica** reimposta la tua modifica e la
salva. Per più modifiche di fila, scegli **Pausa**, sistema tutto, poi **Salva la nuova disposizione**. Puoi
anche salvare la nuova disposizione dal menu (clic destro → **Salva la disposizione attuale**) oppure
disattivare per un po' **Ripristina automaticamente**.
La stessa offerta arriva quando Display Warden si avvia e trova una disposizione che hai cambiato mentre non
era in esecuzione.

## Posso avere disposizioni diverse, per esempio una per giocare sul televisore?

Non ancora; è una buona idea per una versione futura. Nel frattempo: `DisplayWarden.exe --save` e
`--restore` su collegamenti, oppure un secondo strumento come DisplayMagician per profili per gioco.

## Servono diritti di amministratore o Internet?

No e no.

## Funziona anche con grafica AMD e Intel, non solo NVIDIA?

Usa solo le funzioni di visualizzazione di Windows, che funzionano allo stesso modo per ogni scheda grafica.
Finora è stato provato soprattutto con NVIDIA.

## Rallenta il mio PC o i giochi?

No. Dorme finché Windows non segnala una modifica dello schermo e controlla la disposizione una volta ogni
15 secondi come rete di sicurezza, il che richiede una frazione di millisecondo.
