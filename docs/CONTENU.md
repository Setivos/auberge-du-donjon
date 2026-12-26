# Le contenu (`contenu/*.json`)

Presque tout se change dans l'admin. Onglet « Fichiers » pour le reste.

- **butin.json** : `tables` (`monstre:<id>`, `coffre:bois|cuivre|or|secret`). Une table : `or: [min, max]` et jusqu'à 10 `lignes`, tirées chacune à part : `objet` + `min`/`max`, ou `tirage: "equipement"` + `niveau` (0 = celui de l'étage) + `rarete_min` ; `chance` en % ; `rare: true` ; `si.coup`.
- **monstres.json** : `comportement` parmi fonceur, sauteur, tireur, embusque, essaim, gardien, voleur, soigneur, poseur, kamikaze, duelliste, invocateur, gardien-etage. `formes` dessine le modèle : `f` (sphere, boite, cylindre, cone, prisme), `p` place, `t` taille, `r` rotation en degrés, `c` (« 1 », « 2 » ou #hex), `miroir`, `lum`. Il regarde vers +z, pieds à y = 0.
- **objets.json**, **recettes.json** (`ingredients`, `prix`, `bonus`), **equipement.json** (`pieces`, `familles`, `affixes`, `teintes`, `panoplies`), **auberge.json**, **donjon.json**, **biomes.json**, **regles.json**.

Un nouveau `pouvoir`, vent ou agrandissement demande aussi du code (`st("…")`, `vent("…")`, `travaux("…")`).
**Employés** (`auberge.json`) : `prix`, ce qu'ils demandent pour venir (`renom`, `etage` déjà atteint, `travaux`), `valeur` (la force de l'effet) et `effet` (le texte affiché : le changer avec la valeur). `valeur` : gaspard, sa vitesse en % de celle du joueur ; mirabelle, % des clients qui veulent son plat ; bougon, plats en main (2 à 4) ; lison, ingrédients par matin ; octave, secondes ; fanette, pièces pour une panoplie complète (2 ou 3) ; baptiste, % ; plume, places. Sans `effet`, l'employé n'apparaît pas : un NAS qui a encore l'ancien `auberge.json` n'en montre aucun. Un nouvel employé demande aussi du code (`employe("…")`).

Limites de lecture : en haut de `source/donnees.h`. Vérifier avec `tools/test_pc.sh generateur` et `tools/test_pc.sh betes`.

## Les sons
`musiques/<moment>.ogg` : `titre`, `auberge`, `service`, `gardien`, et une par biome, au nom de son `id` (un nouveau biome a besoin de la sienne). `sons/<nom>.ogg` ou `.wav` : les bruitages, dont la liste est `BRUITS` dans `source/moteur/audio.h`.
Pour en changer un : mettre un autre fichier du même nom dans `contenu/` sur le NAS. Pour refaire ceux du jeu : `tools/sons/musiques.cx.js` et `bruits.cx.js` (la partition et les bruits, en texte), puis `tools/sons/faire.py`.
