<!-- translation: README.md f2afd3d2c1f3562e -->
<img src="../../res/app.ico" width="64" alt="Icône de Display Warden">

# Display Warden

<!-- languages -->
[English](../../README.md) · [简体中文](../zh-Hans/README.md) · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · **Français** · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · [Italiano](../it/README.md) · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> Cette traduction a été réalisée avec l'aide de l'IA. L'[original anglais](../../README.md) fait foi.

**Version 0.2.2** · Licence MIT · [Journal des modifications](../../CHANGELOG.md) · [Sécurité](SECURITY.md) · [Contribuer](CONTRIBUTING.md) · [Accessibilité](ACCESSIBILITY.md) · [Wiki](../../wiki/fr/Home-fr.md)

Un petit programme pour la zone de notification de Windows qui mémorise la disposition de vos écrans,
duplication comprise, et la remet en place dès qu'un moniteur ou un téléviseur éteint se rallume.

<img src="../../docs/window.png" width="480" alt="La fenêtre de Display Warden : la disposition enregistrée sous forme de petite carte des écrans, l'état, trois interrupteurs et les boutons Enregistrer de nouveau et Restaurer maintenant">

> [!NOTE]
> **Version préliminaire.** La logique est couverte par des tests automatiques, mais le programme n'a été
> essayé jusqu'ici que sur quelques installations réelles. Si quelque chose ne fonctionne pas chez vous, [ouvrez
> un ticket](https://github.com/Rheinwolf/display-warden/issues/new/choose) avec les lignes du fichier journal.

## Le problème

Vous avez un moniteur dupliqué sur un téléviseur, et peut-être un deuxième moniteur à côté. Vous éteignez
le moniteur pour jouer sur le téléviseur, ou le téléviseur pour travailler au bureau. Dès qu'un écran
s'éteint, il coupe son signal *hot-plug*, Windows pense qu'il a été débranché et réorganise le bureau :
duplication désactivée, autre écran principal, fenêtres déplacées. Si vous rallumez l'écran, la disposition
reste cassée.

Aucun programme ne peut empêcher Windows de réagir, car l'écran lui-même dit « Je ne suis plus là ».
Display Warden fait le ménage après coup : dès que tous les écrans de la disposition enregistrée sont de
retour, il remet la disposition enregistrée. Si vous voulez que Windows ne remarque rien du tout, voyez
[Sans aucun logiciel](#sans-aucun-logiciel).

## Comment l'utiliser

1. Téléchargez `DisplayWarden-<version>-setup.exe` depuis la [dernière version](https://github.com/Rheinwolf/display-warden/releases/latest).
   Windows SmartScreen peut vous avertir, car le programme n'est pas signé : choisissez
   **Informations complémentaires → Exécuter quand même**. La version publiée indique les sommes de contrôle
   SHA256, pour que vous puissiez vérifier que votre téléchargement est bien celui construit à
   partir de ce dépôt (voir [SECURITY.md](SECURITY.md)).
2. L'installateur indique où il va s'installer (pour votre compte Windows uniquement : pas de droits
   d'administrateur, pas de .NET, pas d'internet) et propose trois interrupteurs : **Démarrer avec Windows**,
   **Entrée dans le menu Démarrer** et **Raccourci sur le Bureau**. Cliquez sur **Installer**, puis sur
   **Lancer Display Warden**.
3. La fenêtre de Display Warden s'ouvre, et une icône avec deux écrans apparaît dans la zone de notification
   en bas à droite (peut-être derrière **^**).
4. Allumez tous les écrans et réglez-les comme vous le souhaitez dans les paramètres d'affichage de Windows.
5. Cliquez sur **Enregistrer la disposition** dans la fenêtre.

<img src="../../docs/setup.png" width="480" alt="L'installateur : le dossier d'installation, les interrupteurs Démarrer avec Windows, Entrée dans le menu Démarrer et Raccourci sur le Bureau, et le bouton Installer">

Vous pouvez aussi vous passer de l'installateur : `DisplayWarden-<version>-portable.exe`, de la même version publiée, est le
programme seul. Placez-le dans un dossier qui ne bouge pas, par exemple `C:\Tools`, et lancez-le ;
**Démarrer avec Windows** est alors un interrupteur de la fenêtre.

Ensuite :

- Un écran s'éteint : Display Warden attend et ne change rien tant qu'un écran de la disposition enregistrée est absent.
- L'écran se rallume : environ 3 secondes plus tard, la disposition enregistrée est de nouveau appliquée. Un bref scintillement est normal.
- Vous modifiez vous-même la disposition alors que tous les écrans sont allumés (faire pivoter un écran, une
  autre résolution, Win+P) : elle est également remise en place, et une notification le signale. Cliquez dessus
  pour conserver votre modification en un clic, ou pour mettre Display Warden en pause le temps d'en faire d'autres.
- Vous avez modifié la disposition pendant que Display Warden ne tournait pas : à son prochain démarrage, la
  disposition enregistrée est remise, et la notification vous propose de la même façon de garder la vôtre.
- Un jeu en plein écran exclusif change la résolution : Display Warden le laisse tranquille jusqu'à la fin du jeu.

## La fenêtre

Un clic sur l'icône ou sur l'une de ses notifications ouvre la fenêtre ; lancer Display Warden une seconde fois
fait la même chose. Elle montre :

- **La disposition enregistrée** sous forme de petite carte des écrans, avec la date de l'enregistrement et
  **Enregistrer de nouveau**.
- **L'état :** tout comme enregistré, en attente d'un écran, quelque chose diffère, en pause, ou une erreur.
  Des messages comme « Disposition des écrans restaurée » apparaissent ici tant que la fenêtre est ouverte.
- **Trois interrupteurs :** restaurer automatiquement, afficher les notifications, démarrer avec Windows.
- **Ouvrir le fichier journal**, **Restaurer maintenant**, un menu de langue (mémorisée pour la prochaine
  fois) et un lien vers cette page.
- Après l'annulation d'une de vos modifications : **Conserver ma modification** la rétablit et l'enregistre ;
  **Mettre en pause** arrête la surveillance le temps d'en faire d'autres, puis
  **Enregistrer la nouvelle disposition** l'enregistre et la surveillance reprend, ou **Annuler** remet la
  disposition enregistrée.

Fermer la fenêtre (**×**, Échap ou Alt+F4) ne fait que la masquer : Display Warden continue de surveiller
dans la zone de notification. Pour quitter, clic droit sur l'icône → **Quitter**.

## Le menu

Clic droit sur l'icône (ou sélectionnez-la au clavier et appuyez sur Maj+F10 ou sur la touche Menu).

| Entrée | Ce qu'elle fait |
|---|---|
| **Ouvrir Display Warden** | Ouvre la fenêtre. Un clic sur l'icône fait la même chose. |
| **Enregistrer la disposition actuelle** | Mémorise la disposition telle qu'elle est maintenant, en remplaçant l'ancienne. |
| **Restaurer la disposition maintenant** | Applique tout de suite la disposition enregistrée. Un double-clic sur l'icône fait la même chose. |
| **Restaurer automatiquement** | Désactivé = pause. Pratique si vous voulez une autre disposition pendant un moment. |
| **Afficher les notifications** | Active ou désactive les petits messages « Disposition des écrans restaurée ». Les erreurs sont toujours affichées. |
| **Démarrer avec Windows** | Lance Display Warden quand vous ouvrez votre session (uniquement pour votre utilisateur). |
| **Ouvrir le fichier journal** | Ce que Display Warden a vu et fait, avec l'heure. Merci de le joindre aux rapports de bogue. |
| **Ouvrir le dossier de données** | `%APPDATA%\DisplayWarden`, avec la disposition enregistrée et le journal. |

Tant que la restauration automatique est activée et que tous les écrans sont là, **chaque** modification de
la disposition est annulée, les vôtres aussi : Display Warden ne peut pas savoir qui l'a faite. Il le signale
toutefois dans une notification ; cliquez dessus et choisissez **Conserver ma modification**. Ou faites la
modification, puis **Enregistrer la disposition actuelle** de nouveau.

## Ce qui est enregistré et restauré

Quels écrans sont allumés, lesquels dupliquent lesquels, la position de chaque écran, la résolution, la
fréquence de rafraîchissement, la rotation et l'écran principal. Il ne touche **pas** au HDR, aux réglages
de couleur, à la mise à l'échelle (DPI) ni à l'emplacement de vos fenêtres.

Les écrans sont reconnus d'après la carte graphique et le port auquel ils sont branchés, pas d'après leur
nom. Un écran déplacé vers un autre port compte comme un autre écran : enregistrez de nouveau la
disposition après avoir rebranché.

## Ligne de commande

| Commande | Ce qu'elle fait |
|---|---|
| `DisplayWarden.exe --save` | Enregistre la disposition actuelle et se ferme. |
| `DisplayWarden.exe --restore` | Applique une fois la disposition enregistrée et se ferme (code de sortie 0 = terminé). |
| `DisplayWarden.exe --lang de` | Démarre dans une autre langue que celle de Windows (ou que celle choisie dans la fenêtre). |
| `DisplayWarden.exe --autostart` | Démarre dans la zone de notification sans ouvrir la fenêtre. **Démarrer avec Windows** utilise cette option. |
| `DisplayWarden-<version>-setup.exe --quiet` | Installe sans fenêtre (code de sortie 0 = terminé). Ajoutez au besoin `--dir <dossier>`, `--no-startup`, `--no-menu`, `--desktop` ou `--lang <code>`. |
| `uninstall.exe --uninstall --quiet` | Dans le dossier d'installation : supprime Display Warden sans fenêtre. Ajoutez `--purge` pour supprimer aussi la disposition enregistrée et le journal. |

## Sans aucun logiciel

On ne peut pas dire à Windows d'ignorer un écran qui s'éteint, mais l'écran ou un petit adaptateur peut
maintenir le signal hot-plug :

- **Le menu de l'écran lui-même :** beaucoup de moniteurs ont une option comme *Deep Sleep*, *Auto standby*
  ou *DP/HDMI power saving*. La **désactiver** permet souvent à Windows de continuer à voir l'écran même
  lorsqu'il est éteint.
- **Un émulateur EDID** (aussi appelé *HDMI dummy* ou *hot-plug blocker*) : un petit adaptateur entre le PC
  et l'écran qui dit toujours au PC « un écran est là ». Windows ne réorganise alors jamais rien.

Display Warden fonctionne très bien avec ces deux solutions.

## Outils similaires

| Outil | Restaure tout seul | Duplication |
|---|---|---|
| [MonitorAnchor](https://github.com/guscatalano/MonitorAnchor) | oui | non |
| [DisplayMagician](https://github.com/terrymacdonald/DisplayMagician) | non, par raccourci | oui |
| [Monitor Profile Switcher](https://monitorswitcher.sourceforge.io/) | non, par clic | non mentionnée |
| [NirSoft MultiMonitorTool](https://www.nirsoft.net/utils/multi_monitor_tool.html) | non, par commande | non |
| [DisplayFusion](https://www.displayfusion.com/) (payant) | avec des déclencheurs | oui |

Display Warden existe parce qu'aucun d'eux ne faisait les deux pour l'installation pour laquelle il a été écrit.

## Confidentialité

Display Warden n'envoie rien nulle part et n'établit aucune connexion réseau, l'installateur non plus. Il lit
la disposition des écrans auprès de Windows et écrit deux fichiers dans `%APPDATA%\DisplayWarden` : la
disposition enregistrée et un journal. Ses réglages, y compris la langue choisie dans la fenêtre, se
trouvent dans le registre sous `HKEY_CURRENT_USER\Software\DisplayWarden`, l'entrée de démarrage automatique
sous `...\CurrentVersion\Run`.

L'installateur place le programme et `uninstall.exe` dans `%LOCALAPPDATA%\Programs\Display Warden` (ou dans
le dossier que vous avez choisi), les raccourcis que vous avez choisis dans votre menu Démarrer et sur votre
Bureau, et l'entrée de **Paramètres → Applications** sous
`HKEY_CURRENT_USER\...\CurrentVersion\Uninstall\DisplayWarden`. Tout cela appartient uniquement à votre
compte Windows.

## Désinstallation

**Installé avec l'installateur :** Paramètres → Applications → Applications installées → Display Warden →
**Désinstaller**. Le programme de désinstallation supprime le programme, ses raccourcis et son entrée de
démarrage automatique ; cochez **Supprimer aussi la disposition enregistrée et le fichier journal** pour ne
rien laisser.

**Seulement l'exe :** clic droit → désactivez **Démarrer avec Windows** → **Quitter**. Supprimez ensuite
l'exe et le dossier `%APPDATA%\DisplayWarden`. Il ne reste que la clé de réglages mentionnée plus haut, que
vous pouvez supprimer avec l'Éditeur du Registre.

## Statistiques du projet

La taille qu'a atteinte Display Warden figure dans le [README anglais](../../README.md#project-statistics)
(les chiffres y sont mis à jour automatiquement).

## Compiler soi-même

Voir [CONTRIBUTING.md](CONTRIBUTING.md#compiler). En bref : `sh build.sh` avec MinGW-w64.
