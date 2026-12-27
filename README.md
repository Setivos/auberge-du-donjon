# L'Auberge du Donjon

On tient l'auberge le jour, on descend chercher les ingrédients la nuit. Jeu 3D en C (SDL2 + OpenGL ES 2) pour **Nintendo Switch** (homebrew .nro), **Android** et PC.

- **Un donjon neuf chaque jour** à 5 h : 6 mondes, 30 étages, un gardien tous les 5 étages, 2 « vents du jour » parmi 14. La 1re descente du jour est la même pour tout le monde ; les suivantes sont des « échos », propres à chaque joueur.
- **43 monstres** (37 + 6 gardiens), 13 façons de se battre, chacun sa table de butin. **La façon de vaincre change l'ingrédient.**
- **56 pièces d'équipement**, 6 familles d'armes, 5 raretés, 24 affixes, 5 panoplies, et **27 teintes sur 3 zones** par pièce, visibles en 3D sur le héros.
- **L'auberge** : 49 recettes, 12 sortes de clients, un service à mener en temps réel, 15 agrandissements, 10 employés à embaucher, un potager, une salle à décorer et trois fêtes de saison.
- **À deux sur la même console** : une manette ou un Joy-Con chacun, au donjon comme au service.
- **Le défi du jour** : la première descente, classée entre toutes les consoles reliées au même NAS.
- **La page d'admin** : les tables de butin (avec un simulateur), les monstres, recettes, prix et réglages, sans recompiler.

## Jouer et tester sur Linux
```bash
sudo apt install libsdl2-dev libgles-dev libegl-dev libcurl4-openssl-dev xvfb
```
```bash
tools/test_pc.sh
```
Commandes : flèches ou ZQSD/WASD, A (Entrée) frapper / agir, B (Échap) rouler / retour, Y (E) tisane, X (M) menu ; manette et écran tactile aussi.

Le .nro, l'APK et le paquet du NAS sont dans la dernière [Release](https://github.com/Setivos/auberge-du-donjon/releases/latest), créée à chaque push sur `main`. Suite : [docs/SERVEUR.md](docs/SERVEUR.md), [docs/DONJON.md](docs/DONJON.md), [docs/CONTENU.md](docs/CONTENU.md), [docs/AVANCEMENT.md](docs/AVANCEMENT.md).
