# Avancement

## Fait (lot 1)
Donjon du jour et échos, 25 étages, 35 monstres modélisés, 5 gardiens, 14 vents, combat (6 familles d'armes, tous les pouvoirs et affixes), coffres, marchand, marmite, passages secrets, voleurs ; équipement, teintures, améliorations, panoplies ; réserve, 30 recettes, service en temps réel, 12 clients, 15 agrandissements, épicerie, bestiaire qui se dévoile ; tutoriel ; sauvegarde ; tactile ; serveur, admin et simulateur de butin ; tests et compilation.

## Fait (lot 2)
- Les 8 **employés** : page « Équipe », embauche (or, plus un renom, un étage ou des travaux), un modèle 3D et un effet chacun. Gaspard sert les plats que le joueur a laissé passer, Mirabelle cuisine son plat (et boude un service si on le change), Bougon donne un troisième plat en main, Lison des ingrédients chaque matin, Octave un verre aux impatients, Fanette des panoplies complètes à deux pièces, Baptiste de meilleurs prix à la forge, Plume suit au donjon et agrandit le sac. Prix, conditions et force se règlent dans l'admin.
- Une **attaque à lui pour chaque gardien**, annoncée au sol.
- Tests `employes` et `gardiens`.

## Fait (lot 3)
- La **partie partagée** par le NAS : écran titre → « Partie partagée », un code à six chiffres pour chaque autre console. Chaque sauvegarde part vers le NAS ; au lancement, la console prend la plus récente. Si deux consoles ont avancé chacune de leur côté, le jeu demande laquelle garder. NAS éteint : on joue sur la console, et ça repart au retour du NAS. L'admin liste les parties et peut donner un code.

- **Musiques et bruitages** à lui : 9 musiques autour d'un même motif (titre, auberge, service, gardien et une par biome) et 42 bruitages (bois, cuivre, vaisselle, cloche), des pas selon le sol. Un son par famille d'arme, un pour le plat prêt, le client qui part fâché, l'attaque signature…
- Le bilan du service ne se ferme plus tout seul quand on martelait A.

- **Équilibre** revu avec un robot qui joue des soirées entières (descente, service, achats : `test_pc.sh economie`). Avant : tout était acheté en 4 soirées, moins de deux heures. Maintenant : 4 ou 5 achats le premier soir, une vingtaine sur 23 après 7 soirées (environ 3 heures), le dernier gardien vers la 5e à 7e soirée. La salle rapporte plus que l'or du donjon au début ; plats plus chers, travaux plus chers, or du donjon et revente d'équipement plus bas, monstres plus durs avec les étages. `regles.json` a deux réglages de plus : `revente` et `experience`.

## Fait (lot 4)
- **Tout est redessiné** : 28 textures faites par le jeu, de vraies ombres portées, des meubles arrondis, et cinq décors de donjon (murs, sol, torches, objets propres à chaque biome).
- **Personnages** sur un squelette de 19 os, d'après Animone 3D : grands yeux, mèches, habits, marche, course, coups, roulade, gestes de métier. Le héros, 12 clients, 10 employés, l'épicière, le marchand, le chat. Les monstres ont aussi un squelette, des textures et des yeux colorés.
- **L'étage** : huit chambres. Trois s'ouvrent avec les travaux « L'étage », quatre s'achètent à leur porte, la suite royale a ses travaux. Après le service, des clients servis montent dormir ; ils paient au retour du donjon et laissent la chambre à refaire (lit, sol, linge). Faite à la main, elle rapporte plus et cache parfois un objet.
- Deux **employés du ménage** : Colette (3 chambres par nuit) et Balthazar (5). On les voit travailler ; ce qui reste se finit quand la salle ouvre ou qu'on descend.
- Partie partagée : une console dont le contenu est plus ancien garde les chambres, employés et travaux qu'elle ne connaît pas.
- Tests `chambres` et `galerie` ; chaque capture note ses appels de dessin et ses triangles.

## Pas encore fait
- Pas joué sur une **vraie Switch ni un vrai téléphone** : images par seconde, taille des boutons, son.
- **Équilibre** réglé par des robots seulement : ils esquivent un coup sur deux et ne choisissent pas leurs plats. À revoir avec de vrais joueurs.
- Au retour des étages profonds, le garde-manger ne donne parfois que 5 à 10 plats : voir si ça gêne.
- La partie partagée n'a été essayée qu'entre deux copies du jeu sur PC, pas entre une vraie Switch et un téléphone.
- **Musiques et bruitages** vérifiés à la mesure (niveaux, notes, bouclage), pas encore écoutés par quelqu'un.

## Idées pour la suite
1. **Classement du jour** entre joueurs de la maison (même donjon : qui descend le plus bas, le plus vite ?).
2. **La veille du roi** : il commande un banquet pour le lendemain, il faut aller chercher les bons ingrédients.
3. **Servir les monstres** : un monstre servi trois fois devient un allié pour un étage.
4. **À deux** : l'un descend, l'autre tient la salle, et le monte-charge envoie les ingrédients en direct.
5. Potager vivant, meubles à choisir pour les chambres, fêtes de saison.

## Décisions
- Hors du monde d'Animone ; seul le moteur en vient.
- Chaque push sur `main` dont les tests et les compilations réussissent crée une Release v0.1.<n>.
- Combat en temps réel et court. Le butin ne se trie pas : une case par sorte d'ingrédient.
- La salle ouvre une fois par descente : chaque moitié du jeu nourrit l'autre, sans répétition.
- Le donjon du jour est commun, les échos sont personnels : on se compare et on peut rejouer autant qu'on veut.
- Un employé se paie une seule fois, sans salaire. Gaspard attend la fin de « Parfait » pour prendre un plat : le joueur garde l'avantage.
- La partie partagée se joue sur une console à la fois ; rien n'est fusionné, on choisit une des deux.
- Le contenu est aussi dans le jeu : il se joue sans NAS.
