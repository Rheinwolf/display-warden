<!-- translation: SECURITY.md 81516e1f855e91f8 -->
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
| 0.0.x | sim |
| mais antigas | não, por favor atualize |

## Relatando um problema

Por favor, relate problemas de segurança **em particular**, não em um issue público: use
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) na aba
Security. Você recebe uma resposta o mais rápido possível; é um projeto de hobby, então pode levar alguns dias.

## O que o Display Warden faz no seu PC

É um único exe que roda com os seus direitos normais de usuário. Ele nunca pede direitos de administrador.

- Ele lê e define o layout das telas com as funções do Windows `QueryDisplayConfig`,
  `SetDisplayConfig` e `DisplayConfigGetDeviceInfo`, as mesmas que as configurações de vídeo do Windows usam.
- Ele grava dois arquivos em `%APPDATA%\DisplayWarden`: `layout.dat` (o layout salvo) e `log.txt`
  (no máximo 1 MB; depois começa um novo e guarda o último como `log.txt.old`).
- Ele guarda as configurações em `HKEY_CURRENT_USER\Software\DisplayWarden` e, só se você ativar, uma entrada
  de inicialização automática em `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- Ele **não faz conexões de rede** e não inicia outros programas, exceto que **Abrir arquivo de log** e
  **Abrir pasta de dados** pedem ao Windows para abrir o arquivo ou a pasta com o seu programa habitual.

## Como ele se protege

- **Sem DLLs plantadas:** as DLLs do Windows são carregadas apenas de `System32`, nunca da pasta em que o exe
  foi baixado.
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
- **Compilação reforçada:** o exe é compilado com ASLR (também de alta entropia), DEP, proteção de pilha e
  `_FORTIFY_SOURCE`, os avisos contam como erros, e as GitHub Actions estão fixadas em commits completos.

## O exe não tem assinatura de código

A assinatura de código custa dinheiro todo ano, então o exe não é assinado e o Windows SmartScreen pode avisar
você. Cada versão publicada lista a soma de verificação SHA256 do exe e do zip, gerada pelo GitHub Actions a
partir do código deste repositório. Para conferir o seu download, no PowerShell:

```powershell
Get-FileHash .\DisplayWarden.exe -Algorithm SHA256
```

O resultado deve ser igual à linha de `DisplayWarden.exe` na versão publicada.

## O que o log contém

Horários, os nomes das suas telas (como as telas os informam), os caminhos de dispositivo das suas placas de
vídeo e o layout em forma de números. Nenhum nome de usuário, nenhum caminho de pasta, nada sobre os seus
arquivos ou janelas.
