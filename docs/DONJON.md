# Le donjon et le combat

**Le jour** change à 5 h (heure de la console). `graineEtage(jour, joueur, descente, étage)` : la descente n° 1 ignore le joueur (même donjon pour tous), les suivantes sont des échos à +4 % de vie et d'attaque chacune.

| Étages | Monde | Danger au sol | Gardien |
|---|---|---|---|
| 1–5 | Les Caves Oubliées | fromage collant | Le Roi Croûte |
| 6–10 | La Champignonnière | spores | La Mère Truffe |
| 11–15 | Les Cuisines Englouties | eau électrisée par moments | Le Kraken Marmite |
| 16–20 | La Forge aux Braises | lave | Le Dragon Fourneau |
| 21–25 | Le Garde-Manger de Givre | glace | La Reine Sorbet |
| 26–30 | Le Désert des Épices | sables mouvants | Le Sphinx Loukoum |

**Choisir l'étage** : page « Donjon », « Choisir l'étage » (`departMax`, `menus.h`). Tout étage fini est ouvert : on a pris son escalier, ou vaincu le dernier gardien. Le monte-plats ajoute le plus profond atteint, même pas fini.

**Le défi du jour** : la descente n° 1, si elle part de l'étage 1. On classe par étage atteint, puis monstres vaincus, puis temps (`classement.h`). Un seul résultat par jour et par joueur ; il est noté à chaque étage, donc fermer le jeu ne le perd pas.
**Un allié** (`allies.h`) : le monstre timide servi à table est d'une espèce déjà vaincue, jamais un gardien. Servie assez souvent, elle devient amie ; invitée depuis le bestiaire, elle se bat pendant le premier étage de chaque descente.

**Salles** : départ, monstres, trésor, marchand, piège, coin cuisine, passage secret (un mur fissuré à frapper), escalier ou gardien.
**Remonter** par l'escalier garde tout. Tomber ou abandonner perd environ la moitié du sac ; l'or et l'équipement restent.

**Combat** : dégâts = attaque × famille × 60 / (60 + défense), × 1,5 sur la faiblesse, × 1,75 en critique. Le 3e coup d'une suite est plus fort. La roulade rend intouchable. Une marque au sol annonce chaque attaque. Les gardes s'ouvrent dans le dos ou avec un perce-garde ; un fonceur qui tape un mur est étourdi ; un kamikaze blesse aussi les siens ; un voleur rattrapé rend le double.

**Gardiens** : chacun a une attaque à lui (`signature` dans `combat.h`), en cercles qui se remplissent puis éclatent : pluie de fromage qui colle, ronds de spores qui s'élargissent, tentacules en ligne, souffle en éventail qui brûle le sol, couronne de glace. Elle s'élargit sous la moitié de la vie.

**La façon de vaincre** : dans une table de butin, `"si": {"coup": "tranchant"}` ne vaut que si le dernier coup est de cette sorte. Changer d'arme, c'est changer de menu : on le fait en plein étage (`armes.h`), entre deux coups, parmi une arme par sorte.
**Variantes** : doré (vie ×1,5, butin ×3), costaud (vie ×1,8, attaque ×1,2, butin ×2), affamé (vitesse ×1,3, butin ×1,5).
**Pitié** : après 18 pièces sans « rare » ou mieux, la suivante l'est.
