# Le serveur sur le NAS

1. Prendre `auberge-nas.zip` dans la dernière [Release](https://github.com/Setivos/auberge-du-donjon/releases/latest) ; copier le dossier `auberge` sur le NAS (par exemple `docker/auberge`).
2. Container Manager → Projet → Créer, avec le `docker-compose.yml` du dossier. Le port est 8897 ; s'il est pris, changer celui de gauche.
3. Ouvrir `http://<nas>:8897/admin`. Première visite : le code est dans `donnees/code-installation.txt` ; choisir le mot de passe.
4. Dire aux consoles où est le NAS : variable GitHub `NAS_ADRESSE` (Settings → Secrets and variables → Actions → Variables), puis recompiler ; ou un fichier `serveur.txt` avec l'adresse, dans `sdmc:/switch/auberge-du-donjon/` sur Switch.

Les consoles prennent les changements **au lancement**. NAS éteint : elles jouent avec leur copie. Chaque enregistrement garde l'ancien fichier dans `donnees/sauvegardes/` (40 par fichier). Mot de passe oublié : effacer `donnees/admin.json` et relancer.

## La partie partagée
Première console : écran titre → « Partie partagée » → partager ; un code à six chiffres s'affiche (dix minutes, une seule fois). Autre console : même menu, taper le code. L'admin → « Parties » donne aussi un code, par exemple si la première console est perdue.
Les parties sont dans `donnees/parties/` (60 au plus) ; une copie par jour est gardée sept jours dans `donnees/parties/avant/`. Le NAS ne garde que l'empreinte des jetons des consoles.
Il faut le `serveur.py` et l'`admin.html` de cette version : remplacer les deux fichiers sur le NAS, sans toucher à `donnees/`, puis relancer le projet. Remplacer aussi `contenu/` par celui du paquet (garder l'ancien sous un autre nom), sauf si l'admin a servi à le modifier : un vieux contenu cache les nouveautés et garde l'ancien équilibre.

## Le classement du jour
Rien à régler : chaque console envoie le résultat de sa première descente, sans inscription. L'admin → « Parties » montre les sept derniers jours. Les résultats sont dans `donnees/classements/` (100 par jour, 30 jours). Un joueur n'y est qu'un nom d'enseigne et l'empreinte d'une clé tirée au hasard. Il faut le `serveur.py` et l'`admin.html` de cette version ; avec les anciens, le jeu garde le résultat et dit que le classement ne répond pas.

Depuis Internet, passer par un reverse proxy en https.

**Clé Android** : sans le secret `CLE_ANDROID` (un keystore en base64, alias `androiddebugkey`, mots de passe `android`), chaque APK a une clé d'essai différente : il faut désinstaller l'ancienne version, et la partie s'efface. Le secret est défini depuis le 26/12/2026 ; l'original est gardé par Steve, hors du dépôt. Ne pas le remplacer : les mises à jour ne s'installeraient plus.
