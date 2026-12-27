# CLAUDE.md — L'Auberge du Donjon

Jeu 3D : l'auberge le jour, le donjon la nuit. Switch (.nro), Android (.apk), PC pour les tests. **Tout est écrit en français** : code, commentaires, fichiers, commits, textes du jeu.
À lire en premier : `docs/AVANCEMENT.md` (ce qui est fait, ce qui reste, les décisions), puis `docs/DONJON.md` et `docs/CONTENU.md`.

## Règles
- **Jamais dans le dépôt** : clé de signature, mot de passe, adresse du NAS, parties des joueurs. La clé Android est le secret GitHub `CLE_ANDROID`, l'adresse la variable `NAS_ADRESSE`.
- Le contenu (`contenu/*.json`) fait foi : aucun nom, prix ou pourcentage dans le code. Le contenu du NAS peut être plus récent que celui du dépôt : ne pas l'écraser sans le dire.
- Les **tables de butin se modifient dans l'admin** : toute nouvelle clé de `butin.json` doit être lue par `donnees.h`, vérifiée par `serveur.py` et éditable dans `admin.html`.
- Un texte d'équipement promet un effet exact : changer le texte et le code ensemble.
- Même jour + même étage = même donjon : `donjon.h` ne tire qu'avec `djRand`, jamais `rand()`.
- La sauvegarde garde des identifiants, jamais des numéros. Ne pas renommer un `id` déjà joué.
- L'interface doit rester utilisable **au doigt** (`AUBERGE_TACTILE=1` pour l'essayer).
- Après chaque changement : `tools/test_pc.sh tout`, regarder les captures, mettre à jour `docs/AVANCEMENT.md`.

## Organisation
| Chemin | Rôle |
|---|---|
| `source/main.c` | La boucle, l'écran titre ; **une seule unité de compilation**, tous les `.h` y sont inclus dans l'ordre |
| `source/moteur/` | Le moteur repris d'Animone 3D : plateforme, maths, rendu, texte, entrées, sons |
| `source/donjon.h` | Le générateur d'étages, sans rien du moteur |
| `source/donnees.h` | Lit `contenu/`, tire l'équipement et le butin |
| `source/nas.h` | Prend sur le NAS ce qui a changé ; sans lui, on joue avec la copie |
| `source/partage.h` | La partie partagée par le NAS : envoi, code, conflit |
| `source/joueurs.h` | Une partie par personne : « Qui joue ? », les prénoms ; `fichier("partie")` donne le fichier du joueur, ne jamais écrire `partie.json` en dur |
| `source/jeu.h` | La partie, les statistiques (`st("effet")` additionne équipement, affixes, panoplies, plat), la sauvegarde |
| `source/textures.h`, `formes.h`, `ombres.h` | Les textures dessinées par le jeu (`TX(TX_BOIS, 1)`), les formes, les ombres portées |
| `source/personnages.h`, `gens.h`, `souples.h` | Le squelette et les mouvements ; clients et employés ; le squelette des monstres |
| `source/meubles.h`, `chambres.h` | Les meubles ; l'étage : chambres, dormeurs, ménage |
| `source/modeles.h`, `monde.h`, `combat.h` | Modèles 3D, étage et caméra, monstres et coups |
| `source/auberge.h`, `service.h`, `menus.h` | La salle ; les clients, leurs goûts et la cuisine ; tout ce qui est en 2D |
| `source/nouveautes.h` | Le banquet du roi, les demandes des fidèles, l'équipe qui progresse, le marchand ambulant, le critique déguisé, les surprises |
| `source/decor.h`, `potager.h` | Tables, sièges, tapis, murs, lumières et plantes à choisir, les ambiances et leurs bonus ; le jardin et ses cultures |
| `source/allies.h`, `fetes.h` | Le monstre invité au donjon ; Noël, Halloween, l'été |
| `source/armes.h` | Changer d'arme au donjon : la ceinture, la liste, le bouton au doigt |
| `source/allure.h` | Le corps du joueur 2 : les choix et leurs identifiants |
| `source/duo.h` | Jouer à deux : `H`, `IN`, `S`, `P.pv`… sont ceux du joueur `QUI`, `incarner(q)` les échange ; `CHAQUE_HEROS` fait un tour par joueur, sans `break` ni `return` |
| `source/titre.h` | La page de titre (l'auberge et le donjon en coupe), le logo, l'image de l'icône |
| `source/classement.h` | Le défi du jour et ce qu'il échange avec le NAS |
| `source/journee.h` | L'heure de l'auberge, la lumière, ce que font les clients hors du service |
| `source/autotest.h`, `essais.h`, `galerie.h` | Les scénarios et le robot qui joue ; `galerie` : tous les modèles en images |
| `contenu/musiques/`, `contenu/sons/` | Les sons, en `.ogg`, au nom du moment, du biome ou du bruitage ; faits par `tools/sons/faire.py`, ne pas les retoucher à la main |
| `serveur/` | `serveur.py` (Python seul, port 8897), `admin.html`, `docker-compose.yml` |
| `tools/test_pc.sh` | Compile et teste : `generateur base donjon equilibre economie employes chambres journee cuisine nouveautes decor potager epices allies fetes classement armes fermeture depart joueurs duo manettes titre icone galerie gardiens tactile betes serveur tout` |
| `.github/workflows/compiler.yml` | Tests, .nro, APK, paquet du NAS et Release v0.1.<n> à chaque push sur `main` ; « publier » pour une Release à la main |

Variables : `AUBERGE_JOUR=20261226` (forcer le jour), `AUBERGE_DATA`, `AUBERGE_NAS`, `AUBERGE_ECRAN=1600x720`, `AUBERGE_TACTILE=1`, `AUBERGE_DUO=1` (deux robots dans `equilibre`), `AUBERGE_CAPTURES`.
