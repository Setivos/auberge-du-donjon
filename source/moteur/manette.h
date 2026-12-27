/* manette.h — les manettes branchées : le bon nom des boutons sur Switch, laquelle mène le joueur 1 ou le joueur 2, et les appuis
   brefs qui ne se perdent plus quand une image est longue: « les touches raccourci marchent
   presque jamais »). Inclus avant entrees.h, qui lit ces manettes. */
#pragma once

#define MAX_MANETTES 8
static SDL_GameController *MANETTE, *MANETTE2;          /* celle du joueur 1 ; celle du joueur 2 (duo.h) */
static SDL_GameController *MANETTES[MAX_MANETTES];      /* toutes celles qui sont branchées, ouvertes une seule fois ici */
static int A_DEUX;           /* 1 : on joue à deux sur la console (duo.h) : chacun garde sa manette */
static int QUI;              /* à deux : le joueur dont on s'occupe en ce moment (0 ou 1), voir incarner() dans duo.h */
static int J1_CLAVIER;       /* à deux : le joueur 1 est au clavier ou au doigt, aucune manette n'est à lui */
static int J2_CHERCHE;       /* l'écran « Jouer à deux » attend un appui : une manette touchée ne devient celle de personne */
static SDL_GameController *APPUI_DE;     /* la manette qui a appuyé sur A à cette image */

/* ---------------------------------------------------------------- le nom des boutons
   Le SDL de la Switch (devkitPro, 2.28.5) range les boutons d'après leur place sur une manette Xbox : son « A » est le bouton B de la
   Switch, son « X » le bouton Y. Le jeu écrit « Y : photo », « X : la boutique » : on remet chaque nom sur le bouton qui le porte. Les numéros
   sont ceux de son pilote (SDL_sysjoystick.c), les mêmes pour la console, une manette Pro et un Joy-Con seul. */
#define MANETTE_SWITCH "Switch Controller,a:b0,b:b1,x:b2,y:b3,back:b11,start:b10,leftshoulder:b6,rightshoulder:b7,lefttrigger:b8,righttrigger:b9," \
    "leftstick:b4,rightstick:b5,dpleft:b12,dpup:b13,dpright:b14,dpdown:b15,leftx:a0,lefty:a1,rightx:a2,righty:a3,"
static int manetteNommer(int i) {        /* la manette n° i (avant de l'ouvrir) ; < 0 : refusé par SDL */
    char g[40], m[400]; SDL_JoystickGetGUIDString(SDL_JoystickGetDeviceGUID(i), g, sizeof g);
    snprintf(m, sizeof m, "%s,%s", g, MANETTE_SWITCH);
    int r = SDL_GameControllerAddMapping(m); if (r < 0) SDL_Log("Manette %d : %s", i, SDL_GetError());
    return r;
}

/* ---------------------------------------------------------------- qui tient quelle manette */
static SDL_JoystickID manetteId(SDL_GameController *g) { return g ? SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(g)) : -1; }
static SDL_GameController *manetteDe(SDL_JoystickID id) { for (int i = 0; i < MAX_MANETTES; i++) if (MANETTES[i] && manetteId(MANETTES[i]) == id) return MANETTES[i]; return NULL; }
static void manetteArrivee(int i) {
    if (manetteDe(SDL_JoystickGetDeviceInstanceID(i))) return;
#ifdef __SWITCH__
    static int nommees; if (!nommees) nommees = manetteNommer(i) >= 0;      /* (les 8 ont le même nom) */
#endif
    for (int k = 0; k < MAX_MANETTES; k++) if (!MANETTES[k]) { MANETTES[k] = SDL_GameControllerOpen(i); if (!MANETTE && !A_DEUX && !J2_CHERCHE) MANETTE = MANETTES[k]; return; }
}
static void manettePartie(SDL_JoystickID id) {
    SDL_GameController *g = manetteDe(id); if (!g) return;
    for (int i = 0; i < MAX_MANETTES; i++) if (MANETTES[i] == g) MANETTES[i] = NULL;
    if (MANETTE2 == g) MANETTE2 = NULL;
    if (MANETTE == g) { MANETTE = NULL; if (!A_DEUX) for (int i = 0; i < MAX_MANETTES && !MANETTE; i++) if (MANETTES[i] != MANETTE2) MANETTE = MANETTES[i]; }
    SDL_GameControllerClose(g);
}
static void manettesFermer(void) { for (int i = 0; i < MAX_MANETTES; i++) if (MANETTES[i]) { SDL_GameControllerClose(MANETTES[i]); MANETTES[i] = NULL; } MANETTE = MANETTE2 = NULL; }
/* la manette du joueur 2 : la première qui n'est pas celle du joueur 1 */
static void manette2Chercher(void) { for (int i = 0; i < MAX_MANETTES && !MANETTE2; i++) if (MANETTES[i] && MANETTES[i] != MANETTE) MANETTE2 = MANETTES[i]; }
/* un événement de cette manette compte-t-il pour le joueur 1 ? « vrai » : un vrai geste (un bouton, un stick bien poussé), pas un stick qui
   tremble. Seul, la dernière manette touchée est la bonne (la Switch en annonce toujours 8, branchées ou non : une manette Pro
   reconnue comme joueur 2 ne faisait rien du tout). À deux, chacun garde la sienne ; une manette touchée remplace celle qui s'est débranchée. */
static int manetteJoueur1(SDL_JoystickID id, int vrai) {
    SDL_GameController *g = manetteDe(id);
    if (!g) return 0;
    if (g == MANETTE) return 1;
    if (!vrai) return 0;
    if (J2_CHERCHE) return 0;
    if (A_DEUX) { if (g == MANETTE2) return 0; if (!MANETTE && !J1_CLAVIER) { MANETTE = g; return 1; } if (!MANETTE2) MANETTE2 = g; return 0; }
    if (g == MANETTE2) MANETTE2 = MANETTE;
    MANETTE = g; return 1;
}

/* ---------------------------------------------------------------- ce que la console dit vraiment
   Le pilote SDL de la Switch oublie le relâchement d'un bouton quand la manette se débranche, ou change de forme (Joy-Con détaché, remis,
   mis en veille), pendant l'appui : SDL le croit alors tenu pour toujours. Il n'annonce jamais non plus qu'une manette est partie. On demande
   donc aussi à la console. */
#define ABSENTE_MS 1000      /* à deux : une manette muette depuis tout ce temps est partie, et sa place se reprend */
static int ESSAI_ABSENTE;    /* les essais : un bit par manette, pour jouer une manette débranchée sans que SDL le sache */
static Uint32 COINCES[MAX_MANETTES];     /* par manette (même rang que MANETTES) : les boutons que SDL croit tenus à tort */
#ifdef __SWITCH__
#define STICKS ((u64)(HidNpadButton_StickLLeft | HidNpadButton_StickLUp | HidNpadButton_StickLRight | HidNpadButton_StickLDown | HidNpadButton_StickRLeft | HidNpadButton_StickRUp | HidNpadButton_StickRRight | HidNpadButton_StickRDown))      /* un stick penché n'est pas un bouton */
static PadState *manettePad(SDL_GameController *g) {      /* (le pilote numérote les manettes dans l'ordre des joueurs) */
    static PadState etat[MAX_MANETTES]; static int prets[MAX_MANETTES]; int i = (int)manetteId(g); if (i < 0 || i >= MAX_MANETTES) return NULL;
    if (!prets[i]) { if (i) padInitialize(&etat[i], (HidNpadIdType)(HidNpadIdType_No1 + i)); else padInitialize(&etat[i], HidNpadIdType_No1, HidNpadIdType_Handheld); prets[i] = 1; }
    padUpdate(&etat[i]); return &etat[i];
}
#endif
/* -1 : débranchée ; 0 : là, aucun bouton appuyé ; 1 : là, un bouton appuyé (ou la console ne le dit pas : PC, Android) */
static int manetteEtat(SDL_GameController *g) {
    int id = (int)manetteId(g); if (id >= 0 && id < 31 && ESSAI_ABSENTE >> id & 1) return -1;
#ifdef __SWITCH__
    PadState *p = manettePad(g); if (p) { if (!padIsConnected(p)) return -1; return (padGetButtons(p) & ~STICKS) != 0; }
#endif
    return 1;
}
#define MANETTE_ZL SDL_CONTROLLER_BUTTON_MAX      /* les deux gâchettes, à la suite des boutons */
#define MANETTE_ZR (SDL_CONTROLLER_BUTTON_MAX + 1)
static int manetteCroit(SDL_GameController *g, int b) {
    if (b >= MANETTE_ZL) return SDL_GameControllerGetAxis(g, b == MANETTE_ZL ? SDL_CONTROLLER_AXIS_TRIGGERLEFT : SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > 16000;
    return SDL_GameControllerGetButton(g, (SDL_GameControllerButton)b);
}
/* ce bouton est-il vraiment tenu ? */
static int manetteTient(SDL_GameController *g, int b) {
    if (!g || !manetteCroit(g, b)) return 0;
    for (int i = 0; i < MAX_MANETTES; i++) if (MANETTES[i] == g && COINCES[i] >> b & 1) return 0;
    return 1;
}
/* à chaque image, après les événements : un bouton que SDL croit tenu alors que rien n'est appuyé ne compte plus, jusqu'à ce que SDL le voie relâché */
static void manettesVerifier(void) {
    static Uint32 avant, muette[2]; Uint32 t = SDL_GetTicks(), dt = t - avant > 50 ? 50 : t - avant; avant = t;      /* (50 : la console sort de veille) */
    for (int i = 0; i < MAX_MANETTES; i++) { if (!MANETTES[i]) { COINCES[i] = 0; continue; } int rien = manetteEtat(MANETTES[i]) <= 0;
        for (int b = 0; b <= MANETTE_ZR; b++) { Uint32 m = (Uint32)1 << b; if (!manetteCroit(MANETTES[i], b)) COINCES[i] &= ~m; else if (rien) COINCES[i] |= m; } }
    for (int q = 0; q < 2; q++) { SDL_GameController **g = q ? &MANETTE2 : &MANETTE; if (!A_DEUX || !*g || manetteEtat(*g) >= 0) { muette[q] = 0; continue; } if ((muette[q] += dt) > ABSENTE_MS) { *g = NULL; muette[q] = 0; } }
}

/* le stick gauche (x vers la droite, y vers le bas, de -1 à 1). Un Joy-Con seul se tient couché : son stick est lu directement et tourné,
   sans compter sur le pilote de SDL. */
static int manetteStick(SDL_GameController *g, float *x, float *y) {      /* renvoie 1 pour un Joy-Con seul */
    *x = *y = 0; if (!g || manetteEtat(g) < 0) return 0;
#ifdef __SWITCH__
    PadState *p = manettePad(g);
    if (p) { u32 st = padGetStyleSet(p); int gauche = (st & HidNpadStyleTag_NpadJoyLeft) != 0, droite = (st & HidNpadStyleTag_NpadJoyRight) != 0;
        if ((gauche || droite) && !(st & (HidNpadStyleTag_NpadFullKey | HidNpadStyleTag_NpadHandheld | HidNpadStyleTag_NpadJoyDual))) {
            HidAnalogStickState s = padGetStickPos(p, gauche ? 0 : 1); float a = s.x / 32767.f, b = s.y / 32767.f; if (gauche) { *x = -b; *y = -a; } else { *x = b; *y = a; } return 1; }
    }
#endif
    *x = SDL_GameControllerGetAxis(g, SDL_CONTROLLER_AXIS_LEFTX) / 32767.f; *y = SDL_GameControllerGetAxis(g, SDL_CONTROLLER_AXIS_LEFTY) / 32767.f; return 0;
}

/* ---------------------------------------------------------------- les appuis brefs
   La Switch ne donne que l'état des boutons au moment où on le demande : un appui commencé et fini pendant une longue image n'existait pas.
   Un petit fil le demande 125 fois par seconde ; SDL garde les appuis dans sa file jusqu'à l'image suivante. */
#define APPUI_VIEUX 600      /* (ms) un appui plus vieux (pendant qu'une carte se charge) est oublié */
#ifdef __SWITCH__
static Thread manettesT; static int manettesFil; static SDL_atomic_t manettesArret;
static void manettesBoucle(void *a) { (void)a; while (!SDL_AtomicGet(&manettesArret)) { SDL_JoystickUpdate(); svcSleepThread(8000000); } }
static void manettesLancer(void) {      /* priorité juste au-dessus du jeu : il passe pendant le calcul d'une image */
    if (R_SUCCEEDED(threadCreate(&manettesT, manettesBoucle, NULL, NULL, 0x8000, 0x2B, -2))) { if (R_SUCCEEDED(threadStart(&manettesT))) manettesFil = 1; else threadClose(&manettesT); }
}
static void manettesArreter(void) { if (!manettesFil) return; manettesFil = 0; SDL_AtomicSet(&manettesArret, 1); threadWaitForExit(&manettesT); threadClose(&manettesT); }
#else
static void manettesLancer(void) {}
static void manettesArreter(void) {}
#endif
