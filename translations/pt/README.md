<!-- translation: README.md f2afd3d2c1f3562e -->
<img src="../../res/app.ico" width="64" alt="Ícone do Display Warden">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · **Português** · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · [Italiano](../it/README.md) · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> Esta tradução foi feita com ajuda de IA. O [original em inglês](../../README.md) é o que vale.

**Version 0.2.2** · Licença MIT · [Changelog](../../CHANGELOG.md) · [Segurança](SECURITY.md) · [Contribuindo](CONTRIBUTING.md) · [Acessibilidade](ACCESSIBILITY.md) · [Wiki](../../wiki/pt/Home-pt.md)

Um pequeno programa da área de notificação do Windows que lembra o layout das suas telas, espelhamento
incluído, e o coloca de volta quando um monitor ou uma TV que estava desligado volta a ser ligado.

<img src="../../docs/window.png" width="480" alt="A janela do Display Warden: o layout salvo como um pequeno mapa das telas, o estado, três chaves e os botões Salvar de novo e Restaurar agora">

> [!NOTE]
> **Versão inicial.** A lógica é coberta por testes automáticos, mas até agora só foi experimentada em
> poucas configurações reais. Se algo não funcionar na sua, [abra um issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)
> com as linhas do arquivo de log.

## O problema

Você tem um monitor espelhado em uma TV e talvez um segundo monitor ao lado. Você desliga o monitor para
jogar na TV, ou a TV para trabalhar na mesa. No momento em que uma tela é desligada, ela para de enviar o
sinal de *hot-plug*, o Windows acha que ela foi desconectada e reorganiza a área de trabalho: espelhamento
desativado, outra tela principal, janelas movidas. Ligue a tela de novo e o layout continua quebrado.

Nenhum programa consegue impedir o Windows de reagir, porque a própria tela diz "não estou mais aqui". O
Display Warden arruma depois: assim que todas as telas do layout salvo voltam, ele define o layout salvo de
novo. Se você quer que o Windows nem perceba, veja [Sem nenhum software](#sem-nenhum-software).

## Como usar

1. Baixe o `DisplayWarden-<version>-setup.exe` da [versão mais recente](https://github.com/Rheinwolf/display-warden/releases/latest).
   O Windows SmartScreen pode avisar você porque o programa não tem assinatura de código: escolha
   **Mais informações → Executar assim mesmo**. A versão publicada lista as somas de verificação SHA256,
   para você conferir se o seu download é o que foi compilado a partir deste repositório (veja
   [SECURITY.md](SECURITY.md)).
2. O instalador mostra onde vai instalar (só para a sua conta do Windows: sem direitos de administrador,
   sem .NET, sem internet) e três chaves: **Iniciar com o Windows**, **Entrada no menu Iniciar** e
   **Atalho na área de trabalho**. Clique em **Instalar** e depois em **Iniciar o Display Warden**.
3. A janela do Display Warden abre, e um ícone com duas telas aparece na área de notificação, no canto
   inferior direito (talvez atrás de **^**).
4. Ligue todas as telas e configure-as do jeito que quiser nas configurações de vídeo do Windows.
5. Clique em **Salvar layout** na janela.

<img src="../../docs/setup.png" width="480" alt="O instalador: a pasta de instalação, as chaves Iniciar com o Windows, Entrada no menu Iniciar e Atalho na área de trabalho, e o botão Instalar">

Você também pode pular o instalador: o `DisplayWarden-<version>-portable.exe` da mesma versão publicada é o programa sozinho.
Coloque-o em uma pasta que fique ali, por exemplo `C:\Tools`, e inicie-o; **Iniciar com o Windows** passa a
ser uma chave na janela.

Daí em diante:

- Uma tela é desligada: o Display Warden espera e não muda nada enquanto faltar uma tela do layout salvo.
- A tela é ligada de novo: cerca de 3 segundos depois o layout salvo é definido novamente. Uma piscada rápida é normal.
- Você mesmo muda o layout enquanto todas as telas estão ligadas (gira uma tela, outra resolução, Win+P): isso
  também é desfeito, e uma notificação avisa. Clique nela para manter a sua mudança com um clique, ou para
  pausar o Display Warden enquanto muda mais.
- Você mudou o layout enquanto o Display Warden não estava rodando: no próximo início o layout salvo é colocado
  de volta, e a notificação oferece do mesmo jeito manter o seu.
- Um jogo em tela cheia exclusiva muda a resolução: o Display Warden não mexe nisso até o jogo terminar.

## A janela

Um clique no ícone ou em uma das notificações dele abre a janela; iniciar o Display Warden uma segunda vez
faz o mesmo. Ela mostra:

- **O layout salvo** como um pequeno mapa das telas, com a data em que foi salvo e **Salvar de novo**.
- **O estado:** tudo como salvo, esperando uma tela, algo difere, em pausa ou um erro. Mensagens como
  "Layout das telas restaurado" aparecem aqui enquanto a janela está aberta.
- **Três chaves:** restaurar automaticamente, mostrar notificações, iniciar com o Windows.
- **Abrir arquivo de log**, **Restaurar agora**, um menu de idiomas (lembrado para a próxima vez) e um link
  para esta página.
- Depois que uma mudança sua foi desfeita: **Manter minha mudança** a define de novo e a salva; **Pausar**
  para de vigiar enquanto você muda mais, e então **Salvar novo layout** a salva e a vigilância recomeça, ou
  **Cancelar** traz o layout salvo de volta.

Fechar a janela (**×**, Esc ou Alt+F4) só a esconde: o Display Warden continua vigiando na área de
notificação. Para sair, clique com o botão direito no ícone → **Sair**.

## O menu

Clique com o botão direito no ícone (ou selecione-o com o teclado e pressione Shift+F10 ou a tecla de menu).

| Item | O que faz |
|---|---|
| **Abrir o Display Warden** | Abre a janela. Um clique no ícone faz o mesmo. |
| **Salvar layout atual** | Lembra o layout como está agora, substituindo o antigo. |
| **Restaurar layout agora** | Define o layout salvo imediatamente. Um clique duplo no ícone faz o mesmo. |
| **Restaurar automaticamente** | Desativado = pausado. Útil se você quiser um layout diferente por um tempo. |
| **Mostrar notificações** | Liga ou desliga as pequenas mensagens "Layout das telas restaurado". Os erros sempre são mostrados. |
| **Iniciar com o Windows** | Inicia o Display Warden quando você entra no Windows (apenas para o seu usuário). |
| **Abrir arquivo de log** | O que o Display Warden viu e fez, com a hora. Anexe-o aos relatórios de erro. |
| **Abrir pasta de dados** | `%APPDATA%\DisplayWarden`, com o layout salvo e o log. |

Enquanto a restauração automática estiver ativada e todas as telas estiverem presentes, **toda** mudança no
layout é desfeita, inclusive as suas: o Display Warden não tem como saber quem a fez. Mas ele avisa isso em
uma notificação; clique nela e escolha **Manter minha mudança**. Ou faça a mudança e depois use
**Salvar layout atual** de novo.

## O que ele salva e restaura

Quais telas estão ligadas, quais espelham quais, a posição de cada tela, a resolução, a taxa de atualização,
a rotação e a tela principal. Ele **não** mexe em HDR, configurações de cor, escala (DPI) nem na posição das
suas janelas.

As telas são reconhecidas pela placa de vídeo e pela porta em que estão conectadas, não pelo nome. Uma tela
movida para outra porta conta como uma tela diferente: salve o layout de novo depois de mudar os cabos.

## Linha de comando

| Comando | O que faz |
|---|---|
| `DisplayWarden.exe --save` | Salva o layout atual e fecha. |
| `DisplayWarden.exe --restore` | Define o layout salvo uma vez e fecha (código de saída 0 = concluído). |
| `DisplayWarden.exe --lang de` | Inicia em outro idioma que não o do Windows (ou o escolhido na janela). |
| `DisplayWarden.exe --autostart` | Inicia na área de notificação sem abrir a janela. **Iniciar com o Windows** usa isto. |
| `DisplayWarden-<version>-setup.exe --quiet` | Instala sem janela (código de saída 0 = concluído). Acrescente `--dir <pasta>`, `--no-startup`, `--no-menu`, `--desktop` ou `--lang <código>` conforme precisar. |
| `uninstall.exe --uninstall --quiet` | Na pasta de instalação: remove o Display Warden sem janela. Acrescente `--purge` para apagar também o layout salvo e o log. |

## Sem nenhum software

Não dá para mandar o Windows ignorar uma tela que foi desligada, mas a tela ou um pequeno adaptador podem
manter vivo o sinal de hot-plug:

- **O menu da própria tela:** muitos monitores têm uma opção como *Deep Sleep*, *Auto standby* ou
  *economia de energia DP/HDMI*. **Desativá-la** muitas vezes mantém a tela visível para o Windows enquanto
  ela está desligada.
- **Um emulador de EDID** (também chamado de *HDMI dummy* ou *bloqueador de hot-plug*): um pequeno adaptador
  entre o PC e a tela que sempre avisa ao PC "há uma tela aqui". Assim o Windows nunca reorganiza nada.

O Display Warden funciona bem junto com qualquer um dos dois.

## Ferramentas semelhantes

| Ferramenta | Restaura sozinha | Espelhamento |
|---|---|---|
| [MonitorAnchor](https://github.com/guscatalano/MonitorAnchor) | sim | não |
| [DisplayMagician](https://github.com/terrymacdonald/DisplayMagician) | não, por atalho | sim |
| [Monitor Profile Switcher](https://monitorswitcher.sourceforge.io/) | não, por clique | não mencionado |
| [NirSoft MultiMonitorTool](https://www.nirsoft.net/utils/multi_monitor_tool.html) | não, por comando | não |
| [DisplayFusion](https://www.displayfusion.com/) (pago) | com gatilhos | sim |

O Display Warden existe porque nenhuma delas fazia as duas coisas na configuração para a qual ele foi escrito.

## Privacidade

O Display Warden não envia nada para lugar nenhum e não faz conexões de rede, e o instalador também não. Ele
lê o layout das telas do Windows e grava dois arquivos em `%APPDATA%\DisplayWarden`: o layout salvo e um log.
As configurações dele, inclusive o idioma escolhido na janela, ficam no registro em
`HKEY_CURRENT_USER\Software\DisplayWarden`, e a entrada de inicialização automática em
`...\CurrentVersion\Run`.

O instalador coloca o programa e o `uninstall.exe` em `%LOCALAPPDATA%\Programs\Display Warden` (ou na pasta
que você escolheu), os atalhos que você escolheu no menu Iniciar e na área de trabalho, e a entrada de
**Configurações → Aplicativos** em `HKEY_CURRENT_USER\...\CurrentVersion\Uninstall\DisplayWarden`. Tudo isso
pertence apenas à sua conta do Windows.

## Como remover

**Instalado com o instalador:** Configurações → Aplicativos → Aplicativos instalados → Display Warden →
**Desinstalar**. O desinstalador remove o programa, os atalhos e a entrada de inicialização automática;
marque **Apagar também o layout salvo e o arquivo de log** para não deixar nada para trás.

**Só o exe:** clique com o botão direito → desative **Iniciar com o Windows** → **Sair**. Depois apague o exe
e a pasta `%APPDATA%\DisplayWarden`. A única coisa que sobra é a chave de configurações mencionada acima, que
você pode apagar com o Editor do Registro.

## Estatísticas do projeto

O tamanho que o Display Warden alcançou está no [README em inglês](../../README.md#project-statistics)
(os números são mantidos atualizados automaticamente lá).

## Compilando por conta própria

Veja [CONTRIBUTING.md](CONTRIBUTING.md#compilando). Resumindo: `sh build.sh` com MinGW-w64.
