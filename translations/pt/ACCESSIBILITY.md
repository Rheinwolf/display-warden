<!-- translation: ACCESSIBILITY.md 612d6b4b7deaa52f -->
# Acessibilidade

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · **Português** · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Esta tradução foi feita com ajuda de IA. O [original em inglês](../../ACCESSIBILITY.md) é o que vale.

O Display Warden deve poder ser usado por todos, também só com o teclado, com um leitor de tela, com escala
alta ou em um idioma da direita para a esquerda. Esta página diz o que ele oferece hoje, onde estão os seus
limites, como relatar uma barreira e o que acontece depois.

## Nosso compromisso

- Tudo o que o Display Warden faz pode ser feito só com o teclado, e você sempre vê onde está.
- Cada botão, chave e texto tem um nome que os leitores de tela conseguem ler, e cada estado é dito em
  palavras, nunca só por cor.
- Uma barreira é um erro. Barreiras que impedem você de usar o Display Warden são corrigidas antes de novos
  recursos.
- Quem relata uma barreira não precisa explicar um diagnóstico nem qualquer outra coisa pessoal.

Como referência usamos o WCAG 2.2 Nível AA, no que se aplica a um programa de desktop. Essa é a nossa meta,
não uma declaração verificada de conformidade.

## Ambientes compatíveis

- **Windows 10 e Windows 11**, 64 bits. O Display Warden é desenvolvido e testado no Windows 11.
- **Escala** de 100 % a 300 % e mais, por monitor.
- **Leitores de tela:** o Narrador e o NVDA devem funcionar, porque todos os controles são controles padrão
  do Windows por baixo do desenho. Ainda não são testados regularmente; o JAWS não é testado. Relatos
  ajudam muito.
- **Idiomas:** todos os 16 idiomas do programa; árabe e urdu da direita para a esquerda.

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
- **Instalar sem a janela:** `DisplayWarden-<version>-setup.exe --quiet` instala com as configurações padrão,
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

Se algo for difícil ou impossível de usar para você, abra por favor um issue com o formulário
**[Accessibility barrier](https://github.com/Rheinwolf/display-warden/issues/new?template=accessibility.yml)**
(relatar uma barreira). Você pode escrever no seu próprio idioma. Se puder, conte:

- o que você queria fazer, o que tentou e o que aconteceu,
- qual parte: o ícone da bandeja e o menu dele, a janela, o instalador ou o desinstalador,
- a sua versão do Windows, a sua escala e a sua tecnologia assistiva com a versão,
- quão grave é para você:
  - **Crítico:** você não consegue usar o Display Warden para a função principal (salvar ou restaurar o
    layout, instalá-lo ou removê-lo).
  - **Grave:** funciona, mas só com muito esforço ou uma solução alternativa.
  - **Moderado:** é incômodo ou funciona de forma diferente em lugares diferentes.
  - **Leve:** tem pouco efeito.

## O que acontece depois

- Você recebe uma resposta em alguns dias. O Display Warden é um projeto de hobby, então não dá para ser em
  horas.
- Barreiras críticas e graves são corrigidas antes de novos recursos, em regra na próxima versão. Se isso
  não for possível, você recebe o motivo e uma solução alternativa (muitas vezes o menu da bandeja ou a
  linha de comando).
- Podem pedir que você teste a correção antes de o issue ser fechado.
- Você recebe um agradecimento, não um interrogatório: relatos sobre barreiras são conhecimento de
  especialista, não reclamações.

## Para quem contribui

Antes de uma mudança na janela ou no instalador ser integrada:

- uma passada só com o teclado: todo controle pode ser alcançado com **Tab** em uma ordem sensata, a moldura
  de foco é visível, **Esc** fecha;
- todo controle tem um texto que diz o que ele faz, em todos os idiomas de [`src/strings.c`](../../src/strings.c);
- nenhum estado é mostrado só por cor;
- as imagens ficam corretas a 100 % e a 200 % (`build/preview.exe build\preview 2`), e as janelas reais
  ficam iguais às imagens (`build/preview.exe --live`, também executado pelo GitHub a cada push).
