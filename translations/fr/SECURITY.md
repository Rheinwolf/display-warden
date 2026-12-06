<!-- translation: SECURITY.md cb1d2cc008419ec7 -->
# Politique de sécurité

<!-- languages -->
[English](../../SECURITY.md) · [简体中文](../zh-Hans/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Español](../es/SECURITY.md) · [العربية](../ar/SECURITY.md) · **Français** · [বাংলা](../bn/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [اردو](../ur/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [日本語](../ja/SECURITY.md) · [Italiano](../it/SECURITY.md) · [Polski](../pl/SECURITY.md) · [Nederlands](../nl/SECURITY.md)
<!-- /languages -->

> [!NOTE]
> Cette traduction a été réalisée avec l'aide de l'IA. L'[original anglais](../../SECURITY.md) fait foi.

## Versions prises en charge

Seule la dernière version publiée reçoit des corrections.

| Version | Prise en charge |
|---|---|
| 0.2.x | oui |
| plus anciennes | non, merci de mettre à jour |

## Signaler un problème

Merci de signaler les problèmes de sécurité **en privé**, pas dans un ticket public : utilisez
[Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) dans l'onglet
Security. Vous recevez une réponse dès que possible ; c'est un projet de loisir, cela peut donc prendre quelques jours.

## Ce que Display Warden fait sur votre PC

C'est un seul exe qui s'exécute avec vos droits d'utilisateur normaux. Il ne demande jamais de droits d'administrateur, et l'installateur
non plus.

- Il lit et applique la disposition des écrans avec les fonctions Windows `QueryDisplayConfig`,
  `SetDisplayConfig` et `DisplayConfigGetDeviceInfo`, les mêmes que celles des paramètres d'affichage de Windows.
- Il écrit deux fichiers dans `%APPDATA%\DisplayWarden` : `layout.dat` (la disposition enregistrée) et
  `log.txt` (1 Mo au maximum, ensuite il en commence un nouveau et garde le dernier sous le nom `log.txt.old`).
- Il conserve ses réglages sous `HKEY_CURRENT_USER\Software\DisplayWarden` et, uniquement si vous
  l'activez, une entrée de démarrage automatique sous `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run`.
- Il n'établit **aucune connexion réseau** et ne lance aucun autre programme, sauf que **Ouvrir le fichier journal**
  et **Ouvrir le dossier de données** demandent à Windows d'ouvrir le fichier ou le dossier avec votre
  programme habituel, et que le lien dans la fenêtre ouvre la page de ce projet dans votre navigateur.

## Ce que fait l'installateur

`DisplayWarden-<version>-setup.exe` embarque le programme et l'installe pour votre compte Windows uniquement :

- Il copie `DisplayWarden.exe` et lui-même sous le nom `uninstall.exe` dans
  `%LOCALAPPDATA%\Programs\Display Warden` ou dans le dossier que vous choisissez (un dossier sur un lecteur
  avec une lettre ; les chemins réseau, `..` et les caractères bizarres sont refusés). Un Display Warden en
  cours d'exécution est fermé d'abord, et le nouveau programme est écrit à côté de l'ancien puis prend son
  nom, de sorte qu'une mise à jour ratée ne laisse jamais la moitié d'un programme.
- Il écrit l'entrée de **Paramètres → Applications** sous
  `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Uninstall\DisplayWarden`, l'entrée de
  démarrage automatique si vous le souhaitez, et les raccourcis que vous avez choisis. Rien en dehors de vos
  propres dossiers d'utilisateur et de votre registre.
- Le programme de désinstallation ne supprime que les fichiers que l'installateur y a mis, et l'entrée de
  démarrage automatique seulement si elle pointe dans le dossier d'installation. Avec **Supprimer aussi la
  disposition enregistrée et le fichier journal**, il supprime aussi `%APPDATA%\DisplayWarden` et les
  réglages. Comme un programme en cours d'exécution ne peut pas se supprimer lui-même, un `cmd.exe` masqué
  supprime `uninstall.exe` et le dossier vide deux secondes plus tard.
- Il n'établit aucune connexion réseau et ne télécharge rien.

## Comment il se protège

- **Pas d'injection de DLL :** les DLL de Windows ne sont chargées que depuis `System32`, jamais depuis le
  dossier dans lequel l'exe a été téléchargé. Les programmes n'importent que des DLL que Windows prend
  toujours dans `System32` (les « DLL connues ») et les contrôles communs, que le manifeste prend dans le
  magasin côte à côte (side-by-side) de Windows ; toute autre DLL est chargée plus tard et uniquement depuis
  `System32`. GitHub vérifie la liste des imports des deux programmes à chaque push.
- **La disposition enregistrée est vérifiée avant utilisation :** `layout.dat` n'est lu que si sa taille,
  sa version et la taille de ses structures sont exactement les bonnes, si chaque référence qu'il contient
  pointe vers un emplacement valide et si chaque nom a une fin. Un fichier abîmé ou glissé là par un
  tiers est ignoré, jamais utilisé à moitié. Les tests dans `tests/` lui donnent exprès des fichiers abîmés.
- **Pas de mauvaise disposition pour votre matériel :** la disposition n'est envoyée à Windows que si chaque
  carte graphique qu'elle contient est retrouvée grâce à son chemin de périphérique. Sinon, Display Warden
  ne fait rien et écrit pourquoi dans le journal.
- **Pas de boucle de scintillement :** une disposition qui ne tient pas est essayée 3 fois au plus, puis
  Display Warden attend que les écrans connectés changent.
- **Enregistrement sûr :** une nouvelle disposition est écrite dans un nouveau fichier qui prend ensuite le
  nom, de sorte qu'un plantage pendant l'enregistrement ne laisse jamais de disposition à moitié écrite.
- **Installation testée :** à chaque push, GitHub installe l'installateur en silence sur une vraie machine
  Windows, vérifie chaque fichier, valeur de registre et raccourci, le désinstalle et vérifie qu'il ne reste rien.
- **Compilation durcie :** les deux programmes sont construits avec ASLR (aussi à haute entropie), DEP,
  protection de la pile et `_FORTIFY_SOURCE`, les avertissements comptent comme des erreurs, et les GitHub
  Actions sont épinglées sur des commits complets.

## Les programmes ne sont pas signés

La signature de code coûte de l'argent chaque année, donc ni l'installateur ni l'exe ne sont signés et
Windows SmartScreen peut vous avertir. Chaque version publiée indique les sommes de contrôle SHA256 de
l'installateur et de l'exe portable, construits par GitHub Actions à partir du code de ce dépôt. Pour vérifier
votre téléchargement, dans PowerShell :

```powershell
Get-FileHash .\DisplayWarden-*-setup.exe -Algorithm SHA256
```

Le résultat doit être identique à la ligne de `DisplayWarden-<version>-setup.exe` dans la release (pour l'exe seul :
`DisplayWarden-<version>-portable.exe`).

## Ce que contient le journal

Des heures, les noms de vos écrans (tels que les écrans les signalent), les chemins de périphérique de vos
cartes graphiques et la disposition sous forme de nombres. Pas de nom d'utilisateur, pas de chemins de
dossiers, rien sur vos fichiers ou vos fenêtres.
