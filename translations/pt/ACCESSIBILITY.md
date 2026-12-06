<!-- translation: ACCESSIBILITY.md 05662709cde6a27b -->
# Acessibilidade

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · **Português** · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Esta tradução foi feita com ajuda de IA. O [original em inglês](../../ACCESSIBILITY.md) é o que vale.

O Display Warden deve poder ser usado pelo maior número possível de pessoas. Esta página descreve o que ele
oferece hoje, quais são os limites conhecidos e como relatar uma barreira.

## O que ele faz

- **O menu e as notificações do próprio Windows:** o menu da bandeja e as mensagens são controles padrão do
  Windows, então leitores de tela como o Narrador ou o NVDA os leem, e eles seguem o tamanho do texto e os
  temas de contraste do Windows. (O menu continua claro no modo escuro, como muitos menus clássicos do Windows.)
- **Teclado:** cada item do menu tem uma letra sublinhada. Para chegar ao ícone sem mouse, pressione
  **Win + B**, escolha o ícone com as setas (abra os ícones ocultos com **Enter**, se precisar) e
  pressione **Enter**, **Shift + F10** ou a tecla de menu.
- **Texto, não só símbolos:** o menu diz em palavras o que está salvo ("Salvo: Monitor = TV (duplicado)"),
  e uma marca de seleção ao lado de um item também é lida em voz alta como "marcado".
- **Sem pressão de tempo:** nada exige uma reação rápida. As mensagens somem sozinhas, mas o que o
  Display Warden fez também fica escrito no arquivo de log.
- **Menos surpresas:** com **Mostrar notificações** desativado, o Display Warden trabalha em silêncio e só
  avisa quando algo dá errado.
- **Linha de comando:** `--save` e `--restore` podem ser colocados em um atalho, uma tecla de atalho ou uma
  tecla de macro, então o ícone da bandeja nem é necessário.
- **Idiomas:** o programa segue o idioma de exibição do Windows; `--lang` escolhe outro.

## Limites conhecidos

- O ícone da bandeja é pequeno e só mostra uma imagem; passe o mouse sobre ele para ver o nome e o estado.
- Ao restaurar um layout, as telas ficam pretas por um instante, como em qualquer mudança nas configurações
  de vídeo. Isso não dá para evitar; desative **Restaurar automaticamente** se incomodar e use
  **Restaurar layout agora** quando for conveniente.

## Relatando uma barreira

Se algo for difícil ou impossível de usar para você, abra por favor um
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) e descreva o que você tentou e qual
tecnologia assistiva você usa. Relatos de acessibilidade são tratados como erros.
