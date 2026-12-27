/* combat.h — la descente : créer un étage, les monstres (un comportement par famille), les coups, le butin, les pièges */
#pragma once
#define MAX_BETE 130
enum { BE_CALME, BE_CHASSE, BE_ANNONCE, BE_FRAPPE, BE_REPOS };
typedef struct { SoupleA an; int t, var, et, salle, touche, geste, vole, voleObj, petit, pareOk; float x, z, y, ang, pv, pvm, atq, def, ech, vit, r, tps, cool, dx, dz, cx, cz, gel, lent, etour, saigne, brule, poison, brulD, fragil, flash, phase, soin, pas, kx, kz; int cible, qui; } Bete;      /* à deux : le joueur qu'il vise, le dernier qui l'a touché */
static Bete BET[MAX_BETE]; static int NBET;
typedef struct { float x, z, y, dx, dz, t, r, deg; int el, ami, perce, touche; V3 c; int qui; } Tir; static Tir TIR[120]; static int NTIR;
typedef struct { float x, z, r, t, deg, tic; int el, ami, genre; V3 c; int qui; } Zone; static Zone ZON[60]; static int NZON;      /* genre : 0 brûlure, 1 colle */
typedef struct { int obj, qte, ouvert; Equip e; float x, z, y, vy, t; } Sol; static Sol SOL[120]; static int NSOL;        /* obj −1 : une pièce d'équipement */
typedef struct { float x, z, r, t, t0, deg; int el, laisse; V3 c; } Eclat; static Eclat ECLATS[70]; static int NECL;      /* une marque au sol qui éclate à la fin de t ; laisse : 1 une flaque collante, 2 une brûlure */
static float PLX, PLZ, PLA;                              /* Plume, qui suit au donjon */
static int COFFRE[DJ_OBJETS]; static float CHRONO; static int EXPRESS, BUTIN_N, TUES, OR_GAGNE; static int bossVivant(void) { for (int i = 0; i < NBET; i++) if (MON[BET[i].t].boss) return i; return -1; }
static V3 elementC(int e) { static const char *C[CO_N] = {"#ffffff", "#ffffff", "#ffffff", "#ffffff", "#ff7a2a", "#9fe4ff", "#ffe95a", "#4fa8e8", "#a77be0", "#8fd16a"}; return HX(C[e]); }
static float distH(const Bete *b) { return hypotf(b->x - H.x, b->z - H.z); }

static int toucherHeros(float deg, int el, Bete *b);
/* à deux : le même coup touche aussi l'autre joueur s'il est à moins de r de ce point */
static int autreTouche(float x, float z, float r, float deg, int el, Bete *b) { if (!A_DEUX) return 0; incarner(!QUI); int n = hypotf(H.x - x, H.z - z) < r && toucherHeros(deg, el, b); incarner(!QUI); return n; }

static Bete *beteAjouter(int t, float x, float z, int var, int petit) {
    if (NBET >= MAX_BETE) return NULL; MonstreT *m = &MON[t]; Bete b; memset(&b, 0, sizeof b); b.t = t; b.var = var; b.petit = petit; b.x = x; b.z = z; b.ang = hasard() * 6; b.ech = m->taille * (petit ? .55f : 1) * (var == 2 ? 1.3f : 1) * (vent("tout-petit") && !m->boss ? .6f : 1);
    float pv = m->pv, atq = m->atq, def = m->def; if ((ETAGE < m->e0 || ETAGE > m->e1) && !m->boss) { float sp = 0, sa = 0, sd = 0; int n = 0; for (int i = 0; i < NMON; i++) if (!MON[i].boss && ETAGE >= MON[i].e0 && ETAGE <= MON[i].e1) { sp += MON[i].pv; sa += MON[i].atq; sd += MON[i].def; n++; } if (n) { pv = sp / n; atq = sa / n; def = sd / n; } }
    float ech = DESCENTE > 1 ? 1 + .04f * (DESCENTE - 1) : 1; pv *= RG.mPv + RG.mPvE * (ETAGE - 1); atq *= RG.mAtq + RG.mAtqE * (ETAGE - 1); b.pvm = pv * ech * (var == 1 ? 1.5f : var == 2 ? 1.8f : 1) * (petit ? .25f : 1) * (A_DEUX ? RG.duoPv : 1); b.pv = b.pvm; b.atq = atq * ech * (var == 2 ? 1.2f : 1) * (petit ? .6f : 1); b.def = def; b.vit = m->vit * (var == 3 ? 1.3f : 1) * (vent("tout-petit") ? 1.25f : 1);
    b.r = .42f * b.ech; b.cool = .5f + hasard(); b.salle = salleA(x, z); b.pareOk = 1; b.voleObj = -1; BET[NBET] = b; return &BET[NBET++];
}
static void solAjouter(int obj, int qte, const Equip *e, float x, float z) { if (NSOL >= 120) return; Sol s; memset(&s, 0, sizeof s); s.obj = obj; s.qte = qte; if (e) s.e = *e; float a = hasard() * 6.28f, nx = x, nz = z; bouger(&nx, &nz, cosf(a) * .9f, sinf(a) * .9f, .25f); s.x = nx; s.z = nz; s.y = .8f; s.vy = 3; SOL[NSOL++] = s; }
static void orGagner(int n) { n = (int)(n * (1 + (st("or") + st("or%")) / 100) * (vent("pluie-d-or") ? 2 : 1)); P.po += n; OR_GAGNE += n; }
static void butinLacher(const Butin *b, float x, float z) { if (b->po) { orGagner(b->po); nombre(x, 1.6f, z, 0xffd447, 22, "+%d or", b->po); } for (int i = 0; i < b->nobj; i++) { int q = b->qte[i]; if (!strcmp(OBJ[b->obj[i]].genre, "ingredient") && hasard() * 100 < st("double")) q *= 2; solAjouter(b->obj[i], q, NULL, x, z); } for (int i = 0; i < b->neq; i++) solAjouter(-1, 1, &b->eq[i], x, z); }
static unsigned RBUT = 1;
static void soigner(float v) { float a = P.pv; P.pv = (int)clampf(P.pv + v, 0, S.pvMax); if (P.pv - a >= 1) nombre(H.x, 1.7f, H.z, 0x7be06a, 22, "+%d", (int)(P.pv - a)); }
static void tousSoigner(float part) { CHAQUE_HEROS if (H.mort <= 0 && P.pv < S.pvMax) soigner(S.pvMax * part); }      /* une part de sa vie à chacun */
static void beteMeurt(int i, int coup) {
    Bete b = BET[i]; MonstreT *m = &MON[b.t]; etincelles(b.x, .6f, b.z, m->c1, 14, 3); etincelles(b.x, .6f, b.z, v3(1, 1, 1), 5, 2); sfx_vaincu(); TUES++;
    if (m->id[0] && !b.petit) {
        static const float MB[4] = {1, 3, 2, 1.5f}; float bi = st("viande") + st("viande%") + st("legumes%") + (vent("fringale") ? 25 : 0), br = st("rare") + st("chance-butin%");
        Butin bu = butinTirer(tableDe(m->butin), &RBUT, coup, ETAGE, MB[b.var & 3], bi, br, &P.pitie); butinLacher(&bu, b.x, b.z);
        if (b.voleObj >= 0) solAjouter(b.voleObj, b.vole * 2, NULL, b.x, b.z);
        if (!P.bete[b.t]) message(0x9cf08a, "Bestiaire : %s !", m->nom); P.bete[b.t]++; P.xp += (int)(m->xp * (b.var == 1 ? 3 : 1) * RG.mXp + .5f);
        while (P.xp >= xpPour(P.niveau)) { P.xp -= xpPour(P.niveau); P.niveau++; CHAQUE_HEROS { statsCalculer(); if (H.mort <= 0) P.pv = (int)S.pvMax; } message(0xffd447, "Niveau %d ! Toute la vie revient.", P.niveau); sfx_level(); etincelles(H.x, 1, H.z, HX("#ffd447"), 24, 4); }
        if (m->boss) { char o[60]; snprintf(o, sizeof o, "gardien:%s", m->id); int t = teinteGagner(o); snprintf(o, sizeof o, "biome:%s", m->biome); int t2 = teinteGagner(o); snprintf(o, sizeof o, "donjon:%d", ETAGE); teinteGagner(o); if (t || t2) message(0xff9ecb, "De nouvelles teintes pour l'équipement !"); message(0xffd447, "%s est vaincu !", m->nom); sfx_gardien(); CAMR.secoue = .4f; musique(""); }
        int omb = 1; for (int k = 0; k < NMON; k++) if (MON[k].element == CO_OMBRE && !P.bete[k]) omb = 0; if (omb) teinteGagner("bestiaire:fantomes");
    }
    if (m->boss && !b.petit) NECL = 0; BET[i] = BET[--NBET];
}
static void allieEtage(int premier); static void allieMaj(float dt); static void allieDessiner(void);      /* allies.h */
static void defiEtage(int premier); static float DEFI_T;      /* classement.h */
static int ETAGE_1;      /* l'étage où la descente a commencé */
static void etageEntrer(int e) {
    ETAGE = e; NBET = NTIR = NZON = NECL = NSOL = NPART = NNOM = 0; CHRONO = 0; EXPRESS = 0; memset(COFFRE, 0, sizeof COFFRE);
    DjReglages g = {RG.sMin, RG.sMax, RG.sp[0], vent("grand-marche") ? 100 : RG.sp[1], RG.sp[2], vent("marmite-magique") ? 100 : RG.sp[3], RG.sp[4], vent("fringale") ? 1.25f : 1, vent("pleine-lune") ? 4 : 1, vent("jour-du-dore") ? 10 : 1};
    DjChoix ch[MAX_MON]; int nc = 0, boss = -1; for (int i = 0; i < NMON; i++) { int ici = e >= MON[i].e0 && e <= MON[i].e1; if (MON[i].boss) { if (ici) boss = i; continue; } if (!ici && !(vent("nid-de-voleurs") && MON[i].cp == CP_VOLEUR)) continue; DjChoix c = {i, MON[i].cp == CP_ESSAIM ? 3 : 1, MON[i].cp == CP_SOIGNEUR || MON[i].cp == CP_INVOCATEUR ? .6f : MON[i].cp == CP_ESSAIM ? .5f : 1}; ch[nc++] = c; }
    donjonGenerer(&D, graineEtage(P.jour, P.id, DESCENTE, e), e, &g, ch, nc, boss); RBUT = djHacher(D.graine ^ P.id ^ (AUTOTEST ? 0 : (unsigned)SDL_GetTicks()));
    for (int i = 0; i < D.nm; i++) { Bete *b = beteAjouter(D.m[i].sorte, D.m[i].x * CASE + 1, D.m[i].y * CASE + 1, D.m[i].variante, 0); if (b && MON[b->t].boss) b->ang = 0; }
    CHAQUE_HEROS { H.x = D.dx * CASE + 1; H.z = D.dy * CASE + 1; if (QUI) bouger(&H.x, &H.z, .9f, 0, .35f); H.ang = 0; H.roule = H.coup = -1; H.flash = H.invul = H.lent = H.mort = 0; H.boucl = st("bouclier"); H.cloche = 1; } CAMR.x = PLX = H.x; CAMR.z = PLZ = H.z; etageMaillage(); if (e > P.record) P.record = e; if (DESCENTE == 1 && e > P.recordJour) P.recordJour = e; allieEtage(ETAGE_1 == e); defiEtage(ETAGE_1 == e);
    musique(boss >= 0 ? "gardien" : BIO[biomeDe(e)].id);
}
static void descendre(int etage) { DESCENTE = ++P.descentes; TUES = BUTIN_N = OR_GAGNE = 0; memset(P.sac, 0, sizeof P.sac); statsCalculer(); P.tisanes += (int)st("tisanes"); CHAQUE_HEROS { memset(&H, 0, sizeof H); if (QUI) { statsCalculer(); P.pv = (int)S.pvMax; } } ETAGE_1 = etage; etageEntrer(etage); }

/* ---- le héros prend un coup ---- */
static int toucherHeros(float deg, int el, Bete *b) {
    if (H.invul > 0 || H.mort > 0) { if (H.roule >= 0 && H.roule < .5f && st("lenteur") > 0) H.ralenti = 1.2f; return 0; }
    if (hasard() * 100 < st("esquive")) { nombre(H.x, 1.7f, H.z, 0xffffff, 20, "Esquive"); H.invul = .4f; return 0; }
    static const char *RE[CO_N] = {0, 0, 0, 0, "feu", "glace", "foudre", 0, "ombre", 0}; float k = RG.defMoitie / (RG.defMoitie + S.def) * (1 - fminf(st("garde"), 60) / 100); if (RE[el]) { char a[24], c[24]; snprintf(a, sizeof a, "res-%s", RE[el]); snprintf(c, sizeof c, "resist-%s%%", RE[el]); k *= 1 - fminf(st(a) + st(c), 80) / 100; }
    deg = fmaxf(1, deg * k * (.9f + hasard() * .2f)); if (H.boucl > 0) { float p = fminf(H.boucl, deg); H.boucl -= p; deg -= p; nombre(H.x, 1.9f, H.z, 0x9fe4ff, 18, "Bouclier"); }
    P.pv -= (int)ceilf(deg); if (deg >= 1) nombre(H.x, 1.7f, H.z, 0xff6a5a, 24, "-%d", (int)ceilf(deg)); H.flash = .2f; H.invul = .55f; CAMR.secoue = .22f; sfx_blesse(); etincelles(H.x, .8f, H.z, v3(1, .4f, .3f), 6, 2);
    if (b && st("epines") + st("epines%") > 0) { b->pv -= deg * (st("epines") + st("epines%")) / 100 + 1; b->flash = .1f; }
    if (st("cloche") > 0 && H.cloche > 0 && P.pv < S.pvMax * .3f) { H.cloche = 0; for (int i = 0; i < NBET; i++) if (distH(&BET[i]) < 5) BET[i].etour = 2; nombre(H.x, 2.2f, H.z, 0xffd447, 26, "Ding !"); sfx_cloche(); }
    if (P.pv <= 0) { if (st("renaissance") > 0) { P.pv = (int)(S.pvMax / 2); P.plat = -1; statsCalculer(); message(0xffb347, "Le poulet divin vous relève !"); etincelles(H.x, 1, H.z, HX("#ffb347"), 40, 5); H.invul = 2; } else { P.pv = 0; H.mort = .01f; H.releve = 0; H.coup = H.roule = -1; if (A_DEUX && H2.mort <= 0) message(0xffa0a0, "Le joueur %d est à terre : restez près de lui pour le relever !", QUI + 1); sfx_defaite(); } }
    return 1;
}
static void tirAjouter(float x, float z, float dx, float dz, float v, float deg, int el, int ami, V3 c, float r) { if (NTIR >= 120) return; Tir t = {x, z, .7f, dx * v, dz * v, 0, r, deg, el, ami, 0, -1, c, QUI}; TIR[NTIR++] = t; }
static void zoneAjouter(float x, float z, float r, float t, float deg, int el, int ami, int genre, V3 c) { if (NZON >= 60) { memmove(ZON, ZON + 1, sizeof ZON[0] * 59); NZON = 59; } Zone q = {x, z, r, t, deg, 0, el, ami, genre, c, QUI}; ZON[NZON++] = q; }

/* ---- un monstre prend un coup (renvoie 1 s'il en meurt) ---- */
static int toucherBete(int i, float mult, int coup, float recul, int direct) {
    Bete *b = &BET[i]; MonstreT *m = &MON[b->t]; b->qui = QUI; float dx = b->x - H.x, dz = b->z - H.z, l = hypotf(dx, dz); if (l < .01f) l = 1; dx /= l; dz /= l;
    float devant = -(sinf(b->ang) * dx + cosf(b->ang) * dz); int cache = m->cp == CP_EMBUSQUE && b->et == BE_CALME;
    if (direct && m->cp == CP_DUELLISTE && b->pareOk && devant > .2f && b->etour <= 0 && b->gel <= 0 && !st("perce-garde")) { b->pareOk = 0; b->cool = 0; b->et = BE_CHASSE; b->phase = 0; nombre(b->x, 1.9f, b->z, 0xffffff, 20, "Paré !"); sfx_pare(); return 0; }
    float def = b->def * (1 - fminf(b->fragil, 60) / 100); float deg = S.atq * mult * RG.defMoitie / (RG.defMoitie + def) * (.92f + hasard() * .16f); unsigned c = 0xffffff; float g = 22;
    if (coup == m->faible) { deg *= RG.faible; c = 0xffe06a; g = 27; } if (cache) deg *= 1.5f; if (direct && st("dos") > 0 && devant < -.3f) { deg *= 2; c = 0xffb347; } if (m->element == CO_OMBRE) deg *= 1 + st("anti-fantome") / 100; if (m->boss) deg *= 1 + st("degats-gardien%") / 100; if (direct && H.vit > .8f) deg *= 1 + st("elan") / 100;
    if (m->cp == CP_GARDIEN && devant > .3f && b->et != BE_REPOS && b->etour <= 0 && !st("perce-garde") && direct) { deg *= .3f; c = 0xaab4c4; g = 18; }
    int crit = hasard() * 100 < S.crit; if (crit) { deg *= RG.crit; c = 0xff9a3c; g = 32; }
    if (direct) { deg += (st("degats-feu") * (m->faible == CO_FEU ? 1.5f : 1) + st("degats-glace") * (m->faible == CO_GLACE ? 1.5f : 1) + st("degats-foudre") * (m->faible == CO_FOUDRE ? 1.5f : 1)) * mult; if (st("poison") > 0) { b->poison = 4; } if (st("saigne") > 0 && H.combo % 3 == 0) b->saigne = 3; if (st("brule") > 0 || st("degats-feu") > 0) b->brule = 2.5f; if (st("ralentit") > 0) b->lent = 2; if (st("fragilise") > 0) b->fragil += st("fragilise"); if (!m->boss && hasard() * 100 < st("etourdit")) b->etour = 1.2f; if (st("roulade-gel") > 0 && H.rouPrete) { b->gel = m->boss ? .5f : 1.6f; H.rouPrete = 0; } }
    if (coup == CO_GLACE && !m->boss) b->lent = 2.5f; if (coup == CO_FEU) b->brule = 2.5f; b->brulD = S.atq * .1f;
    b->pv -= deg; b->flash = .14f; nombre(b->x, 1.3f * b->ech + .5f, b->z, c, g, crit ? "%d !" : "%d", (int)ceilf(deg)); etincelles(b->x, .7f * b->ech, b->z, coup >= CO_FEU ? elementC(coup) : m->c2, crit ? 9 : 5, 2.4f); sfx_hit(crit);
    if (b->et == BE_CALME) { b->et = BE_CHASSE; for (int k = 0; k < NBET; k++) if (BET[k].salle && BET[k].salle == b->salle && BET[k].et == BE_CALME && MON[BET[k].t].cp != CP_EMBUSQUE) BET[k].et = BE_CHASSE; }
    if (!m->boss) { float f = recul * (1 + (st("recul") + st("recul%")) / 100) / (.6f + b->ech * .6f); if (direct && st("attire") > 0) f = -fabsf(f) * .8f; b->kx += dx * f; b->kz += dz * f; if (b->et == BE_ANNONCE && (crit || m->cp != CP_GARDIEN) && hasard() < .35f) { b->et = BE_REPOS; b->tps = .3f; } }
    if (S.vol > 0 && direct) { static float restes[2]; float *reste = &restes[QUI]; *reste += deg * S.vol / 100; if (*reste >= 1) { P.pv = (int)fminf(S.pvMax, P.pv + floorf(*reste)); *reste -= floorf(*reste); } } if (direct && st("soin-coup") > 0) soigner(1);
    if (!m->boss && st("acheve") > 0 && b->pv > 0 && b->pv < b->pvm * st("acheve") / 100) { b->pv = 0; nombre(b->x, 2, b->z, 0xff5a5a, 26, "Achevé !"); }
    if (b->pv <= 0) { beteMeurt(i, coup); return 1; } return 0;
}
static void frapper(void) {        /* le moment où le coup porte */
    int coup = S.coup; float por = (FAM[S.fam].portee + .25f) * (1 + st("portee") / 100), mult = FAM[S.fam].degats * 1.55f; int fini = H.combo % 3 == 0; if (fini) mult *= 1.4f; float sx = sinf(H.ang), sz = cosf(H.ang);
    if (st("alterne") > 0) { static const int A[3] = {CO_GLACE, CO_FEU, CO_FOUDRE}; coup = A[H.alterne++ % 3]; }
    if (S.fam == FM_LOUCHE) { V3 c = elementC(coup); int n = fini ? 3 : 1; float av = .5f; for (int i = 0; i < NBET; i++) av = fminf(av, distH(&BET[i]) < .8f ? 0 : .5f);      /* un monstre collé au héros prend aussi le tir */
        for (int k = 0; k < n; k++) { float a = H.ang + (k - (n - 1) / 2.f) * .22f; tirAjouter(H.x + sx * av, H.z + sz * av, sinf(a), cosf(a), 11, mult / (n > 1 ? 1.5f : 1), coup, 1, c, .24f); TIR[NTIR - 1].perce = st("perce") > 0; } sfx_louche(); return; }
    sfx_epee(S.fam == FM_HACHOIR || S.fam == FM_POELE || S.fam == FM_ROULEAU); float arc = st("tourne") > 0 ? -2 : S.fam == FM_BROCHE ? .75f - st("large") / 100 : S.fam == FM_ROULEAU ? -.1f : .2f; if (S.fam == FM_BROCHE && st("large") > 0) por += .4f; int touche = 0;
    for (int i = NBET - 1; i >= 0; i--) { Bete *b = &BET[i]; float dx = b->x - H.x, dz = b->z - H.z, l = hypotf(dx, dz); if (l - b->r > por || b->y > 1.2f) continue; if (l > .3f && (dx * sx + dz * sz) / l < arc) continue; float bx = b->x, bz = b->z; touche++; toucherBete(i, mult, coup, fini ? 6 : 3, 1);
        if (st("onde") > 0 && fini) { for (int k = NBET - 1; k >= 0; k--) if (hypotf(BET[k].x - bx, BET[k].z - bz) < 2.4f && hypotf(BET[k].x - bx, BET[k].z - bz) > .05f) toucherBete(k, mult * st("onde") / 100, coup, 2, 0); etincelles(bx, .2f, bz, HX("#d8c8a8"), 14, 4); if (i > NBET) i = NBET; } }
    if (touche) CAMR.secoue = fmaxf(CAMR.secoue, fini ? .12f : .05f);
    if (st("renvoi") > 0) for (int i = 0; i < NTIR; i++) if (!TIR[i].ami && hypotf(TIR[i].x - H.x, TIR[i].z - H.z) < por + .5f) { TIR[i].ami = 1; TIR[i].qui = QUI; TIR[i].dx *= -1.3f; TIR[i].dz *= -1.3f; TIR[i].deg = mult; }
    /* un mur fissuré, un tonneau */
    int cx = (int)floorf((H.x + sx * 1.3f) / CASE), cz = (int)floorf((H.z + sz * 1.3f) / CASE); if (cx >= 0 && cz >= 0 && cx < DJ_N && cz < DJ_N && D.c[cz][cx] == DC_FISSURE) { D.c[cz][cx] = DC_COULOIR; etincelles(cx * CASE + 1, 1, cz * CASE + 1, HX("#9a8a78"), 30, 4); CAMR.secoue = .3f; sfx_fracas(1); sfx_quete(); message(0xffd447, "Un passage secret !"); etageMaillage(); }
    for (int i = 0; i < D.no; i++) if (D.o[i].genre == DO_TONNEAU && !COFFRE[i]) { float x = D.o[i].x * CASE + 1, z = D.o[i].y * CASE + 1, dx = x - H.x, dz = z - H.z, l = hypotf(dx, dz); if (l < por + .4f && (l < .4f || (dx * sx + dz * sz) / l > arc)) { COFFRE[i] = 1; etincelles(x, .5f, z, HX("#8a5f3c"), 14, 3); sfx_casse(); if (hasard() < .5f) { orGagner(1 + rand() % (3 + ETAGE)); sfx_achat(); } else if (hasard() < .25f) { int o = objetDe("potion"); if (o >= 0) solAjouter(o, 1, NULL, x, z); } } }
}

/* ---- les monstres ---- */
static void beteTirs(Bete *b, int n, float ouv, float v) { MonstreT *m = &MON[b->t]; float a0 = atan2f(H.x - b->x, H.z - b->z); for (int k = 0; k < n; k++) { float a = n > 1 ? a0 - ouv / 2 + ouv * k / (n - (ouv < 6 ? 1 : 0)) : a0; tirAjouter(b->x, b->z, sinf(a), cosf(a), v, b->atq * .8f, m->element, 0, m->element >= CO_FEU ? elementC(m->element) : m->c2, .22f * fminf(1.4f, b->ech)); } sfx_lance(); }
static void beteFin(Bete *b, float repos, float cool) { b->et = BE_REPOS; b->tps = repos; b->cool = cool; b->y = 0; }
static void onde(Bete *b, float r) { etincelles(b->x, .2f, b->z, HX("#e8d8b8"), 18, 5); CAMR.secoue = fmaxf(CAMR.secoue, .15f); if (distH(b) < r) toucherHeros(b->atq, MON[b->t].element, b); autreTouche(b->x, b->z, r, b->atq, MON[b->t].element, b); sfx_fracas(.8f); }
enum { GE_COUP, GE_FONCE, GE_SAUT, GE_TIR, GE_ONDE, GE_BOUM, GE_INVOQUE, GE_COURONNE, GE_SIGNE };
static float gesteRayon(const Bete *b) { return (b->geste == GE_BOUM ? 2.3f : b->geste == GE_SAUT ? 1.35f : 1.9f) * fmaxf(.8f, b->ech); }
static void eclatAjouter(float x, float z, float r, float t, const Bete *b, float k, int laisse, V3 c) { if (NECL >= 70 || mur(caseA(x, z))) return; Eclat e = {x, z, r, t, t, b->atq * k, MON[b->t].element, laisse, c}; ECLATS[NECL++] = e; }
/* l'attaque que chaque gardien est seul à faire ; en rage (moitié de la vie), elle est plus large */
static void signature(const Bete *b) {
    int rage = b->pv < b->pvm * .5f; float a0 = atan2f(H.x - b->x, H.z - b->z);
    switch (biomeDe(ETAGE)) {
    case 0: for (int k = 0; k < (rage ? 6 : 4); k++) { float a = hasard() * 6.283f, l = k ? 1.7f + hasard() * 1.4f : 0; eclatAjouter(H.x + sinf(a) * l, H.z + cosf(a) * l, 1.15f, .8f + k * .14f, b, .9f, 1, HX("#f2cf5b")); } break;                      /* le Roi Croûte : une pluie de fromage, qui colle */
    case 1: for (int k = 0; k < (rage ? 3 : 2); k++) { float l = 2 + k * 1.7f; int n = 9 + k * 6; for (int q = 0; q < n; q++) eclatAjouter(b->x + sinf(q * 6.283f / n) * l, b->z + cosf(q * 6.283f / n) * l, .95f, .6f + k * .5f, b, .9f, 0, HX("#b7e08a")); } break;      /* la Mère Truffe : des ronds de spores qui s'élargissent ; on roule dans le rond déjà passé */
    case 2: for (int k = rage ? -1 : 0; k <= (rage ? 1 : 0); k++) for (int q = 0; q < 8; q++) { float a = a0 + k * .55f, l = 1.6f + q * 1.3f; eclatAjouter(b->x + sinf(a) * l, b->z + cosf(a) * l, .85f, .55f + q * .09f, b, 1, 0, HX("#b478d0")); } break;                /* le Kraken Marmite : les tentacules sortent du sol, en ligne */
    case 3: for (int q = 1; q <= 5; q++) for (int k = 0; k <= q; k++) { float a = a0 + (k / (float)q - .5f) * (rage ? 1.6f : 1), l = .9f + q * 1.35f; eclatAjouter(b->x + sinf(a) * l, b->z + cosf(a) * l, .85f, .55f + q * .1f, b, .9f, 2, HX("#ff7a2a")); } break;     /* le Dragon Fourneau : un souffle en éventail, le sol brûle */
    case 5: { int n = rage ? 4 : 3; for (int k = 0; k < n; k++) for (int q = 0; q < 7; q++) { float a = a0 + k * 6.283f / n + q * .34f, l = 1.5f + q * 1.1f; eclatAjouter(b->x + sinf(a) * l, b->z + cosf(a) * l, .85f, .55f + q * .13f, b, .9f, q & 1, HX("#f0b84a")); } } break;      /* le Sphinx Loukoum : des bras de sable qui tournent ; ils laissent du sable où l'on s'enlise */
    default: { int n = 12, tr = rand() % n; for (int q = 0; q < n; q++) { if ((q - tr + n) % n < (rage ? 2 : 3)) continue; eclatAjouter(H.x + sinf(q * 6.283f / n) * 2.4f, H.z + cosf(q * 6.283f / n) * 2.4f, .75f, .85f, b, .8f, 0, HX("#bfe9ff")); } eclatAjouter(H.x, H.z, 1.65f, 1.35f, b, 1.1f, 0, HX("#ff9ecb")); } }      /* la Reine Sorbet : une couronne de glace autour du héros, puis le milieu */
}
static void eclatsMaj(float dt) {
    for (int i = 0; i < NECL;) { Eclat *e = &ECLATS[i]; if ((e->t -= dt) > 0) { i++; continue; } Eclat q = *e; ECLATS[i] = ECLATS[--NECL]; etincelles(q.x, .2f, q.z, q.c, 7, 3.5f); CAMR.secoue = fmaxf(CAMR.secoue, .07f); CHAQUE_HEROS if (hypotf(H.x - q.x, H.z - q.z) < q.r + .15f && toucherHeros(q.deg, q.el, NULL) && q.el == CO_GLACE) H.lent = 1.5f; if (q.laisse) zoneAjouter(q.x, q.z, q.r * .9f, q.laisse == 1 ? 4 : 2, q.laisse == 1 ? 0 : q.deg * .3f, q.el, 0, q.laisse == 1, q.c); }
}
static void beteMaj(int i, float dt) {
    Bete *b = &BET[i]; MonstreT *m = &MON[b->t]; float dx = H.x - b->x, dz = H.z - b->z, d = hypotf(dx, dz); if (b->pv <= 0) { beteMeurt(i, S.coup); return; }      /* tué par les épines */
    if (d < .01f) d = .01f; dx /= d; dz /= d; b->phase += dt;
    if (b->flash > 0) b->flash -= dt; if (b->kx || b->kz) { bouger(&b->x, &b->z, b->kx * dt, b->kz * dt, b->r); b->kx *= expf(-9 * dt); b->kz *= expf(-9 * dt); }
    int moi = QUI; if (A_DEUX) incarner(b->qui);      /* ce qui ronge un monstre a la force de celui qui l'a touché */
    float dot = (b->saigne > 0 ? S.atq * .12f : 0) + (b->brule > 0 ? b->brulD : 0) + (b->poison > 0 ? st("poison") : 0); if (b->saigne > 0) b->saigne -= dt; if (b->brule > 0) { b->brule -= dt; if (hasard() < dt * 8) etincelles(b->x, .8f * b->ech, b->z, HX("#ff7a2a"), 1, 1); } if (b->poison > 0) b->poison -= dt; if (dot > 0) { b->pv -= dot * dt; if (b->pv <= 0) { beteMeurt(i, b->brule > 0 ? CO_FEU : S.coup); incarner(moi); return; } }
    incarner(moi);
    if (b->gel > 0) { b->gel -= dt; return; } if (b->etour > 0) { b->etour -= dt; b->y = 0; if (b->et > BE_CHASSE) b->et = BE_CHASSE; return; } if (b->lent > 0) b->lent -= dt; if (b->fragil > 0) b->fragil -= dt * 3;
    float vit = b->vit * (b->lent > 0 ? .5f : 1) * dt; if (b->cool > 0) b->cool -= dt;
    if (b->et == BE_CALME) { float vue = m->cp == CP_EMBUSQUE ? 2.6f : vent("silence") ? 2.5f : 7.5f; int meme = !b->salle || salleA(H.x, H.z) == b->salle; if (((d < vue && (meme || d < 4)) || (m->boss && b->salle && meme)) && H.mort <= 0) { b->et = BE_CHASSE; if (m->cp == CP_EMBUSQUE) { b->cool = 0; nombre(b->x, 1.8f, b->z, 0xff5a5a, 28, "!"); sfx_alerte(); } }
        else if (m->cp != CP_EMBUSQUE && !m->boss && !vent("silence")) { b->pas -= dt; if (b->pas < 0) { b->pas = 1 + hasard() * 3; float a = hasard() * 6.28f; b->dx = sinf(a); b->dz = cosf(a); if (hasard() < .5f) b->dx = b->dz = 0; } if (b->dx || b->dz) { if (bouger(&b->x, &b->z, b->dx * vit * .35f, b->dz * vit * .35f, b->r)) b->pas = 0; b->ang = angleVers(b->ang, atan2f(b->dx, b->dz), dt * 6); } } return; }
    if (d > 16 && !m->boss) { b->et = BE_CALME; return; }
    if (b->et == BE_REPOS) { b->tps -= dt; if (b->tps <= 0) b->et = BE_CHASSE; return; }
    if (b->et == BE_CHASSE) {
        b->ang = angleVers(b->ang, atan2f(dx, dz), 1 - expf(-dt * 8)); if (m->cp == CP_DUELLISTE && b->phase > 5) b->pareOk = 1; float px = dx, pz = dz, k = 1; int g = -1; float an = .55f, por = b->r + 1.15f;
        switch (m->cp) {
        case CP_FONCEUR: if (d < 6 && d > 2 && b->cool <= 0) g = GE_FONCE, an = .65f; else if (d < por) g = GE_COUP; break;
        case CP_SAUTEUR: if (d < 5.5f && b->cool <= 0) g = GE_SAUT, an = .5f; break;
        case CP_TIREUR: if (d < 7.5f && b->cool <= 0) g = GE_TIR, an = .5f; if (d < 4) k = -1; else if (d < 6) { px = dz; pz = -dx; k = .5f; } break;
        case CP_EMBUSQUE: case CP_ESSAIM: if (d < por) g = GE_COUP, an = m->cp == CP_ESSAIM ? .35f : .4f; else if (m->cp == CP_ESSAIM) { float s = sinf(b->phase * 1.7f + i) * .9f; px = dx + dz * s; pz = dz - dx * s; } break;
        case CP_GARDIEN: if (d < 2.2f * b->ech && b->cool <= 0) g = GE_ONDE, an = .8f; break;
        case CP_VOLEUR: if (b->voleObj >= 0) { k = -1; if (d > 13) { BET[i] = BET[--NBET]; message(0xffa0a0, "Le voleur s'est enfui avec votre butin !"); return; } } else if (d < por) { int l[MAX_OBJ], n = 0; for (int o = 0; o < NOBJ; o++) if (P.sac[o]) l[n++] = o; if (toucherHeros(b->atq * .6f, m->element, b) && n) { int o = l[rand() % n]; b->voleObj = o; b->vole = 1; P.sac[o]--; message(0xffa0a0, "%s vole : %s ! Rattrapez-le, il rend le double.", m->nom, OBJ[o].nom); } b->cool = 1; } break;
        case CP_SOIGNEUR: k = d < 5 ? -1 : .3f; b->soin -= dt; if (b->soin <= 0) { b->soin = 2.5f; for (int o = 0; o < NBET; o++) if (o != i && BET[o].pv < BET[o].pvm * .95f && hypotf(BET[o].x - b->x, BET[o].z - b->z) < 7) { BET[o].pv = fminf(BET[o].pvm, BET[o].pv + BET[o].pvm * .2f); nombre(BET[o].x, 1.6f, BET[o].z, 0x7be06a, 20, "+"); etincelles(BET[o].x, 1, BET[o].z, HX("#8fd16a"), 6, 1.5f); break; } } if (d < 6 && b->cool <= 0) g = GE_TIR; break;
        case CP_POSEUR: b->pas -= dt; if (b->pas < 0) { b->pas = .7f; int colle = m->element == CO_NEUTRE; zoneAjouter(b->x, b->z, .75f * fmaxf(.8f, b->ech), 5, colle ? 0 : b->atq * .35f, m->element, 0, colle, colle ? HX("#f2cf5b") : elementC(m->element)); } if (d < por && b->cool <= 0) g = GE_COUP; break;
        case CP_KAMIKAZE: k = 1.2f; if (d < 1.7f) g = GE_BOUM, an = .75f; break;
        case CP_DUELLISTE: if (d < 5 && b->cool <= 0) g = GE_FONCE, an = .4f; else if (d < 3) { px = dz; pz = -dx; k = .6f; } break;
        case CP_INVOCATEUR: if (d < 5) k = -.6f; if (b->cool <= 0) { int n = 0; for (int o = 0; o < NBET; o++) n += BET[o].petit && BET[o].t == b->t; g = n < 3 ? GE_INVOQUE : GE_TIR; an = .7f; if (b->petit) g = d < por ? GE_COUP : -1; } if (b->petit) k = 1; break;
        case CP_BOSS: { if (b->cool <= 0) { int rage = b->pv < b->pvm * .5f; static const int CY5[6][6] = {{GE_SAUT, GE_SIGNE, GE_INVOQUE, GE_ONDE, GE_FONCE, GE_SAUT}, {GE_FONCE, GE_SIGNE, GE_ONDE, GE_FONCE, GE_COURONNE, GE_INVOQUE}, {GE_TIR, GE_SIGNE, GE_ONDE, GE_TIR, GE_INVOQUE, GE_COURONNE}, {GE_TIR, GE_SIGNE, GE_COURONNE, GE_ONDE, GE_SAUT, GE_FONCE}, {GE_TIR, GE_SIGNE, GE_COURONNE, GE_INVOQUE, GE_FONCE, GE_SAUT}, {GE_FONCE, GE_SIGNE, GE_SAUT, GE_COURONNE, GE_INVOQUE, GE_ONDE}}; g = CY5[biomeDe(ETAGE)][b->pareOk++ % 6]; if ((g == GE_ONDE && d > 4.5f) || (g == GE_SIGNE && b->petit)) g = GE_FONCE; if (g == GE_INVOQUE) { int n = 0; for (int o = 0; o < NBET; o++) n += BET[o].petit; if (n > 3) g = GE_COURONNE; }      /* six renforts au plus à la fois */ an = rage ? .6f : .85f; } else if (d < 2) k = 0; break; }
        }
        if (g < 0 && d < por * .75f && k > 0) k = 0; if (g < 0 && b->cool <= 0 && d < por && m->cp != CP_KAMIKAZE && m->cp != CP_VOLEUR && !m->boss) g = GE_COUP;
        if (g >= 0 && b->cool <= 0) { b->et = BE_ANNONCE; b->geste = g; b->tps = an; b->dx = dx; b->dz = dz; b->cx = H.x; b->cz = H.z; b->touche = 0; if (g == GE_ONDE || g == GE_BOUM || g == GE_COUP) b->cx = b->x, b->cz = b->z; return; }
        if (k) { bouger(&b->x, &b->z, px * vit * k, pz * vit * k, b->r); for (int o = 0; o < NBET; o++) if (o != i) { float ex = b->x - BET[o].x, ez = b->z - BET[o].z, l = hypotf(ex, ez), mi = b->r + BET[o].r; if (l < mi && l > .01f) bouger(&b->x, &b->z, ex / l * (mi - l) * .3f, ez / l * (mi - l) * .3f, b->r); } } return; }
    if (b->et == BE_ANNONCE) { b->tps -= dt; if (b->geste == GE_BOUM) { b->cx = b->x; b->cz = b->z; } if (b->tps > 0) return; b->et = BE_FRAPPE; b->tps = b->geste == GE_FONCE ? .5f : b->geste == GE_SAUT ? .5f : .12f; float rage = m->boss ? (b->pv < b->pvm * .5f ? .9f : 1.5f) : 1.6f + hasard();
        if (b->geste == GE_COUP) { if (d < b->r + 1.35f && dx * b->dx + dz * b->dz > .3f) toucherHeros(b->atq, m->element, b); beteFin(b, .35f, .9f); }
        if (b->geste == GE_TIR) { if (m->boss) beteTirs(b, 5, 1, 7); else beteTirs(b, m->pv > 80 ? 3 : 1, .5f, 6.5f); beteFin(b, .4f, rage + .4f); } if (b->geste == GE_COURONNE) { beteTirs(b, 14, 6.283f, 5.5f); beteFin(b, .5f, rage); }
        if (b->geste == GE_SIGNE) { signature(b); sfx_signature(); beteFin(b, .9f, rage + .8f); }
        if (b->geste == GE_ONDE) { onde(b, gesteRayon(b) + .4f); beteFin(b, 1.1f, rage); }
        if (b->geste == GE_INVOQUE) { int t = m->boss ? D.m[0].sorte : b->t; for (int k = 0; k < (m->boss ? 3 : 1); k++) { float x = b->x, z = b->z; float a = hasard() * 6.28f; bouger(&x, &z, sinf(a) * 1.6f, cosf(a) * 1.6f, .4f); int bi = b - BET; Bete *n = beteAjouter(t, x, z, 0, 1); b = &BET[bi]; if (n) { n->et = BE_CHASSE; if (MON[n->t].boss) { n->pvm = n->pv = b->pvm * .03f; n->ech = .8f; n->r = .35f; } etincelles(x, .5f, z, v3(1, 1, 1), 8, 2); } } beteFin(b, .5f, rage + (m->boss ? 1 : 3)); }
        if (b->geste == GE_BOUM) { etincelles(b->x, .6f, b->z, HX("#ff7a2a"), 40, 6); float x = b->x, z = b->z, a = b->atq; if (d < 2.4f) toucherHeros(a, CO_FEU, NULL); autreTouche(x, z, 2.4f, a, CO_FEU, NULL); CAMR.secoue = .35f; sfx_fracas(1); beteMeurt(i, CO_NEUTRE); for (int o = NBET - 1; o >= 0; o--) if (hypotf(BET[o].x - x, BET[o].z - z) < 2.4f) { BET[o].pv -= a * 2; BET[o].flash = .2f; if (BET[o].pv <= 0) beteMeurt(o, CO_FEU); } return; }
        return; }
    /* BE_FRAPPE : la charge et le saut */
    b->tps -= dt; if (b->geste == GE_FONCE) { float v = (m->boss ? 13 : 10) * dt; int bl = bouger(&b->x, &b->z, b->dx * v, b->dz * v, b->r); b->ang = atan2f(b->dx, b->dz); if (!b->touche && distH(b) < b->r + .55f) b->touche = toucherHeros(b->atq * 1.15f, m->element, b); autreTouche(b->x, b->z, b->r + .55f, b->atq * 1.15f, m->element, b); if (bl) { etincelles(b->x, .5f, b->z, HX("#d8c8a8"), 8, 3); CAMR.secoue = fmaxf(CAMR.secoue, .12f); beteFin(b, m->boss ? 1.4f : 1.2f, 1.5f); b->etour = m->boss ? 1 : .8f; } else if (b->tps <= 0) beteFin(b, .6f, m->boss ? .9f : 1.6f + hasard()); }
    else if (b->geste == GE_SAUT) { float u = 1 - b->tps / .5f; bouger(&b->x, &b->z, (b->cx - b->x) * dt * 6, (b->cz - b->z) * dt * 6, b->r); b->y = sinf(clampf(u, 0, 1) * PI) * 1.8f; if (b->tps <= 0) { b->y = 0; if (distH(b) < gesteRayon(b) + .2f) toucherHeros(b->atq, m->element, b); autreTouche(b->x, b->z, gesteRayon(b) + .2f, b->atq, m->element, b); etincelles(b->x, .2f, b->z, m->c1, 10, 3); CAMR.secoue = fmaxf(CAMR.secoue, m->boss ? .25f : .06f); sfx_fracas(m->boss ? 1 : .35f); beteFin(b, m->boss ? .7f : .5f, m->boss ? .8f : 1 + hasard()); } }
    else beteFin(b, .3f, 1);
}
/* ---- une image de la descente ---- */
static int ramasser(Sol *s) {
    if (s->obj < 0) { int i = invAjouter(s->e); if (i < 0) return 0; Rarete *r = &RAR[s->e.rarete]; message(hexDe(r->c), "%s (%s)", PIE[s->e.piece].nom, r->nom); if (s->e.rarete >= RA_RARE) sfx_succes(); else sfx_item(); BUTIN_N++; return 1; }
    Objet *o = &OBJ[s->obj]; if (!strcmp(o->id, "potion")) { P.tisanes += s->qte; message(0x7be06a, "Tisane de soin x%d", s->qte); sfx_item(); return 1; }
    if (!strcmp(o->genre, "special")) {       /* une page de recette, une fiole de teinture : elles servent tout de suite */
        int l[MAX_REC], n = 0; if (strstr(o->id, "teinture")) { for (int i = 0; i < NTEI; i++) if (!P.teinte[i] && strncmp(TEI[i].obt, "gardien", 7) && strncmp(TEI[i].obt, "donjon", 6)) l[n++] = i; if (n) { int t = l[rand() % n]; P.teinte[t] = 1; message(0xff9ecb, "Nouvelle teinte : %s !", TEI[t].nom); sfx_succes(); return 1; } }
        else if (strstr(o->id, "recette")) { for (int i = 0; i < NREC; i++) if (!P.recette[i] && !REC[i].secrete && !*REC[i].fete) l[n++] = i; if (n) { int r = l[rand() % n]; P.recette[r] = P.carte[r] = 1; message(0xffd447, "Recette retrouvée : %s !", REC[r].nom); sfx_succes(); return 1; } }
        orGagner(o->prix); message(0xffd447, "%s : vendu %d or", o->nom, o->prix); sfx_achat(); return 1; }
    if (!P.sac[s->obj] && sacCases() >= S.sac) return 0; P.sac[s->obj] += s->qte; BUTIN_N++; message(o->rarete >= RA_RARE ? 0x4aa3ff : 0xffffff, "%s x%d", o->nom, s->qte); if (o->rarete >= RA_RARE) sfx_quete(); else sfx_item(); return 1;
}
static void attaquer(void) {
    if (H.coup >= 0 || H.roule >= 0 || H.mort > 0) return; float bd = 4.2f, a = H.ang; int c = -1; if (S.fam == FM_LOUCHE) bd = 8.5f; if (S.fam == FM_BROCHE) bd = 5;
    for (int i = 0; i < NBET; i++) { Bete *b = &BET[i]; if (MON[b->t].cp == CP_EMBUSQUE && b->et == BE_CALME) continue; float d = distH(b) - b->r, an = atan2f(b->x - H.x, b->z - H.z); if (hypotf(IN.mx, IN.my) > .3f && cosf(an - H.ang) < .2f) d += 3; if (d < bd) { bd = d; a = an; c = i; } }
    if (c >= 0) H.ang = a; if (H.comboT <= 0) H.combo = 0; H.combo++; H.coup = 0; H.coupT = 1 / (FAM[S.fam].cadence * S.vite); H.porte = 0; H.comboT = H.coupT + .5f;
}
static void rouler(void) { if (H.roule >= 0 || H.rcool > 0 || H.mort > 0) return; float x = IN.mx, z = IN.my; if (hypotf(x, z) < .2f) { x = sinf(H.ang); z = cosf(H.ang); } float l = hypotf(x, z); H.rdx = x / l; H.rdz = z / l; H.roule = 0; H.coup = -1; H.invul = fmaxf(H.invul, RG.invul + .05f); H.rouPrete = 1; H.ang = atan2f(x, z); sfx_run(); }
static void boireTisane(void) { if (P.tisanes <= 0 || P.pv >= S.pvMax || H.mort > 0) return; P.tisanes--; H.boit = .9f; soigner(S.pvMax * .4f * (vent("pluie-d-or") ? .5f : 1)); sfx_heal(); etincelles(H.x, 1, H.z, HX("#8fd16a"), 14, 2); }
/* à deux : un monstre vise le plus proche encore debout, et ne change pas d'avis pour un pas ni pendant une attaque */
static int beteViser(Bete *b) {
    struct Heros *a = herosDe(b->cible), *o = herosDe(!b->cible); if (a->mort > 0 && o->mort <= 0) return b->cible = !b->cible; if (o->mort > 0 || b->et == BE_ANNONCE || b->et == BE_FRAPPE) return b->cible;
    if (hypotf(o->x - b->x, o->z - b->z) + (b->et == BE_CALME ? 0 : 1.5f) < hypotf(a->x - b->x, a->z - b->z)) b->cible = !b->cible; return b->cible;
}
static int deboutPresDe(float x, float z) { struct Heros *a = herosDe(0), *b = herosDe(1); if (a->mort > 0) return 1; if (b->mort > 0) return 0; return hypotf(b->x - x, b->z - z) < hypotf(a->x - x, a->z - z); }
/* ce que fait le héros d'un joueur pendant une image : bouger, rouler, frapper, marcher dans un piège */
static void herosMaj(float dt, int attaque) {
    if (H.flash > 0) H.flash -= dt; if (H.boit > 0) H.boit -= dt; if (H.invul > 0) H.invul -= dt; if (H.rcool > 0) H.rcool -= dt; if (H.lent > 0) H.lent -= dt; if (H.comboT > 0) H.comboT -= dt;
    int bi = biomeDe(ETAGE), sol = caseA(H.x, H.z); float v = S.marche * (H.lent > 0 && !st("anti-lent") ? .5f : 1) * (H.coup >= 0 ? .45f : 1); int eau = sol == DC_DANGER && bi == 2; if (eau && !st("marche-eau")) v *= .55f;
    if (H.mort <= 0) {
        if (H.roule >= 0) { H.roule += dt / .36f; bouger(&H.x, &H.z, H.rdx * 10 * S.roulade * dt, H.rdz * 10 * S.roulade * dt, .35f); if (st("traine") > 0 && hasard() < dt * 25) zoneAjouter(H.x, H.z, .7f, 2, S.atq * .5f, CO_FEU, 1, 0, HX("#ff7a2a")); if (H.roule >= 1) { H.roule = -1; H.rcool = .25f; } }
        else { float mx = IN.mx, mz = IN.my, l = hypotf(mx, mz); int gl = (vent("sol-savonneux") || (bi == 4 && sol == DC_DANGER)) && !st("antiglisse"); float k = gl ? 1 - expf(-dt * 2.2f) : 1; H.glx += (mx * v - H.glx) * k; H.glz += (mz * v - H.glz) * k; { float ax = H.x, az = H.z; bouger(&H.x, &H.z, H.glx * dt, H.glz * dt, .35f); if (H.x == ax) H.glx *= .5f; if (H.z == az) H.glz *= .5f; } H.vit = l; H.marche += l * dt * 11; sfx_marche(H.marche, eau ? B_PAS_EAU : bi == 1 || bi == 4 || (bi == 5 && sol == DC_DANGER) ? B_PAS_DOUX : B_PAS_PIERRE); if (l > .15f && H.coup < 0) H.ang = angleVers(H.ang, atan2f(mx, mz), 1 - expf(-dt * 16)); }
        if (attaque) attaquer(); if (H.coup >= 0) { H.coup += dt / H.coupT; if (H.coup > .35f && !H.porte) { H.porte = 1; frapper(); } if (H.coup >= 1) H.coup = -1; }
        int pres = 0; for (int i = 0; i < NBET; i++) pres |= BET[i].et != BE_CALME && distH(&BET[i]) < 9; if (!pres && (st("regen") > 0)) { H.regen += dt * S.pvMax * .012f * st("regen"); if (H.regen >= 1) { P.pv = (int)fminf(S.pvMax, P.pv + 1); H.regen = 0; } }
        if (sol == DC_DANGER && H.roule < 0) { float f = 1 - st("pieges") / 100, a = 6 + ETAGE * 1.8f; float cy = fmodf(TEMPS, 3); if (bi == 0) H.lent = .3f; if (bi == 1) { H.lent = .3f; if (H.invul <= 0) toucherHeros(a * .5f * f, CO_NATURE, NULL); } if (bi == 2 && cy < .7f && !st("marche-eau")) toucherHeros(a * f, CO_FOUDRE, NULL); if (bi == 3) toucherHeros(a * f, CO_FEU, NULL); if (bi == 5) { H.lent = .3f; if (H.invul <= 0) toucherHeros(a * .5f * f, CO_NATURE, NULL); } }
    } else H.mort += dt;
}
static void duoHerosMaj(float dt, int attaque);      /* duo.h */
static void descenteMaj(float dt, int attaque) {
    CHAQUE_HEROS if (H.ralenti > 0) { H.ralenti -= dt; }
    float dtm = dt * (H.ralenti > 0 || (A_DEUX && H2.ralenti > 0) ? .35f : 1); CHRONO += dt; if (A_DEUX) duoHerosMaj(dt, attaque); else herosMaj(dt, attaque);
    for (int i = NBET - 1; i >= 0; i--) if (i < NBET) { if (A_DEUX) incarner(beteViser(&BET[i])); beteMaj(i, dtm); } incarner(0);
    for (int i = 0; i < NTIR;) { Tir *t = &TIR[i]; t->t += dtm; if (vent("courants-d-air")) { t->dx += sinf(TEMPS * 1.3f) * 4 * dtm; } t->x += t->dx * dtm; t->z += t->dz * dtm; int fin = t->t > 2.5f || mur(caseA(t->x, t->z));
        if (!fin && t->ami) { incarner(t->qui); for (int k = NBET - 1; k >= 0; k--) if (hypotf(BET[k].x - t->x, BET[k].z - t->z) < BET[k].r + t->r + .1f && t->touche != k) { float bx = BET[k].x, bz = BET[k].z; int el = t->el, pe = t->perce; float de = t->deg; toucherBete(k, de, el, 2, 1); t->touche = k; if (st("chaine") > 0) { int n = (int)st("chaine"); for (int o = NBET - 1; o >= 0 && n; o--) if (hypotf(BET[o].x - bx, BET[o].z - bz) < 4 && hypotf(BET[o].x - bx, BET[o].z - bz) > .05f) { etincelles(BET[o].x, 1, BET[o].z, elementC(CO_FOUDRE), 8, 3); toucherBete(o, de * .5f, CO_FOUDRE, 1, 0); n--; } } if (!pe) fin = 1; break; } incarner(0); }
        else if (!fin) CHAQUE_HEROS if (!fin && hypotf(t->x - H.x, t->z - H.z) < t->r + .35f) { if (toucherHeros(t->deg, t->el, NULL)) { fin = 1; if (t->el == CO_GLACE) H.lent = 1.5f; } }
        if (fin) { etincelles(t->x, t->y, t->z, t->c, 4, 1.5f); TIR[i] = TIR[--NTIR]; } else i++; }
    for (int i = 0; i < NZON;) { Zone *z = &ZON[i]; z->t -= dtm; z->tic -= dtm; if (z->tic <= 0) { z->tic = .4f; if (z->ami) { incarner(z->qui); for (int k = NBET - 1; k >= 0; k--) if (hypotf(BET[k].x - z->x, BET[k].z - z->z) < z->r + BET[k].r) { BET[k].pv -= z->deg; BET[k].brule = 1; BET[k].brulD = S.atq * .1f; if (BET[k].pv <= 0) beteMeurt(k, CO_FEU); } incarner(0); } else CHAQUE_HEROS if (hypotf(H.x - z->x, H.z - z->z) < z->r && H.roule < 0) { if (z->genre) H.lent = .6f; else toucherHeros(z->deg, z->el, NULL); } } if (z->t <= 0) ZON[i] = ZON[--NZON]; else i++; }
    for (int i = 0; i < NSOL;) { Sol *s = &SOL[i]; s->t += dt; s->vy -= 12 * dt; s->y += s->vy * dt; if (s->y < .25f) { s->y = .25f; s->vy = 0; } if (A_DEUX) incarner(deboutPresDe(s->x, s->z)); float d = hypotf(s->x - H.x, s->z - H.z), po = st("aimant") > 0 ? 9 : 1.7f; if (s->t > .5f && d < po && H.mort <= 0) { float k = fminf(1, dt * 9); s->x += (H.x - s->x) * k; s->z += (H.z - s->z) * k; } if (s->t > .5f && d < .7f && H.mort <= 0) { if (ramasser(s)) { SOL[i] = SOL[--NSOL]; continue; } static float dit; if (TEMPS - dit > 3) { dit = TEMPS; message(0xffa0a0, "Le sac est plein ! (%d sortes)", S.sac); } } i++; }
    incarner(0); DEFI_T += dtm; if (H.mort > 0) incarner(1); allieMaj(dtm); incarner(0); eclatsMaj(dtm); if (employe("plume")) { float dx = H.x - PLX, dz = H.z - PLZ, l = hypotf(dx, dz); if (l > 12) { PLX = H.x; PLZ = H.z; } else if (l > 1.3f) { float k = (l - 1.3f) / l * (1 - expf(-dt * 5)); PLX += dx * k; PLZ += dz * k; PLA = angleVers(PLA, atan2f(dx, dz), 1 - expf(-dt * 8)); } }
    particulesMaj(dt); cameraSuivre(dt);
}
static Mesh M_COFFRE[4], M_OUVERT, M_TONNEAU, M_MARMITE, M_MARCHAND, M_FISSURE, M_SAC;
static void objetsMaillages(void) {
    static const char *CC[4][2] = {{"#a8743f", "#6a6570"}, {"#d8844a", "#8a4a26"}, {"#ffd24a", "#a0642a"}, {"#8d6cc0", "#ffcf33"}}; Constr k = {0}, *c = &k;
    for (int i = 0; i < 5; i++) { V3 a = HX(CC[i % 4][0]), b = HX(CC[i % 4][1]), n = HX("#2a2028"), or = HX("#ffe08a"); int tb = i == 0 || i == 4 ? TX_PLANCHES : i == 3 ? TX_CUIR : TX_MARTELE;
        TX(tb, 1.3f); BT(0, .27f, 0, .48f, .23f, .33f, a); TX(TX_METAL, 1.5f); for (int s = -1; s <= 1; s += 2) { BT(.36f * s, .27f, 0, .05f, .24f, .345f, b); BT(.44f * s, .04f, .28f, .07f, .04f, .07f, b); BT(.44f * s, .04f, -.28f, .07f, .04f, .07f, b); BOULE(.36f * s, .4f, .35f, .02f, .02f, .014f, or, 8, 5); BOULE(.36f * s, .16f, .35f, .02f, .02f, .014f, or, 8, 5); } BT(0, .075f, 0, .49f, .025f, .34f, b); BT(0, .485f, 0, .49f, .022f, .34f, b);
        if (i < 4) { TX(tb, 1.3f); cTronc(c, transfo(v3(0, .5f, 0), v3(0, 0, 90), v3(.33f, .96f, .33f)), 1, 1, a, 0, 20); TX(TX_METAL, 1.5f); for (int s = -1; s <= 1; s += 2) cTronc(c, transfo(v3(.36f * s, .5f, 0), v3(0, 0, 90), v3(.346f, .1f, .346f)), 1, 1, b, 0, 20); UNI; BT(0, .48f, .35f, .075f, .09f, .025f, or); BOULE(0, .49f, .375f, .02f, .02f, .01f, n, 8, 5); BT(0, .455f, .376f, .008f, .025f, .006f, n); if (i == 3) for (int s = 0; s < 5; s++) cSphere(c, transfo(v3(-.24f + s * .12f, .74f + (s == 2 ? .08f : 0), .16f), v3(0, 0, 45), v3(.03f, .03f, .02f)), HX("#9fe4ff"), .5f, 8, 5); M_COFFRE[i] = envoyerVide(c); }
        else { TX(tb, 1.3f); cBoite(c, transfo(v3(0, .8f, -.38f), v3(-14, 0, 0), v3(.48f, .3f, .05f)), a, 0); TX(TX_METAL, 1.5f); for (int s = -1; s <= 1; s += 2) cBoite(c, transfo(v3(.36f * s, .8f, -.375f), v3(-14, 0, 0), v3(.05f, .31f, .062f)), b, 0); UNI; BT(0, .502f, 0, .42f, .008f, .28f, n); M_OUVERT = envoyerVide(c); } }
    TX(TX_PLANCHES, 1.2f); TOUR(m4id(), HX("#b88650"), 18, {0, 0}, {0, .3f}, {.2f, .355f}, {.4f, .375f}, {.6f, .355f}, {.8f, .3f}, {.8f, .27f}, {.77f, .26f}, {.77f, 0}); TX(TX_METAL, 1.5f); TOUR(m4id(), HX("#6a6570"), 18, {.12f, .33f}, {.12f, .345f}, {.19f, .366f}, {.19f, .34f}); TOUR(m4id(), HX("#6a6570"), 18, {.61f, .34f}, {.61f, .366f}, {.68f, .345f}, {.68f, .32f}); M_TONNEAU = envoyerVide(c);
    TX(TX_BOIS, 1.4f); for (int i = 0; i < 6; i++) cTronc(c, transfo(v3(.24f * sinf(i * 1.047f), .09f, .24f * cosf(i * 1.047f)), v3(70, i * 60, 0), v3(.055f, .5f, .055f)), 1, .9f, HX("#7a5436"), 0, 9); UNI; for (int i = 0; i < 5; i++) cSphere(c, transfo(v3(.13f * sinf(i * 1.26f), .2f, .13f * cosf(i * 1.26f)), v3(0, 0, 0), v3(.08f, .17f - (i & 1) * .05f, .08f)), HX(i & 1 ? "#ffc33a" : "#ff8a2a"), 1, 9, 7);
    TX(TX_METAL, 1.3f); TOUR(m4id(), HX("#4a4d55"), 24, {.32f, 0}, {.33f, .22f}, {.42f, .4f}, {.62f, .5f}, {.85f, .5f}, {.96f, .44f}, {.98f, .5f}, {1.03f, .5f}, {1.03f, .42f}, {.95f, .4f}); UNI; cTronc(c, transfo(v3(0, .985f, 0), v3(0, 0, 0), v3(.42f, .02f, .42f)), 1, 1, HX("#e8a850"), .25f, 24); for (int i = 0; i < 6; i++) SP3(.25f * sinf(i * 1.7f), .995f, .25f * cosf(i * 1.7f), .07f, .03f, .07f, HX(i % 3 == 0 ? "#e8743b" : i % 3 == 1 ? "#7ab84a" : "#fff0c8")); TX(TX_BOIS, 2); cTronc(c, transfo(v3(.18f, 1.2f, -.1f), v3(-18, 0, -24), v3(.025f, .7f, .025f)), 1, 1, HX("#a8743f"), 0, 9); M_MARMITE = envoyerVide(c);
    TX(TX_PLANCHES, 1.2f); BT(0, .3f, .8f, .8f, .3f, .28f, HX("#a8743f")); TX(TX_RAYURES, 1.2f); BT(0, .62f, .8f, .86f, .025f, .36f, HX("#d8404a")); BT(0, .52f, 1.15f, .86f, .1f, .014f, HX("#d8404a")); UNI; SP3(.4f, .74f, .8f, .09f, .11f, .09f, HX("#8fd9b6")); CY(.4f, .87f, .8f, .03f, .08f, HX("#8a5f3c")); SP3(.18f, .72f, .88f, .07f, .09f, .07f, HX("#ff8fb8")); CY(.18f, .82f, .88f, .025f, .06f, HX("#8a5f3c")); SP3(-.12f, .7f, .78f, .06f, .06f, .06f, HX("#c8283c")); TX(TX_CUIR, 2); SP3(-.42f, .73f, .82f, .13f, .11f, .11f, HX("#a8754a")); UNI; for (int i = 0; i < 5; i++) CY(-.62f + (i % 2) * .05f, .655f + i * .012f, .95f, .045f, .012f, HX("#ffcf33")); M_MARCHAND = envoyerVide(c);
    M_FISSURE = M_CUBE; TX(TX_TISSU, 1.6f); TOUR(m4id(), HX("#e8c48e"), 14, {0, 0}, {.01f, .13f}, {.1f, .2f}, {.2f, .18f}, {.29f, .07f}, {.31f, .06f}, {.37f, .11f}, {.36f, .02f}); UNI; TOUR(m4id(), HX("#a86a3a"), 12, {.285f, .06f}, {.29f, .085f}, {.32f, .08f}, {.325f, .05f}); M_SAC = envoyerVide(c);
}
static Souple MSOU[MAX_MON];
static Souple *monstreSouple(int i) { MonstreT *m = &MON[i]; if (!MSOU[i].m.vbo) { int a = texNom(m->tx[0]), b = texNom(m->tx[1]); soupleFormes(&MSOU[i], m->formes, m->c1, m->c2, m->squelette, a < 0 ? TX_GRAIN : a, b < 0 ? TX_GRAIN : b); } return &MSOU[i]; }
static void beteDessiner(Bete *b) {
    MonstreT *m = &MON[b->t]; float e = b->ech, y = b->y; V3 t = v3(1, 1, 1); if (b->var == 1) t = v3(1.5f, 1.25f, .5f); if (b->var == 3) t = v3(.8f, .85f, .95f); if (b->gel > 0) t = v3(.6f, .9f, 1.4f); else if (b->brule > 0) t = v3(1.25f, .85f, .7f); if (b->flash > 0) t = v3(2.6f, 2.6f, 2.6f); if (b->et == BE_ANNONCE && b->geste == GE_BOUM && sinf(TEMPS * 30) > 0) t = v3(2, 1, .8f);
    if (m->cp == CP_EMBUSQUE && b->et == BE_CALME) y = 0;
    dessinerOmbre(v3(b->x, 0, b->z), .5f * e); soupleDessiner(monstreSouple(b->t), &b->an, b->et == BE_ANNONCE, b->et == BE_FRAPPE, b->etour > 0, b->gel > 0, b->x, y, b->z, b->ang, e, t.x, t.y, t.z);
}
static int SANS_DESSIN; static void plumeDessiner(float x, float y, float z, float a, float e);
static void duoAnneau(void);      /* duo.h */
static void descenteDessiner(void) {
    if (SANS_DESSIN) { cameraPoser(.5f); return; }
    int bi = biomeDe(ETAGE); Ambiance a = ambianceBiome(bi); glClearColor(a.brume.x, a.brume.y, a.brume.z, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    V3 cam = cameraPoser(.5f); float mx = milieuX(), mz = milieuZ(), lampe = (8.5f + (A_DEUX ? hypotf(H.x - H2.x, H.z - H2.z) / 2 : 0)) * (1 + st("lumiere") / 100) * (vent("nuit-noire") ? .6f : 1); LAMPE = v3(mx, 1.8f, mz); LAMPE_R = lampe; LAMPE_C = v3(.75f, .58f, .36f); LAMPE_NOIR = vent("nuit-noire") ? .9f : .3f; ombresPreparer(v3(CAMR.x, 0, CAMR.z), a.soleil, .5f, BLOCS, NBLOCS); LAMPE_R = lampe; scene3D(VUE, PROJ, cam, &a);
    for (int i = 0; i < NBLOCS; i++) if (boiteVisible(BLOCS[i].mn, BLOCS[i].mx)) dessinerM(&BLOCS[i].m, m4id());
    if (bi == 2 && fmodf(TEMPS, 3) < .7f) for (int z = 0; z < DJ_N; z++) for (int x = 0; x < DJ_N; x++) if (D.c[z][x] == DC_DANGER && fabsf(x * 2 - mx) < 14 && fabsf(z * 2 - mz) < 12) marque(x * CASE + 1, z * CASE + 1, 1, 1, 0, 0, HX("#ffe95a"), .35f + .2f * sinf(TEMPS * 50 + x));
    for (int z = 0; z < DJ_N; z++) for (int x = 0; x < DJ_N; x++) if (D.c[z][x] == DC_FISSURE) { V3 c = assombrir(BIO[bi].c[0], .75f); dessiner(&M_CUBE, m4mul(m4trans(v3(x * CASE + 1, .8f, z * CASE + 1)), m4echelle(v3(1, .8f, 1))), c.x, c.y, c.z, 1); for (int k = 0; k < 3; k++) dessiner(&M_CUBE, m4mul(m4trans(v3(x * CASE + 1 + (k - 1) * .3f, 1.61f, z * CASE + 1)), m4mul(m4rotY(k * 1.1f), m4echelle(v3(.05f, .02f, .5f)))), .1f, .08f, .08f, 1); }
    for (int i = 0; i < D.no; i++) { float x = D.o[i].x * CASE + 1, z = D.o[i].y * CASE + 1; if (hypotf(x - mx, z - mz) > 22) continue; int g = D.o[i].genre; if (g == DO_TONNEAU) { if (!COFFRE[i]) { dessinerOmbre(v3(x, 0, z), .45f); dessinerM(&M_TONNEAU, poser3(x, 0, z, i, 1)); } } else if (g == DO_MARMITE) { dessinerM(&M_MARMITE, poser3(x, 0, z, 0, 1)); if (hasard() < .15f) etincelles(x, 1.1f, z, HX("#fff4dc"), 1, .4f); } else if (g == DO_MARCHAND) { static Anim am; Etat e = faire(fmodf(TEMPS, 9) < 3 ? GS_SALUER : 0); dessinerM(&M_MARCHAND, poser3(x, 0, z, 0, 1)); persoDessiner(&GENS_MARCHAND, &am, &e, x, 0, z, 0, 1.05f, 1, 1, 1, NULL); } else { dessinerOmbre(v3(x, 0, z), .6f); dessinerM(COFFRE[i] ? &M_OUVERT : &M_COFFRE[g], poser3(x, 0, z, 0, 1)); } }
    for (int i = 0; i < NZON; i++) marque(ZON[i].x, ZON[i].z, ZON[i].r, ZON[i].r, 0, 1, ZON[i].c, fminf(.55f, ZON[i].t));
    for (int i = 0; i < NECL; i++) { Eclat *e = &ECLATS[i]; float u = clampf(1 - e->t / e->t0, 0, 1); marque(e->x, e->z, e->r, e->r, 0, 1, v3(1, .2f, .12f), .3f); marque(e->x, e->z, e->r * u, e->r * u, 0, 1, e->c, .5f); }
    for (int i = 0; i < NBET; i++) { Bete *b = &BET[i]; if (b->et != BE_ANNONCE) continue; V3 r = v3(1, .2f, .12f); float k = .25f + .2f * sinf(TEMPS * 18); if (b->geste == GE_FONCE) marque(b->x + b->dx * 2.6f, b->z + b->dz * 2.6f, b->r + .15f, 2.6f, atan2f(b->dx, b->dz), 0, r, k); else if (b->geste == GE_SAUT || b->geste == GE_ONDE || b->geste == GE_BOUM) marque(b->cx, b->cz, gesteRayon(b), gesteRayon(b), 0, 1, r, k); else if (b->geste == GE_COUP) marque(b->x + b->dx * (b->r + .6f), b->z + b->dz * (b->r + .6f), .75f, .75f, 0, 1, r, k); else marque(b->x, b->z, b->r + .35f, b->r + .35f, 0, 1, v3(1, .6f, .1f), k); }
    for (int i = 0; i < NBET; i++) if (hypotf(BET[i].x - CAMR.x, BET[i].z - CAMR.z) < 20) beteDessiner(&BET[i]);
    for (int i = 0; i < NSOL; i++) { Sol *s = &SOL[i]; float y = s->y + sinf(TEMPS * 4 + i) * .05f; V3 c = s->obj < 0 ? RAR[s->e.rarete].c : RAR[OBJ[s->obj].rarete].c; dessinerOmbre(v3(s->x, 0, s->z), .22f); if (s->obj < 0) { M4 m = poser3(s->x, y + .25f, s->z, TEMPS * 2, .28f); dessiner(&M_CUBE, m4mul(m, m4rotX(.7f)), c.x, c.y, c.z, 1); } else dessiner(&M_SAC, poser3(s->x, y - .1f, s->z, TEMPS, 1), .4f + c.x * .7f, .4f + c.y * .7f, .4f + c.z * .7f, 1);
        int ra = s->obj < 0 ? s->e.rarete : OBJ[s->obj].rarete; if (ra >= RA_RARE) { glUseProgram(P3); glUniform1f(U3.brut, 1); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE); glDepthMask(GL_FALSE); dessiner(&M_RAYON, m4mul(m4trans(v3(s->x, 0, s->z)), m4echelle(v3(.16f, 3 + ra * .6f, .16f))), c.x, c.y, c.z, .35f); glDepthMask(GL_TRUE); glDisable(GL_BLEND); glUniform1f(U3.brut, 0); } }
    for (int i = 0; i < NTIR; i++) { Tir *t = &TIR[i]; dessiner(&M_BOULE, m4mul(m4trans(v3(t->x, t->y, t->z)), m4echelle(v3(t->r, t->r, t->r))), t->c.x * 1.2f, t->c.y * 1.2f, t->c.z * 1.2f, 1); }
    CHAQUE_HEROS if (H.coup > .2f && H.coup < .7f && S.fam != FM_LOUCHE) { float po = FAM[S.fam].portee * (1 + st("portee") / 100), al = .5f * (1 - fabsf(H.coup - .45f) * 4); if (S.fam == FM_BROCHE) marque(H.x + sinf(H.ang) * po * .6f, H.z + cosf(H.ang) * po * .6f, .15f, po * .6f, H.ang, 0, v3(1, 1, .9f), al); else for (int k = -4; k <= 4; k++) { float an = H.ang + k * .26f; marque(H.x + sinf(an) * po, H.z + cosf(an) * po, .26f, .1f, an, 0, S.coup >= CO_FEU ? elementC(S.coup) : v3(1, 1, .9f), al); } }
    allieDessiner(); if (employe("plume")) plumeDessiner(PLX, .75f + sinf(TEMPS * 6) * .08f, PLZ, PLA, .85f);
    CHAQUE_HEROS { float f = H.flash > 0 ? 2.2f : 1; dessinerOmbre(v3(H.x, 0, H.z), .42f); if (A_DEUX) duoAnneau(); if (H.mort > 0) { Etat e = ETAT0; e.mort = H.mort; herosDessiner(0, v3(H.x, 0, H.z), H.ang, &e, 1, 1, 1, 1, NULL); } else if (!(H.invul > 0 && H.flash <= 0 && H.roule < 0 && sinf(TEMPS * 45) > .3f)) { Etat e = ETAT0; e.tient = 1; e.style = herosStyle(); e.combo = H.combo > 0 ? H.combo - 1 : 0; e.coup = H.coup; e.roule = H.roule; e.touche = H.flash; if (H.boit > 0) e.geste = GS_BOIRE; herosDessiner(0, v3(H.x, 0, H.z), H.ang, &e, 1, f, f, f, NULL); } }
    particulesDessiner();
}
