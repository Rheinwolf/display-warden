<!-- translation: Troubleshooting.md 3a3e48b7be534697 -->
# Dépannage

<!-- languages -->
[English](Troubleshooting) · [简体中文](Troubleshooting-zh-Hans) · [हिन्दी](Troubleshooting-hi) · [Español](Troubleshooting-es) · [العربية](Troubleshooting-ar) · **Français** · [বাংলা](Troubleshooting-bn) · [Português](Troubleshooting-pt) · [Русский](Troubleshooting-ru) · [Bahasa Indonesia](Troubleshooting-id) · [اردو](Troubleshooting-ur) · [Deutsch](Troubleshooting-de) · [日本語](Troubleshooting-ja) · [Italiano](Troubleshooting-it) · [Polski](Troubleshooting-pl) · [Nederlands](Troubleshooting-nl)
<!-- /languages -->

> [!NOTE]
> Cette traduction a été réalisée avec l'aide de l'IA. L'[original anglais](Troubleshooting) fait foi.

La plupart des réponses se trouvent dans le journal : clic droit sur l'icône de la zone de notification →
**Ouvrir le fichier journal**. Chaque ligne commence par l'heure, cherchez donc le moment où cela s'est produit.

## Rien ne se passe quand l'écran se rallume

- L'icône est-elle là et affiche-t-elle *Surveillance active* quand vous la survolez ? *En pause* signifie
  que **Restaurer automatiquement** est désactivé.
- Le journal montre-t-il `Event: display changed` à ce moment-là ? Sinon, Windows n'a signalé aucun
  changement. Essayez **Restaurer la disposition maintenant**.
- Le journal indique `Layout differs (attempt 3)` et ensuite plus rien : trois essais n'ont pas tenu,
  donc Display Warden attend le prochain changement des écrans connectés. Les lignes `is:` et `should be:`
  montrent ce qui est différent, et `SetDisplayConfig:` montre ce que Windows a répondu.

## « Tous les écrans ne sont pas là »

Windows ne voit pas un écran de la disposition enregistrée. Avec un récepteur AV entre les deux, le
récepteur peut avoir besoin de quelques secondes de plus que le téléviseur. Si l'écran est vraiment allumé
et reste pourtant absent, enregistrez de nouveau la disposition : il est peut-être branché sur un autre
port qu'avant.

## « La restauration a échoué »

Cherchez la ligne `SetDisplayConfig:` dans le journal. Réponses courantes :

| Numéro | Signification | Que faire |
|---|---|---|
| 87 | Windows n'accepte pas la disposition telle quelle | Enregistrer de nouveau la disposition avec tous les écrans allumés |
| 31 | Le pilote graphique l'a refusée | Mettre à jour le pilote, puis enregistrer de nouveau |
| 5 | Accès refusé | Arrive sur l'écran de verrouillage ou dans une session Bureau à distance ; une nouvelle tentative a lieu à votre retour |

`A graphics card of the saved layout is not there` signifie que la carte graphique a été remplacée ou
déplacée vers un autre emplacement : enregistrez de nouveau la disposition.

## L'écran scintille lors de la restauration de la disposition

C'est normal, la même chose se produit quand vous modifiez la disposition dans les paramètres de Windows.
Cela arrive une fois par restauration, 3 fois de suite au maximum.

## Windows SmartScreen ou mon antivirus met en garde contre l'exe

L'exe n'est pas signé, donc Windows ne le connaît pas encore. Comparez la somme de contrôle SHA256 avec
celle de la release (voir SECURITY.md) et choisissez **Informations complémentaires → Exécuter quand même**.

## Toujours bloqué ?

Ouvrez un [ticket](https://github.com/Rheinwolf/display-warden/issues/new/choose) avec le formulaire de
rapport de bogue et collez les lignes du journal.
