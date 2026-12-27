/* duo.h — jouer à deux sur la même console, chacun sa manette (ou un Joy-Con chacun) : rejoindre, quitter, et ce que l'un change pour l'autre.
   Le deuxième joueur est l'invité de la partie : même bourse, même sac, même armoire. Il a sa vie et ses mains, et choisit son corps (allure.h) et ce qu'il
   porte ; tant qu'il n'a rien choisi à un emplacement, il porte la même chose que le premier. Ces choix sont gardés dans la partie.
   Le principe : tout le jeu parle d'un seul héros (H, IN, S, P.pv, l'arme portée…). incarner(1) met ceux du deuxième joueur à cette place, incarner(0) remet
   ceux du premier. Hors des quelques endroits qui s'occupent de chacun (CHAQUE_HEROS, monde.h), c'est toujours le premier. */
#pragma once
#define DUO_LX 13.f          /* on ne s'éloigne pas plus l'un de l'autre au donjon (en m) : la caméra garde les deux */
#define DUO_LZ 9.f
static struct { int on, etape, clavier, absent, att; SDL_GameController *m1; float t, tire; } DUO;      /* on, etape : l'écran « Jouer à deux » ; tire : depuis quand l'un tire sur la laisse */
#define ECHANGER(type, a, b) do { type t_ = a; a = b; b = t_; } while (0)
static void incarner(int q) {
    if (!A_DEUX || q == QUI) return; QUI = q; entreesEchanger(); ECHANGER(struct Heros, H, H2); ECHANGER(struct Stats, S, S2); ECHANGER(struct Sta *, STA, STA2); ECHANGER(int, NSTA, NSTA2);
    ECHANGER(int, P.pv, PV2); for (int e = 0; e < EM_N; e++) ECHANGER(int, P.porte[e], PORTE_2[e]); ECHANGER(struct Arm, ARM, ARM2); ECHANGER(int, PRES_O, PRES_O2); ECHANGER(int, PRES_E, PRES_E2);
    ECHANGER(int, SV.nporte, NPORTE2); for (int i = 0; i < 4; i++) ECHANGER(int, SV.porte[i], PORTE2[i]);
}
/* son arme en arrivant : la plus forte d'une autre sorte que celle du premier, sinon la même */
static int duoArme(void) {
    int l[MAX_INV], n = ceinture(l), b = P.porte[EM_ARME], v = -1; for (int i = 0; i < n; i++) if (l[i] != P.porte[EM_ARME] && (v < 0 || armeForce(&P.inv[l[i]]) > armeForce(&P.inv[v]))) v = l[i]; return v >= 0 ? v : b;
}
/* ce qu'il porte : une pièce partie de l'armoire est remplacée ; là où il n'a rien choisi, la même que le premier */
static void duoSuivre(void) {
    for (int e = 0; e < EM_N; e++) { int k = PORTE_2[e], la = k >= 0 && k < P.ninv && PIE[P.inv[k].e.piece].em == e; if (e == EM_ARME) { if (!la) { ARME2 = duoArme(); STATS_VIEUX = TENUE_VIEUX = 1; } continue; }
        if (k >= 0 && !la) SUIT2 |= 1 << e; if (SUIT2 >> e & 1 && k != P.porte[e]) { PORTE_2[e] = P.porte[e]; STATS_VIEUX = TENUE_VIEUX = 1; } }
}
/* dans la salle, debout à côté du premier, là où rien ne gêne */
static void duoPlacer(void) {
    memset(&H2, 0, sizeof H2); H2.roule = H2.coup = -1; H2.ang = PI; float cx = H.x, cz = H.z; if (HAUT.on || JAR.on) cx = 0, cz = 2.6f; H2.x = cx; H2.z = cz;
    for (int r = 0; r < 3; r++) for (int i = 0; i < 12; i++) { float a = PI / 2 + i * PI / 6, x = cx + sinf(a) * (1.1f + r * .6f), z = cz + cosf(a) * (1.1f + r * .6f); if (!solideAuberge(x, z)) { H2.x = x; H2.z = z; return; } }
}
static void duoCommencer(SDL_GameController *m1, SDL_GameController *m2, int clavier) {
    DUO.on = DUO.absent = 0; DUO.tire = 0; J2_CHERCHE = 0; MANETTE = m1; MANETTE2 = m2; J1_CLAVIER = clavier; A_DEUX = 1; QUI = 0; memset(&IN2, 0, sizeof IN2); memset(gachettes2, 0, sizeof gachettes2); NPORTE2 = 0; ARM2 = (struct Arm){-1, 0, 0};
    duoPlacer(); duoSuivre(); incarner(1); statsCalculer(); P.pv = (int)S.pvMax; herosRefaire(); incarner(0); STATS_VIEUX = TENUE_VIEUX = 0;
    etincelles(H2.x, .9f, H2.z, HX("#4aa3ff"), 24, 3); sfx_quete(); message(0x9fd4ff, "Le joueur 2 est là, en bleu ! Avec + ou X, il choisit son corps et sa tenue.");
}
static void duoQuitter(void) {
    DUO.on = 0; J2_CHERCHE = 0; if (!A_DEUX) return; incarner(0);
    if (ETAT == E_DESCENTE) {      /* en plein étage : les monstres reprennent leur vie d'un seul joueur, et le premier se relève si l'autre tenait encore */
        if (H.mort > 0 && H2.mort <= 0) { H.mort = 0; H.invul = 2; P.pv = (int)fmaxf(1, S.pvMax * RG.duoVie / 100); }
        for (int i = 0; i < NBET; i++) { BET[i].pv /= RG.duoPv; BET[i].pvm /= RG.duoPv; BET[i].cible = BET[i].qui = 0; } for (int i = 0; i < NTIR; i++) TIR[i].qui = 0; for (int i = 0; i < NZON; i++) ZON[i].qui = 0; }
    etincelles(H2.x, .9f, H2.z, HX("#4aa3ff"), 16, 3); A_DEUX = 0; MANETTE2 = NULL; J1_CLAVIER = 0; NPORTE2 = 0; if (MN.qui) MN.on = 0; MN.qui = MN.par = 0; message(0x9fd4ff, "Le joueur 2 a quitté la partie.");
}
/* l'écran où chacun prend sa manette ; sur Switch, la console propose d'abord d'associer deux manettes */
static void duoOuvrir(void) {
    if (A_DEUX || ETAT != E_AUBERGE) return;
#ifdef __SWITCH__
    { HidLaControllerSupportArg a; hidLaCreateControllerSupportArg(&a); a.hdr.player_count_min = 1; a.hdr.player_count_max = 2; hidLaShowControllerSupport(NULL, &a); }      /* (fermé ou refusé : on passe à la suite, les manettes déjà là suffisent) */
#endif
    memset(&DUO, 0, sizeof DUO); DUO.on = 1; J2_CHERCHE = 1; sfx_menu();
}
static void duoFermer(void) { DUO.on = 0; J2_CHERCHE = 0; sfx_back(); IN.a = IN.b = IN.y = IN.menu = IN.tap = 0; }
static void duoDessiner(void) {
    if (!DUO.on) return; DUO.t += 1; float w = X_(700), h = X_(300), x = (ECR_L - w) / 2, y = (ECR_H - h) / 2; rect(0, 0, ECR_L, ECR_H, C4(0x000000, .5f)); parchemin(x, y, w, h); texteC("Jouer à deux", ECR_L / 2.f, y + X_(18), X_(30), C4(ENCRE, 1)); int et = DUO.etape;
    for (int q = 0; q < 2; q++) { float cx = x + X_(24) + q * (w / 2 - X_(18)), cw = w / 2 - X_(30), cy = y + X_(70); int fait = q < et; rectR(cx, cy, cw, X_(136), X_(14), C4(q == et ? 0xf3cf87 : 0xf6e6c6, 1)); disque(cx + X_(34), cy + X_(34), X_(20), C4(q ? 0x3a78c2 : 0xc8283c, 1)); texteC(q ? "2" : "1", cx + X_(34), cy + X_(18), X_(26), C4(0xffffff, 1)); texte(q ? "Joueur 2" : "Joueur 1", cx + X_(66), cy + X_(18), X_(24), C4(ENCRE, 1));
        texteBloc(fait ? "C'est bon !" : q == et ? (q ? "Appuyez sur A, sur l'autre manette." : TACTILE ? "Touchez ici, ou appuyez sur A sur votre manette." : "Appuyez sur A sur votre manette, ou sur Entrée au clavier.") : "Un instant…", cx + X_(18), cy + X_(66), cw - X_(36), X_(19), C4(fait ? 0x3f8a3a : ENCRE, 1)); }
    int n = 0; for (int i = 0; i < MAX_MANETTES; i++) n += MANETTES[i] && MANETTES[i] != DUO.m1; if (et && !n) texteC("Aucune autre manette n'est branchée pour l'instant.", ECR_L / 2.f, y + X_(212), X_(17), C4(0xb83a2a, 1));
    if (DUO.t < 6) { IN.a = IN.b = IN.tap = 0; return; } if (bouton("Annuler (B)", ECR_L / 2.f - X_(120), y + h - X_(58), X_(240), X_(44), 0x7a4f2c, 0) || IN.b) { duoFermer(); return; }
    if (!et && (APPUI_DE || IN.a || IN.tap)) { DUO.m1 = APPUI_DE; DUO.clavier = !APPUI_DE; DUO.etape = 1; sfx_ok(); } else if (et && APPUI_DE && APPUI_DE != DUO.m1) duoCommencer(DUO.m1, APPUI_DE, DUO.clavier);
    IN.a = IN.b = IN.y = IN.menu = IN.tap = 0;
}
/* la page « Joueurs » du menu */
static void duoPage(float x, float y, float w) {
    texte(A_DEUX ? "Le joueur 2 est avec vous" : "À deux sur cette console", x, y, X_(22), C4(0x3a78c2, 1));
    texteBloc(A_DEUX ? "Il partage votre bourse, votre sac et votre armoire, mais il a son corps et sa tenue. Il les change ici, ou avec + ou X sur sa manette ; au donjon, L et R changent son arme." : "Chacun sa manette, ou un Joy-Con chacun. Un ami vous rejoint dans cette partie : il cuisine, sert et descend au donjon avec vous. Les monstres sont plus solides, mais on peut se relever l'un l'autre.", x, y + X_(32), w, X_(18), C4(0x7a6248, 1));
}
/* à chaque image, avant le reste */
static void duoMaj(void) {
    if (!A_DEUX) return; incarner(0); duoSuivre();
    if (STATS_VIEUX || TENUE_VIEUX) { int t = TENUE_VIEUX; incarner(1); statsCalculer(); if (t) herosRefaire(); incarner(0); STATS_VIEUX = TENUE_VIEUX = 0; }
    int libre = !MN.on && !Q.on && !BILAN.on && !SV.fini, perdue = !MANETTE2 ? 2 : !MANETTE && !J1_CLAVIER ? 1 : 0;
    if (!perdue) DUO.absent = 0;
    if (perdue && libre && !DUO.absent && !AUTOTEST) { char t[90]; DUO.absent = 1; snprintf(t, sizeof t, "La manette du joueur %d s'est débranchée", perdue); question(QU_DUO, t); option("Continuer : appuyez sur un bouton pour la reprendre"); option("Arrêter de jouer à deux"); }
    else if (IN2.menu && libre) { incarner(1); question(QU_DUO, "Joueur 2 : une pause ?"); option("Continuer"); if (!SV.on) option("Mon équipement"); if (!SV.on && ETAT == E_AUBERGE) option("Mon corps et mon allure"); option("Arrêter de jouer à deux"); IN.menu = 0; incarner(0); sfx_menu(); }
}
/* ses pages du menu : les mêmes que celles du premier (menus.h), à sa place ; les deux manettes et le doigt y répondent */
static void duoHabiller(int page, int par) { MN.on = 1; MN.page = page; MN.qui = 1; MN.par = par; MN.sel = MN.haut = MN.etages = 0; MN.defil = 0; }
static void duoRepondre(int c) { if (c == Q.n - 1) duoQuitter(); else if (c > 0) duoHabiller(c == 1 ? PG_EQUIP : PG_ALLURE, 1); }
static void duoMenu(void) {
    if (!A_DEUX || !MN.qui) { menuDessiner(); return; }
    incarner(1); IN.a |= IN2.a; IN.b |= IN2.b; IN.y |= IN2.y; IN.menu |= IN2.menu; IN.lb |= IN2.lb; IN.rb |= IN2.rb; IN.haut |= IN2.haut; IN.bas |= IN2.bas; IN.gauche |= IN2.gauche; IN.droite |= IN2.droite; IN.tap = IN2.tap; IN.tx = IN2.tx; IN.ty = IN2.ty; IN.glisse = IN2.glisse;
    menuDessiner(); incarner(0);
}
/* la page « Joueurs », à deux : 1, c'est fait ; 2, changer de joueur */
static int duoChoix(float cx, float cw, float bas, int valide, int act2) {
    static const char *T[4] = {"Équipement du joueur 2", "Corps du joueur 2", "Changer de joueur", "Arrêter à deux (Y)"}; float bw = cw / 2 - X_(6); int c = -1; if (MN.sel > 3) MN.sel = 0;
    if (!Q.on) { if (IN.bas) { MN.sel = (MN.sel + 1) % 4; sfx_move(); } if (IN.haut) { MN.sel = (MN.sel + 3) % 4; sfx_move(); } }
    for (int i = 0; i < 4; i++) if (bouton(T[i], cx + (i & 1) * (bw + X_(12)), bas + X_(4) - (i < 2 ? X_(62) : 0), bw, X_(52), i < 2 ? 0x3a78c2 : i == 2 ? 0x3f8a3a : 0x9a6a1c, i == MN.sel) && !Q.on) c = i;
    if (valide) c = MN.sel; if (act2) c = 3; if (c < 0) return 0; IN.a = IN.y = IN.tap = 0; if (c == 2) return 2;
    if (c == 3) { MN.on = 0; sauvegarder(); duoQuitter(); } else { duoHabiller(c ? PG_ALLURE : PG_EQUIP, 0); sfx_ok(); } return 1;
}
/* la page « Allure » : une ligne par choix, gauche et droite (ou les flèches, au doigt) */
static void duoAllure(float cx, float cy, float cw, float bas) {
    if (MN.sel >= AL_N) MN.sel = 0; int d = 0, l = MN.sel; if (!Q.on) { if (IN.bas) { l = (l + 1) % AL_N; sfx_move(); } if (IN.haut) { l = (l + AL_N - 1) % AL_N; sfx_move(); } if (IN.gauche) d = -1; if (IN.droite || IN.a) d = 1; } MN.sel = l;
    float lh = (bas + X_(20) - cy) / AL_N; for (int k = 0; k < AL_N; k++) {
        float y = cy + k * lh, h = lh - X_(6), f = fminf(h - X_(8), X_(44)), xg = cx + cw * .3f, xd = cx + cw - f - X_(8), fy = y + (h - f) / 2, m = (xg + f + xd) / 2; int v = ALLURE2[k], n = allureN(k); rectR(cx, y, cw, h, X_(10), C4(k == l ? 0xf3cf87 : 0xf6e6c6, 1)); texte(AL_NOM[k], cx + X_(14), y + h / 2 - X_(13), X_(20), C4(ENCRE, 1));
        if (zone(cx, y, cw, h)) { MN.sel = l = k; d = 0; } if (bouton("<", xg, fy, f, f, 0x7a4f2c, 0)) d = -1; if (bouton(">", xd, fy, f, f, 0x7a4f2c, 0)) d = 1;
        if (AL_COULEUR(k)) { float p = fminf((xd - xg - f - X_(12)) / n, X_(40)), x0 = m - p * (n - 1) / 2, r = fminf(p, h) * .36f; for (int i = 0; i < n; i++) { if (i == v) disque(x0 + i * p, y + h / 2, r + X_(5), C4(0x3a78c2, 1)); disque(x0 + i * p, y + h / 2, r + X_(1.5f), C4(0x7a4f2c, 1)); disque(x0 + i * p, y + h / 2, r, C4(AL[k][i].v, 1)); if (zone(x0 + i * p - p / 2, y, p, h)) d = i - v; } }
        else texteC(AL[k][v].nom, m, y + h / 2 - X_(13), X_(20), C4(ENCRE, 1)); }
    if (d) { int n = allureN(l); ALLURE2[l] = ((ALLURE2[l] + d) % n + n) % n; herosRefaire(); sfx_move(); }
    aide("Haut/bas : choisir · Gauche/droite : changer · B : terminé", cx, bas + X_(32));
}
/* une question ouverte par le deuxième joueur : c'est lui qui répond (le doigt, sur l'écran, marche toujours) ; le bilan se ferme par l'un ou l'autre */
static void duoReponse(void) {
    if (!A_DEUX) return; if (Q.on && Q.qui) { IN.a = IN2.a; IN.b = IN2.b; IN.haut = IN2.haut; IN.bas = IN2.bas; } if (BILAN.on || SV.fini) { IN.a |= IN2.a; IN.b |= IN2.b; }
}

/* ---- au donjon ---- */
/* ce que le deuxième joueur demande : agir près de quelque chose, frapper, rouler, boire */
static void duoAgir(void) {
    DUO.att = 0; if (!A_DEUX || ETAT != E_DESCENTE || Q.on) return; incarner(1); presCalculer();
    if (H.mort <= 0) { int ici = PRES_E || PRES_O >= 0; if (IN.a && ici && agirPres()) IN.a = 0; else if (!ici) DUO.att = IN.a || btTenu(touches[ACT_OK]); if (IN.b) rouler(); if (IN.y) boireTisane(); } incarner(0);
}
static int duoMur(float x, float z) { const float r = .3f; return mur(caseA(x - r, z - r)) || mur(caseA(x + r, z - r)) || mur(caseA(x - r, z + r)) || mur(caseA(x + r, z + r)); }
static void duoHerosMaj(float dt, int attaque) {
    int tire = 0; CHAQUE_HEROS {
        float x = H.x, z = H.z; herosMaj(dt, QUI ? DUO.att : attaque); int b = 0; if (fabsf(H.x - H2.x) > DUO_LX && fabsf(H.x - H2.x) > fabsf(x - H2.x)) { H.x = x; b = 1; } if (fabsf(H.z - H2.z) > DUO_LZ && fabsf(H.z - H2.z) > fabsf(z - H2.z)) { H.z = z; b = 1; } if (b && duoMur(H.x, H.z)) { H.x = x; H.z = z; }
        /* l'un tire, l'autre ne bouge plus (il est coincé, ou il a posé sa manette) : on l'amène */
        if (b && H.mort <= 0 && H2.mort <= 0 && hypotf(IN2.mx, IN2.my) < .25f && H2.coup < 0) { tire = 1; if (DUO.tire > 1.2f) { etincelles(H2.x, .8f, H2.z, v3(1, 1, 1), 10, 2); H2.x = H.x; H2.z = H.z; H2.invul = fmaxf(H2.invul, .8f); etincelles(H.x, .8f, H.z, v3(1, 1, 1), 10, 2); tire = 0; } } }
    DUO.tire = tire ? DUO.tire + dt : 0;
    CHAQUE_HEROS if (H.mort > 0 && H2.mort <= 0) {
        H.releve = clampf(H.releve + (hypotf(H.x - H2.x, H.z - H2.z) < 1.5f && H2.roule < 0 ? dt / fmaxf(.1f, RG.duoRelever) : -dt * .5f), 0, 1);
        if (H.releve >= 1) { H.mort = H.releve = 0; H.invul = 2; P.pv = (int)fmaxf(1, S.pvMax * RG.duoVie / 100); etincelles(H.x, 1, H.z, HX("#8fd16a"), 24, 3); sfx_heal(); message(0x9cf08a, "Le joueur %d est debout !", QUI + 1); } }
}
/* tombés tous les deux, depuis assez longtemps pour remonter */
static int duoTombes(void) { return H.mort > 1.8f && (!A_DEUX || H2.mort > 1.8f); }
/* aux pieds de chacun, un rond de sa couleur ; il se remplit pendant qu'on le relève */
static void duoAnneau(void) { V3 c = QUI ? HX("#4aa3ff") : HX("#ff4a4a"); marque(H.x, H.z, .56f, .56f, 0, 1, c, .45f); if (H.mort > 0) { marque(H.x, H.z, 1.5f, 1.5f, 0, 1, c, .18f); if (H.releve > 0) marque(H.x, H.z, 1.5f * H.releve, 1.5f * H.releve, 0, 1, HX("#9cf08a"), .5f); } }
static float duoHaut(void) { return X_(16) + DJ_N * X_(TACTILE ? 3.4f : 4) + X_(16); }      /* sous la carte */
/* sous la carte : la vie du deuxième joueur, puis son arme (armesHud) et ce qu'il peut faire ici ; au-dessus de celui qui est à terre, un appel */
static void duoHud(void) {
    if (!A_DEUX) return; char b[60]; float w = X_(300), x = ECR_L - w - X_(18), y = duoHaut(), sx, sy;
    CHAQUE_HEROS if (H.mort > 0 && H2.mort <= 0 && VERS(H.x, 1.5f, H.z, &sx, &sy)) { const char *t = "Relevez-le !"; float l = largeurTexte(t, X_(20)) + X_(24); rectR(sx - l / 2, sy - X_(30), l, X_(30), X_(10), C4(0xc8283c, .9f)); texteC(t, sx, sy - X_(28), X_(20), C4(0xffffff, 1)); jauge(sx - X_(50), sy + X_(6), X_(100), X_(13), H.releve, 0x9cf08a); }
    incarner(1); jauge(x, y, w, X_(28), P.pv / S.pvMax, P.pv < S.pvMax * .3f ? 0xff8a4a : 0x3a78c2); if (H.boucl > 0) jauge(x, y + X_(20), w * fminf(1, H.boucl / 25), X_(10), 1, 0x9fe4ff); if (H.mort > 0) COPIE(b, "Joueur 2 · à terre"); else snprintf(b, sizeof b, "Joueur 2 · %d / %.0f", P.pv, S.pvMax); texteC(b, x + w / 2, y + X_(2), X_(19), C4(0xffffff, 1));
    const char *t = presTexte(); if (t && !MN.on && !Q.on && ARM.t <= 0 && H.mort <= 0) { float l = largeurTexte(t, X_(19)) + X_(52), by = y + X_(84), bx = ECR_L - X_(18) - l; rectR(bx, by, l, X_(36), X_(12), C4(0x1c1420, .8f)); disque(bx + X_(21), by + X_(18), X_(13), C4(0x3a78c2, 1)); texteC("A", bx + X_(21), by + X_(7), X_(17), C4(0xffffff, 1)); texte(t, bx + X_(42), by + X_(6), X_(19), C4(0xffffff, 1)); } incarner(0);
}
