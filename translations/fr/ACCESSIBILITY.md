<!-- translation: ACCESSIBILITY.md 612d6b4b7deaa52f -->
# Accessibilité

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · **Français** · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> Cette traduction a été réalisée avec l'aide de l'IA. L'[original anglais](../../ACCESSIBILITY.md) fait foi.

Display Warden doit pouvoir être utilisé par tout le monde, aussi au clavier seul, avec un lecteur d'écran,
avec une mise à l'échelle élevée ou dans une langue qui s'écrit de droite à gauche. Cette page dit ce qu'il
prend en charge aujourd'hui, où sont ses limites, comment signaler un obstacle et ce qui se passe ensuite.

## Notre engagement

- Tout ce que fait Display Warden peut se faire au clavier seul, et vous voyez toujours où vous êtes.
- Chaque bouton, interrupteur et texte a un nom que les lecteurs d'écran peuvent lire, et chaque état est dit
  avec des mots, jamais seulement par la couleur.
- Un obstacle est un bogue. Les obstacles qui vous empêchent d'utiliser Display Warden sont corrigés avant
  les nouvelles fonctions.
- Qui signale un obstacle n'a pas à expliquer un diagnostic ni quoi que ce soit de personnel.

Comme guide, nous utilisons WCAG 2.2 Level AA dans ce qui s'applique à un programme de bureau. C'est notre
objectif, pas une déclaration de conformité vérifiée.

## Environnements pris en charge

- **Windows 10 et Windows 11**, en 64 bits. Display Warden est développé et testé sous Windows 11.
- **Mise à l'échelle** de 100 % à 300 % et plus, par moniteur.
- **Lecteurs d'écran :** le Narrateur et NVDA devraient fonctionner, car tous les contrôles sont des
  contrôles Windows standard sous leur dessin. Ils ne sont pas encore testés régulièrement ; JAWS n'est pas
  testé. Les retours aident beaucoup.
- **Langues :** les 16 langues du programme ; arabe et ourdou de droite à gauche.

## Ce qu'il fait

- **La fenêtre et l'installateur se commandent au clavier :** **Tab** et **Maj + Tab** parcourent chaque
  bouton, interrupteur et lien dans un ordre fixe, **Espace** ou **Entrée** appuie ou bascule, **Alt** plus la
  lettre soulignée fonctionne comme dans toute boîte de dialogue Windows, et **Échap** ferme. Un cadre couleur
  laiton montre où vous êtes dès que vous utilisez le clavier.
- **Lecteurs d'écran :** les boutons, interrupteurs et textes de la fenêtre et de l'installateur sont de
  vrais éléments Windows sous leur dessin, donc le Narrateur ou NVDA lisent leurs noms, si un interrupteur est
  activé ou désactivé, et le texte de l'état.
- **Le menu et les notifications propres à Windows :** le menu de la zone de notification et les messages
  sont des éléments Windows standard, donc les lecteurs d'écran les lisent, et ils suivent la taille du texte
  de Windows et les thèmes de contraste. (Le menu de l'icône reste clair en mode sombre, comme beaucoup de
  menus Windows classiques.)
- **Atteindre l'icône :** appuyez sur **Win + B**, choisissez l'icône avec les touches fléchées (ouvrez les
  icônes masquées avec **Entrée** si nécessaire), puis **Entrée** ouvre la fenêtre, **Maj + F10** ou la touche
  Menu ouvre le menu. Chaque entrée du menu a une lettre soulignée.
- **Du texte, pas seulement de la couleur :** l'état dans la fenêtre a toujours un titre en mots (« En
  attente d'un écran »), la couleur de son badge ne fait que le répéter. Le menu dit avec des mots ce qui est
  enregistré (« Enregistrée : Moniteur = TV (dupliqué) »), et une coche est aussi lue à voix haute comme « activé ».
- **Net à toutes les tailles :** la fenêtre et l'installateur suivent la mise à l'échelle de chaque moniteur
  (de 100 % à 300 % et plus) et restent nets quand on les déplace vers un moniteur avec une autre mise à l'échelle.
- **De droite à gauche :** en arabe et en ourdou, la fenêtre et l'installateur sont inversés en miroir, comme
  le fait Windows.
- **Pas de mouvement si vous n'en voulez pas :** avec **Effets d'animation** désactivés dans les paramètres
  de Windows (Accessibilité → Effets visuels), la fenêtre apparaît sans fondu.
- **Pas de pression de temps :** rien ne demande une réaction rapide. Les messages disparaissent tout
  seuls, mais ce que Display Warden a fait est aussi écrit dans le fichier journal.
- **Moins de surprises :** avec **Afficher les notifications** désactivé, Display Warden travaille en
  silence et ne se manifeste que si quelque chose se passe mal.
- **Ligne de commande :** `--save` et `--restore` peuvent être placés sur un raccourci, un raccourci
  clavier ou une touche de macro, de sorte que l'icône de la zone de notification n'est plus du tout nécessaire.
- **Langues :** le programme suit la langue d'affichage de Windows ; le menu de langue de la fenêtre ou
  `--lang` en choisit une autre.
- **Installer sans fenêtre :** `DisplayWarden-<version>-setup.exe --quiet` installe avec les réglages par défaut,
  `uninstall.exe --uninstall --quiet` le supprime (voir le README).

## Limites connues

- La fenêtre et l'installateur ont leurs propres couleurs sombres : ils ne passent **pas** à un thème de
  contraste de Windows, et leur texte grandit avec la mise à l'échelle du moniteur mais pas avec le réglage
  séparé **Taille du texte** de Windows. Le menu de la zone de notification et les messages font les deux, et
  tout ce que fait la fenêtre peut aussi s'y faire, sauf choisir la langue (pour cela, il y a `--lang`).
- L'icône elle-même est petite et ne montre qu'une image ; survolez-la pour voir son nom et son état.
- La restauration d'une disposition fait passer les écrans au noir un instant, comme toute modification des
  paramètres d'affichage. On ne peut pas l'éviter ; désactivez **Restaurer automatiquement** si cela vous
  gêne et utilisez **Restaurer la disposition maintenant** quand cela vous convient.

## Signaler un obstacle

Si quelque chose est difficile ou impossible à utiliser pour vous, ouvrez s'il vous plaît un ticket avec le
formulaire [Accessibility barrier](https://github.com/Rheinwolf/display-warden/issues/new?template=accessibility.yml)
(signaler un obstacle). Vous pouvez écrire dans votre propre langue. Si vous le pouvez, dites-nous :

- ce que vous vouliez faire, ce que vous avez essayé et ce qui s'est passé,
- quelle partie : l'icône de la zone de notification et son menu, la fenêtre, l'installateur ou le désinstallateur,
- votre version de Windows, votre mise à l'échelle et votre technologie d'assistance avec sa version,
- la gravité pour vous :
  - **Critical (critique) :** vous ne pouvez pas utiliser Display Warden pour sa tâche principale
    (enregistrer ou restaurer la disposition, l'installer ou le supprimer).
  - **Serious (grave) :** cela fonctionne, mais seulement avec beaucoup d'efforts ou une solution de contournement.
  - **Moderate (modérée) :** c'est gênant ou cela fonctionne différemment selon les endroits.
  - **Minor (mineure) :** l'effet est faible.

## Que se passe-t-il ensuite

- Vous recevez une réponse en quelques jours. Display Warden est un projet de loisir, ce ne peut donc pas être
  une question d'heures.
- Les obstacles critiques et graves sont corrigés avant les nouvelles fonctions, en règle générale dans la
  version suivante. Si ce n'est pas possible, vous recevez la raison et une solution de contournement (souvent
  le menu de la zone de notification ou la ligne de commande).
- On peut vous demander d'essayer la correction avant la fermeture du ticket.
- On vous remercie, on ne vous interroge pas : les signalements d'obstacles sont de l'expertise, pas des plaintes.

## Pour les contributeurs

Avant qu'une modification de la fenêtre ou de l'installateur soit fusionnée :

- un passage au clavier seul : chaque contrôle est accessible avec **Tab** dans un ordre sensé, le cadre de
  focus est visible, **Échap** ferme ;
- chaque contrôle a un texte qui dit ce qu'il fait, dans toutes les langues de [`src/strings.c`](../../src/strings.c) ;
- aucun état n'est montré uniquement par la couleur ;
- les images sont correctes à 100 % et à 200 % (`build/preview.exe build\preview 2`), et les vraies fenêtres
  ressemblent aux images (`build/preview.exe --live`, aussi exécuté par GitHub à chaque push).
