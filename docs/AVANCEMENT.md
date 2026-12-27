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

## Fait (lot 5)
- **Le jour et la nuit** à l'auberge : une horloge en haut à droite (une heure = 30 secondes, une journée = 12 minutes), le soleil qui tourne, le crépuscule, la lune et les étoiles aux fenêtres, les ombres qui suivent. L'heure s'arrête dans les menus. On revient du donjon au matin ; sonner la cloche avant 11 h fait sauter à midi. Toucher l'horloge (ou Y) passe le temps : midi, soir, nuit, ou dormir jusqu'au matin.
- **Les clients vivent leur journée** en dehors du service : manger, boire, faire la sieste, bavarder à deux, faire ses courses, lire le tableau ou le grand livre, caresser le chat, jouer un air, prendre l'air. Le fantôme vient après minuit. En passant près d'un client, on lit ce qu'il fait.
- Qui a pris une **chambre** veille en bas ou sort, monte se coucher à 22 h par l'escalier et le couloir, dort, se lève à 7 h, paie, déjeune et repart. La nuit se paie donc au lever du jour, ou au retour du donjon si l'on descend avant ; toujours une seule fois par service.
- `auberge.json` a `reglages_journee` (durée d'une heure, lever, coucher), modifiable dans l'admin. Test `journee`.

## Fait (lot 6)
- **Les goûts** : chaque client a les siens, chaque plat aussi (`gouts`). Un cœur sur la commande dit qu'il aime ce plat ; servi à temps, il donne un cœur et un meilleur pourboire. La princesse et le fantôme ne viennent que si la carte leur plaît, l'habitué veut toujours le même plat, la famille en commande quatre et paie chacun.
- **Le geste** : pendant la cuisson, le fourneau demande de saisir (1 appui), assaisonner (2) ou remuer (3). Le rater ne coûte rien. Un plat prêt oublié 12 secondes **brûle** : il faut le refaire, sans repayer les ingrédients.
- **Les réactions** : une phrase, un petit bond ou une mine triste. Assez de cœurs font un **fidèle** : un cadeau une fois, puis il revient plus souvent et patiente mieux. Page « Clients » dans le menu.
- **L'ardoise** : sonner la cloche demande le plat du jour (un tiers des clients le prennent, il se paie 10 % de plus).
- **Petit-déjeuner, déjeuner, dîner** : le moment est celui de l'heure où l'on sonne ; envies, patience, affluence et pourboires changent. Sonner le matin ne fait plus sauter à midi.
- Équilibre comparé sur 12 parties de trois soirées : 930 or par service au lieu de 810, avec un robot qui réussit tous les gestes ; autant d'achats qu'avant (10,8 contre 10,6).
- Tout se règle dans l'admin (Auberge, Recettes). Un NAS d'avant ce lot marche : le jeu complète avec son propre contenu, sans toucher aux prix du NAS. Test `cuisine`.

## Fait (lot 7)
- **Les repas hors du service** se servent vraiment : le plat (selon les goûts et l'heure) sort du garde-manger, son prix entre dans la bourse, et l'étiquette du client dit ce qu'il mange. Sans plat pour lui, il fait autre chose. Retirer un plat de la carte le met à l'abri.
- Tant que la salle n'a pas servi, **des plats restent gardés** pour le service (dix à l'origine, vingt depuis le lot 11). Prix (100 %) et plats gardés se règlent dans l'admin (Auberge, Le jour et la nuit).
- **L'équipe travaille aussi hors du service** : Mirabelle cuisine les commandes une à une (pas quand elle boude), Octave remplit les chopes, Gaspard apporte ; sans lui, c'est Mirabelle. Le client paie en s'asseyant et attend son plat. Sans équipe, il est servi tout de suite. Cela n'ajoute pas d'or.
- Mesuré sur 12 parties de trois soirées : 10,4 achats contre 10,8, donc pas d'or facile. Test `journee`.

## Fait (lot 8)
- **Le banquet du roi** : à partir de 25 de renom, tous les quatre services, un héraut annonce trois plats parmi les plus chers que l'on sait faire. Trois services pour réunir les ingrédients, mis de côté dès qu'on les a. Quand tout est là, le roi vient à la prochaine ouverture : chaque plat payé trois fois, 15 de renom, une pièce rare ou mieux. Manqué : 5 de renom en moins.
- **Les demandes des fidèles** : un client devenu fidèle veut des objets ou des monstres vaincus, et donne une des dix recettes secrètes, à son goût. Elles ne s'apprennent pas autrement. Page « Commandes », rappelée sous la bourse quand quelque chose attend.
- **L'équipe progresse** : un service de plus pour chacun, cinq niveaux (3, 8, 15 et 25 services). La force de l'effet monte, le texte affiché suit ; au niveau 3, un talent.
- **Le marchand ambulant** : là environ un service sur trois, d'un service au suivant. Une recette, deux ingrédients rares, une pièce d'équipement.
- **Le critique déguisé** : un client ordinaire qui « note ». Goût, « Parfait », geste et rapidité font une note sur cinq, dite au bilan : de -10 à +10 de renom.
- **Surprises** pendant un service sur trois : bagarre (trois appuis pour la calmer), souris (lui courir dessus, sinon elle emporte un ingrédient), orage (la salle se remplit).
- Tout se règle dans l'admin (Auberge, Recettes) ; le jeu complète un NAS d'avant ce lot. Mesuré sur 12 parties de trois soirées : 858 or par service contre 867, 10,6 achats contre 10,4. Le banquet n'arrive qu'après : son gain n'est pas mesuré sur une longue partie. Test `nouveautes`.

## Fait (lot 9)
- **Le potager** : une porte à gauche de la salle mène au jardin. Semer, arroser, cueillir dix cultures, qui poussent avec l'horloge de l'auberge.
- **L'auberge à décorer** : page « Décor », quinze modèles de tables, tapis et murs, chacun avec son effet. Le marchand ambulant en vend un parfois.
- **Le Désert des Épices** : étages 26 à 30, sept monstres, un gardien, 24 objets, six plats, trois teintes, une musique, des sables mouvants.
- **Les monstres alliés** : le monstre timide servi trois fois devient un ami ; on l'invite depuis le bestiaire et il se bat pendant le premier étage. Le changer en plein premier étage remplace aussitôt celui qui suit ; plus bas, le nouveau vient à la prochaine descente.
- **Les fêtes** : Noël (15 décembre au 5 janvier), Halloween (20 octobre au 2 novembre), l'été (21 juin au 31 août). Un décor, un plat, des invités qui paient mieux, le jardin sous la neige à Noël.
- **Le défi du jour** : page « Défi », le classement de la première descente entre les consoles reliées au même NAS. Il faut mettre à jour `serveur.py` et `admin.html` sur le NAS.
- Combat : un gardien n'appelle plus de renforts sans fin (six au plus), un tir touche aussi le monstre collé au héros, et un monstre vidé par les épines meurt. Vu avec le robot sur 40 descentes de graines différentes (`AUBERGE_GRAINE`).
- Tout se règle dans l'admin ; un NAS d'avant ce lot est complété par le jeu. Tests `decor`, `potager`, `epices`, `allies`, `fetes`, `classement`.

## Fait (lot 10)
- **La page de titre** a sa scène à elle : l'auberge au crépuscule, et dans la terre coupée dessous, la champignonnière et l'antre du dragon. Le chef salue, le chat regarde, la cheminée fume ; sous la neige pendant la fête de Noël. Les boutons sont à gauche, les commandes au doigt ne s'affichent plus par-dessus.
- **Le logo** est dessiné par le jeu à partir de la police (or, bord brun, ombre), net à toutes les tailles.
- **L'icône** : le chef devant la lune, couteau et louche croisés, un bolet. Faite avec les modèles du jeu par `tools/test_pc.sh icone` ; à refaire si le héros change. Sur Android 8 et plus, icône adaptative (`icon-large.png`), découpée par le téléphone.
- Test `titre`.
- Corrigé : les jours impairs, la partie se relisait avec la date du lendemain. Relancer le jeu redonnait un jour neuf (service, tisanes, récoltes) et le défi du jour partait au mauvais jour.

## Fait (lot 11)
- **La fin du service** : dès que plus personne ne peut entrer (garde-manger vide, ou porte fermée 12 secondes avant la fin) et que la salle est vide, le bilan s'affiche. Avant, il fallait attendre la fin du chronomètre. Une souris en cuisine finit d'abord sa course.
- Quand il n'y a plus de quoi faire un plat, le jeu le dit (« ce sont les derniers clients »), en haut de l'écran et dans le bilan.
- **Vingt plats gardés** pour le service au lieu de dix (`plats_gardes`) : les repas hors du service vidaient le garde-manger jusqu'à dix plats, et la salle s'arrêtait vers neuf clients. Un NAS garde sa propre valeur : la changer dans l'admin (Auberge, Le jour et la nuit).
- Test `fermeture`.

## Fait (lot 12)
- **Meubler l'auberge** : 42 modèles au lieu de 15, en six sortes (tables, sièges, tapis, murs, lumières, plantes), chacun avec sa forme en 3D et son effet.
- **Six ambiances** (campagne, taverne, grand large, clairière, nuit étoilée, palais) : trois modèles de la même posés ensemble donnent un bonus dans la salle, les six un bonus au donjon (vie, attaque, défense, critique, butin rare ou or). Mélanger garde les effets de chaque modèle.
- La page « Décor » a un onglet par sorte et un onglet « Ambiances » : ce qu'on a, ce qui est posé, tout ce que la salle donne en ce moment, et un bouton pour poser d'un coup ce qu'on possède d'une ambiance.
- **La malle à décors**, contre le mur de gauche, ouvre cette page : avant, elle ne se trouvait que dans le menu.
- Tout se règle dans l'admin. Un NAS d'avant ce lot garde ses prix, le jeu y ajoute les modèles et les ambiances ; l'admin demande le `serveur.py` et l'`admin.html` de cette version pour les modifier. Test `decor`.

## Fait (lot 13)
- **Choisir l'étage** : page « Donjon », bouton « Choisir l'étage » (Y) dès que l'étage 2 est fini. Une grille par monde, à la croix ou au doigt ; tous les étages déjà finis sont ouverts, sans rien acheter. Une ligne rouge prévient quand la première descente du jour ne comptera pas pour le défi.
- **Le monte-plats** ouvre en plus l'étage le plus profond atteint, même pas fini : qui l'a déjà acheté garde tout ce qu'il pouvait faire. Son texte change dans `auberge.json` ; un NAS d'avant garde l'ancien texte, le jeu marche pareil.
- Mesuré sur 6 parties de sept soirées avec un robot qui part toujours le plus bas possible : 7 à 10 achats, contre 17 à 22 en partant de l'étage 1. Sauter des étages coûte des ingrédients et des niveaux, donc pas d'or facile. Pas mesuré : un joueur qui refait le même gardien pour sa pièce rare.
- Test `depart`.

## Fait (lot 14)
- **Changer d'arme sans ouvrir le menu** : L et R à la manette, R au clavier (ou Page préc. / Page suiv.), le bouton « Arme » au doigt. L'arme en main s'affiche sous la vie ; la toucher ouvre la liste, et on touche celle que l'on veut.
- La **ceinture** montre une arme par sorte (famille et façon de frapper) : la dernière portée, sinon la plus forte. Rien à régler ; le menu « Équipement » garde toutes les armes.
- Le changement attend la fin du coup commencé et remet la suite de coups à zéro. Un tir déjà parti garde la force de l'arme qui l'a lancé.
- `source/armes.h`, test `armes` (manette et doigt). Pas encore essayé sur une vraie Switch ni un vrai téléphone.

## Fait (lot 15)
- **Une partie par personne** : jusqu'à six joueurs sur la même console. « Qui joue ? » à l'écran titre montre une carte par joueur (prénom, niveau, or, étage atteint) ; « Nouveau joueur » demande un prénom et ouvre une partie neuve, sans toucher aux autres. « Gérer » change le prénom ou efface la partie, après confirmation.
- En jeu : menu, page « Joueurs », « Changer de joueur » enregistre et revient au choix. Au lancement, « Continuer » reprend la partie du dernier joueur.
- La partie d'avant devient celle du premier joueur (`partie.json`) ; les autres sont dans `partie-2.json` à `partie-6.json`. Chacune peut être partagée par le NAS de son côté. Rien à changer sur le NAS.
- **Sauvegarde plus sûre** : l'ancien fichier n'est remplacé qu'une fois le nouveau écrit en entier ; si le jeu est coupé juste à ce moment, il retrouve la partie. Un fichier illisible est gardé à part. Sur Android, le jeu enregistre aussi quand il passe derrière une autre application.
- Test `joueurs`.

## Fait (lot 16)
- **Jouer à deux sur la même console** : page « Joueurs » du menu, « Jouer à deux » (Y). Chacun appuie sur A de sa manette ; sur la Switch, le jeu ouvre d'abord l'écran des manettes de la console (deux manettes, ou un Joy-Con chacun). Sur PC et téléphone, le premier peut garder le clavier ou le doigt. On arrête au même endroit, ou avec + (X) sur la deuxième manette.
- **Au donjon** : même écran, une vie et une arme chacun ; le sac, l'or, l'armoire et les tisanes sont communs (tenue du joueur 2 : lot 17). Un joueur à terre se relève quand l'autre reste à côté de lui ; la descente ne s'arrête que si les deux tombent. Celui qui traîne trop loin est ramené. Les monstres ont plus de vie (`duo_monstres_pv`).
- **À l'auberge** : deux cuisiniers, chacun ses mains, dans la même salle.
- La partie est celle du premier joueur ; le deuxième n'a rien à créer. Seul, rien ne change : mêmes graines, mêmes descentes qu'avant.
- Une descente à deux ne compte pas pour le défi du jour.
- Équilibre : six graines, trois descentes chacune, 8,7 étages en moyenne pour un robot seul, 8,8 pour deux (`AUBERGE_DUO=1` avec le test `equilibre`).
- `source/duo.h`, test `duo` (deux manettes simulées). Les variables du héros sont toujours celles du joueur `QUI` ; `incarner` les échange avec celles de l'autre.

## Fait (lot 17)
- **Le joueur 2 choisit son corps** : taille, carrure, peau, coiffure, cheveux, yeux et barbe, page « Allure ». Et **son équipement** : il porte ce qu'il veut de l'armoire commune, avec ses propres statistiques, et peut teindre ce qu'il porte.
- Il ouvre ses pages avec + ou X sur sa manette ; le premier peut aussi l'habiller depuis la page « Joueurs ». Les deux manettes et le doigt répondent. Au donjon, il peut changer d'équipement, pas de corps.
- Là où il n'a rien choisi, il porte la même pièce que le premier, en bleu, et le suit quand il en change ; une pièce à lui garde ses teintes. Les deux peuvent porter la même pièce. Vendre et améliorer restent au premier, et une pièce portée par l'un ou l'autre ne se vend pas.
- Tout est gardé dans la partie (`joueur2`, et `porte2` sur les pièces) ; sans joueur 2, la partie ne contient rien de plus. Une console restée à une version plus ancienne garde le corps, mais oublie la tenue.
- `source/allure.h` (les choix), `source/duo.h` (les pages), test `duo`.

## Fait (correction du bouton A)
- **Le bouton A qui restait enfoncé** : si une manette se débranche ou change de forme (Joy-Con détaché, remis, en veille) pendant un appui, le pilote SDL de la Switch oublie le relâchement et croit le bouton tenu pour toujours. Le héros frappait sans fin dès l'arrivée au donjon. `manette.h` demande maintenant à la console si un bouton est vraiment appuyé, et ne croit plus une manette partie (ni ses boutons, ni ses sticks).
- **À deux**, une manette partie depuis une seconde libère sa place : le jeu le dit, et un appui sur n'importe quelle manette libre la reprend. Avant, la Switch ne l'annonçait jamais.
- Cause lue dans le SDL de devkitPro et rejouée sur PC (test `manettes`), pas encore revue sur une vraie Switch. Après une coupure, le tout premier appui sur le bouton resté coincé peut ne pas compter.

## Pas encore fait
- **À deux** : pas essayé sur une vraie Switch, ni avec un Joy-Con chacun ; images par seconde non mesurées. L'or d'un service à deux n'est pas rééquilibré.
- **Prix et force des ambiances** choisis à la main : le robot d'`economie` n'achète pas de décor.
- Le classement n'a été essayé qu'entre des copies du jeu sur PC.
- **Désert des Épices** : difficulté réglée avec un robot invulnérable et des chiffres, pas avec un joueur équipé pour l'étage 26.
- **Les gestes** au fourneau n'ont été essayés que par des robots : voir si le temps laissé convient, surtout au doigt.
- Pas joué sur une **vraie Switch ni un vrai téléphone** : images par seconde, taille des boutons, son.
- **Équilibre** réglé par des robots seulement : ils esquivent un coup sur deux et ne choisissent pas leurs plats. À revoir avec de vrais joueurs.
- Au retour des étages profonds, le garde-manger ne donne parfois que 5 à 10 plats : voir si ça gêne.
- La partie partagée n'a été essayée qu'entre deux copies du jeu sur PC, pas entre une vraie Switch et un téléphone.
- **Musiques et bruitages** vérifiés à la mesure (niveaux, notes, bouclage), pas encore écoutés par quelqu'un.

## Idées pour la suite
1. **À deux, chacun son côté** : l'un descend, l'autre tient la salle, et le monte-charge envoie les ingrédients en direct.
2. Meubles à choisir pour les chambres.

## Décisions
- Le prénom d'un joueur reste sur la console (`joueurs.json`) : ni la partie, ni le NAS, ni le classement ne le reçoivent.
- Au classement, on se présente par une enseigne composée par le jeu : rien à taper, aucun nom réel.
- Le défi ne compte qu'une descente par jour, depuis l'étage 1 : partir de plus bas fausserait la comparaison.
- Hors du monde d'Animone ; seul le moteur en vient.
- Chaque push sur `main` dont les tests et les compilations réussissent crée une Release v0.1.<n>.
- Combat en temps réel et court. Le butin ne se trie pas : une case par sorte d'ingrédient.
- La salle ouvre une fois par descente : chaque moitié du jeu nourrit l'autre, sans répétition.
- Le donjon du jour est commun, les échos sont personnels : on se compare et on peut rejouer autant qu'on veut.
- Hors du service, qui mange prend un plat de la carte au garde-manger et le paie, sans pourboire ni cœur : le service rapporte plus pour le même plat, et attendre ne rapporte que ce que le garde-manger contient. Les autres occupations ne coûtent et ne paient rien. Les clients de passage n'arrivent qu'après le premier service.
- L'horloge de l'auberge n'a rien à voir avec le jour du donjon, qui change toujours à 5 h, heure réelle.
- La salle ouvre toujours une seule fois par descente, quel que soit le moment : on choisit son moment, on ne sert pas trois fois.
- Un employé se paie une seule fois, sans salaire. Gaspard attend la fin de « Parfait » pour prendre un plat : le joueur garde l'avantage.
- La partie partagée se joue sur une console à la fois ; rien n'est fusionné, on choisit une des deux.
- Le contenu est aussi dans le jeu : il se joue sans NAS.
