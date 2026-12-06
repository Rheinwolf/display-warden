<!-- translation: ACCESSIBILITY.md 05662709cde6a27b -->
# Accessibilité

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · **Français** · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Cette traduction a été réalisée avec l'aide de l'IA. L'[original anglais](../../ACCESSIBILITY.md) fait foi.

Display Warden doit pouvoir être utilisé par le plus grand nombre de personnes possible. Cette page décrit
ce qu'il prend en charge aujourd'hui, quelles sont ses limites connues et comment signaler un obstacle.

## Ce qu'il fait

- **Le menu et les notifications propres à Windows :** le menu de la zone de notification et les messages
  sont des éléments Windows standard, donc les lecteurs d'écran comme le Narrateur ou NVDA les lisent, et ils
  suivent la taille du texte de Windows et les thèmes de contraste. (Le menu reste clair en mode sombre,
  comme beaucoup de menus Windows classiques.)
- **Clavier :** chaque entrée du menu a une lettre soulignée. Pour atteindre l'icône sans souris, appuyez
  sur **Win + B**, choisissez l'icône avec les touches fléchées (ouvrez les icônes masquées avec **Entrée**
  si nécessaire) et appuyez sur **Entrée**, **Maj + F10** ou la touche Menu.
- **Du texte, pas seulement des symboles :** le menu dit avec des mots ce qui est enregistré
  (« Enregistrée : Moniteur = TV (dupliqué) »), et une coche à côté d'une entrée est aussi lue à voix haute
  comme « activé ».
- **Pas de pression de temps :** rien ne demande une réaction rapide. Les messages disparaissent tout
  seuls, mais ce que Display Warden a fait est aussi écrit dans le fichier journal.
- **Moins de surprises :** avec **Afficher les notifications** désactivé, Display Warden travaille en
  silence et ne se manifeste que si quelque chose se passe mal.
- **Ligne de commande :** `--save` et `--restore` peuvent être placés sur un raccourci, un raccourci
  clavier ou une touche de macro, de sorte que l'icône de la zone de notification n'est plus du tout nécessaire.
- **Langues :** le programme suit la langue d'affichage de Windows ; `--lang` en choisit une autre.

## Limites connues

- L'icône elle-même est petite et ne montre qu'une image ; survolez-la pour voir son nom et son état.
- La restauration d'une disposition fait passer les écrans au noir un instant, comme toute modification des
  paramètres d'affichage. On ne peut pas l'éviter ; désactivez **Restaurer automatiquement** si cela vous
  gêne et utilisez **Restaurer la disposition maintenant** quand cela vous convient.

## Signaler un obstacle

Si quelque chose est difficile ou impossible à utiliser pour vous, ouvrez s'il vous plaît un
[ticket](https://github.com/Rheinwolf/display-warden/issues/new/choose) et décrivez ce que vous avez essayé
et quelle technologie d'assistance vous utilisez. Les signalements d'accessibilité sont traités comme des bogues.
