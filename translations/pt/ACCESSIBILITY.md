<!-- translation: ACCESSIBILITY.md aa57179b2ffeab7f -->
# Acessibilidade

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · **Português** · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Esta tradução foi feita com ajuda de IA. O [original em inglês](../../ACCESSIBILITY.md) é o que vale.

O Display Warden deve poder ser usado pelo maior número possível de pessoas. Esta página descreve o que ele
oferece hoje, quais são os limites conhecidos e como relatar uma barreira.

## O que ele faz

- **A janela e o instalador funcionam com o teclado:** **Tab** e **Shift + Tab** passam por todos os
  botões, chaves e links em uma ordem fixa, **Espaço** ou **Enter** aciona ou alterna, **Alt** mais a letra
  sublinhada funciona como em qualquer caixa de diálogo do Windows, e **Esc** fecha. Uma moldura dourada
  mostra onde você está assim que você usa o teclado.
- **Leitores de tela:** os botões, chaves e textos da janela e do instalador são controles reais do
  Windows por baixo do desenho, então o Narrador ou o NVDA leem os nomes deles, se uma chave está ligada ou
  desligada, e o texto de estado.
- **O menu e as notificações do próprio Windows:** o menu da bandeja e as mensagens são controles padrão do
  Windows, então leitores de tela os leem, e eles seguem o tamanho do texto e os temas de contraste do
  Windows. (O menu do ícone continua claro no modo escuro, como muitos menus clássicos do Windows.)
- **Chegar ao ícone:** pressione **Win + B**, escolha o ícone com as setas (abra os ícones ocultos com
  **Enter**, se precisar); depois **Enter** abre a janela, e **Shift + F10** ou a tecla de menu abre o menu.
  Cada item do menu tem uma letra sublinhada.
- **Texto, não só cor:** o estado na janela sempre tem um título em palavras ("Esperando uma tela"); a cor
  do selo apenas o repete. O menu diz em palavras o que está salvo ("Salvo: Monitor = TV (duplicado)"), e
  uma marca de seleção também é lida em voz alta como "marcado".
- **Nítido em qualquer tamanho:** a janela e o instalador seguem a escala de cada monitor (de 100 % a 300 %
  e mais) e continuam nítidos ao serem movidos para um monitor com outra escala.
- **Da direita para a esquerda:** em árabe e urdu a janela e o instalador são espelhados, como o Windows faz.
- **Sem movimento, se você não quiser:** com **Efeitos de animação** desativados nas configurações do
  Windows (Acessibilidade → Efeitos visuais), a janela aparece sem esmaecer.
- **Sem pressão de tempo:** nada exige uma reação rápida. As mensagens somem sozinhas, mas o que o
  Display Warden fez também fica escrito no arquivo de log.
- **Menos surpresas:** com **Mostrar notificações** desativado, o Display Warden trabalha em silêncio e só
  avisa quando algo dá errado.
- **Linha de comando:** `--save` e `--restore` podem ser colocados em um atalho, uma tecla de atalho ou uma
  tecla de macro, então o ícone da bandeja nem é necessário.
- **Idiomas:** o programa segue o idioma de exibição do Windows; o menu de idiomas na janela ou `--lang`
  escolhe outro.
- **Instalar sem a janela:** `DisplayWarden-setup.exe --quiet` instala com as configurações padrão,
  `uninstall.exe --uninstall --quiet` remove (veja o README).

## Limites conhecidos

- A janela e o instalador têm as próprias cores escuras: eles **não** passam para um tema de contraste do
  Windows, e o texto deles cresce com a escala do monitor, mas não com a configuração separada **Tamanho do
  texto** do Windows. O menu da bandeja e as mensagens fazem as duas coisas, e tudo o que a janela faz
  também pode ser feito ali, exceto escolher o idioma (para isso existe `--lang`).
- O ícone da bandeja é pequeno e só mostra uma imagem; passe o mouse sobre ele para ver o nome e o estado.
- Ao restaurar um layout, as telas ficam pretas por um instante, como em qualquer mudança nas configurações
  de vídeo. Isso não dá para evitar; desative **Restaurar automaticamente** se incomodar e use
  **Restaurar layout agora** quando for conveniente.

## Relatando uma barreira

Se algo for difícil ou impossível de usar para você, abra por favor um
[issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) e descreva o que você tentou e qual
tecnologia assistiva você usa. Relatos de acessibilidade são tratados como erros.
