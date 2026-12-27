# Le contenu (`contenu/*.json`)

Presque tout se change dans l'admin. Onglet « Fichiers » pour le reste.

- **butin.json** : `tables` (`monstre:<id>`, `coffre:bois|cuivre|or|secret`). Une table : `or: [min, max]` et jusqu'à 10 `lignes`, tirées chacune à part : `objet` + `min`/`max`, ou `tirage: "equipement"` + `niveau` (0 = celui de l'étage) + `rarete_min` ; `chance` en % ; `rare: true` ; `si.coup`.
- **monstres.json** : `comportement` parmi fonceur, sauteur, tireur, embusque, essaim, gardien, voleur, soigneur, poseur, kamikaze, duelliste, invocateur, gardien-etage. `formes` dessine le modèle : `f` (sphere, boite, cylindre, cone, prisme), `p` place, `t` taille, `r` rotation en degrés, `c` (« 1 », « 2 » ou #hex), `miroir`, `lum`. Il regarde vers +z, pieds à y = 0. `textures` habille les couleurs dans l'ordre (noms : `TX_ID`, en haut de `source/textures.h`) ; `tx` sur une forme change la sienne.
- **objets.json**, **recettes.json** (`ingredients`, `prix`, `bonus`), **equipement.json** (`pieces`, `familles`, `affixes`, `teintes`, `panoplies`), **auberge.json**, **donjon.json**, **biomes.json**, **regles.json**.

Un nouveau `pouvoir`, vent ou agrandissement demande aussi du code (`st("…")`, `vent("…")`, `travaux("…")`).
**À deux** (`regles.json`) : `duo_monstres_pv`, la vie des monstres quand on joue à deux, multipliée (1 : comme seul) ; `duo_relever_secondes`, le temps à rester près de l'autre pour le relever ; `duo_relever_vie`, la vie qu'il retrouve, en %. Se règlent aussi dans l'admin, « Difficulté ».

**Employés** (`auberge.json`) : `prix`, ce qu'ils demandent pour venir (`renom`, `etage` déjà atteint, `travaux`), `valeur` (la force de l'effet) et `effet` (le texte affiché : le changer avec la valeur). `valeur` : gaspard, sa vitesse en % de celle du joueur ; mirabelle, % des clients qui veulent son plat ; bougon, plats en main (2 à 4) ; lison, ingrédients par matin ; octave, secondes ; fanette, pièces pour une panoplie complète (2 ou 3) ; baptiste, % ; plume, places ; colette et balthazar, chambres refaites après chaque nuit. Sans `effet`, l'employé n'apparaît pas : un NAS qui a encore l'ancien `auberge.json` n'en montre aucun. Un nouvel employé demande aussi du code (`employe("…")`).

**Chambres** (`auberge.json`) : `chambres`, huit au plus, dans l'ordre des places (la huitième est la suite royale, avec baldaquin et baignoire). `prix` 0 : ouverte avec ses `travaux` ; sinon elle s'achète à sa porte, dès le `renom` demandé. `nuit` : l'or que paie un client. `couleurs` : le lit, puis le mur ; `motif` : une texture (rayures, fleurs, vichy…). `reglages_chambres` : `clients` (% des clients servis qui restent dormir), `soin` (% d'or en plus si le joueur fait lui-même les trois tâches), `trouvaille` (% de chance d'un objet oublié). Sans `chambres`, l'étage reste fermé et l'ancienne prime de nuit revient.

**La journée** (`auberge.json`, `reglages_journee`) : `secondes_par_heure` (secondes réelles pour une heure de l'auberge, 5 à 600), `lever` (5 à 11 h : les dormeurs paient et descendent déjeuner) et `coucher` (18 à 23 h). `repas_prix` : ce que paie un client qui mange hors du service, en % du prix du plat (0 à 300) ; `plats_gardes` : tant que la salle n'a pas servi, on garde ce nombre de plats pour le service (0 à 99). Absent : 30, 7, 22, 100 et 20. Qui fait quoi à quelle heure est dans `source/journee.h` (`ENVIE`, `QUI`).

**Les goûts et le service** : `gouts` (simple, sucre, viande, mer, epice, ombre, raffine) sur les recettes, les clients et les moments ; `geste` d'une recette : saisir, remuer ou assaisonner. Dans `auberge.json` : un client a aussi `exigeant` (ne vient que si la carte a ce qu'il aime), `moment` (ne vient qu'à celui-là), `coeurs` (pour devenir fidèle), `cadeau` (`sorte` : or, renom, objet ou equipement ; `nombre` ; `objet` ou `rarete`) et `phrases` (`aime`, `content`, `decu` : trois au plus, 71 octets chacune ; la police n'a pas le caractère « … », écrire trois points). `moments` : quatre au plus, du plus tôt au plus tard ; `affluence`, `patience` et `pourboire` en %. `reglages_service` : `envie_gout` et `envie_moment` (le poids qui s'ajoute aux 10 d'un plat ordinaire), `plat_du_jour_demande`, `plat_du_jour_prix`, `pourboire_aime`, `pourboire_geste`, `fidele_retour`, `fidele_patience` (en %), `brule_apres` (secondes, 0 : jamais). Ce qui manque à un contenu du NAS plus ancien se prend dans celui du jeu (`completer`, `source/donnees.h`). L'ordre des douze clients ne change pas : le code les connaît par leur place.

Limites de lecture : en haut de `source/donnees.h`. Vérifier avec `tools/test_pc.sh generateur` et `tools/test_pc.sh betes`.

## Les sons
`musiques/<moment>.ogg` : `titre`, `auberge`, `service`, `gardien`, et une par biome, au nom de son `id` (un nouveau biome a besoin de la sienne). `sons/<nom>.ogg` ou `.wav` : les bruitages, dont la liste est `BRUITS` dans `source/moteur/audio.h`.
Pour en changer un : mettre un autre fichier du même nom dans `contenu/` sur le NAS. Pour refaire ceux du jeu : `tools/sons/musiques.cx.js` et `bruits.cx.js` (la partition et les bruits, en texte), puis `tools/sons/faire.py`.

**L'équipe qui progresse** (`auberge.json`) : un employé a `par_niveau` (ce que gagne `valeur` à chaque niveau, arrondi en dessous) et `talent` (`nom`, `texte`, `valeur`). Le nombre égal à `valeur` dans `effet` suit le niveau à l'écran. `reglages_equipe` : `niveau_2` à `niveau_5`, les services demandés, et `talent`, le niveau où il vient. L'effet de chaque talent est dans le jeu : changer sa valeur et son texte ensemble.

**Les demandes** : un client a `quete` : `sorte` (objet ou monstre), `cible`, `nombre`, `recette` (celle qu'il donne) et `phrase` (100 lettres). Une recette avec `secrete` ne s'apprend que là ; elle doit donc être promise par un client.

**Le décor** (`auberge.json`, `decor`, 64 au plus) : 42 modèles, chacun d'une `sorte` (table, siege, tapis, mur, lumiere, plante) et d'une `forme` (`FORME_ID`, `source/donnees.h`), avec un `prix`, le `renom` demandé, un `effet` de `valeur` % et une `ambiance`. Effets dans la salle : patience, pourboire, affluence, nuit, repas ; au donjon : vie, attaque, defense, critique, butin, or. Il faut un modèle gratuit par sorte.

**Les ambiances** (`auberge.json`, `ambiances`, douze au plus) : `effet3` et `valeur3` dès trois modèles posés, `effet6` et `valeur6` en plus quand les six en sont. Le jeu écrit les textes d'après les valeurs.

**Le potager** (`auberge.json`, `potager`) : le nombre de carrés, l'arrosage et les `cultures` (ce qu'on sème, ce qu'on récolte, en combien d'heures de l'auberge). Le temps y avance avec l'horloge, et d'une journée quand le donjon change.

**Les fêtes** (`auberge.json`, `fetes`, huit au plus) : `du` et `au` (mois-jour, l'année peut être franchie), `decor` (sapin, citrouille, lampions), trois `couleurs`, `affluence` (% de clients en plus), `invites` (% des clients qui sont des invités), `prime` (% payés en plus), trois `phrases` (ravi, servi, déçu). Une recette avec `fete` n'est à la carte que pendant cette fête.

**Les alliés** (`auberge.json`, `reglages_allies`) : `repas` pour devenir ami (0 : jamais), `force` (% de l'attaque du héros), `cadence` (centièmes de seconde entre deux coups).

**Les enseignes** (`auberge.json`, `enseignes`) : `debuts` et `fins`, les mots dont le jeu compose le nom de chaque auberge au classement.

**Ajouter au contenu d'un NAS plus ancien** : un élément marqué `"depuis": 1` est ajouté par le jeu quand la `version` du fichier du NAS est plus basse ; une clé absente d'`auberge.json` est prise dans le jeu.

**Les événements** (`auberge.json`, `reglages_evenements`) : `banquet_tous_les` (services entre deux banquets, 0 : jamais), `banquet_delai` (services pour tout réunir), `banquet_renom` (demandé), `banquet_gain` (renom gagné, un tiers perdu si c'est manqué) ; `marchand_chance` (%), `marchand_recette` (prix d'une recette, en fois le prix du plat) ; `critique_chance` (% par service), `critique_gain` (renom au plus, en plus ou en moins) ; `surprise_chance` (% par service : bagarre, souris ou orage).
