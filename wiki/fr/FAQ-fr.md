<!-- translation: FAQ.md a1041899bc1b3f73 -->
# FAQ

<!-- languages -->
[English](FAQ) · [简体中文](FAQ-zh-Hans) · [हिन्दी](FAQ-hi) · [Español](FAQ-es) · [العربية](FAQ-ar) · **Français** · [বাংলা](FAQ-bn) · [Português](FAQ-pt) · [Русский](FAQ-ru) · [Bahasa Indonesia](FAQ-id) · [اردو](FAQ-ur) · [Deutsch](FAQ-de) · [日本語](FAQ-ja) · [Italiano](FAQ-it) · [Polski](FAQ-pl) · [Nederlands](FAQ-nl)
<!-- /languages -->

> [!NOTE]
> Cette traduction a été réalisée avec l'aide de l'IA. L'[original anglais](FAQ) fait foi.

## Pourquoi Display Warden ne peut-il pas empêcher Windows de tout réorganiser dès le départ ?

Parce que l'écran dit à Windows qu'il n'est plus là. Un écran éteint coupe son signal *hot-plug* (en HDMI,
c'est une seule broche, la broche 19), et pour Windows, cela ressemble exactement à un câble débranché. Il
n'existe aucun réglage Windows ni aucune clé de registre pour l'ignorer. Ce qui aide, c'est de maintenir le
signal : désactivez *Deep Sleep* ou une option semblable dans le menu de l'écran, ou utilisez un émulateur
EDID. Voir la section « Sans aucun logiciel » du README.

## L'un de mes écrans peut être éteint sans problème, un autre non. Pourquoi ?

Les écrans diffèrent par leur façon d'être vraiment « éteints ». Certains gardent leur électronique éveillée
et restent visibles pour Windows, d'autres disparaissent complètement. Un moniteur derrière un récepteur AV
peut même rester visible quand il est éteint, parce que le récepteur répond à sa place.

## Modifie-t-il ma disposition pendant qu'un écran est éteint ?

Non. Tant qu'un écran de la disposition enregistrée est absent, Display Warden attend et ne change rien.
La disposition propre à Windows reste en place jusqu'au retour de l'écran.

## J'ai modifié ma disposition exprès et Display Warden l'a remise comme avant.

C'est précisément son rôle : il ne peut pas savoir qui l'a modifiée, vous ou Windows. Mais il vous le signale
dans une notification. Cliquez dessus, puis **Conserver ma modification** rétablit votre modification et
l'enregistre. Pour plusieurs modifications à la suite, choisissez **Mettre en pause**, réglez tout, puis
**Enregistrer la nouvelle disposition**. Vous pouvez aussi enregistrer la nouvelle disposition depuis le menu
(clic droit → **Enregistrer la disposition actuelle**) ou désactiver **Restaurer automatiquement** pendant un
moment.
La même proposition apparaît quand Display Warden démarre et trouve une disposition que vous avez modifiée
pendant qu'il ne tournait pas.

## Puis-je avoir plusieurs dispositions, par exemple une pour jouer sur le téléviseur ?

Pas encore ; c'est une bonne idée pour une version ultérieure. En attendant : `DisplayWarden.exe --save` et
`--restore` sur des raccourcis, ou un second outil comme DisplayMagician pour des profils par jeu.

## A-t-il besoin de droits d'administrateur ou d'Internet ?

Non et non.

## Fonctionne-t-il aussi avec les cartes graphiques AMD et Intel, pas seulement NVIDIA ?

Il n'utilise que les fonctions d'affichage propres à Windows, qui fonctionnent de la même façon pour toutes
les cartes graphiques. Il a surtout été essayé avec NVIDIA jusqu'ici.

## Ralentit-il mon PC ou mes jeux ?

Non. Il dort jusqu'à ce que Windows signale un changement d'affichage, et regarde la disposition une fois
toutes les 15 secondes comme filet de sécurité, ce qui prend une fraction de milliseconde.
