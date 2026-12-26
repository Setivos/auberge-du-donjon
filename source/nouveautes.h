/* nouveautes.h — ce qui surprend et donne un but : le banquet du roi, les commandes des clients fidèles, l'équipe qui progresse,
   le marchand ambulant, le critique déguisé, et ce qui arrive pendant un service (bagarre, souris, orage).
   Les nombres sont dans auberge.json (reglages_evenements, reglages_equipe, « quete » d'un client, « talent » d'un employé). */
#pragma once
static int HASARDS = 1;         /* 0 : ni surprise ni critique (les scénarios d'essai qui comptent tout) */
static Mesh M_SOURIS, M_BALLOT;
static int NOUVELLE;            /* une demande ou un banquet qu'on n'a pas encore regardé */

/* ---- le banquet du roi : trois plats annoncés, à réunir avant quelques services ---- */
static int banquetPret(void) { if (!P.banqN) return 0; static int s[MAX_OBJ]; memcpy(s, P.reserve, sizeof s); for (int k = 0; k < 3; k++) { int r = P.banq[k]; if (r < 0 || recettePossible(r, s) < 1) return 0; for (int i = 0; i < REC[r].n; i++) s[REC[r].ing[i]] -= REC[r].qte[i]; } return 1; }
static void banquetAnnoncer(void) {
    int l[MAX_REC], n = 0; for (int r = 0; r < NREC; r++) if (P.recette[r]) { int ok = 1; for (int i = 0; i < REC[r].n; i++) { int m = monstreDe(OBJ[REC[r].ing[i]].source); if (m >= 0 && MON[m].e0 > P.record) ok = 0; } if (ok) l[n++] = r; } if (n < 3) return;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (REC[l[j]].prix > REC[l[i]].prix) { int t = l[i]; l[i] = l[j]; l[j] = t; } int m = n / 2 < 4 ? (n < 4 ? n : 4) : n / 2;      /* parmi les plus chers qu'on sait faire */
    for (int k = 0; k < 3; k++) { int q = k + rand() % (m - k), t = l[k]; l[k] = l[q]; l[q] = t; P.banq[k] = l[k]; } P.banqN = RE.banqDelai; P.banqAttente = 0; NOUVELLE = 1; message(0xffd447, "Un héraut : le roi veut un banquet chez vous !");
}
/* le roi s'installe le premier ; les ingrédients de ses plats sortent tout de suite */
static void banquetInstaller(void) {
    ClientS *c = &SV.c[0]; memset(c, 0, sizeof *c); c->et = 1; c->type = 11; c->banquet = 1; c->table = AUB_TABLES / 2; c->x = -7; c->z = 4.7f; c->patM = c->pat = 80;
    for (int k = 0; k < 3; k++) { int r = P.banq[k]; c->com[c->ncom++] = r; for (int i = 0; i < REC[r].n; i++) P.reserve[REC[r].ing[i]] -= REC[r].qte[i]; } SV.banquet = 1; message(0xffd447, "Le roi arrive avec sa couronne et sa faim !");
}
static void banquetFini(int reussi) {
    P.banqN = P.banqAttente = 0; SV.banquet = 2 + reussi; if (!reussi) { int p = RE.banqGain / 3; P.renom = P.renom > p ? P.renom - p : 0; message(0xffa0a0, "Le roi repart vexé : -%d de renom.", p); return; }
    P.renom += RE.banqGain; Equip e = equipTirer(&RBUT, P.record > 1 ? P.record + 1 : 2, RA_RARE, 100, &P.pitie); int i = invAjouter(e); if (i < 0 && e.piece >= 0) { InvE v = {e, 0, 0}; P.po += prixVente(&v); } message(0xffd447, "Banquet réussi : +%d de renom%s%s !", RE.banqGain, i >= 0 ? " et " : "", i >= 0 ? PIE[e.piece].nom : ""); sfx_quete();
}

/* ---- les commandes des fidèles ---- */
static int queteLa(int k) { return k < NCLI && CLI[k].qN > 0 && CLI[k].qRec >= 0; }
static int queteFait(int k) { Client *c = &CLI[k]; int n = c->qMon ? P.bete[c->qCible] - P.queteB[k] : P.reserve[c->qCible]; return n < 0 ? 0 : n > c->qN ? c->qN : n; }
static int queteFinie(int k) { return P.quete[k] == 1 && queteFait(k) >= CLI[k].qN; }
static void queteProposer(int k) { if (!queteLa(k) || P.quete[k]) return; P.quete[k] = 1; P.queteB[k] = CLI[k].qMon ? P.bete[CLI[k].qCible] : 0; NOUVELLE = 1; message(0xff9ecb, "%s a une demande : voyez les commandes.", CLI[k].nom); }
static void queteRendre(int k) { Client *c = &CLI[k]; if (!queteFinie(k)) return; if (!c->qMon) P.reserve[c->qCible] -= c->qN; P.quete[k] = 2; P.recette[c->qRec] = P.carte[c->qRec] = 1; P.renom += 3; sfx_quete(); message(0xff9ecb, "Recette secrète : %s !", REC[c->qRec].nom); sauvegarder(); }
static int commandesPretes(void) { int n = banquetPret(); for (int k = 0; k < NCLI && k < 12; k++) n += queteLa(k) && queteFinie(k); return n; }

/* ---- l'équipe progresse : un service de plus pour chacun ---- */
static void equipeApprendre(void) {
    int q = -1, k = 0; for (int i = 0; i < NEMP; i++) if (P.equipe[i]) { int n = employeNiveau(i); P.eqXp[i]++; if (employeNiveau(i) > n) { q = i; k++; } } statsCalculer(); if (!k) return; if (k > 1) { message(0x9cf08a, "L'équipe progresse : %d employés gagnent un niveau !", k); return; }
    if (employeNiveau(q) == RE.talent && *EMP[q].talNom) message(0x9cf08a, "%s passe niveau %d ! Talent : %s", EMP[q].nom, employeNiveau(q), EMP[q].talNom); else message(0x9cf08a, "%s passe niveau %d !", EMP[q].nom, employeNiveau(q));
}

/* ---- le marchand ambulant : là certains jours, d'un service à l'autre ---- */
static struct { int rec, obj[2], prixR, prixO[2], prixE, dec, prixD; Equip e; } COL;
static int colporteurLa(void) { if (SV.on || P.services < 2 || nuitDort()) return 0; return (int)(djHacher(P.id * 31u + (unsigned)P.services * 977u) % 100) < RE.marchand; }
static void colporteurPreparer(void) {
    if (P.colJour != P.services) { P.colJour = P.services; P.colVu = 0; P.colRec = -1; } unsigned r = djHacher(P.id * 17u + (unsigned)P.services * 1301u); int l[MAX_OBJ + MAX_REC], n = 0;
    COL.rec = -1; for (int i = 0; i < NREC; i++) { int ok = !REC[i].secrete && !P.recette[i]; for (int k = 0; ok && k < REC[i].n; k++) { int m = monstreDe(OBJ[REC[i].ing[k]].source); if (m >= 0 && MON[m].e0 > P.record + 4) ok = 0; } if (ok) l[n++] = i; }
    if (n) { COL.rec = l[djEntre(&r, 0, n - 1)]; COL.prixR = REC[COL.rec].prix * RE.marchandRec; } n = 0; for (int i = 0; i < NOBJ; i++) { int m = strcmp(OBJ[i].genre, "ingredient") ? -1 : monstreDe(OBJ[i].source); if (m >= 0 && OBJ[i].rarete >= RA_PEU && !MON[m].boss && MON[m].e0 <= P.record + 3) l[n++] = i; }
    for (int k = 0; k < 2; k++) { COL.obj[k] = n > k ? l[djEntre(&r, 0, n - 1)] : -1; if (k && n > 1) while (COL.obj[1] == COL.obj[0]) COL.obj[1] = l[djEntre(&r, 0, n - 1)]; COL.prixO[k] = COL.obj[k] >= 0 ? OBJ[COL.obj[k]].prix * 3 : 0; }
    int pit = 0; COL.e = equipTirer(&r, P.record + 2, RA_RARE, 60, &pit); InvE v = {COL.e, 0, 0}; COL.prixE = COL.e.piece >= 0 ? prixEquip(&v) * 4 : 0;
    COL.dec = -1; n = 0; for (int i = 0; i < NDEC; i++) if (!decorAcquis(i)) l[n++] = i; if (n) { COL.dec = l[djEntre(&r, 0, n - 1)]; COL.prixD = DEC[COL.dec].prix * RE.marchandDec / 100; }      /* un meuble soldé, même si l'on n'a pas encore le renom qu'il faut */
}
static void colporteurDire(void) { if (colporteurLa()) message(0xd0b0ff, "Un marchand ambulant s'est installé dans la salle."); }

/* ---- le critique déguisé : noté sur cinq à la fin du service ---- */
static int critiqueRenom(int note) { static const int K[6] = {-10, -6, -2, 2, 6, 10}; return K[note < 0 ? 0 : note > 5 ? 5 : note] * RE.critGain / 10; }
static void critiqueNoter(const ClientS *c, int q, int aime) { SV.critNote = 1 + aime + (q & PARFAIT ? 1 : 0) + (q & SOIGNE ? 1 : 0) + (c->pat > c->patM * .4f); SV.crit = 3; }
static void critiqueFin(void) { if (SV.crit < 2) return; SV.crit = 3; int d = critiqueRenom(SV.critNote); P.renom = P.renom + d > 0 ? P.renom + d : 0; }      /* (le bilan le dit) */

/* ---- les surprises d'un service ---- */
enum { SU_RIEN, SU_BAGARRE, SU_SOURIS, SU_ORAGE, SU_N };
static void hasardsTirer(void) { SV.crit = SV.sur = SV.surEt = 0; if (!HASARDS) return; if (P.renom >= 10 && rand() % 100 < RE.critique) SV.crit = 1; if (P.services && rand() % 100 < RE.surprise) { SV.sur = 1 + rand() % (SU_N - 1); SV.surT = 18 + rand() % 40; } }
static void sourisViser(void) { static const float L[7][2] = {{-6, -2.2f}, {5, -2.2f}, {0, -1.9f}, {-6, 3.4f}, {4.4f, 3.2f}, {-3, -2.3f}, {3, -1.9f}}; int i = rand() % 7; SV.surGx = L[i][0]; SV.surGz = L[i][1]; }
static void surpriseFinir(void) { SV.surEt = 2; SV.surK[0] = SV.surK[1] = -1; }
static int bagarreVoisin(int a) { int b = -1; float d = 1e9f; for (int k = 0; k < 20; k++) if (k != a && SV.c[k].et == 2 && !SV.c[k].banquet) { float l = hypotf(SV.c[k].x - SV.c[a].x, SV.c[k].z - SV.c[a].z); if (l < d) { d = l; b = k; } } return b; }
static int bagarrePres(void) { if (SV.sur != SU_BAGARRE || SV.surEt != 1) return 0; for (int q = 0; q < 2; q++) if (hypotf(SV.c[SV.surK[q]].x - H.x, SV.c[SV.surK[q]].z - H.z) < 2) return 1; return 0; }
/* renvoie 1 si le bouton A a servi à calmer la bagarre */
static int surpriseMaj(float dt, int action) {
    if (!SV.sur || SV.surEt == 2) return 0;
    if (!SV.surEt) {
        if ((SV.surT -= dt) > 0 || SV.t > SV.duree - 10) return 0;
        if (SV.sur == SU_BAGARRE) { int a = -1; for (int k = 0; k < 20 && a < 0; k++) if (SV.c[k].et == 2 && !SV.c[k].banquet) a = k; int b = a >= 0 ? bagarreVoisin(a) : -1; if (b < 0) return 0; SV.surK[0] = a; SV.surK[1] = b; SV.surN = 3; SV.surT = 11; message(0xffa0a0, "Une bagarre éclate : allez calmer la table !"); sfx_fache(); }
        if (SV.sur == SU_SOURIS) { SV.surX = 5; SV.surZ = -2.6f; SV.surT = 13; sourisViser(); message(0xffd7a0, "Une souris en cuisine : attrapez-la !"); sfx_alerte(); }
        if (SV.sur == SU_ORAGE) { SV.surT = 26; SV.prochain = fminf(SV.prochain, .5f); message(0xb8c4ff, "L'orage éclate : tout le monde vient s'abriter !"); sfx_fracas(.7f); }
        SV.surEt = 1; return 0;
    }
    SV.surT -= dt;
    if (SV.sur == SU_BAGARRE) {
        ClientS *a = &SV.c[SV.surK[0]], *b = &SV.c[SV.surK[1]]; if (a->et != 2 || b->et != 2) { surpriseFinir(); return 0; } a->pat -= dt; b->pat -= dt; if (hasard() < dt * 14) { ClientS *q = hasard() < .5f ? a : b; etincelles(q->x + .2f, 1.2f, q->z, HX("#efe2c8"), 3, 1.6f); }
        if (action && bagarrePres()) { sfx_hit(0); if (--SV.surN <= 0) { a->pat = fminf(a->patM, a->pat + 9); b->pat = fminf(b->patM, b->pat + 9); P.renom++; nombre(H.x, 2, H.z, 0x9cf08a, 24, "On se calme !"); message(0x9cf08a, "La salle applaudit : +1 de renom."); sfx_succes(); surpriseFinir(); } return 1; }
        if (SV.surT <= 0) { a->pat = fmaxf(1, a->pat - 5); b->pat = fmaxf(1, b->pat - 5); message(0xffa0a0, "Ils se sont calmés tout seuls, de mauvaise humeur."); surpriseFinir(); }
    } else if (SV.sur == SU_SOURIS) {
        float dx = SV.surGx - SV.surX, dz = SV.surGz - SV.surZ, l = hypotf(dx, dz), p = 3.1f * dt; if (l < .15f) sourisViser(); else { SV.surA = atan2f(dx, dz); SV.surX += dx / l * fminf(l, p); SV.surZ += dz / l * fminf(l, p); }
        if (hypotf(SV.surX - H.x, SV.surZ - H.z) < .8f) { P.renom++; nombre(SV.surX, 1, SV.surZ, 0x9cf08a, 24, "Attrapée !"); message(0x9cf08a, "La souris file dehors : cuisine impeccable, +1 de renom."); sfx_succes(); surpriseFinir(); }
        else if (SV.surT <= 0) { int l1[MAX_OBJ], n = 0; for (int i = 0; i < NOBJ; i++) if (P.reserve[i] > 0) l1[n++] = i; if (n) { int o = l1[rand() % n]; P.reserve[o]--; message(0xffa0a0, "La souris emporte : %s.", OBJ[o].nom); } sfx_back(); surpriseFinir(); }
    } else if (SV.surT <= 0) surpriseFinir(); else if (hasard() < dt * .22f) { SV.eclair = .35f; sfx_fracas(.45f); }
    SV.eclair = fmaxf(0, SV.eclair - dt); return 0;
}
/* le service est fini : chacun a appris, le critique a noté, le roi attend toujours, les fidèles demandent */
static void nouveautesServiceFin(void) {
    equipeApprendre(); critiqueFin(); if (SV.banquet == 1) banquetFini(0); else if (P.banqN && !--P.banqN) banquetFini(0); else if (!P.banqN && !SV.banquet && HASARDS && RE.banqTous > 0 && P.renom >= RE.banqRenom && ++P.banqAttente >= RE.banqTous) banquetAnnoncer();
    for (int k = 0; k < 10; k++) if (fidele(k) && queteLa(k) && !P.quete[k]) { queteProposer(k); break; } colporteurDire();
}
static int orage(void) { return SV.on && SV.sur == SU_ORAGE && SV.surEt == 1; }

/* ---- ce qu'on en voit ---- */
static void nouveautesMaillages(void) {
    Constr k = {0}, *c = &k; M4 M = m4id(); UNI; V3 g = HX("#8a8494"); cSphere(c, FO(0, .1f, 0, 0, 0, 0, .1f, .09f, .15f), g, 0, 14, 9); cSphere(c, FO(0, .13f, .15f, 0, 0, 0, .065f, .06f, .08f), g, 0, 12, 8); cSphere(c, FO(0, .125f, .235f, 0, 0, 0, .017f, .017f, .017f), HX("#e88a9a"), 0, 6, 5);
    for (int s = -1; s <= 1; s += 2) { cSphere(c, FO(.055f * s, .2f, .13f, 0, 0, 0, .04f, .045f, .014f), HX("#e8a8b0"), 0, 10, 6); cSphere(c, FO(.032f * s, .15f, .205f, 0, 0, 0, .012f, .014f, .012f), HX("#1c1420"), 0, 6, 5); } for (int i = 0; i < 5; i++) cSphere(c, FO(.03f * sinf(i * 1.1f), .06f + i * .012f, -.16f - i * .05f, 0, 0, 0, .013f, .013f, .035f), HX("#d8909a"), 0, 6, 5); M_SOURIS = envoyerVide(c);
    mCaisse(c, m4trans(v3(0, 0, 0)), .22f, HX("#a8703c")); mSac(c, m4trans(v3(.5f, 0, .05f)), .8f, HX("#8a6ab0")); mSac(c, m4trans(v3(-.42f, 0, .1f)), .62f, HX("#d8a83a")); TX(TX_TISSU, 2); { M4 M = m4trans(v3(0, .44f, 0)); TOUR(M, HX("#c8485a"), 14, {0, 0}, {0, .13f}, {.12f, .15f}, {.24f, .07f}, {.26f, 0}); } UNI; M_BALLOT = envoyerVide(c);
}
static void nouveautesDessiner(void) {
    if (colporteurLa()) { static Anim a; Etat e = faire(fmodf(TEMPS, 7) < 2 ? GS_APPELER : 0); dessinerOmbre(v3(COL_X, 0, COL_Z), .4f); persoDessiner(&GENS_MARCHAND, &a, &e, COL_X, 0, COL_Z, .9f, 1, 1, 1, 1, NULL); dessinerM(&M_BALLOT, poser3(COL_X - .85f, 0, COL_Z + .25f, .3f, 1)); }
    if (SV.on && SV.sur == SU_SOURIS && SV.surEt == 1) { dessinerOmbre(v3(SV.surX, 0, SV.surZ), .24f); dessinerM(&M_SOURIS, poser3(SV.surX, .02f * fabsf(sinf(TEMPS * 18)), SV.surZ, SV.surA, 2.1f)); }
}
