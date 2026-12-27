/* L'Auberge du Donjon — tenir l'auberge le jour, descendre chercher les ingrédients la nuit (Switch, Android, PC).
   Une seule unité de compilation : tous les morceaux (les .h de source/) sont inclus ici, dans l'ordre. */
#include <stdarg.h>
#include <stddef.h>
#include <time.h>
#include "moteur/plat.h"
#include "moteur/maths.h"
#include "moteur/rendu.h"
#include "moteur/texte.h"
#include "moteur/manette.h"
#include "moteur/entrees.h"
#include "donjon.h"          /* le générateur d'étages */
#include "donnees.h"         /* le contenu (json) et le tirage du butin */
#include "moteur/audio.h"
#include "nas.h"
#include "allure.h"          /* le corps du joueur 2 */
#include "jeu.h"
#include "textures.h"
#include "formes.h"
#include "ombres.h"
#include "meubles.h"
#include "monde.h"
#include "personnages.h"
#include "souples.h"
#include "modeles.h"
#include "gens.h"
#include "combat.h"
#include "allies.h"          /* les monstres apprivoisés à table */
#include "fetes.h"           /* les fêtes de saison */
#include "decor.h"           /* les tables, les tapis et les murs choisis */
#include "auberge.h"
#include "service.h"         /* les clients, leurs goûts, la cuisine */
#include "chambres.h"
#include "journee.h"         /* l'heure, la lumière, la vie des clients */
#include "nouveautes.h"      /* le banquet, les commandes, le marchand ambulant, les surprises */
#include "potager.h"         /* le jardin derrière l'auberge */
#include "classement.h"      /* le défi du jour */
#include "menus.h"
#include "armes.h"           /* changer d'arme dans le donjon */
#include "duo.h"             /* jouer à deux sur la même console */
#include "partage.h"         /* la partie partagée par le NAS */
#include "joueurs.h"         /* une partie par personne */
#include "titre.h"           /* la page de titre et l'image de l'icône */
#include "galerie.h"
#include "autotest.h"
#include "cJSON.c"


static void nasEcran(int i, int n) {
    SDL_Event e; while (SDL_PollEvent(&e)) entreesEvenement(&e);
    SDL_GL_GetDrawableSize(WIN, &ECR_L, &ECR_H); glViewport(0, 0, ECR_L, ECR_H); glClearColor(.17f, .11f, .14f, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); debut2D(); char b[96]; snprintf(b, sizeof b, "Le livreur décharge : %d / %d", i + 1, n); texteC(b, ECR_L / 2.f, ECR_H * .42f, X_(28), C4(0xffe8c0, 1)); jauge(ECR_L / 2.f - X_(200), ECR_H * .52f, X_(400), X_(22), (i + 1.f) / (n > 0 ? n : 1), 0xe0a030); fin2D(); SDL_GL_SwapWindow(WIN);
}
static int FINI;
static void titreDessiner(void) {
    static int sel; const char *T[5]; int A[5], n = 0; char cont[60]; snprintf(cont, sizeof cont, joueursN() > 1 || JOU.nom[JOUEUR][0] ? "Continuer · %s" : "Continuer", joueurNom(JOUEUR)); if (PARTIE_LA) T[n] = cont, A[n++] = 0; T[n] = "Nouvelle partie"; A[n++] = 1; T[n] = "Qui joue ?"; A[n++] = 4; if (NAS.adresse[0]) T[n] = "Partie partagée", A[n++] = 3; T[n] = "Quitter"; A[n++] = 2; if (sel >= n) sel = 0; int libre = !Q.on && !SAISIE.on && !JOU.on; if (libre) { if (IN.haut) sel = (sel + n - 1) % n, sfx_move(); if (IN.bas) sel = (sel + 1) % n, sfx_move(); }
    /* à gauche : le logo, la devise, les boutons, posés depuis le bas ; à droite, la scène (titre.h) */
    float hu = ECR_H / ECH, cx = X_(hu < 650 ? 290 : 325), pas = n > 4 ? 57 : n > 3 ? 62 : 68, y0 = fminf(hu * .56f, hu - 50 - n * pas), hl = fminf(290, y0 - 52); logoDessiner(cx, X_(hu < 650 ? 6 : 34), hl); { const char *d = "On sert à midi ce qu'on a vaincu à minuit."; float w = largeurTexte(d, X_(20)), y = X_(y0 - 44); rectR(cx - w / 2 - X_(16), y - X_(3), w + X_(32), X_(31), X_(15), C4(0x1c1024, .62f)); texteC(d, cx, y, X_(20), C4(0xffe2b8, 1)); } int c = -1; for (int i = 0; i < n; i++) if (titreBouton(T[i], cx - X_(170), X_(y0 + i * pas), X_(340), X_(n > 4 ? 48 : 52), i == sel) && libre) c = i; if (IN.a && libre) c = sel; char b[120]; snprintf(b, sizeof b, "Contenu : %s · version 0.1.%d", NAS.etat == NAS_A_JOUR ? "à jour avec le NAS" : NAS.etat == NAS_HORS_LIGNE ? "copie gardée (NAS injoignable)" : NAS.etat == NAS_INCOMPLET ? "NAS, téléchargement incomplet" : "celui du jeu", AUBERGE_BUILD); { float w = largeurTexte(b, X_(15)); rectR(cx - w / 2 - X_(12), ECR_H - X_(34), w + X_(24), X_(24), X_(12), C4(0x1c1024, .55f)); } texteC(b, cx, ECR_H - X_(32), X_(15), C4(0xe8d4bc, 1));
    if (c >= 0) { c = A[c]; sfx_ok(); if (c == 3) partageQuestion(); IN.a = IN.tap = 0; if (c == 0) continuer(); if (c == 4) joueursOuvrir(); if (c == 1) { if (PARTIE_LA) { char t[120]; snprintf(t, sizeof t, PAR.jeton[0] ? "Recommencer la partie de %s ? Celle du NAS y reste." : "Recommencer la partie de %s ? Elle sera effacée.", joueurNom(JOUEUR)); question(QU_NOUVELLE, t); option("Non, la garder"); option("Oui, recommencer"); if (joueurLibre() >= 0) option("La garder, et ajouter un joueur"); } else { Q.quoi = QU_NOUVELLE; Q.n = 2; repondre(1); } } if (c == 2) FINI = 1; }
    joueursDessiner();
}
static void tutoDessiner(void) {
    static const char *T[] = {"Bienvenue, chef ! La salle est vide et le garde-manger aussi, ou presque.", "Sous la trappe, un donjon se reconstruit chaque matin. Ses monstres sont délicieux.", "Frappez avec A, roulez avec B, buvez une tisane avec Y. Un cercle rouge annonce un coup : sortez-en !", "Le secret du métier : la façon de vaincre change l'ingrédient. Tranchant, contondant, feu… le bestiaire note tout.", "Remontez par un escalier pour garder tout le sac. Si vous tombez, la moitié se perd.", "Puis sonnez la cloche du comptoir : cuisinez, servez, et agrandissez l'auberge."}; int n = 6; if (P.tuto >= n || MN.on || Q.on || BILAN.on || SV.on) return; if (ETAT != E_AUBERGE) return;
    float w = X_(760), h = X_(130), x = (ECR_L - w) / 2, y = ECR_H - h - X_(30); parchemin(x, y, w, h); texteBloc(T[P.tuto], x + X_(28), y + X_(20), w - X_(56), X_(22), C4(ENCRE, 1)); texte(TACTILE ? "Touchez pour continuer" : "A : continuer", x + w - X_(210), y + h - X_(34), X_(16), C4(0xc8283c, 1)); if (IN.a || IN.tap) { P.tuto++; sfx_ok(); IN.a = IN.tap = 0; if (P.tuto >= n) sauvegarder(); }
}
/* un menu, une question ou un autre écran est ouvert : le stick y fait défiler comme la croix */
static int stickMenu(void) { return ETAT == E_TITRE || MN.on || Q.on || BILAN.on || SAISIE.on || JOU.on || NOMME.on || DUO.on; }
static void imageJeu(float dt) {
    duoMaj();
    if (P.tuto < 6 && ETAT == E_AUBERGE && !MN.on && !Q.on && !BILAN.on) { H.vit = 0; }
    int libre = !MN.on && !Q.on && !BILAN.on && !SV.fini && !DUO.on, a = IN.a, menu = IN.menu; DGA.att = DGT.att && !DGA.att; if (TACTILE && libre) { a = DGA.att || IN.a; if (DGT.roule) IN.b = 1; if (DGT.tis && !DGA.tis) IN.y = 1; if (DGT.menu && !DGA.menu) menu = 1; }
    partageMaj(); defiMaj(ETAT == E_AUBERGE); if (IN.mx * IN.mx + IN.my * IN.my > 1) { float l = hypotf(IN.mx, IN.my); IN.mx /= l; IN.my /= l; }
    if (GAL_PAGE >= 0) { galerieDessiner(); return; } if (ICONE) { iconeDessiner(); return; }
    CHAQUE_HEROS armesMaj(dt, libre && ETAT == E_DESCENTE);
    if (ETAT == E_TITRE) { H.x = 0; H.z = 1; journeeMaj(dt, 0); titreScene(); }
    else if (ETAT == E_AUBERGE) {
        int tuto = P.tuto < 6 && libre && !SV.on; if (LIEU_ICI >= 100 && libre && !tuto && !SV.on) { lieuOuvrir(LIEU_ICI - 100); IN.a = IN.tap = 0; a = 0; } else if (libre && !tuto && !SV.on) { if (menu) { menuOuvrir(PG_EQUIP); IN.menu = 0; } else if (IN.y) { attendreDemander(); IN.y = 0; } else if (a && LIEU_ICI >= 0) { lieuOuvrir(LIEU_ICI); IN.a = 0; IN.tap = 0; a = 0; } }
        if (!BILAN.on && !SV.fini) journeeMaj(dt, libre && !MN.on && !Q.on && !tuto); PERSO_LOIN = 1; if (HAUT.on) { chambresMaj(dt, libre && !MN.on); if (MN.on) aubergeDessiner(1 + MN.qui); else chambresDessiner(); } else if (JAR.on) { potagerMaj(dt, libre && !MN.on); if (MN.on) aubergeDessiner(1 + MN.qui); else potagerDessiner(); } else { aubergeMaj(dt, libre && !MN.on && !tuto, a && SV.on); aubergeDessiner(MN.on ? 1 + MN.qui : 0); } PERSO_LOIN = 0;
    } else {
        if (libre) { presCalculer(); int tenu = DGT.att || AUTOTEST ? DGT.att : btTenu(touches[ACT_OK]) || SDL_GetKeyboardState(NULL)[SDL_SCANCODE_J] || SDL_GetKeyboardState(NULL)[SDL_SCANCODE_SPACE]; if (duoTombes()) remonter(1); else { if (a && H.mort <= 0 && (PRES_E || PRES_O >= 0) && agirPres()) { a = 0; tenu = 0; IN.a = IN.tap = 0; } if (PRES_E || PRES_O >= 0) tenu = 0; if (IN.b) rouler(); if (IN.y) boireTisane(); if (menu && ETAT == E_DESCENTE && !Q.on) { question(QU_REMONTER, "Une pause au milieu des monstres"); option("Continuer"); option("Abandonner (la moitié du sac se perd)"); option("Voir l'équipement, le sac, le bestiaire"); if (A_DEUX) option("Continuer seul (le joueur 2 s'arrête)"); IN.menu = 0; } else if (ETAT == E_DESCENTE) { duoAgir(); descenteMaj(dt, a || tenu); } } }
        if (ETAT == E_DESCENTE) { descenteDessiner(); PV_MEM = m4mul(PROJ, VUE); } else aubergeDessiner(0);
    }
    if (MN.on && MN.page == PG_BETES && BETE_VUE) { glEnable(GL_SCISSOR_TEST); glScissor(0, 0, (int)(ECR_L * .4f), ECR_H); glClearColor(.23f, .17f, .2f, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); Ambiance am = ambianceBiome(0); am.brumeProche = 40; am.brumeLoin = 60; am.ciel = v3(1, .95f, .88f); LAMPE_R = 0; LAMPE_NOIR = 0; V3 o = v3(1.02f, .5f, 0), cam = v3(1.02f, 1.1f, 3.6f); M4 pr = m4persp(.78f, ECR_L / (float)ECR_H, .1f, 60); scene3D(m4regard(cam, o, v3(0, 1, 0)), pr, cam, &am); float e = .95f / fmaxf(.75f, BETE_E) * BETE_E; e = fminf(e, 1.0f); dessinerOmbre(v3(0, 0, 0), .5f); { static SoupleA va; static const Souple *vu; if (vu != BETE_VUE) { vu = BETE_VUE; va.pret = 0; } float c = fmodf(TEMPS, 5); soupleDessiner(BETE_VUE, &va, c > 3.2f && c < 3.8f, c > 3.8f && c < 4.1f, 0, 0, 0, 0, 0, sinf(TEMPS * .5f) * .9f, e, 1, 1, 1); } glDisable(GL_SCISSOR_TEST); }
    if (SANS_DESSIN && !MN.on && !Q.on && !BILAN.on && !DUO.on) return;
    debut2D(); if (ETAT == E_TITRE) titreDessiner(); else if (ETAT == E_DESCENTE) { hudDescente(); CHAQUE_HEROS armesHud(); duoHud(); } else if (!MN.on) hudAuberge(); if (ETAT != E_TITRE) doigtsDessiner(ETAT == E_DESCENTE);
    duoReponse(); if (MN.on) duoMenu(); if (BILAN.on || SV.fini) bilanDessiner(); else if (Q.on) { int quoi = Q.quoi, sel = Q.sel; int v = IN.a || IN.tap; questionDessiner(); (void)sel; if (v && quoi == QU_REMONTER && !Q.on && Q.sel == 2 && ETAT == E_DESCENTE) { menuOuvrir(PG_EQUIP); } } tutoDessiner(); if (SAISIE.on) saisieDessiner(); if (NOMME.on) nomDessiner(); duoDessiner(); messagesDessiner(); fin2D();
}
int main(int argc, char **argv) {
    (void)argc; (void)argv; platInit(); const char *test = getenv("AUBERGE_TEST"); AUTOTEST = test && *test; int partage = AUTOTEST && (!strcmp(test, "partage") || getenv("AUBERGE_GESTE")); { const char *j = getenv("AUBERGE_JOUR"); if (j) JOUR_FORCE = atoi(j); }
    if (AUTOTEST) HASARDS = !strcmp(test, "economie"); if (AUTOTEST && !partage) { { const char *g = getenv("AUBERGE_GRAINE"); srand(g ? (unsigned)atoi(g) : 42); } char p[600]; snprintf(p, sizeof p, "%spartie.json", DATA_DIR); remove(p); snprintf(p, sizeof p, "%sjoueurs.json", DATA_DIR); remove(p); } else srand((unsigned)time(NULL));
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight"); SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0"); SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0"); SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");
#ifdef __ANDROID__
    TACTILE = 1; UI_GRAND = 1;
#endif
    { const char *t = getenv("AUBERGE_TACTILE"); if (t && *t == '1') TACTILE = UI_GRAND = 1; }
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER | SDL_INIT_AUDIO) < 0) { SDL_Log("SDL : %s", SDL_GetError()); return 1; }
    if (!platFenetre(0)) return 1; manettesLancer(); renduInit(); texturesInit(); ombresInit(); texteInit(); audioInit(); nasSynchro(AUTOTEST ? NULL : nasEcran);
    if (!donneesCharger()) { SDL_Log("NAS : contenu illisible, on reprend celui du jeu"); CONTENU_NAS = 0; if (!donneesCharger()) return 1; }
    objetsMaillages(); objetsAuberge(); journeeMaillages(); nouveautesMaillages(); gensMaillages(); fetesMaillages(); monde3DInit(); joueursLancer(); partageLancer(); PARTIE_LA = partieCharger(); if (!PARTIE_LA) partieNouvelle(); jourDonjon(); ventsDuJour(P.jour ? P.jour : jourDonjon()); herosRefaire(); aubergeEntrer(); ETAT = E_TITRE; musique("titre");
    Uint64 avant = SDL_GetPerformanceCounter();
    while (!IN.quitter && !FINI) {
        entreesDebut(); SDL_Event e; while (SDL_PollEvent(&e)) entreesEvenement(&e); { static int fond; if (FOND_DEPUIS && !fond && !AUTOTEST && ETAT != E_TITRE) sauvegarder(); fond = FOND_DEPUIS != 0; }      /* (Android peut fermer un jeu passé derrière sans le dire) */ entreesTenues(); { int j2 = A_DEUX && (Q.on ? Q.qui : MN.on && MN.par); static Uint64 av; Uint64 t = SDL_GetPerformanceCounter(); if (j2) entreesEchanger(); entreesStick(fminf(.05f, (float)(t - av) / SDL_GetPerformanceFrequency()), stickMenu()); if (j2) entreesEchanger(); av = t; } Uint64 m = SDL_GetPerformanceCounter(); float dt = (float)(m - avant) / SDL_GetPerformanceFrequency(); avant = m; if (dt > .05f) dt = .05f; if (AUTOTEST) dt = 1 / 30.f; TEMPS += dt; memset(&STATS, 0, sizeof STATS);
        if (AUTOTEST && autotestMaj(test)) break; SDL_GL_GetDrawableSize(WIN, &ECR_L, &ECR_H); glViewport(0, 0, ECR_L, ECR_H); if (SANS_DESSIN) { glEnable(GL_SCISSOR_TEST); glScissor(0, 0, 1, 1); } imageJeu(dt); if (AUTOTEST) autotestCapture(); if (!SANS_DESSIN) SDL_GL_SwapWindow(WIN); glDisable(GL_SCISSOR_TEST);
    }
    if (!AUTOTEST && ETAT != E_TITRE) sauvegarder(); partageFinir(); defiFinir(); manettesArreter(); SDL_GL_DeleteContext(GLCTX); SDL_DestroyWindow(WIN); SDL_Quit();
#ifdef __SWITCH__
    curl_global_cleanup(); socketExit(); romfsExit();
#endif
    return AUTOTEST && AT_ERR ? 2 : 0;
}
