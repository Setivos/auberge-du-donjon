# Le contenu (`contenu/*.json`)

Presque tout se change dans l'admin. Onglet « Fichiers » pour le reste.

- **butin.json** : `tables` (`monstre:<id>`, `coffre:bois|cuivre|or|secret`). Une table : `or: [min, max]` et jusqu'à 10 `lignes`, tirées chacune à part : `objet` + `min`/`max`, ou `tirage: "equipement"` + `niveau` (0 = celui de l'étage) + `rarete_min` ; `chance` en % ; `rare: true` ; `si.coup`.
- **monstres.json** : `comportement` parmi fonceur, sauteur, tireur, embusque, essaim, gardien, voleur, soigneur, poseur, kamikaze, duelliste, invocateur, gardien-etage. `formes` dessine le modèle : `f` (sphere, boite, cylindre, cone, prisme), `p` place, `t` taille, `r` rotation en degrés, `c` (« 1 », « 2 » ou #hex), `miroir`, `lum`. Il regarde vers +z, pieds à y = 0.
- **objets.json**, **recettes.json** (`ingredients`, `prix`, `bonus`), **equipement.json** (`pieces`, `familles`, `affixes`, `teintes`, `panoplies`), **auberge.json**, **donjon.json**, **biomes.json**, **regles.json**.

Un nouveau `pouvoir`, vent ou agrandissement demande aussi du code (`st("…")`, `vent("…")`, `travaux("…")`).
Limites de lecture : en haut de `source/donnees.h`. Vérifier avec `tools/test_pc.sh generateur` et `tools/test_pc.sh betes`.
