<!-- translation: README.md b92deb6755f372ac -->
<img src="../../res/app.ico" width="64" alt="Ícone do Display Warden">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · **Português** · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · [Italiano](../it/README.md) · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> Esta tradução foi feita com ajuda de IA. O [original em inglês](../../README.md) é o que vale.

**Version 0.0.2** · Licença MIT · [Changelog](../../CHANGELOG.md) · [Segurança](SECURITY.md) · [Contribuindo](CONTRIBUTING.md) · [Acessibilidade](ACCESSIBILITY.md) · [Wiki](../../wiki/pt/Home-pt.md)

Um pequeno programa da área de notificação do Windows que lembra o layout das suas telas, espelhamento
incluído, e o coloca de volta quando um monitor ou uma TV que estava desligado volta a ser ligado.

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

1. Baixe o `DisplayWarden.exe` da [versão mais recente](https://github.com/Rheinwolf/display-warden/releases/latest)
   e coloque-o em uma pasta que fique ali, por exemplo `C:\Tools`. Sem instalação, sem .NET, sem
   direitos de administrador.
2. Inicie o programa. O Windows SmartScreen pode avisar você porque o exe não tem assinatura de código:
   escolha **Mais informações → Executar assim mesmo**. A versão publicada lista a soma de verificação
   SHA256 do exe, para você conferir se o seu download é o que foi compilado a partir deste repositório
   (veja [SECURITY.md](SECURITY.md)).
3. Um ícone com duas telas aparece na área de notificação, no canto inferior direito (talvez atrás de **^**).
4. Ligue todas as telas e configure-as do jeito que quiser nas configurações de vídeo do Windows.
5. Clique com o botão direito no ícone → **Salvar layout atual**.
6. Clique com o botão direito → **Iniciar com o Windows**, se quiser.

Daí em diante:

- Uma tela é desligada: o Display Warden espera e não muda nada enquanto faltar uma tela do layout salvo.
- A tela é ligada de novo: cerca de 3 segundos depois o layout salvo é definido novamente. Uma piscada rápida é normal.
- Algo mais difere enquanto todas as telas estão presentes (por exemplo, um jogo mudou o layout): isso também é desfeito.

## O menu

| Item | O que faz |
|---|---|
| **Salvar layout atual** | Lembra o layout como está agora, substituindo o antigo. |
| **Restaurar layout agora** | Define o layout salvo imediatamente. Um clique duplo no ícone faz o mesmo. |
| **Restaurar automaticamente** | Desativado = pausado. Útil se você quiser um layout diferente por um tempo. |
| **Mostrar notificações** | Liga ou desliga as pequenas mensagens "Layout das telas restaurado". Os erros sempre são mostrados. |
| **Iniciar com o Windows** | Inicia o Display Warden quando você entra no Windows (apenas para o seu usuário). |
| **Abrir arquivo de log** | O que o Display Warden viu e fez, com a hora. Anexe-o aos relatórios de erro. |
| **Abrir pasta de dados** | `%APPDATA%\DisplayWarden`, com o layout salvo e o log. |

Enquanto a restauração automática estiver ativada e todas as telas estiverem presentes, **toda** mudança no
layout é desfeita, inclusive as suas. Para manter uma mudança: faça-a e depois use **Salvar layout atual** de novo.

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
| `DisplayWarden.exe --lang de` | Inicia em outro idioma que não o do Windows. |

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

O Display Warden não envia nada para lugar nenhum e não faz conexões de rede. Ele lê o layout das telas do
Windows e grava dois arquivos em `%APPDATA%\DisplayWarden`: o layout salvo e um log. As configurações dele
ficam no registro em `HKEY_CURRENT_USER\Software\DisplayWarden`, e a entrada de inicialização automática em
`...\CurrentVersion\Run`.

## Como remover

Clique com o botão direito → desative **Iniciar com o Windows** → **Sair**. Depois apague o exe e a pasta
`%APPDATA%\DisplayWarden`. A única coisa que sobra é a chave de configurações mencionada acima, que você
pode apagar com o Editor do Registro.

## Estatísticas do projeto

O tamanho que o Display Warden alcançou está no [README em inglês](../../README.md#project-statistics)
(os números são mantidos atualizados automaticamente lá).

## Compilando por conta própria

Veja [CONTRIBUTING.md](CONTRIBUTING.md#compilando). Resumindo: `sh build.sh` com MinGW-w64.
