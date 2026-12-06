<!-- translation: FAQ.md a1041899bc1b3f73 -->
# FAQ

<!-- languages -->
[English](FAQ) · [简体中文](FAQ-zh-Hans) · [हिन्दी](FAQ-hi) · [Español](FAQ-es) · [العربية](FAQ-ar) · [Français](FAQ-fr) · [বাংলা](FAQ-bn) · **Português** · [Русский](FAQ-ru) · [Bahasa Indonesia](FAQ-id) · [اردو](FAQ-ur) · [Deutsch](FAQ-de) · [日本語](FAQ-ja) · [Italiano](FAQ-it) · [Polski](FAQ-pl) · [Nederlands](FAQ-nl)
<!-- /languages -->

> [!NOTE]
> Esta tradução foi feita com ajuda de IA. O [original em inglês](FAQ) é o que vale.

## Por que o Display Warden não consegue impedir o Windows de reorganizar tudo logo de cara?

Porque a tela diz ao Windows que não está mais ali. Uma tela desligada para de enviar o sinal de *hot-plug*
(no HDMI é um único pino, o pino 19), e para o Windows isso parece exatamente igual a puxar o cabo. Não
existe nenhuma configuração do Windows nem chave do registro para ignorar isso. O que ajuda é manter o sinal
vivo: desativar o *Deep Sleep* ou algo parecido no menu da própria tela, ou usar um emulador de EDID. Veja a
seção "Sem nenhum software" do README.

## Uma das minhas telas pode ser desligada sem problema, outra não. Por quê?

As telas diferem no quanto estão realmente "desligadas". Algumas mantêm a eletrônica acordada e continuam
visíveis para o Windows, outras somem por completo. Um monitor atrás de um receiver AV pode até continuar
visível quando está desligado, porque o receiver responde por ele.

## Ele muda o meu layout enquanto uma tela está desligada?

Não. Enquanto faltar uma tela do layout salvo, o Display Warden espera e não muda nada. A própria
organização do Windows permanece até a tela voltar.

## Mudei o meu layout de propósito e o Display Warden o desfez.

É para isso que ele serve: ele não tem como saber se foi você ou o Windows que mudou o layout. Mas ele avisa
em uma notificação. Clique nela, e **Manter minha mudança** define a sua mudança de novo e a salva. Para
várias mudanças seguidas, escolha **Pausar**, configure tudo e depois **Salvar novo layout**. Você também pode
salvar o novo layout pelo menu (clique com o botão direito → **Salvar layout atual**) ou desativar
**Restaurar automaticamente** por um tempo.
A mesma oferta aparece quando o Display Warden inicia e encontra um layout que você mudou enquanto ele não
estava rodando.

## Posso ter layouts diferentes, por exemplo um para jogar na TV?

Ainda não; é uma boa ideia para uma versão futura. Até lá: `DisplayWarden.exe --save` e
`--restore` em atalhos, ou uma segunda ferramenta como o DisplayMagician para perfis por jogo.

## Ele precisa de direitos de administrador ou de internet?

Não e não.

## Funciona com gráficos AMD e Intel, não só NVIDIA?

Ele usa apenas as funções de vídeo do próprio Windows, que funcionam igual para qualquer placa de vídeo.
Até agora foi testado principalmente com NVIDIA.

## Ele deixa o meu PC ou os jogos mais lentos?

Não. Ele fica dormindo até o Windows avisar de uma mudança de vídeo e, como rede de segurança, olha o layout
uma vez a cada 15 segundos, o que leva uma fração de milissegundo.
