# Le contenu (`contenu/*.json`)

Presque tout se change dans l'admin. Onglet « Fichiers » pour le reste.

- **butin.json** : `tables` (`monstre:<id>`, `coffre:bois|cuivre|or|secret`). Une table : `or: [min, max]` et jusqu'à 10 `lignes`, tirées chacune à part : `objet` + `min`/`max`, ou `tirage: "equipement"` + `niveau` (0 = celui de l'étage) + `rarete_min` ; `chance` en % ; `rare: true` ; `si.coup`.
- **monstres.json** : `comportement` parmi fonceur, sauteur, tireur, embusque, essaim, gardien, voleur, soigneur, poseur, kamikaze, duelliste, invocateur, gardien-etage. `formes` dessine le modèle : `f` (sphere, boite, cylindre, cone, prisme), `p` place, `t` taille, `r` rotation en degrés, `c` (« 1 », « 2 » ou #hex), `miroir`, `lum`. Il regarde vers +z, pieds à y = 0. `textures` habille les couleurs dans l'ordre (noms : `TX_ID`, en haut de `source/textures.h`) ; `tx` sur une forme change la sienne.
- **objets.json**, **recettes.json** (`ingredients`, `prix`, `bonus`), **equipement.json** (`pieces`, `familles`, `affixes`, `teintes`, `panoplies`), **auberge.json**, **donjon.json**, **biomes.json**, **regles.json**.

Un nouveau `pouvoir`, vent ou agrandissement demande aussi du code (`st("…")`, `vent("…")`, `travaux("…")`).
**Employés** (`auberge.json`) : `prix`, ce qu'ils demandent pour venir (`renom`, `etage` déjà atteint, `travaux`), `valeur` (la force de l'effet) et `effet` (le texte affiché : le changer avec la valeur). `valeur` : gaspard, sa vitesse en % de celle du joueur ; mirabelle, % des clients qui veulent son plat ; bougon, plats en main (2 à 4) ; lison, ingrédients par matin ; octave, secondes ; fanette, pièces pour une panoplie complète (2 ou 3) ; baptiste, % ; plume, places ; colette et balthazar, chambres refaites après chaque nuit. Sans `effet`, l'employé n'apparaît pas : un NAS qui a encore l'ancien `auberge.json` n'en montre aucun. Un nouvel employé demande aussi du code (`employe("…")`).

**Chambres** (`auberge.json`) : `chambres`, huit au plus, dans l'ordre des places (la huitième est la suite royale, avec baldaquin et baignoire). `prix` 0 : ouverte avec ses `travaux` ; sinon elle s'achète à sa porte, dès le `renom` demandé. `nuit` : l'or que paie un client. `couleurs` : le lit, puis le mur ; `motif` : une texture (rayures, fleurs, vichy…). `reglages_chambres` : `clients` (% des clients servis qui restent dormir), `soin` (% d'or en plus si le joueur fait lui-même les trois tâches), `trouvaille` (% de chance d'un objet oublié). Sans `chambres`, l'étage reste fermé et l'ancienne prime de nuit revient.

**La journée** (`auberge.json`, `reglages_journee`) : `secondes_par_heure` (secondes réelles pour une heure de l'auberge, 5 à 600), `lever` (5 à 11 h : les dormeurs paient et descendent déjeuner) et `coucher` (18 à 23 h). Absent : 30, 7 et 22. Qui fait quoi à quelle heure est dans `source/journee.h` (`ENVIE`, `QUI`).

Limites de lecture : en haut de `source/donnees.h`. Vérifier avec `tools/test_pc.sh generateur` et `tools/test_pc.sh betes`.

## Les sons
`musiques/<moment>.ogg` : `titre`, `auberge`, `service`, `gardien`, et une par biome, au nom de son `id` (un nouveau biome a besoin de la sienne). `sons/<nom>.ogg` ou `.wav` : les bruitages, dont la liste est `BRUITS` dans `source/moteur/audio.h`.
Pour en changer un : mettre un autre fichier du même nom dans `contenu/` sur le NAS. Pour refaire ceux du jeu : `tools/sons/musiques.cx.js` et `bruits.cx.js` (la partition et les bruits, en texte), puis `tools/sons/faire.py`.
