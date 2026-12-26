# Avancement

## Fait (lot 1)
Donjon du jour et échos, 25 étages, 35 monstres modélisés, 5 gardiens, 14 vents, combat (6 familles d'armes, tous les pouvoirs et affixes), coffres, marchand, marmite, passages secrets, voleurs ; équipement, teintures, améliorations, panoplies ; réserve, 30 recettes, service en temps réel, 12 clients, 15 agrandissements, épicerie, bestiaire qui se dévoile ; tutoriel ; sauvegarde ; tactile ; serveur, admin et simulateur de butin ; tests et compilation.

## Pas encore fait
- Les 8 **employés** (`auberge.json`) : écrits, sans rôle dans le jeu.
- Pas joué sur une **vraie Switch ni un vrai téléphone** : images par seconde, taille des boutons, son.
- **Équilibre** réglé par des robots seulement. À revoir avec de vrais joueurs : or des premières descentes, prix des travaux.
- La partie reste **sur la console** : pas de compte ni de partie partagée par le NAS.
- Musiques et bruitages : ceux du synthétiseur d'Animone. Un gardien par monde, mais des attaques communes en ordres différents.

## Idées pour la suite
1. **Employés** : Gaspard sert, Mirabelle cuisine, Plume porte un second sac.
2. **Classement du jour** entre joueurs de la maison (même donjon : qui descend le plus bas, le plus vite ?).
3. **La veille du roi** : il commande un banquet pour le lendemain, il faut aller chercher les bons ingrédients.
4. **Servir les monstres** : un monstre servi trois fois devient un allié pour un étage.
5. **À deux** : l'un descend, l'autre tient la salle, et le monte-charge envoie les ingrédients en direct.
6. Potager vivant, chambres à décorer, fêtes de saison.

## Décisions
- Hors du monde d'Animone ; seul le moteur en vient.
- Chaque push sur `main` dont les tests et les compilations réussissent crée une Release v0.1.<n>.
- Combat en temps réel et court. Le butin ne se trie pas : une case par sorte d'ingrédient.
- La salle ouvre une fois par descente : chaque moitié du jeu nourrit l'autre, sans répétition.
- Le donjon du jour est commun, les échos sont personnels : on se compare et on peut rejouer autant qu'on veut.
- Le contenu est aussi dans le jeu : il se joue sans NAS.
