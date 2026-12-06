<!-- translation: CONTRIBUTING.md f89d94fe3562b865 -->
# Contribuer

<!-- languages -->
[English](../../CONTRIBUTING.md) · [简体中文](../zh-Hans/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · **Français** · [বাংলা](../bn/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [اردو](../ur/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md)
<!-- /languages -->

> [!NOTE]
> Cette traduction a été réalisée avec l'aide de l'IA. L'[original anglais](../../CONTRIBUTING.md) fait foi.

Merci de vouloir aider ! Display Warden est un petit projet de loisir, donc tout rapport de bogue, toute
correction de traduction et toute idée sont les bienvenus.

Merci de respecter le [Code de conduite](CODE_OF_CONDUCT.md) dans les tickets, les discussions et les Pull requests.

## Signaler des bogues

Ouvrez un [ticket](https://github.com/Rheinwolf/display-warden/issues/new/choose) (Issue) avec le formulaire
**Bug report** et indiquez :

- la version de Display Warden (survolez l'icône de la zone de notification),
- votre version de Windows et votre carte graphique,
- vos écrans et la façon dont ils sont branchés (par exemple « moniteur 4K en DisplayPort, téléviseur via un récepteur AV en HDMI »),
- ce que vous avez fait, ce qui s'est passé et ce que vous attendiez,
- les lignes du fichier journal (clic droit sur l'icône → **Ouvrir le fichier journal**).

> [!NOTE]
> Le journal contient les noms de vos écrans et les chemins de périphérique de votre carte graphique, rien
> de personnel. Jetez tout de même un coup d'œil avant de le publier.

Les problèmes de sécurité passent par la voie privée décrite dans [SECURITY.md](SECURITY.md), pas par un ticket public.

## Traductions

Le programme parle la langue de Windows, avec l'anglais comme solution de repli. Tous ses textes sont dans
[`src/strings.c`](../../src/strings.c), un bloc par langue, avec l'anglais en premier comme référence :

- Gardez chaque texte. Un texte manquant retombe sur l'anglais, et la vérification ci-dessous échoue.
- Gardez les espaces réservés (`%s`) exactement tels quels, dans le même ordre.
- Gardez le `&` qui marque la lettre du menu, et choisissez une lettre unique dans le menu.
- Écrivez les lettres hors ASCII sous forme d'échappements `\x` (`\x00e4` pour ä), afin que le fichier reste
  en ASCII pur. Une lettre ou un chiffre juste après un échappement doit commencer un nouveau morceau de
  chaîne : `L"\x00e4" L"hle"`.
- Utilisez les mots que Windows emploie lui-même dans ses paramètres d'affichage dans votre langue.

### La documentation

Le README, ce fichier, [SECURITY.md](SECURITY.md), [ACCESSIBILITY.md](ACCESSIBILITY.md),
[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) et les pages du wiki dans [`wiki/`](../../wiki) sont traduits. Les
traductions ont été faites avec l'aide de l'IA, et l'anglais reste la version principale. Les traductions
des documents se trouvent dans [`translations/`](..), un dossier par langue, avec les mêmes noms de fichier
qu'en anglais. Les pages du wiki d'une langue se trouvent dans `wiki/<code>/` et se terminent par son
code, par exemple `FAQ-de.md`.

- Corrigez une traduction avec une Pull request qui ne modifie que ce fichier.
- Laissez la première ligne (`<!-- translation: ... -->`), la barre de langues et les liens tels quels.
- La première ligne contient une somme de contrôle du texte anglais à partir duquel la traduction a été
  faite. Quand le texte anglais change, la vérification ci-dessous échoue jusqu'à ce que chaque traduction
  ait suivi, de sorte qu'elles ne peuvent pas prendre de retard. Si vous modifiez un document anglais,
  dites-le dans votre Pull request ; vous n'avez pas besoin de le traduire vous-même.
- Les tickets, discussions et Pull requests peuvent être rédigés dans votre propre langue.

## Code

Tout le programme est du C pur avec l'API Windows, sans framework et sans autre bibliothèque :

| Fichier | Contenu |
|---|---|
| [`src/topology.c`](../../src/topology.c) | La disposition sous forme de données : comparer, décrire, vérifier quels écrans sont là, enregistrer dans un fichier et relire. Aucun appel Windows, donc testable partout. |
| [`src/display.c`](../../src/display.c) | Le dialogue avec Windows : `QueryDisplayConfig`, `SetDisplayConfig`, `DisplayConfigGetDeviceInfo`. |
| [`src/main.c`](../../src/main.c) | L'icône de la zone de notification, le menu, les événements (`WM_DISPLAYCHANGE`, arrivée et retrait d'un moniteur, sortie de veille, déverrouillage), le journal. |
| [`src/strings.c`](../../src/strings.c) | Tous les textes du programme, par langue. |
| [`tests/test_topology.c`](../../tests/test_topology.c) | Tests pour `topology.c` avec des dispositions inventées. |

Règles importantes :

- **La logique pure va dans `topology.c`**, pour pouvoir la tester sans vrais écrans.
- **Pas d'accès réseau, pas de nouveaux programmes, pas de droits d'administrateur.** Tout le reste
  demande une très bonne raison et une mise à jour de la section Confidentialité du README et de SECURITY.md.
- **N'envoyez jamais à Windows une disposition qui ne correspond pas au matériel.** Dans le doute, ne faites
  rien et écrivez pourquoi dans le journal.
- Les commentaires de code, les lignes de journal, les messages de commit et la documentation sont en **anglais**. Les fichiers source sont en ASCII pur.

### Compiler

Avec [MinGW-w64](https://www.mingw-w64.org/), sous Linux (`sudo apt install gcc-mingw-w64-x86-64`) ou sous
Windows dans un shell MinGW64 de [MSYS2](https://www.msys2.org/) (`pacman -S mingw-w64-x86_64-gcc`) :

```sh
sh build.sh
```

Cela produit `build/DisplayWarden.exe` et `build/test_topology.exe`. Les avertissements comptent comme des
erreurs. Les versions publiées sont construites de la même manière par GitHub Actions.

### Tester

Toutes les vérifications, dans le dossier du dépôt :

```sh
python3 .github/check.py      # dépôt, versions, textes, traductions
sh tests/run.sh               # tests de logique avec AddressSanitizer (Linux ou macOS)
build/test_topology.exe       # les mêmes tests sous Windows, après build.sh
```

`check.py` se termine par « All good » ou indique ce qui a échoué. `python3 .github/check.py --fix-bars`
réécrit les barres de langues quand une langue a été ajoutée. GitHub les exécute toutes à chaque push et à
chaque Pull request (voir [`.github/workflows/check.yml`](../../.github/workflows/check.yml)), les tests
Windows sur une vraie machine Windows.

Ce que les tests automatiques ne peuvent pas faire, c'est éteindre et rallumer de vrais écrans. Pour une
modification dans `display.c` ou `main.c`, indiquez donc dans la Pull request avec quels écrans vous l'avez essayée.

### Versions

Chaque commit sur `main` est une nouvelle version, et chaque version reçoit tout cela automatiquement de
GitHub Actions ([`release.yml`](../../.github/workflows/release.yml)) :

- **Release :** les vérifications s'exécutent, l'exe est construit, le tag `vX.Y.Z` et la release sont
  créés avec la section de cette version du `CHANGELOG.md` comme notes, avec l'exe, un zip et leurs sommes
  de contrôle SHA256. Une section manquante dans le changelog fait échouer la release.
- **Package :** la version X.Y.Z du paquet npm `@rheinwolf/display-warden` sur GitHub Packages, avec le
  code source de ce tag et l'exe de sa release. Les versions manquantes y sont ajoutées, rien n'est
  jamais supprimé.
- **Deployment :** l'exécution de la release est un déploiement vers l'environnement `release`, lié à la
  page de la release, de sorte que la liste *Deployments* du dépôt montre chaque version.
- **Entrée de projet :** la Pull request arrive dans le projet GitHub *Display Warden* grâce au workflow
  intégré *Auto-add to project* du projet.

Dependabot maintient les GitHub Actions à jour.

Chaque release change la version à tous ces endroits, et `check.py` s'assure qu'ils concordent :

- `src/version.h` (quatre lignes)
- la ligne `**Version x.y.z**` dans `README.md` et dans `translations/*/README.md`
- la version prise en charge dans le tableau de `SECURITY.md` et de ses traductions
- une nouvelle entrée en haut de `CHANGELOG.md`

Comme chaque Pull request fusionnée est une release, la vérification d'une Pull request échoue tant que sa
version n'est pas supérieure à celle de `main`. Si vous ne savez pas quel numéro prendre, laissez-le : le
mainteneur le fixe avant la fusion.

## Pull requests

Gardez-les petites et centrées sur un seul sujet, décrivez ce qui a changé et pourquoi, et remplissez la
liste de contrôle du modèle.

Chaque modification, y compris celles du mainteneur, entre dans `main` par une Pull request en exactement un
commit, et chaque Pull request fusionnée devient une release avec son propre numéro de version.

En contribuant, vous acceptez que votre travail soit publié sous la [licence MIT](../../LICENSE) du projet,
et vous respectez le [Code de conduite](CODE_OF_CONDUCT.md).
