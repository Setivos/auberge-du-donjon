# Avancement

## Fait (lot 1)
Donjon du jour et échos, 25 étages, 35 monstres modélisés, 5 gardiens, 14 vents, combat (6 familles d'armes, tous les pouvoirs et affixes), coffres, marchand, marmite, passages secrets, voleurs ; équipement, teintures, améliorations, panoplies ; réserve, 30 recettes, service en temps réel, 12 clients, 15 agrandissements, épicerie, bestiaire qui se dévoile ; tutoriel ; sauvegarde ; tactile ; serveur, admin et simulateur de butin ; tests et compilation.

## Fait (lot 2)
- Les 8 **employés** : page « Équipe », embauche (or, plus un renom, un étage ou des travaux), un modèle 3D et un effet chacun. Gaspard sert les plats que le joueur a laissé passer, Mirabelle cuisine son plat (et boude un service si on le change), Bougon donne un troisième plat en main, Lison des ingrédients chaque matin, Octave un verre aux impatients, Fanette des panoplies complètes à deux pièces, Baptiste de meilleurs prix à la forge, Plume suit au donjon et agrandit le sac. Prix, conditions et force se règlent dans l'admin.
- Une **attaque à lui pour chaque gardien**, annoncée au sol.
- Tests `employes` et `gardiens`.

## Pas encore fait
- Pas joué sur une **vraie Switch ni un vrai téléphone** : images par seconde, taille des boutons, son.
- **Équilibre** réglé par des robots seulement. À revoir avec de vrais joueurs : or des premières descentes, prix des travaux et des employés, attaques des gardiens.
- La partie reste **sur la console** : pas de compte ni de partie partagée par le NAS.
- Musiques et bruitages : ceux du synthétiseur d'Animone.

## Idées pour la suite
1. **Classement du jour** entre joueurs de la maison (même donjon : qui descend le plus bas, le plus vite ?).
2. **La veille du roi** : il commande un banquet pour le lendemain, il faut aller chercher les bons ingrédients.
3. **Servir les monstres** : un monstre servi trois fois devient un allié pour un étage.
4. **À deux** : l'un descend, l'autre tient la salle, et le monte-charge envoie les ingrédients en direct.
5. Potager vivant, chambres à décorer, fêtes de saison.

## Décisions
- Hors du monde d'Animone ; seul le moteur en vient.
- Chaque push sur `main` dont les tests et les compilations réussissent crée une Release v0.1.<n>.
- Combat en temps réel et court. Le butin ne se trie pas : une case par sorte d'ingrédient.
- La salle ouvre une fois par descente : chaque moitié du jeu nourrit l'autre, sans répétition.
- Le donjon du jour est commun, les échos sont personnels : on se compare et on peut rejouer autant qu'on veut.
- Un employé se paie une seule fois, sans salaire. Gaspard attend la fin de « Parfait » pour prendre un plat : le joueur garde l'avantage.
- Le contenu est aussi dans le jeu : il se joue sans NAS.
