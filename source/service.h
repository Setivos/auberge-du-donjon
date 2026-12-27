/* service.h — le service : les clients arrivent selon le moment (petit-déjeuner, déjeuner, dîner), commandent selon leurs goûts, on cuisine, on sert à temps.
   Un plat aimé et servi à temps donne un cœur ; assez de cœurs font un fidèle : un cadeau, puis il revient plus souvent et patiente mieux.
   Tous les nombres sont dans auberge.json (clients, moments, reglages_service) ; les goûts et le geste de chaque plat, dans recettes.json. */
#pragma once
static int PLAT_JOUR = -1;      /* ce qu'on vient d'écrire sur l'ardoise, pour le service qui ouvre */
/* les gestes au fourneau : combien d'appuis, en combien de temps */
static const struct { const char *dire, *bien; int n; float duree; } GESTE[CU_N] = {{"Saisir !", "Bien saisi !", 1, 1.3f}, {"Remuer !", "Bien remué !", 3, 2.1f}, {"Assaisonner !", "Bien relevé !", 2, 1.7f}};
#define FEU_DEBUT .4f           /* le geste se demande à cette part de la cuisson */
#define PARFAIT 1
#define SOIGNE 2

#define PAR_GASPARD 4
/* nouveautes.h */
enum { SU_RIEN, SU_BAGARRE, SU_SOURIS, SU_ORAGE, SU_N };      /* les surprises d'un service */
static int banquetPret(void), surpriseMaj(float dt, int action); static void banquetInstaller(void), banquetFini(int reussi), queteProposer(int k), hasardsTirer(void), critiqueNoter(const ClientS *c, int q, int aime), nouveautesServiceFin(void);
/* ce que le banquet du roi met de côté ne se sert à personne d'autre */
static int stockLibre(int o) { int n = P.reserve[o]; for (int k = 0; k < 3 && P.banqN; k++) { Recette *r = &REC[P.banq[k]]; for (int i = 0; i < r->n; i++) if (r->ing[i] == o) n -= r->qte[i]; } return n > 0 ? n : 0; }
static int carteStock(int r) { if (!P.recette[r] || !P.carte[r]) return 0; int n = 99; for (int k = 0; k < REC[r].n; k++) { int q = stockLibre(REC[r].ing[k]) / REC[r].qte[k]; if (q < n) n = q; } return n; }
static int momentDe(int minutes) { int m = NMOM - 1; for (int i = 0; i < NMOM; i++) if (minutes >= MOM[i].debut * 60) m = i; return m; }      /* avant le premier : encore le dernier de la veille */
static int clientAime(int type, int r) { if (type >= NCLI) return 0; return type == 0 ? r == P.habitue : (CLI[type].gouts & REC[r].gouts) != 0; }
static int fidele(int type) { return type < NCLI && CLI[type].coeurs > 0 && P.cliCoeurs[type] >= CLI[type].coeurs; }
static void goutsDire(int m, char *b, size_t n) { b[0] = 0; for (int i = 0; i < NGOUT; i++) if (m >> i & 1) snprintf(b + strlen(b), n - strlen(b), "%s%s", *b ? ", " : "", GOUT_NOM[i]); }
static int auFourneau(void) { return H.z < -2.5f && H.x < -7 + nbFours() * 1.25f + 1.2f; }
static int bruleApres(void) { return RS.brule > 0 ? RS.brule + talent("bougon") : 0; }
#define PORTE_FERME 12          /* secondes avant la fin où plus personne n'entre */
static int porteFermee(void) { return SV.vide || SV.t >= SV.duree - PORTE_FERME; }
static int brule(int i) { return SV.four[i].rec >= 0 && RS.brule > 0 && SV.four[i].t > SV.four[i].d + bruleApres(); }
static int gesteOuvert(int i) { if (SV.four[i].rec < 0 || SV.four[i].soin) return 0; int g = REC[SV.four[i].rec].geste; float d = SV.four[i].d * FEU_DEBUT; return g >= 0 && SV.four[i].t >= d && SV.four[i].t < fminf(SV.four[i].d, d + GESTE[g].duree); }
static int gesteFour(void) { int b = -1; for (int i = 0; i < nbFours(); i++) if (gesteOuvert(i) && (b < 0 || SV.four[i].t > SV.four[b].t)) b = i; return b; }
/* combien de fois ce client attend encore ce plat */
static int veut(const ClientS *c, int r) { int n = 0; for (int i = 0; i < c->ncom; i++) n += c->com[i] == r; return n; }

static int serviceOuvrir(void) {
    int n = 0; for (int r = 0; r < NREC; r++) n += carteStock(r); if (!P.service) { message(0xffa0a0, "La salle a déjà servi ce soir : redescendez d'abord au donjon."); return 0; } if (!n && !banquetPret()) { message(0xffa0a0, P.banqN ? "Rien à servir : le reste est gardé pour le banquet du roi." : "Rien à servir : il faut des ingrédients pour un plat de la carte."); return 0; }
    menageFinir(); memset(&SV, 0, sizeof SV); NPORTE2 = 0; SV.on = 1; SV.duree = 95; SV.prochain = 1; for (int i = 0; i < 4; i++) SV.four[i].rec = -1; SV.gasp.rec = -1; SV.gasp.x = -2.1f; SV.gasp.z = -2.7f; P.service = 0; NPART = 0;
    SV.jour = PLAT_JOUR >= 0 && carteStock(PLAT_JOUR) ? PLAT_JOUR : -1; PLAT_JOUR = -1; if (!NMOM && P.heure < 11 * 60) { P.heure = 12 * 60; FONDU = 1; } SV.moment = momentDe(P.heure);
    AUB_TABLES = nbTables(); hasardsTirer(); if (banquetPret()) banquetInstaller();
    vieService(); musique("service"); sfx_cloche(); if (SV.moment >= 0) message(0xffd447, "%s : la salle est ouverte !", MOM[SV.moment].nom); else message(0xffd447, "La salle est ouverte !"); if (P.boude && employe("mirabelle")) message(0xffa0a0, "On a changé la recette de Mirabelle : ce soir, elle boude."); return 1;
}

/* ---- qui vient, et ce qu'il commande ---- */
static int clientPeut(int type, const int *l, int n) {
    if (type == 11 && (!travaux("chambres-2") || SV.banquet)) return 0; if (type >= NCLI) return 1; if (*CLI[type].moment && SV.moment >= 0 && strcmp(CLI[type].moment, MOM[SV.moment].id)) return 0;
    if (CLI[type].exigeant) { for (int i = 0; i < n; i++) if (clientAime(type, l[i])) return 1; return 0; } return 1;
}
static int clientType(const int *l, int n) {
    if (rand() % 100 < RS.retour) { int f[12], nf = 0; for (int i = 0; i < 10; i++) if (fidele(i) && clientPeut(i, l, n)) f[nf++] = i; if (nf) return f[rand() % nf]; }
    static const int T[] = {0, 0, 0, 1, 1, 2, 2, 5, 7, 8}; for (int essai = 0; essai < 12; essai++) { int r = rand() % 100, t = r < 4 ? 10 : r < 9 ? 3 : r < 16 ? 6 : r < 21 ? 4 : r < 26 ? 9 : r < 30 ? 11 : T[rand() % 10]; if (clientPeut(t, l, n)) return t; } return 0;
}
static int platPeser(int type, const int *l, int n) { int w[MAX_REC], som = 0; for (int i = 0; i < n; i++) som += w[i] = 10 + (clientAime(type, l[i]) || (type == 0 && NCLI && (CLI[0].gouts & REC[l[i]].gouts)) ? RS.envie : 0) + (SV.moment >= 0 && (MOM[SV.moment].gouts & REC[l[i]].gouts) ? RS.envieMoment : 0); int r = rand() % som, i = 0; while (r >= w[i]) r -= w[i++]; return l[i]; }
static int platChoisir(int type, const int *l0, int n0) {
    int l[MAX_REC], n = 0; for (int i = 0; i < n0; i++) if (type >= NCLI || !CLI[type].exigeant || clientAime(type, l0[i])) l[n++] = l0[i]; if (!n) return l0[rand() % n0];
    if (type == 0) { if (P.habitue < 0) { int s[MAX_REC], m = 0; for (int i = 0; i < n; i++) if (!platDeFete(l[i])) s[m++] = l[i]; if (!m) return l[0]; P.habitue = platPeser(0, s, m); } if (carteStock(P.habitue)) return P.habitue; }
    if (type == 11) { int b = l[0]; for (int i = 0; i < n; i++) if (REC[l[i]].prix > REC[b].prix) b = l[i]; return b; }
    int m = employe("mirabelle"); for (int i = 0; m && !P.boude && i < n; i++) if (l[i] == P.platMira && rand() % 100 < m) return P.platMira;
    for (int i = 0; i < n; i++) if (l[i] == SV.jour && rand() % 100 < RS.jour) return SV.jour; return platPeser(type, l, n);
}
static int carteListe(int *l) { int n = 0; for (int r = 0; r < NREC; r++) if (carteStock(r)) l[n++] = r; return n; }
static int HASARDS = 1;         /* 0 : ni surprise ni critique (les scénarios d'essai qui comptent tout) */
/* un invité de la fête : il prend la place d'un client ordinaire, et vient d'abord pour le plat de saison */
static void feteInviter(ClientS *c) {
    c->type = c->manque = 0; c->fete = 1; for (int r = 0; r < NREC; r++) if (platDeFete(r) && r != c->com[0]) { Recette *a = &REC[c->com[0]]; for (int i = 0; i < a->n; i++) P.reserve[a->ing[i]] += a->qte[i]; if (carteStock(r)) c->com[0] = r; a = &REC[c->com[0]]; for (int i = 0; i < a->n; i++) P.reserve[a->ing[i]] -= a->qte[i]; }
}
static void clientArrive(void) {
    int t[12], nt = 0; for (int i = 0; i < AUB_TABLES; i++) { int pris = 0; for (int k = 0; k < 20; k++) pris |= SV.c[k].et && SV.c[k].table == i; if (!pris) t[nt++] = i; } int l[MAX_REC], n = carteListe(l); if (!nt || !n) return;
    for (int k = 0; k < 20; k++) if (!SV.c[k].et) { ClientS *c = &SV.c[k]; memset(c, 0, sizeof *c); c->et = 1; c->type = clientType(l, n); c->table = t[rand() % nt]; c->x = -7; c->z = 4.7f;
        for (int q = c->type == 1 ? 4 : 1; q > 0 && (n = carteListe(l)) > 0; q--) { int r = platChoisir(c->type, l, n); c->com[c->ncom++] = r; for (int i = 0; i < REC[r].n; i++) P.reserve[REC[r].ing[i]] -= REC[r].qte[i]; } c->manque = c->type == 0 && c->com[0] != P.habitue; if (SV.crit == 1 && c->type < 10 && c->type != 3 && c->ncom == 1 && rand() % 3 == 0) { SV.crit = 2; c->deguise = 1; }
        if (FETE >= 0 && HASARDS && !c->deguise && c->ncom == 1 && (c->type < 3 || c->type > 5) && c->type < 9 && rand() % 100 < FET[FETE].invites) feteInviter(c);
        int troupe = 0; for (int i = 0; i < 20; i++) troupe |= SV.c[i].et && SV.c[i].type == 9; c->patM = c->pat = (c->type == 6 ? 17 : c->type == 1 ? 18 + 7 * c->ncom : c->type == 0 ? 36 : 30) * (1 + (travaux("scene") ? .15f : 0) + (troupe ? .2f : 0) + decorEffet(DF_PATIENCE) / 100.f + (fidele(c->type) ? RS.patience / 100.f : 0) + (SV.moment >= 0 ? MOM[SV.moment].patience / 100.f : 0)); return; }
}

/* ---- ce qu'ils en disent ---- */
static void clientDire(ClientS *c, int hu) { c->humeur = hu; if (c->fete && FETE >= 0) { COPIE(c->dit, FET[FETE].dit[hu]); c->ditT = 3.6f; return; } if (c->type >= NCLI || !CLI[c->type].ndit[hu]) return; COPIE(c->dit, CLI[c->type].dit[hu][rand() % CLI[c->type].ndit[hu]]); c->ditT = 3.6f; }
static void cadeauDire(int type, char *b, size_t n) { Client *c = &CLI[type]; if (c->cadeau == CA_OR) snprintf(b, n, "%d or", c->cadN); else if (c->cadeau == CA_RENOM) snprintf(b, n, "%d de renom", c->cadN); else if (c->cadeau == CA_OBJET) snprintf(b, n, "%s x%d", OBJ[c->cadObj].nom, c->cadN); else if (c->cadeau == CA_EQUIP) snprintf(b, n, "une pièce d'équipement"); else snprintf(b, n, "son amitié"); }
static void cadeauDonner(int type) {
    Client *c = &CLI[type]; char b[90]; cadeauDire(type, b, sizeof b); if (c->cadeau == CA_OR) P.po += c->cadN; if (c->cadeau == CA_RENOM) P.renom += c->cadN; if (c->cadeau == CA_OBJET) P.reserve[c->cadObj] += c->cadN;
    if (c->cadeau == CA_EQUIP) for (int i = 0; i < c->cadN; i++) { Equip e = equipTirer(&RBUT, P.record > 1 ? P.record : 1, c->cadRar, 0, NULL); if (invAjouter(e) >= 0) COPIE(b, PIE[e.piece].nom); else if (e.piece >= 0) { InvE v = {e, 0, 0}; P.po += prixVente(&v); snprintf(b, sizeof b, "%d or (l'armoire est pleine)", prixVente(&v)); } }
    sfx_succes(); message(0xff9ecb, "%s devient fidèle ! Cadeau : %s", c->nom, b); queteProposer(type);
}
/* un plat posé devant lui ; q : PARFAIT, SOIGNE. La famille paie chaque plat, et ne mange que quand tout est là */
static void amiServir(void);      /* allies.h */
static void clientServi(ClientS *c, int r, int q) {
    for (int i = 0; i < c->ncom; i++) if (c->com[i] == r) { for (int k = i; k < c->ncom - 1; k++) c->com[k] = c->com[k + 1]; c->ncom--; break; }
    int aime = c->fete ? platDeFete(r) : clientAime(c->type, r), p = REC[r].prix; if (c->fete && FETE >= 0) p += p * FET[FETE].prime / 100; if (r == SV.jour) p += p * RS.jourPrix / 100; if (c->type == 6) p *= 2; if (c->type == 11) p *= 3; float hum = c->pat / c->patM;
    int pb = (int)(p * (.05f + .25f * hum + (q & PARFAIT ? .15f : 0) + (q & SOIGNE ? RS.geste / 100.f : 0) + (q & PAR_GASPARD ? talent("gaspard") / 100.f : 0) + (aime ? RS.aime / 100.f : 0) + (SV.moment >= 0 ? MOM[SV.moment].pourboire / 100.f : 0)) * (1 + (st("pourboire") + st("pourboire%")) / 100) + .5f); if (c->type == 10) p = pb = 0;
    P.po += p + pb; SV.or0 += p; SV.pourb += pb; c->aime |= aime; if (p) nombre(c->x, 1.8f, c->z, 0xffd447, 26, "+%d", p + pb); sfx_achat(); etincelles(c->x, 1.4f, c->z, HX("#ffd447"), 8, 2); if (c->ncom) { c->pat = fminf(c->patM, c->pat + 6); return; }
    if (c->deguise) critiqueNoter(c, q, aime); if (c->banquet) banquetFini(1);
    SV.servis++; SV.servisT[c->type % 12]++; if (!c->fete) P.cliServis[c->type % 12]++; P.renom += c->type == 3 ? (hum > .5f ? 6 : 2) : 1; c->et = 3; c->mange = 4; if (c->type == 8) amiServir(); clientDire(c, c->manque || hum < .2f ? HU_DECU : c->aime ? HU_AIME : HU_CONTENT);
    if (c->humeur == HU_AIME) { SV.coeurs++; if (!c->fete) P.cliCoeurs[c->type]++; etincelles(c->x, 1.7f, c->z, HX("#ff6a8a"), 10, 1.6f); if (!c->fete && P.cliCoeurs[c->type] == CLI[c->type].coeurs) cadeauDonner(c->type); }
    if (c->type == 4) { int t = teinteGagner("client:princesse"); if (t) message(0xff9ecb, "La princesse offre la teinte %s !", TEI[t - 1].nom); } if (c->type == 2 && hum > .4f && rand() % 100 < 35) { Equip e = equipTirer(&RBUT, P.record > 1 ? P.record : 1, 1, 100, &P.pitie); if (invAjouter(e) >= 0) message(hexDe(RAR[e.rarete].c), "L'aventurier vous laisse : %s", PIE[e.piece].nom); }
    if (c->type == 10) { message(0xffd7a0, "Le chat ronronne : toute la salle patiente mieux."); for (int i = 0; i < 20; i++) SV.c[i].pat = fminf(SV.c[i].patM, SV.c[i].pat + 8); } if (c->type == 3) message(0xd0b0ff, hum > .5f ? "Le critique masqué est conquis : +6 de renom" : "Le critique masqué prend des notes…");
}

/* ---- la cuisine et l'équipe ---- */
static int platsMax(void) { int n = employe("bougon"); return n ? (n < 2 ? 2 : n > 4 ? 4 : n) : 2; }
/* combien de clients attendent encore cette recette sans qu'elle soit sur le feu ni en main */
static int commandeAttend(int r) { int n = 0; for (int q = 0; q < 20; q++) if (SV.c[q].et == 1 || SV.c[q].et == 2) n += veut(&SV.c[q], r); for (int q = 0; q < nbFours(); q++) n -= SV.four[q].rec == r && !brule(q); for (int q = 0; q < SV.nporte; q++) n -= (SV.porte[q] & 255) == r; for (int q = 0; A_DEUX && q < NPORTE2; q++) n -= (PORTE2[q] & 255) == r; return n - (SV.gasp.rec == r); }
static void cuire(int four, int r) { SV.four[four].rec = r; SV.four[four].t = 0; SV.four[four].g = SV.four[four].soin = 0; SV.four[four].d = 2.4f + REC[r].etoiles * .7f; sfx_feu(); }
static void porteRetirer(int p) { for (int q = p; q < SV.nporte - 1; q++) SV.porte[q] = SV.porte[q + 1]; SV.nporte--; }
/* Gaspard : il prend un plat prêt que le chef a laissé passer (« Parfait » reste au joueur), et l'apporte au client le plus pressé */
static void gaspardMaj(float dt) {
    int val = employe("gaspard"); if (!val) return; float gx = -2.1f, gz = -2.7f; int four = -1; ClientS *cl = NULL; SV.gasp.t += dt;
    if (SV.gasp.rec < 0) { for (int i = 0; i < nbFours() && four < 0; i++) if (SV.four[i].rec >= 0 && !brule(i) && SV.four[i].t >= SV.four[i].d + 1.6f) for (int k = 0; k < 20; k++) if (SV.c[k].et == 2 && veut(&SV.c[k], SV.four[i].rec)) four = i; if (four >= 0) { gx = -6.7f + four * 1.25f; gz = -3.1f; } }
    else { for (int k = 0; k < 20; k++) if (SV.c[k].et == 2 && veut(&SV.c[k], SV.gasp.rec) && (!cl || SV.c[k].pat < cl->pat)) cl = &SV.c[k]; if (cl) { gx = cl->x - .45f; gz = cl->z; } else { int ar = 0; for (int k = 0; k < 20; k++) ar |= SV.c[k].et == 1 && veut(&SV.c[k], SV.gasp.rec); if (!ar) SV.gasp.rec = -1; } }
    float dx = gx - SV.gasp.x, dz = gz - SV.gasp.z, l = hypotf(dx, dz), v = fminf(l, 5.6f * val / 100 * dt); SV.gasp.vit = l > .1f; if (l > .1f) { dx /= l; dz /= l; SV.gasp.x += dx * v; SV.gasp.z += dz * v; SV.gasp.ang = angleVers(SV.gasp.ang, atan2f(dx, dz), 1 - expf(-dt * 10));
        for (int i = 0; i < AUB_TABLES; i++) { float tx, tz; tablePos(i, &tx, &tz); float ex = SV.gasp.x - tx, ez = SV.gasp.z - tz, e = hypotf(ex, ez); if (e < .78f && e > .01f) { float c = ex * dz - ez * dx > 0 ? 1 : -1; SV.gasp.x = tx + ex / e * .78f + dz * c * v * .5f; SV.gasp.z = tz + ez / e * .78f - dx * c * v * .5f; } } }
    else if (four >= 0) { SV.gasp.rec = SV.four[four].rec; SV.four[four].rec = -1; sfx_item(); } else SV.gasp.ang = angleVers(SV.gasp.ang, 0, dt * 6);
    if (cl && hypotf(cl->x - SV.gasp.x, cl->z - SV.gasp.z) < .75f) { int r = SV.gasp.rec; SV.gasp.rec = -1; clientServi(cl, r, PAR_GASPARD); }
}
static void equipeMaj(float dt) {
    gaspardMaj(dt); int oct = employe("octave"); if (oct) for (int k = 0; k < 20; k++) { ClientS *c = &SV.c[k]; if (c->et != 2 || c->verre || c->pat > c->patM * .4f) continue; c->verre = 1; c->pat = fminf(c->patM, c->pat + oct); nombre(c->x, 1.9f, c->z, 0xff9ecb, 22, "Santé !"); etincelles(c->x, 1.2f, c->z, HX("#e8a23a"), 6, 1.5f); }
    if (employe("mirabelle") && !P.boude && P.platMira >= 0 && (SV.mira -= dt) <= 0) { SV.mira = 1; for (int i = 0; i < nbFours(); i++) if ((SV.four[i].rec < 0 || brule(i)) && commandeAttend(P.platMira) > 0) { cuire(i, P.platMira); break; } }
}
/* A au fourneau : le geste demandé d'abord, puis ce qui est prêt, ce qui a brûlé, et enfin la commande la plus pressée */
static void fourneauAgir(void) {
    int f = gesteFour(); if (f >= 0) { int g = REC[SV.four[f].rec].geste; if (++SV.four[f].g >= GESTE[g].n) { SV.four[f].soin = 1; nombre(-6.7f + f * 1.25f, 2, -3.9f, 0x9cf08a, 24, "%s", GESTE[g].bien); etincelles(-6.7f + f * 1.25f, 1.3f, -4, HX("#ffd447"), 8, 1.6f); sfx_louche(); } else sfx_move(); return; }
    for (int i = 0; i < nbFours(); i++) if (SV.four[i].rec >= 0 && !brule(i) && SV.four[i].t >= SV.four[i].d && SV.nporte < platsMax()) { int parf = SV.four[i].t - SV.four[i].d < 1.6f; SV.porte[SV.nporte++] = SV.four[i].rec | (parf ? PARFAIT << 8 : 0) | (SV.four[i].soin ? SOIGNE << 8 : 0); if (parf) nombre(H.x, 2, H.z, 0x9cf08a, 24, "Parfait !"); SV.four[i].rec = -1; sfx_item(); return; }
    for (int i = 0; i < nbFours(); i++) if (brule(i)) { SV.four[i].rec = -1; nombre(H.x, 2, H.z, 0xd8c4a0, 20, "À la poubelle !"); sfx_back(); return; }
    for (int i = 0; i < nbFours(); i++) if (SV.four[i].rec < 0) { int best = -1; float bp = 1e9f; for (int k = 0; k < 20; k++) if (SV.c[k].et == 2 || SV.c[k].et == 1) for (int m = 0; m < SV.c[k].ncom; m++) { int r = SV.c[k].com[m]; if (commandeAttend(r) > 0 && SV.c[k].pat < bp) { bp = SV.c[k].pat; best = r; } } if (best >= 0) { cuire(i, best); return; } }
    /* les mains pleines d'un plat que plus personne n'attend : on le jette */
    if (SV.nporte >= platsMax()) for (int p = 0; p < SV.nporte; p++) { int n = 0; for (int k = 0; k < 20; k++) if (SV.c[k].et == 1 || SV.c[k].et == 2) n += veut(&SV.c[k], SV.porte[p] & 255); if (!n) { porteRetirer(p); nombre(H.x, 2, H.z, 0xd8c4a0, 20, "Plus personne n'en veut"); sfx_back(); return; } }
}
/* A pendant le service : donner le plat à qui l'attend, sinon s'occuper du fourneau */
static int bagarrePres(void); static int bagarreCalmer(void);      /* nouveautes.h */
static void chefAgir(void) {
    int servi = 0; for (int k = 0; k < 20 && !servi; k++) { ClientS *c = &SV.c[k]; if (c->et != 2 || hypotf(c->x + .4f - H.x, c->z - H.z) > 1.75f) continue; for (int p = 0; p < SV.nporte; p++) if (veut(c, SV.porte[p] & 255)) { int q = SV.porte[p]; porteRetirer(p); clientServi(c, q & 255, q >> 8); servi = 1; break; } }
    if (!servi && auFourneau()) fourneauAgir();
}
static void serviceMaj(float dt, int action) {
    if (surpriseMaj(dt, action)) action = 0;
    SV.t += dt; SV.prochain -= dt; if (!porteFermee() && SV.prochain <= 0) { clientArrive(); SV.prochain = fmaxf(2.2f, 7.5f - AUB_TABLES * .35f - fminf(P.renom, 200) * .012f) * (.7f + hasard() * .6f) / (1 + (SV.moment >= 0 ? MOM[SV.moment].affluence / 100.f : 0) + decorEffet(DF_AFFLUENCE) / 100.f + (FETE >= 0 ? FET[FETE].affluence / 100.f : 0)) * (orage() ? .4f : 1); }
    int attente = 0; for (int k = 0; k < 20; k++) { ClientS *c = &SV.c[k]; if (!c->et) continue; float tx, tz; tablePos(c->table, &tx, &tz); tx -= .85f; c->t += dt; c->ditT -= dt;
        if (c->et == 1 || c->et == 4) { float gx = c->et == 1 ? tx : -7, gz = c->et == 1 ? tz : 4.9f, dx = gx - c->x, dz = gz - c->z, l = hypotf(dx, dz); if (l < .1f) { if (c->et == 4) c->et = 0; else { c->et = 2; c->x = tx; c->z = tz; c->ang = PI / 2; sfx_client(); if (c->deguise) { COPIE(c->dit, "Je note, je note..."); c->ditT = 4; } } } else { float v = fminf(l, 3.2f * dt); c->x += dx / l * v; c->z += dz / l * v; c->ang = atan2f(dx, dz); } }
        else if (c->et == 2) { c->pat -= dt; if (c->pat < c->patM * .3f && !c->presse) { c->presse = 1; COPIE(c->dit, "C'est long..."); c->ditT = 2.2f; } if (c->pat <= 0) { c->et = 4; if (c->banquet) banquetFini(0); SV.partis++; if (P.renom > 0) P.renom--; nombre(c->x, 1.8f, c->z, 0xff6a5a, 24, "Trop long !"); clientDire(c, HU_DECU); sfx_fache(); } }
        else if (c->et == 3) { c->mange -= dt; if (c->mange <= 0) c->et = 4; } if (c->et) attente = 1; }
    for (int i = 0; i < nbFours(); i++) if (SV.four[i].rec >= 0) { int b0 = brule(i); float av = SV.four[i].t; SV.four[i].t += dt; if (av < SV.four[i].d && SV.four[i].t >= SV.four[i].d) sfx_pret(); if (!b0 && brule(i)) { SV.brules++; nombre(-6.7f + i * 1.25f, 2, -3.9f, 0xff6a5a, 26, "Brûlé !"); sfx_casse(); } if (brule(i) && hasard() < dt * 9) etincelles(-6.7f + i * 1.25f, 1.3f, -4.1f, HX("#5a5460"), 1, .7f); }
    equipeMaj(dt);
    if (action) chefAgir();
    if (A_DEUX) { incarner(1); if (IN.a && !(bagarrePres() && bagarreCalmer())) chefAgir(); incarner(0); }
    /* plus de quoi faire un plat : on le dit une fois. Dès que plus personne ne peut entrer et que la salle est vide, le service se termine, sans attendre le chronomètre (une souris en cuisine finit d'abord sa course) */
    int l[MAX_REC]; if (!SV.vide && !carteListe(l)) { SV.vide = 1; if (SV.t < SV.duree - PORTE_FERME) message(0xffd7a0, "Le garde-manger est vide : ce sont les derniers clients."); }
    if ((porteFermee() && !attente && !(SV.sur == SU_SOURIS && SV.surEt == 1)) || SV.t > SV.duree + 40) { SV.on = 0; SV.fini = 1; P.services++; P.boude = 0; P.renom += SV.servis / 4; chambresNuit(); nouveautesServiceFin(); musique("auberge"); sfx_quete(); sauvegarder(); }
}
