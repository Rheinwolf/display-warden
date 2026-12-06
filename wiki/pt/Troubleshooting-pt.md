<!-- translation: Troubleshooting.md 3a3e48b7be534697 -->
# Solução de problemas

<!-- languages -->
[English](Troubleshooting) · [简体中文](Troubleshooting-zh-Hans) · [हिन्दी](Troubleshooting-hi) · [Español](Troubleshooting-es) · [العربية](Troubleshooting-ar) · [Français](Troubleshooting-fr) · [বাংলা](Troubleshooting-bn) · **Português** · [Русский](Troubleshooting-ru) · [Bahasa Indonesia](Troubleshooting-id) · [اردو](Troubleshooting-ur) · [Deutsch](Troubleshooting-de) · [日本語](Troubleshooting-ja) · [Italiano](Troubleshooting-it) · [Polski](Troubleshooting-pl) · [Nederlands](Troubleshooting-nl)
<!-- /languages -->

> [!NOTE]
> Esta tradução foi feita com ajuda de IA. O [original em inglês](Troubleshooting) é o que vale.

A maioria das respostas está no log: clique com o botão direito no ícone da bandeja →
**Abrir arquivo de log**. Cada linha começa com a hora, então procure o momento em que aconteceu.

## Nada acontece quando a tela volta

- O ícone está lá e diz *Monitorando* quando você passa o mouse sobre ele? *Pausado* significa que
  **Restaurar automaticamente** está desativado.
- O log mostra `Event: display changed` nesse horário? Se não, o Windows não informou nenhuma mudança.
  Tente **Restaurar layout agora**.
- O log diz `Layout differs (attempt 3)` e depois nada: três tentativas não se mantiveram, então o
  Display Warden espera a próxima mudança nas telas conectadas. As linhas `is:` e `should be:` mostram o que
  é diferente, e `SetDisplayConfig:` mostra o que o Windows respondeu.

## "Nem todas as telas estão presentes"

O Windows não vê uma tela do layout salvo. Com um receiver AV no meio, o receiver pode precisar de alguns
segundos a mais do que a TV. Se a tela está mesmo ligada e mesmo assim falta, salve o layout de novo: ela
pode estar conectada a uma porta diferente da de antes.

## "Não foi possível restaurar"

Procure a linha `SetDisplayConfig:` no log. Respostas comuns:

| Número | Significado | O que fazer |
|---|---|---|
| 87 | O Windows não aceita o layout como está | Salve o layout de novo com todas as telas ligadas |
| 31 | O driver de vídeo recusou | Atualize o driver e salve de novo |
| 5 | Acesso negado | Acontece na tela de bloqueio ou em uma sessão de Área de Trabalho Remota; é tentado de novo quando você volta |

`A graphics card of the saved layout is not there` significa que a placa de vídeo foi trocada ou movida para
outro slot: salve o layout de novo.

## A tela pisca quando o layout é restaurado

Isso é normal, o mesmo acontece quando você muda o layout nas configurações do Windows. Acontece uma vez por
restauração, no máximo 3 vezes seguidas.

## O Windows SmartScreen ou o meu antivírus avisa sobre o exe

O exe não tem assinatura de código, então o Windows ainda não o conhece. Confira a soma de verificação SHA256
com a da versão publicada (veja SECURITY.md) e escolha **Mais informações → Executar assim mesmo**.

## Ainda travado?

Abra um [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) com o formulário de relatório
de erro e cole as linhas do log.
