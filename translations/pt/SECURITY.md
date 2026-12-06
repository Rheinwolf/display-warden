<!-- translation: SECURITY.md cb1d2cc008419ec7 -->
# Política de segurança

<!-- languages -->
[English](../../SECURITY.md) · [简体中文](../zh-Hans/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Español](../es/SECURITY.md) · [العربية](../ar/SECURITY.md) · [Français](../fr/SECURITY.md) · [বাংলা](../bn/SECURITY.md) · **Português** · [Русский](../ru/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [اردو](../ur/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [日本語](../ja/SECURITY.md) · [Italiano](../it/SECURITY.md) · [Polski](../pl/SECURITY.md) · [Nederlands](../nl/SECURITY.md)
<!-- /languages -->

> [!NOTE]
> Esta tradução foi feita com ajuda de IA. O [original em inglês](../../SECURITY.md) é o que vale.

## Versões com suporte

Apenas a versão mais recente recebe correções.

| Versão | Com suporte |
|---|---|
| 0.2.x | sim |
| mais antigas | não, por favor atualize |

## Relatando um problema

Por favor, relate problemas de segurança **em particular**, não em um issue público: use
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) na aba
Security. Você recebe uma resposta o mais rápido possível; é um projeto de hobby, então pode levar alguns dias.

## O que o Display Warden faz no seu PC

É um único exe que roda com os seus direitos normais de usuário. Ele nunca pede direitos de administrador, e o instalador também não.

- Ele lê e define o layout das telas com as funções do Windows `QueryDisplayConfig`,
  `SetDisplayConfig` e `DisplayConfigGetDeviceInfo`, as mesmas que as configurações de vídeo do Windows usam.
- Ele grava dois arquivos em `%APPDATA%\DisplayWarden`: `layout.dat` (o layout salvo) e `log.txt`
  (no máximo 1 MB; depois começa um novo e guarda o último como `log.txt.old`).
- Ele guarda as configurações em `HKEY_CURRENT_USER\Software\DisplayWarden` e, só se você ativar, uma entrada
  de inicialização automática em `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- Ele **não faz conexões de rede** e não inicia outros programas, exceto que **Abrir arquivo de log** e
  **Abrir pasta de dados** pedem ao Windows para abrir o arquivo ou a pasta com o seu programa habitual, e o
  link na janela abre a página deste projeto no seu navegador.

## O que o instalador faz

O `DisplayWarden-<version>-setup.exe` leva o programa dentro e o instala apenas para a sua conta do Windows:

- Ele copia o `DisplayWarden.exe` e a si mesmo como `uninstall.exe` para
  `%LOCALAPPDATA%\Programs\Display Warden` ou para a pasta que você escolher (uma pasta em uma unidade com
  letra; caminhos de rede, `..` e caracteres estranhos são recusados). Um Display Warden em execução é fechado
  antes, e o programa novo é gravado ao lado do antigo e só depois assume o nome dele, então uma atualização
  que falha nunca deixa meio programa para trás.
- Ele grava a entrada de **Configurações → Aplicativos** em
  `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Uninstall\DisplayWarden`, a entrada de
  inicialização automática se você quiser e os atalhos que você escolheu. Nada fora das suas próprias pastas
  de usuário e do seu registro.
- O desinstalador apaga apenas os arquivos que o instalador colocou ali, e a entrada de inicialização
  automática só se ela apontar para a pasta de instalação. Com **Apagar também o layout salvo e o arquivo de
  log** ele também apaga `%APPDATA%\DisplayWarden` e as configurações. Como um programa em execução não
  consegue se apagar, um `cmd.exe` oculto apaga o `uninstall.exe` e a pasta vazia dois segundos depois.
- Ele não faz conexões de rede e não baixa nada.

## Como ele se protege

- **Sem DLLs plantadas:** as DLLs do Windows são carregadas apenas de `System32`, nunca da pasta em que o exe
  foi baixado. Os programas importam apenas DLLs que o Windows sempre pega de `System32` (as "known DLLs") e
  os controles comuns, que o manifesto pega do repositório side-by-side do Windows; qualquer outra DLL é
  carregada depois e só de `System32`. O GitHub confere a lista de importações dos dois programas a cada
  push.
- **O layout salvo é verificado antes do uso:** o `layout.dat` só é lido se o tamanho, a versão e os
  tamanhos das estruturas estiverem exatamente certos, cada referência interna apontar para um lugar válido e
  cada nome tiver um fim. Um arquivo quebrado ou plantado é ignorado, nunca usado pela metade. Os testes em
  `tests/` alimentam o programa com arquivos quebrados de propósito.
- **Nenhum layout errado para o seu hardware:** o layout só é enviado ao Windows quando cada placa de vídeo
  nele é encontrada de novo pelo caminho de dispositivo. Caso contrário, o Display Warden não faz nada e
  escreve o motivo no log.
- **Sem ciclo de piscadas:** um layout que não se mantém é tentado no máximo 3 vezes; depois o Display Warden
  espera até que as telas conectadas mudem.
- **Salvamento seguro:** um novo layout é gravado em um arquivo novo que depois assume o nome, então uma falha
  durante o salvamento nunca deixa um layout gravado pela metade.
- **Instalação testada:** a cada push o GitHub instala o instalador em silêncio em uma máquina Windows de
  verdade, confere cada arquivo, valor do registro e atalho, desinstala e confere que nada sobrou.
- **Compilação reforçada:** os dois programas são compilados com ASLR (também de alta entropia), DEP, proteção de pilha e
  `_FORTIFY_SOURCE`, os avisos contam como erros, e as GitHub Actions estão fixadas em commits completos.

## Os programas não têm assinatura de código

A assinatura de código custa dinheiro todo ano, então nem o instalador nem o exe são assinados e o Windows
SmartScreen pode avisar você. Cada versão publicada lista as somas de verificação SHA256 do instalador e do exe
portátil, geradas pelo GitHub Actions a partir do código deste repositório. Para conferir o seu download, no
PowerShell:

```powershell
Get-FileHash .\DisplayWarden-*-setup.exe -Algorithm SHA256
```

O resultado deve ser igual à linha de `DisplayWarden-<version>-setup.exe` na versão publicada (para o exe sozinho:
`DisplayWarden-<version>-portable.exe`).

## O que o log contém

Horários, os nomes das suas telas (como as telas os informam), os caminhos de dispositivo das suas placas de
vídeo e o layout em forma de números. Nenhum nome de usuário, nenhum caminho de pasta, nada sobre os seus
arquivos ou janelas.
