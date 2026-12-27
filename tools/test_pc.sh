#!/bin/sh
# Compile la version PC et joue les tests (sans fenêtre visible : Xvfb).
#   tools/test_pc.sh              compile puis lance le jeu
#   tools/test_pc.sh compiler     compile seulement
#   tools/test_pc.sh generateur   deux ans de donjons et le butin, sans fenêtre
#   tools/test_pc.sh base         titre, auberge, toutes les pages du menu, sauvegarde, un service entier
#   tools/test_pc.sh donjon       un robot descend les 30 étages (invulnérable)
#   tools/test_pc.sh equilibre    un robot joue sans triche : jusqu'où va-t-on au début ?
#   tools/test_pc.sh economie     plusieurs soirées de suite : le temps de tout construire (AUBERGE_SOIREES, AUBERGE_GRAINE)
#   tools/test_pc.sh employes     l'équipe : chaque effet, un service sans le joueur
#   tools/test_pc.sh gardiens     l'attaque à lui de chaque gardien
#   tools/test_pc.sh tactile      de vrais doigts, sur un écran de téléphone
#   tools/test_pc.sh betes        une image par monstre
#   tools/test_pc.sh chambres     l'étage : ouvrir, louer, refaire, l'équipe du ménage
#   tools/test_pc.sh journee      le jour et la nuit : l'heure, ce que font les clients, le coucher, le lever
#   tools/test_pc.sh cuisine      les goûts, le geste, le brûlé, les fidèles, l'ardoise, les trois moments (AUBERGE_SERVICES)
#   tools/test_pc.sh nouveautes   le banquet, les demandes, l'équipe qui progresse, le marchand ambulant, le critique, les surprises
#   tools/test_pc.sh decor, potager, epices, allies, fetes, classement, armes     une nouveauté chacun (source/essais.h)
#   tools/test_pc.sh fermeture    la fin du service : garde-manger vide, ou porte fermée et salle vide
#   tools/test_pc.sh depart       choisir l'étage d'où partir, avec et sans monte-plats
#   tools/test_pc.sh joueurs      une partie par personne : ajouter, changer, renommer, effacer
#   tools/test_pc.sh duo          jouer à deux sur la même console, avec deux fausses manettes
#   tools/test_pc.sh manettes     une manette débranchée pendant un appui : rien ne reste enfoncé
#   tools/test_pc.sh galerie      tous les personnages et tous les monstres, de près, en mouvement
#   tools/test_pc.sh titre        la page de titre, en été et sous la neige
#   tools/test_pc.sh icone        redessine les icônes (icon.png, icon.jpg, icon-large.png) avec les modèles du jeu
#   tools/test_pc.sh serveur      le serveur, son admin, et le jeu qui prend son contenu
#   tools/test_pc.sh tout         tout ce qui a un verdict
set -e
cd "$(dirname "$0")/.."; mkdir -p build-pc
CAP="${AUBERGE_CAPTURES:-/tmp/auberge}"; mkdir -p "$CAP"; export AUBERGE_CAPTURES="$CAP"
F="-O2 -g -Wall -Wno-unused-function -Wno-unused-variable -Wno-misleading-indentation -Wno-format-truncation -Iinclude"
compiler() { gcc $F $(sdl2-config --cflags) source/main.c -o build-pc/auberge $(sdl2-config --libs) -lGLESv2 -lcurl -lm; echo "compilé : build-pc/auberge"; }
jouer() { export SDL_AUDIODRIVER=dummy AUBERGE_DATA="${AUBERGE_DATA:-$CAP/donnees}" AUBERGE_JOUR="${AUBERGE_JOUR:-20261226}" AUBERGE_LISSAGE="${AUBERGE_LISSAGE:-0}"; mkdir -p "$AUBERGE_DATA"
  if [ -z "$DISPLAY" ]; then AUBERGE_TEST=$1 xvfb-run -a -s "-screen 0 ${AUBERGE_ECRAN:-1280x720}x24" ./build-pc/auberge; else AUBERGE_TEST=$1 ./build-pc/auberge; fi; }
generateur() { gcc -O2 -Iinclude $(sdl2-config --cflags) tools/test_donjon.c -o build-pc/test_donjon $(sdl2-config --libs) -lGLESv2 -lcurl -lm; ./build-pc/test_donjon; }
case "$1" in
  "") compiler; exec ./build-pc/auberge;;
  compiler) compiler;;
  generateur) generateur;;
  serveur) compiler; python3 tools/test_serveur.py;;
  tout) generateur; compiler; jouer base; jouer titre; jouer donjon; jouer equilibre; jouer economie; jouer employes; jouer chambres; jouer journee; jouer cuisine; jouer nouveautes; for s in decor potager epices allies fetes classement armes fermeture depart joueurs duo manettes; do jouer $s; done; jouer gardiens; (export AUBERGE_TACTILE=1 AUBERGE_ECRAN=1600x720; jouer tactile; jouer armes); python3 tools/test_serveur.py; echo "TOUT EST BON";;
  icone) compiler; export AUBERGE_ECRAN=2048x2048; jouer icone; python3 tools/icone.py "$CAP/icone.bmp";;
  tactile) compiler; export AUBERGE_TACTILE=1 AUBERGE_ECRAN=1600x720; jouer tactile;;
  *) compiler; jouer "$1";;
esac
