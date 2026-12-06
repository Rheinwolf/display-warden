<!-- translation: CONTRIBUTING.md 6dc0f0f6e7b44021 -->
# Contribuindo

<!-- languages -->
[English](../../CONTRIBUTING.md) · [简体中文](../zh-Hans/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [বাংলা](../bn/CONTRIBUTING.md) · **Português** · [Русский](../ru/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [اردو](../ur/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md)
<!-- /languages -->

> [!NOTE]
> Esta tradução foi feita com ajuda de IA. O [original em inglês](../../CONTRIBUTING.md) é o que vale.

Obrigado por querer ajudar! O Display Warden é um pequeno projeto de hobby, então todo relatório de erro,
correção de tradução e ideia é bem-vindo.

Por favor, siga o [Código de Conduta](CODE_OF_CONDUCT.md) em issues, discussões e pull requests.

## Relatando erros

Abra um [issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) com o formulário
**Bug report** e informe:

- a versão do Display Warden (ao lado do título na janela, ou passe o mouse sobre o ícone da bandeja),
- se você a instalou com o instalador ou usa o `DisplayWarden-<version>-portable.exe` sozinho,
- a sua versão do Windows e a sua placa de vídeo,
- as suas telas e como estão conectadas (por exemplo, "monitor 4K por DisplayPort, TV por um receiver AV via HDMI"),
- o que você fez, o que aconteceu e o que você esperava; uma captura de tela ajuda quando algo parece errado,
- as linhas do arquivo de log (**Abrir arquivo de log** na janela, ou clique com o botão direito no ícone → **Abrir arquivo de log**).

Algo difícil ou impossível de usar, por exemplo com o teclado ou um leitor de tela, vai no formulário
**Accessibility barrier** (relatar uma barreira); veja [ACCESSIBILITY.md](ACCESSIBILITY.md). Todos os
formulários podem ser preenchidos no seu próprio idioma.

> [!NOTE]
> O log contém os nomes das suas telas e os caminhos de dispositivo da sua placa de vídeo, nada
> pessoal. Mesmo assim, dê uma olhada antes de publicá-lo.

Problemas de segurança vão pelo caminho privado descrito em [SECURITY.md](SECURITY.md), não por um issue público.

## Traduções

O programa fala o idioma do Windows, com o inglês como alternativa. Todos os textos dele estão em
[`src/strings.c`](../../src/strings.c), um bloco por idioma, com o inglês primeiro como referência:

- Mantenha todos os textos. Um que faltar volta para o inglês, e a verificação abaixo falha.
- Mantenha os marcadores de posição (`%s`) exatamente como estão, na mesma ordem.
- Mantenha o `&` que marca a letra do menu e escolha uma letra que seja única dentro do menu.
- Escreva letras fora do ASCII como sequências `\x` (`\x00e4` para ä), para que o arquivo continue sendo
  ASCII puro. Uma letra ou um dígito logo depois de uma sequência deve começar um novo pedaço de string:
  `L"\x00e4" L"hle"`.
- Use as palavras que o próprio Windows usa nas configurações de vídeo no seu idioma.

### A documentação

O README, este arquivo, [SECURITY.md](SECURITY.md), [ACCESSIBILITY.md](ACCESSIBILITY.md),
[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) e as páginas do wiki em [`wiki/`](../../wiki) estão traduzidos. As
traduções foram feitas com ajuda de IA, e o inglês continua sendo a versão principal. As traduções dos
documentos ficam em [`translations/`](..), uma pasta por idioma, com os mesmos nomes de arquivo do inglês.
As páginas do wiki de um idioma ficam em `wiki/<code>/` e terminam com o código dele, por exemplo
`FAQ-de.md`.

- Corrija uma tradução com um pull request que altere apenas esse arquivo.
- Deixe a primeira linha (`<!-- translation: ... -->`), a barra de idiomas e os links como estão.
- A primeira linha contém uma soma de verificação do texto em inglês a partir do qual a tradução foi feita.
  Quando o texto em inglês muda, a verificação abaixo falha até que todas as traduções o acompanhem, então
  elas não ficam para trás. Se você mudar um documento em inglês, diga isso no seu pull request; você não
  precisa traduzi-lo.
- Issues, discussões e pull requests podem ser escritos no seu próprio idioma.

## Código

O programa inteiro é C puro com a API do Windows, sem frameworks e sem outras bibliotecas. As janelas são
desenhadas com GDI+, que faz parte do Windows:

| Arquivo | O que há nele |
|---|---|
| [`src/topology.c`](../../src/topology.c) | O layout como dados: comparar, descrever, verificar quais telas estão presentes, salvar em um arquivo e ler de volta, e as telas como um pequeno mapa para a janela. Sem chamadas ao Windows, então pode ser testado em qualquer lugar. |
| [`src/display.c`](../../src/display.c) | A conversa com o Windows: `QueryDisplayConfig`, `SetDisplayConfig`, `DisplayConfigGetDeviceInfo`. |
| [`src/main.c`](../../src/main.c) | O ícone da bandeja, o menu, os eventos (`WM_DISPLAYCHANGE`, chegada e remoção de monitores, retomada, desbloqueio), o log, as configurações. |
| [`src/window.c`](../../src/window.c) | A janela do Display Warden: mostra o que o `main.c` entrega e diz ao `main.c` o que foi clicado. |
| [`src/setup.c`](../../src/setup.c) | O instalador e o desinstalador (`DisplayWarden-setup.exe`, que leva o `DisplayWarden.exe` dentro, veja [`res/setup.rc`](../../res/setup.rc)). |
| [`src/ui.c`](../../src/ui.c) | O visual que as duas janelas compartilham: cores, fontes, os botões e chaves desenhados sobre controles reais do Windows, escala, da direita para a esquerda. |
| [`src/strings.c`](../../src/strings.c) | Todos os textos do programa e do instalador, por idioma. |
| [`tests/test_topology.c`](../../tests/test_topology.c) | Testes de `topology.c` com layouts inventados. |
| [`tests/preview.c`](../../tests/preview.c) | Desenha as duas janelas em todos os estados como imagens (`build/preview.exe <pasta> [escala]`), sem instalar nada. |

Regras que importam:

- **A lógica pura vai em `topology.c`**, para poder ser testada sem telas reais.
- **Sem acesso à rede, sem programas novos, sem direitos de administrador.** Qualquer outra coisa exige um
  motivo muito bom e uma atualização da seção de privacidade do README e do SECURITY.md.
- **Nunca envie ao Windows um layout que não combine com o hardware.** Na dúvida, não faça nada e escreva
  o motivo no log.
- Comentários de código, linhas de log, mensagens de commit e documentação são em **inglês**. Os arquivos-fonte são ASCII puro.

### Compilando

Com o [MinGW-w64](https://www.mingw-w64.org/), no Linux (`sudo apt install gcc-mingw-w64-x86-64`) ou no
Windows em um shell MinGW64 do [MSYS2](https://www.msys2.org/) (`pacman -S mingw-w64-x86_64-gcc`) ou com o
[WinLibs](https://winlibs.com/) (a pasta `bin` dele no `PATH`, por exemplo no Git Bash):

```sh
sh build.sh
```

Isso compila `build/DisplayWarden.exe`, depois `build/DisplayWarden-setup.exe` com esse programa dentro,
`build/test_topology.exe` e `build/preview.exe`. Avisos contam como erros. As versões publicadas são
compiladas da mesma forma pelo GitHub Actions.

### Testes

Todas as verificações, na pasta do repositório:

```sh
python3 .github/check.py      # repository, versions, texts, translations
sh tests/run.sh               # logic tests with AddressSanitizer (Linux or macOS)
build/test_topology.exe       # the same tests on Windows, after build.sh
build/preview.exe pictures    # both windows in all states as PNG files, to look at a design change
build/preview.exe --live      # the real windows, painted by Windows, must look like those pictures
```

O `check.py` termina com "All good" ou diz o que falhou. O `python3 .github/check.py --fix-bars` reescreve
as barras de idiomas quando um idioma foi adicionado. O GitHub executa todas elas a cada push e pull request
(veja [`.github/workflows/check.yml`](../../.github/workflows/check.yml)), os testes do Windows em uma
máquina Windows de verdade. Lá o GitHub também instala o instalador em silêncio, confere cada arquivo, valor
do registro e atalho, desinstala de novo, compara as janelas reais com as imagens e guarda todas as imagens por uma semana (artefato
`pictures`).

O que os testes automáticos não conseguem fazer é desligar e ligar telas reais. Por isso, para uma mudança
em `display.c` ou `main.c`, diga no pull request com quais telas você testou. Para uma mudança na janela
ou no instalador, faça as verificações de [ACCESSIBILITY.md](ACCESSIBILITY.md).

### Versões

Cada commit em `main` é uma nova versão, e cada versão recebe tudo isto automaticamente do GitHub
Actions ([`release.yml`](../../.github/workflows/release.yml)):

- **Release:** as verificações rodam, os programas são compilados, a tag `vX.Y.Z` e o release são criados
  com a seção daquela versão do `CHANGELOG.md` como notas, com
  `DisplayWarden-X.Y.Z-setup.exe`, `DisplayWarden-X.Y.Z-portable.exe` e as somas de verificação SHA256 deles.
  Uma seção do changelog faltando faz o release falhar.
- **Package:** a versão X.Y.Z do pacote npm `@rheinwolf/display-warden` no GitHub Packages, com o código-fonte
  daquela tag e o exe e o instalador do release dela. Versões que faltam lá são adicionadas; nada nunca é removido.
- **Deployment:** a execução do release é um deployment no ambiente `release`, ligado à página do release,
  então a lista *Deployments* do repositório mostra cada versão.
- **Entrada no projeto:** o pull request vai parar no projeto do GitHub *Display Warden* pelo fluxo
  embutido do projeto *Auto-add to project*.

O Dependabot mantém as GitHub Actions atualizadas.

Cada release muda a versão em todos estes lugares, e o `check.py` garante que eles coincidam:

- `src/version.h` (quatro linhas)
- a linha `**Version x.y.z**` no `README.md` e em `translations/*/README.md`
- a versão com suporte na tabela do `SECURITY.md` e nas traduções dele
- uma nova entrada no início do `CHANGELOG.md`

Como todo pull request integrado é um release, a verificação de um pull request falha enquanto a versão dele
não for maior que a de `main`. Se você não tiver certeza de qual número usar, deixe como está: o mantenedor
define antes de integrar.

## Pull requests

Mantenha-os pequenos e focados em uma coisa só, descreva o que mudou e por quê, e preencha a lista de
verificação do modelo.

Toda mudança, inclusive as do mantenedor, entra em `main` por um pull request como exatamente um commit, e
todo pull request integrado vira um release com o seu próprio número de versão.

Ao contribuir, você concorda que o seu trabalho seja publicado sob a [licença MIT](../../LICENSE) do projeto
e segue o [Código de Conduta](CODE_OF_CONDUCT.md).
