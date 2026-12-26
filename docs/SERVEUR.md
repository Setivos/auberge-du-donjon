# Le serveur sur le NAS

1. Prendre `auberge-nas.zip` dans la dernière [Release](https://github.com/Setivos/auberge-du-donjon/releases/latest) ; copier le dossier `auberge` sur le NAS (par exemple `docker/auberge`).
2. Container Manager → Projet → Créer, avec le `docker-compose.yml` du dossier. Le port est 8897 ; s'il est pris, changer celui de gauche.
3. Ouvrir `http://<nas>:8897/admin`. Première visite : le code est dans `donnees/code-installation.txt` ; choisir le mot de passe.
4. Dire aux consoles où est le NAS : variable GitHub `NAS_ADRESSE` (Settings → Secrets and variables → Actions → Variables), puis recompiler ; ou un fichier `serveur.txt` avec l'adresse, dans `sdmc:/switch/auberge-du-donjon/` sur Switch.

Les consoles prennent les changements **au lancement**. NAS éteint : elles jouent avec leur copie. Chaque enregistrement garde l'ancien fichier dans `donnees/sauvegardes/` (40 par fichier). Mot de passe oublié : effacer `donnees/admin.json` et relancer.
Depuis Internet, passer par un reverse proxy en https.

**Clé Android** : sans le secret `CLE_ANDROID` (un keystore en base64, alias `androiddebugkey`, mots de passe `android`), chaque APK a une clé d'essai différente : il faut désinstaller l'ancienne version, et la partie s'efface. Le secret est défini depuis le 26/12/2026 ; l'original est gardé par Steve, hors du dépôt. Ne pas le remplacer : les mises à jour ne s'installeraient plus.
