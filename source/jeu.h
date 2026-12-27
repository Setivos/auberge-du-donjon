/* jeu.h — la partie du joueur : or, réserve, équipement, bestiaire, auberge ; ses statistiques ; la sauvegarde (partie.json, une par joueur) */
#pragma once
#include <time.h>
#define MAX_INV 160
typedef struct { Equip e; int plus, neuf, prise; } InvE;      /* prise : la dernière arme portée de sa sorte, celle que la ceinture propose (armes.h) */
static struct {
    int po, niveau, xp, pv, tisanes, renom, etoiles, plat, platQ;     /* plat : la recette mangée avant la descente (−1 : rien) */
    int reserve[MAX_OBJ], sac[MAX_OBJ];                               /* sac : ce qu'on a ramassé pendant la descente */
    InvE inv[MAX_INV]; int ninv, porte[EM_N];
    unsigned char teinte[MAX_TEINTE], recette[MAX_REC], carte[MAX_REC], travaux[20];
    int bete[MAX_MON]; int pitie, jour, descentes, record, recordJour, services, service;      /* service : on peut ouvrir la salle ce soir */
    unsigned char equipe[12]; int platMira, boude;                    /* platMira : la recette confiée à Mirabelle (−1 : aucune) ; boude : elle ne cuisine pas au prochain service */
    unsigned char chOuv[MAX_CHA], chEtat[MAX_CHA], chQui[MAX_CHA], chFait[MAX_CHA], chSoin[MAX_CHA]; int menage[2];      /* les chambres : achetée, CH_…, qui y dort, tâches faites (3 bits), tâches faites par le joueur ; menage : chambres que Colette et Balthazar peuvent encore refaire */
    int cliServis[12], cliCoeurs[12], habitue;                        /* les clients : servis, cœurs (un plat aimé, servi à temps) ; habitue : le plat de l'habitué (−1 : pas encore choisi) */
    int banq[3], banqN, banqAttente;                                  /* le banquet du roi : ses trois plats, combien de services pour les réunir (0 : pas de banquet), services depuis le dernier */
    int quete[12], queteB[12];                                        /* la demande de chaque client : 0 pas encore faite, 1 en cours, 2 rendue ; queteB : monstres déjà vaincus quand il l'a faite */
    int eqXp[12];                                                     /* les services faits par chaque employé */
    int colJour, colVu, colRec;                                       /* le marchand ambulant : sa visite (P.services), ce qu'il a déjà vendu (un bit par ligne), la recette vendue */
    unsigned char decor[MAX_DEC]; int decorMis[DE_N];                 /* le décor acheté ; celui qui est posé, par sorte (−1 : celui d'origine) */
    int ami[MAX_MON], amiInvite, amiN;      /* les monstres apprivoisés : repas servis à chaque espèce ; celui qui vient au donjon (−1 : personne) */
    char enseigne[48], defiCle[32]; int defiJour, defiEtage, defiTues, defiTemps, defiEnvoye;      /* le défi du jour (classement.h) */
    int potObj[MAX_POT], potPousse[MAX_POT], potEau[MAX_POT], recoltes;      /* le potager : ce qui pousse (numéro + 1, 0 : rien), en centièmes de minute, arrosé */
    unsigned id; int tuto, heure;                                     /* heure : celle de l'auberge, en minutes (0 à 1439) */
} P;
static int JOUR_FORCE;
static cJSON *AUTRES;                       /* ce que la partie contient et que cette version ne connaît pas (partie partagée avec une console plus récente) : rendu tel quel */
static void partageNoter(const char *t);     /* partage.h */
/* le jour du donjon : AAAAMMJJ, il change à RG.heure (5 h) */
static int jourDonjon(void) { if (JOUR_FORCE) return JOUR_FORCE; time_t t = time(NULL) - RG.heure * 3600; struct tm *l = localtime(&t); return (l->tm_year + 1900) * 10000 + (l->tm_mon + 1) * 100 + l->tm_mday; }
static int VENTS[4], NVENTS;
/* la fête du jour (−1 : aucune) ; son plat n'est à la carte que pendant ce temps-là */
static int FETE = -1;
static int feteDe(int jour) { int d = jour % 10000; for (int i = 0; i < NFET; i++) if (FET[i].d0 <= FET[i].d1 ? d >= FET[i].d0 && d <= FET[i].d1 : d >= FET[i].d0 || d <= FET[i].d1) return i; return -1; }
static int platDeFete(int r) { return FETE >= 0 && *REC[r].fete && !strcmp(REC[r].fete, FET[FETE].id); }
static void platMirabelle(int prem);      /* menus.h */
static void fetesDuJour(int jour) { FETE = feteDe(jour); for (int r = 0; r < NREC; r++) if (*REC[r].fete) { int la = platDeFete(r); if (la && !P.recette[r]) P.carte[r] = 1; P.recette[r] = la; if (!la) { P.carte[r] = 0; if (P.habitue == r) P.habitue = -1; if (P.platMira == r) { P.platMira = -1; platMirabelle(1); } } } }      /* la fête finie, Mirabelle et l'habitué changent de plat sans se vexer */
static void ventsDuJour(int jour) { unsigned r = djHacher((unsigned)jour * 31u + 5u); NVENTS = 0; while (NVENTS < RG.ventsN && NVENTS < 4 && NVENTS < NVEN) { int v = djEntre(&r, 0, NVEN - 1), deja = 0; for (int i = 0; i < NVENTS; i++) deja |= VENTS[i] == v; if (!deja) VENTS[NVENTS++] = v; } fetesDuJour(jour); }
static int vent(const char *id) { for (int i = 0; i < NVENTS; i++) if (!strcmp(VEN[VENTS[i]].id, id)) return 1; return 0; }
static int travaux(const char *id) { for (int i = 0; i < NTRA; i++) if (!strcmp(TRA[i].id, id)) return P.travaux[i]; return 0; }
/* un employé embauché : la valeur de son métier (auberge.json), 0 s'il n'est pas là */
static int employeNiveau(int i) { int n = 1; for (int k = 0; k < 4 && RE.niv[k] > 0 && P.eqXp[i] >= RE.niv[k]; k++) n++; return n; }
static int employeVal(int i) { return EMP[i].val + (int)(EMP[i].parNiv * (employeNiveau(i) - 1) + .001f); }
static int employe(const char *id) { for (int i = 0; i < NEMP; i++) if (!strcmp(EMP[i].id, id)) return P.equipe[i] ? employeVal(i) : 0; return 0; }
/* le talent d'un employé, dès qu'il a le niveau (reglages_equipe) : sa valeur, 0 sinon */
static int talentLa(int i) { return P.equipe[i] && RE.talent > 0 && *EMP[i].talNom && employeNiveau(i) >= RE.talent; }
static int talent(const char *id) { for (int i = 0; i < NEMP; i++) if (!strcmp(EMP[i].id, id)) return talentLa(i) ? EMP[i].talVal : 0; return 0; }
/* le décor : le modèle d'origine d'une sorte (le premier gratuit), et ce que donnent les modèles posés et les ambiances réunies, en % */
static int decorOrigine(int sorte) { for (int i = 0; i < NDEC; i++) if (DEC[i].sorte == sorte && DEC[i].prix <= 0) return i; return -1; }
static int ambiancePoses(int a) { int n = 0; for (int s = 0; s < DE_N; s++) n += P.decorMis[s] >= 0 && DEC[P.decorMis[s]].amb == a; return n; }
static int decorEffet(int effet) { int n = 0; for (int a = 0; a < NAMB; a++) for (int k = 0; k < 2; k++) if (AMB[a].effet[k] == effet && ambiancePoses(a) >= AMB_SEUIL[k]) n += AMB[a].val[k]; for (int s = 0; s < DE_N; s++) { int i = P.decorMis[s]; if (i >= 0 && DEC[i].effet == effet) n += DEC[i].val; } return n; }
enum { CH_PROPRE, CH_OCCUPEE, CH_SALE }; static const char *CH_ID[3] = {"propre", "occupee", "sale"};
static const char *CLIENT_ID[12] = {"habitue", "famille", "aventurier", "critique", "princesse", "fantome", "marchand", "sorciere", "monstre-timide", "troupe", "chat", "roi"};
static int chambreOuverte(int i) { return P.chOuv[i] || (CHA[i].prix <= 0 && travaux(CHA[i].travaux)); }
static int chambresOuvertes(void) { int n = 0; for (int i = 0; i < NCHA; i++) n += chambreOuverte(i); return n; }
static int nuitPrix(int i) { return CHA[i].nuit * (100 + (P.chSoin[i] >= 3 ? CHR.soin : 0) + decorEffet(DF_NUIT) + talent("colette")) / 100; }      /* ce que paie un client pour sa nuit */
static int MATIN_OR, MATIN_N; static struct { int n, type[MAX_CHA]; } MATINAUX;      /* MATINAUX : ceux qui viennent de payer et descendent déjeuner (journee.h) */
/* le matin : les clients paient et s'en vont ; l'équipe du ménage est reposée */
/* le potager pousse avec l'horloge : minute par minute, plus vite s'il est arrosé, et chaque culture à son heure. L'eau sèche au lever, puis Lison repasse. */
static int cultureDe(int obj) { for (int i = 0; i < NCUL; i++) if (CUL[i].objet == obj) return i; return -1; }
static int potCulture(int i) { return P.potObj[i] > 0 ? cultureDe(P.potObj[i] - 1) : -1; }
static int cultureOuverte(int c) { Objet *o = &OBJ[CUL[c].objet]; int m = monstreDe(o->source); return m < 0 || P.bete[m] > 0; }
static int potPas(int c, int h, int eau) { int jour = h >= POT.jour0 * 60 && h < POT.jour1 * 60; return CUL[c].quand == 1 && !jour ? 0 : CUL[c].quand == 2 && jour ? 0 : 100 + (eau ? POT.eau : 0); }
static void potagerAvancer(int minutes) {
    int h = P.heure; for (int m = 0; m < minutes; m++) { for (int i = 0; i < POT.parcelles; i++) { int c = potCulture(i); if (c >= 0 && P.potPousse[i] < CUL[c].heures * 6000) P.potPousse[i] += potPas(c, h, P.potEau[i]); } h = (h + 1) % 1440; if (h == RJ.lever * 60) for (int i = 0; i < POT.parcelles; i++) P.potEau[i] = employe("lison") && P.potObj[i]; }
}
static void chambresMatin(void) { potagerAvancer((RJ.lever * 60 - P.heure + 1440) % 1440); P.heure = RJ.lever * 60; MATIN_OR = MATIN_N = 0; for (int i = 0; i < NCHA; i++) if (P.chEtat[i] == CH_OCCUPEE) { if (MATINAUX.n < MAX_CHA) MATINAUX.type[MATINAUX.n++] = P.chQui[i] % 12; MATIN_N++; MATIN_OR += nuitPrix(i); P.chEtat[i] = CH_SALE; P.chFait[i] = P.chSoin[i] = 0; } P.po += MATIN_OR; if (MATIN_N) P.renom += talent("balthazar"); P.menage[0] = employe("colette"); P.menage[1] = employe("balthazar"); }
static int panoplieMax(void) { int n = employe("fanette"); return n ? (n < 2 ? 2 : n > 3 ? 3 : n) : 3; }      /* combien de pièces pour une panoplie complète */
static int LISON_OBJ = -1;

/* ---- les statistiques : tout ce que donnent l'équipement, les affixes, les panoplies et le plat, additionné par nom d'effet ---- */
static struct Sta { char k[24]; float v; } STAS[2][90], *STA = STAS[0], *STA2 = STAS[1]; static int NSTA, NSTA2;      /* les « 2 » : ceux de l'autre joueur, à deux (duo.h) */
static struct Stats { float atq, def, pvMax, crit, vite, marche, vol, roulade; int fam, coup, sac; } S, S2;
static int PV2, PORTE_2[EM_N] = {-1, -1, -1, -1, -1}, SUIT2 = -1, STATS_VIEUX, TENUE_VIEUX;      /* PORTE_2 : ce que porte le joueur 2 ; SUIT2 : un bit par emplacement où il met la même chose que le premier (jamais l'arme) ; …_VIEUX : l'équipement a changé, à refaire pour lui aussi */
#define ARME2 PORTE_2[EM_ARME]
static void incarner(int q);
static void joueur2Neuf(void) { for (int e = 0; e < EM_N; e++) PORTE_2[e] = -1; SUIT2 = -1; allureOrigine(); }
static void staPlus(const char *k, float v) { for (int i = 0; i < NSTA; i++) if (!strcmp(STA[i].k, k)) { STA[i].v += v; return; } if (NSTA < 90) { COPIE(STA[NSTA].k, k); STA[NSTA++].v = v; } }
static float st(const char *k) { for (int i = 0; i < NSTA; i++) if (!strcmp(STA[i].k, k)) return STA[i].v; return 0; }
static InvE *porteE(int em) { return P.porte[em] >= 0 && P.porte[em] < P.ninv ? &P.inv[P.porte[em]] : NULL; }
static float puissance(const InvE *i) { return RAR[i->e.rarete].puis * (1 + .06f * i->plus); }
static int panoplieN(int k) { int n = 0; for (int m = 0; m < 3; m++) for (int e = 0; e < EM_N; e++) if (porteE(e) && porteE(e)->e.piece == PAN[k].p[m]) n++; return n; }
/* deux armes de même sorte : même famille et même façon de frapper */
static int armeMemeSorte(const InvE *a, const InvE *b) { const Piece *p = &PIE[a->e.piece], *q = &PIE[b->e.piece]; return p->em == EM_ARME && q->em == EM_ARME && p->fam == q->fam && p->coup == q->coup; }
static void armeNoter(void) { InvE *a = porteE(EM_ARME); if (!a || a->prise) return; for (int i = 0; i < P.ninv; i++) if (armeMemeSorte(&P.inv[i], a)) P.inv[i].prise = 0; a->prise = 1; }
static void statsCalculer(void) {
    STATS_VIEUX = 1; if (!QUI) armeNoter();
    NSTA = 0; float a = 6 + P.niveau, d = 0; S.fam = FM_COUTEAU; S.coup = CO_TRANCHANT;
    for (int e = 0; e < EM_N; e++) { InvE *i = porteE(e); if (!i) continue; const Piece *p = &PIE[i->e.piece]; a += p->atq * puissance(i); d += p->def * puissance(i);
        staPlus(p->pouvoir, p->val); for (int k = 0; k < 4; k++) if (i->e.aff[k] >= 0) staPlus(AFF[i->e.aff[k]].effet, i->e.val[k]); if (e == EM_ARME) { S.fam = p->fam < 0 ? 0 : p->fam; S.coup = p->coup; } }
    for (int k = 0; k < NPAN; k++) { int n = panoplieN(k); if (n >= 2) staPlus(PAN[k].k2, PAN[k].v2); if (n >= panoplieMax()) staPlus(PAN[k].k3, PAN[k].v3); }
    if (P.plat >= 0) { float q = 1 + st("plats") / 100 + st("duree-plats%") / 100; staPlus(REC[P.plat].effet, REC[P.plat].val * q); }
    if (travaux("trophees")) { int n = 0; for (int i = 0; i < NMON; i++) n += P.bete[i] >= 10; staPlus("atq%", n); } if (travaux("etoile")) staPlus("pourboire", 50); for (int e = 1; e < DF_N; e++) if (DF_STAT[e] && decorEffet(e)) staPlus(DF_STAT[e], decorEffet(e));
    if (talent("fanette")) staPlus("def%", talent("fanette")); if (talent("baptiste")) staPlus("atq%", talent("baptiste")); if (talent("plume")) staPlus("chance-butin%", talent("plume"));
    float t = st("tout%");
    S.atq = a * (1 + (st("atq%") + st("atq") + t) / 100); S.def = d * (1 + (st("def%") + t) / 100); S.pvMax = floorf((RG.pvBase + RG.pvNiv * (P.niveau - 1)) * (1 + (st("pv%") + st("pv") + t + (travaux("bains") ? 10 : 0)) / 100));
    S.crit = (RG.critBase + st("critique%") + st("critique") + t) * (vent("grosses-tetes") ? 2 : 1); S.vite = 1 + (st("vite") + st("vitesse%")) / 100; S.marche = 4.6f * (1 + (st("vitesse") + st("vitesse%") + t) / 100);
    S.vol = st("vol") + st("vol-vie%"); S.roulade = 1 + (st("roulade") + st("roulade%")) / 100; S.sac = RG.sac + (int)st("sac") + employe("plume");
    if (P.pv > S.pvMax) P.pv = (int)S.pvMax;
}
static int xpPour(int n) { return 40 + n * n * 14; }
static int sacCases(void) { int n = 0; for (int i = 0; i < NOBJ; i++) n += P.sac[i] > 0; return n; }
static int invAjouter(Equip e) { if (e.piece < 0) return -1; if (P.ninv >= MAX_INV) return -1; InvE i = {e, 0, 1, 0}; P.inv[P.ninv] = i; return P.ninv++; }
static void invRetirer(int k) { for (int e = 0; e < EM_N; e++) { if (P.porte[e] == k) P.porte[e] = -1; else if (P.porte[e] > k) P.porte[e]--; } for (int e = 0; e < EM_N; e++) if (PORTE_2[e] == k) { PORTE_2[e] = -1; SUIT2 |= 1 << e; } else if (PORTE_2[e] > k) PORTE_2[e]--; for (int i = k; i < P.ninv - 1; i++) P.inv[i] = P.inv[i + 1]; P.ninv--; }
static int prixEquip(const InvE *i) { return (int)((8 + PIE[i->e.piece].niv * 4) * (1 + i->e.rarete * 1.1f) * (1 + .2f * i->plus)); }
static int prixVente(const InvE *i) { return (int)fmaxf(1, prixEquip(i) * RG.mVente * (1 + employe("baptiste") / 100.f)); }
static int prixPlus(const InvE *i) { return (int)(fmaxf(.1f, 1 - employe("baptiste") / 100.f) * (20 + PIE[i->e.piece].niv * 9) * (1 + i->plus * .7f) * (1 + i->e.rarete * .4f)); }
static int teinteGagner(const char *obt) { int n = 0; for (int i = 0; i < NTEI; i++) if (!P.teinte[i] && !strcmp(TEI[i].obt, obt)) { P.teinte[i] = 1; n = i + 1; } return n; }
static int recettePossible(int r, const int *stock) { int n = 99; for (int k = 0; k < REC[r].n; k++) { int q = stock[REC[r].ing[k]] / REC[r].qte[k]; if (q < n) n = q; } return n; }

static void partieNouvelle(void) {
    cJSON_Delete(AUTRES); AUTRES = NULL; joueur2Neuf();
    memset(&P, 0, sizeof P); P.niveau = 1; P.po = 60; P.tisanes = 3; P.plat = P.platMira = P.habitue = P.colRec = -1; P.service = 1; for (int s = 0; s < DE_N; s++) P.decorMis[s] = -1; P.amiInvite = -1; P.heure = RJ.lever * 60; MATINAUX.n = 0; P.id = AUTOTEST ? 4242 : (unsigned)time(NULL) ^ (unsigned)SDL_GetPerformanceCounter(); for (int e = 0; e < EM_N; e++) P.porte[e] = -1;
    static const char *D[] = {"couteau-d-office", "toque-de-commis", "tablier-de-commis", "sabots-de-cuisine", "rouleau-a-patisserie"};
    for (int k = 0; k < 5; k++) { int p = pieceDe(D[k]); if (p < 0) continue; Equip e; memset(&e, 0, sizeof e); e.piece = p; for (int m = 0; m < 4; m++) e.aff[m] = -1; for (int m = 0; m < 3; m++) e.teinte[m] = PIE[p].teinte[m]; int i = invAjouter(e); P.inv[i].neuf = 0; if (k < 4) P.porte[PIE[p].em] = i; }
    teinteGagner("départ"); static const char *R[] = {"tartine-de-cave", "pain-perdu", "soupe-a-l-ail", "raclette", "cidre-chaud"}; for (int k = 0; k < 5; k++) { int r = recetteDe(R[k]); if (r >= 0) P.recette[r] = P.carte[r] = 1; }
    static const char *O[] = {"mie-dure", "fromage-fondant", "gousse-pale", "legumes", "oeuf", "lait", "herbes"}; for (int k = 0; k < 7; k++) { int o = objetDe(O[k]); if (o >= 0) P.reserve[o] = 4; }
    statsCalculer(); P.pv = (int)S.pvMax;
}
/* une console au contenu plus ancien ne connaît pas tout (une chambre, un employé, des travaux) : elle le rend tel quel dans la partie */
static int connu(const char *cle, const char *id) { if (!strcmp(cle, "chambres")) { for (int i = 0; i < NCHA; i++) if (!strcmp(CHA[i].id, id)) return 1; } else if (!strcmp(cle, "equipe")) { for (int i = 0; i < NEMP; i++) if (!strcmp(EMP[i].id, id)) return 1; } else if (!strcmp(cle, "decor")) { for (int i = 0; i < NDEC; i++) if (!strcmp(DEC[i].id, id)) return 1; } else for (int i = 0; i < NTRA; i++) if (!strcmp(TRA[i].id, id)) return 1; return 0; }
static void inconnusGarder(cJSON *j, const char *cle) { cJSON *x, *a = cJSON_GetObjectItem(j, cle); cJSON_ArrayForEach(x, cJSON_GetObjectItem(AUTRES, cle)) { const char *id = x->valuestring ? x->valuestring : jstr(x, "id", ""); if (*id && !connu(cle, id)) cJSON_AddItemToArray(a, cJSON_Duplicate(x, 1)); } }
/* chaque joueur de la console a sa partie (joueurs.h) : le premier garde les noms d'origine (partie.json), les autres ont leur numéro (partie-2.json) */
#define MAX_JOUEURS 6
static int JOUEUR;      /* qui joue : 0 à MAX_JOUEURS − 1 */
static const char *fichierDe(int j, const char *nom) { static SDL_atomic_t tour; static char b[8][40]; char *f = b[SDL_AtomicAdd(&tour, 1) & 7]; if (j) snprintf(f, sizeof b[0], "%s-%d.json", nom, j + 1); else snprintf(f, sizeof b[0], "%s.json", nom); return f; }
static const char *fichier(const char *nom) { return fichierDe(JOUEUR, nom); }
/* la partie d'un joueur ; si le jeu a été coupé au moment de remplacer le fichier, la nouvelle est encore dans le .tmp */
static cJSON *partieLire(int joueur) {
    const char *f = fichierDe(joueur, "partie"); char *t = lireDonnee(f), n[60]; cJSON *j = t ? cJSON_Parse(t) : NULL; if (j) { free(t); return j; }
    if (t && *t) { SDL_Log("%s est illisible, gardé à part", f); ecrireDonnee(fichierDe(joueur, "partie-abimee"), t); } free(t); snprintf(n, sizeof n, "%s.tmp", f); t = lireDonnee(n); j = t ? cJSON_Parse(t) : NULL; free(t); return j;
}
/* la sauvegarde garde les identifiants, jamais les numéros : le contenu peut changer dans l'admin sans casser les parties */
static void partieEcrire(void) {
    cJSON *j = cJSON_CreateObject(), *a; 
#define N(k) cJSON_AddNumberToObject(j, #k, P.k)
    N(po); N(niveau); N(xp); N(pv); N(tisanes); N(renom); N(pitie); N(jour); N(descentes); N(record); N(recordJour); N(services); N(service); N(tuto); N(boude); N(heure);
#undef N
    cJSON_AddNumberToObject(j, "id", P.id); if (P.plat >= 0) cJSON_AddStringToObject(j, "plat", REC[P.plat].id); if (P.platMira >= 0) cJSON_AddStringToObject(j, "platMira", REC[P.platMira].id); if (P.habitue >= 0) cJSON_AddStringToObject(j, "habitue", REC[P.habitue].id);
    a = cJSON_AddObjectToObject(j, "clients"); for (int i = 0; i < 12; i++) if (P.cliServis[i]) { cJSON *o = cJSON_AddObjectToObject(a, CLIENT_ID[i]); cJSON_AddNumberToObject(o, "servis", P.cliServis[i]); cJSON_AddNumberToObject(o, "coeurs", P.cliCoeurs[i]); }
    a = cJSON_AddObjectToObject(j, "reserve"); for (int i = 0; i < NOBJ; i++) if (P.reserve[i]) cJSON_AddNumberToObject(a, OBJ[i].id, P.reserve[i]);
    a = cJSON_AddObjectToObject(j, "bestiaire"); for (int i = 0; i < NMON; i++) if (P.bete[i]) cJSON_AddNumberToObject(a, MON[i].id, P.bete[i]);
    a = cJSON_AddArrayToObject(j, "teintes"); for (int i = 0; i < NTEI; i++) if (P.teinte[i]) cJSON_AddItemToArray(a, cJSON_CreateString(TEI[i].id));
    a = cJSON_AddArrayToObject(j, "recettes"); for (int i = 0; i < NREC; i++) if (P.recette[i]) cJSON_AddItemToArray(a, cJSON_CreateString(REC[i].id));
    a = cJSON_AddArrayToObject(j, "carte"); for (int i = 0; i < NREC; i++) if (P.carte[i]) cJSON_AddItemToArray(a, cJSON_CreateString(REC[i].id));
    a = cJSON_AddArrayToObject(j, "travaux"); for (int i = 0; i < NTRA; i++) if (P.travaux[i]) cJSON_AddItemToArray(a, cJSON_CreateString(TRA[i].id));
    a = cJSON_AddArrayToObject(j, "equipe"); for (int i = 0; i < NEMP; i++) if (P.equipe[i]) cJSON_AddItemToArray(a, cJSON_CreateString(EMP[i].id));
    a = cJSON_AddArrayToObject(j, "chambres"); for (int i = 0; i < NCHA; i++) if (P.chOuv[i] || P.chEtat[i] || P.chSoin[i]) { cJSON *o = cJSON_CreateObject(); cJSON_AddStringToObject(o, "id", CHA[i].id); if (P.chOuv[i]) cJSON_AddTrueToObject(o, "ouverte"); cJSON_AddStringToObject(o, "etat", CH_ID[P.chEtat[i]]); if (P.chEtat[i] == CH_OCCUPEE) cJSON_AddStringToObject(o, "client", CLIENT_ID[P.chQui[i] % 12]); cJSON_AddNumberToObject(o, "fait", P.chFait[i]); cJSON_AddNumberToObject(o, "soin", P.chSoin[i]); cJSON_AddItemToArray(a, o); }
    a = cJSON_AddArrayToObject(j, "decor"); for (int i = 0; i < NDEC; i++) if (P.decor[i]) cJSON_AddItemToArray(a, cJSON_CreateString(DEC[i].id));
    a = cJSON_AddObjectToObject(j, "decorMis"); for (int s = 0; s < DE_N; s++) { const char *q = P.decorMis[s] >= 0 ? DEC[P.decorMis[s]].id : jstr(cJSON_GetObjectItem(AUTRES, "decorMis"), DE_ID[s], ""); if (*q) cJSON_AddStringToObject(a, DE_ID[s], q); } { cJSON *x; cJSON_ArrayForEach(x, cJSON_GetObjectItem(AUTRES, "decorMis")) if (dansListe(x->string, DE_ID, DE_N, -1) < 0) cJSON_AddItemToObject(a, x->string, cJSON_Duplicate(x, 1)); }      /* (un modèle que cette console ne connaît pas reste posé chez l'autre) */
    a = cJSON_AddObjectToObject(j, "amis"); for (int i = 0; i < NMON; i++) if (P.ami[i]) cJSON_AddNumberToObject(a, MON[i].id, P.ami[i]); { cJSON *k; cJSON_ArrayForEach(k, cJSON_GetObjectItem(AUTRES, "amis")) if (monstreDe(k->string) < 0) cJSON_AddItemToObject(a, k->string, cJSON_Duplicate(k, 1)); } cJSON_AddStringToObject(j, "amiInvite", P.amiInvite >= 0 ? MON[P.amiInvite].id : ""); cJSON_AddNumberToObject(j, "amiN", P.amiN);
    if (P.enseigne[0]) cJSON_AddStringToObject(j, "enseigne", P.enseigne); if (P.defiCle[0]) { cJSON_AddStringToObject(j, "defiCle", P.defiCle); a = cJSON_AddObjectToObject(j, "defi"); cJSON_AddNumberToObject(a, "jour", P.defiJour); cJSON_AddNumberToObject(a, "etage", P.defiEtage); cJSON_AddNumberToObject(a, "tues", P.defiTues); cJSON_AddNumberToObject(a, "temps", P.defiTemps); cJSON_AddNumberToObject(a, "envoye", P.defiEnvoye); }
    a = cJSON_AddArrayToObject(j, "potager"); for (int i = 0; i < MAX_POT; i++) { const cJSON *av = cJSON_GetArrayItem(cJSON_GetObjectItem(AUTRES, "potager"), i); const char *q = jstr(av, "objet", ""); if (P.potObj[i] <= 0 && *q && objetDe(q) < 0) { cJSON_AddItemToArray(a, cJSON_Duplicate(av, 1)); continue; }      /* (une plante d'un contenu plus récent) */
        cJSON *k = cJSON_CreateObject(); if (P.potObj[i] > 0) { cJSON_AddStringToObject(k, "objet", OBJ[P.potObj[i] - 1].id); cJSON_AddNumberToObject(k, "pousse", P.potPousse[i]); cJSON_AddNumberToObject(k, "eau", P.potEau[i]); } cJSON_AddItemToArray(a, k); }
    cJSON_AddNumberToObject(j, "recoltes", P.recoltes);
    a = cJSON_AddArrayToObject(j, "menage"); for (int k = 0; k < 2; k++) cJSON_AddItemToArray(a, cJSON_CreateNumber(P.menage[k]));
    a = cJSON_AddArrayToObject(j, "equipement"); for (int i = 0; i < P.ninv; i++) { InvE *v = &P.inv[i]; cJSON *o = cJSON_CreateObject(), *q; cJSON_AddStringToObject(o, "id", PIE[v->e.piece].id); cJSON_AddStringToObject(o, "rarete", RAR[v->e.rarete].id); cJSON_AddNumberToObject(o, "plus", v->plus); if (v->neuf) cJSON_AddTrueToObject(o, "neuf"); if (v->prise) cJSON_AddTrueToObject(o, "prise");
        q = cJSON_AddObjectToObject(o, "affixes"); for (int k = 0; k < 4; k++) if (v->e.aff[k] >= 0) cJSON_AddNumberToObject(q, AFF[v->e.aff[k]].id, v->e.val[k]); q = cJSON_AddArrayToObject(o, "teintes"); for (int k = 0; k < 3; k++) cJSON_AddItemToArray(q, cJSON_CreateString(TEI[v->e.teinte[k]].id));
        for (int e = 0; e < EM_N; e++) { if (P.porte[e] == i) cJSON_AddTrueToObject(o, "porte"); if (PORTE_2[e] == i && (e == EM_ARME || !(SUIT2 >> e & 1))) cJSON_AddTrueToObject(o, "porte2"); } cJSON_AddItemToArray(a, o); }
    { int nu = 0; for (int e = 1; e < EM_N; e++) nu |= PORTE_2[e] < 0 && !(SUIT2 >> e & 1); if (nu || allureChoisie()) {      /* le joueur 2 : son corps, et là où il a choisi de ne rien mettre */
        a = cJSON_AddObjectToObject(j, "joueur2"); cJSON *q = cJSON_AddObjectToObject(a, "allure"); for (int k = 0; k < AL_N; k++) cJSON_AddStringToObject(q, AL_ID[k], AL[k][ALLURE2[k]].id); q = cJSON_AddArrayToObject(a, "sans"); for (int e = 1; e < EM_N; e++) if (PORTE_2[e] < 0 && !(SUIT2 >> e & 1)) cJSON_AddItemToArray(q, cJSON_CreateString(EM_ID[e])); } }
    a = cJSON_AddObjectToObject(j, "banquet"); cJSON_AddNumberToObject(a, "reste", P.banqN); cJSON_AddNumberToObject(a, "attente", P.banqAttente); if (P.banqN) { cJSON *q = cJSON_AddArrayToObject(a, "plats"); for (int k = 0; k < 3; k++) cJSON_AddItemToArray(q, cJSON_CreateString(REC[P.banq[k]].id)); }
    a = cJSON_AddObjectToObject(j, "demandes"); for (int i = 0; i < 12; i++) if (P.quete[i]) { cJSON *o = cJSON_AddObjectToObject(a, CLIENT_ID[i]); cJSON_AddNumberToObject(o, "etat", P.quete[i]); cJSON_AddNumberToObject(o, "avant", P.queteB[i]); }
    a = cJSON_AddObjectToObject(j, "metier"); for (int i = 0; i < NEMP; i++) if (P.eqXp[i]) cJSON_AddNumberToObject(a, EMP[i].id, P.eqXp[i]); { cJSON *x; cJSON_ArrayForEach(x, cJSON_GetObjectItem(AUTRES, "metier")) if (!connu("equipe", x->string)) cJSON_AddItemToObject(a, x->string, cJSON_Duplicate(x, 1)); }
    a = cJSON_AddObjectToObject(j, "ambulant"); cJSON_AddNumberToObject(a, "visite", P.colJour); cJSON_AddNumberToObject(a, "vendu", P.colVu); if (P.colRec >= 0) cJSON_AddStringToObject(a, "recette", REC[P.colRec].id);
    if (AUTRES) { inconnusGarder(j, "travaux"); inconnusGarder(j, "equipe"); inconnusGarder(j, "chambres"); inconnusGarder(j, "decor"); }
    if (AUTRES) for (cJSON *x = AUTRES->child; x; x = x->next) if (!cJSON_GetObjectItem(j, x->string)) cJSON_AddItemToObject(j, x->string, cJSON_Duplicate(x, 1));
    char *t = cJSON_Print(j); if (t) { if (!ecrireDonnee(fichier("partie"), t)) SDL_Log("sauvegarde impossible"); partageNoter(t); free(t); } cJSON_Delete(j);
}
static void sauvegarder(void) { int q = QUI; incarner(0); partieEcrire(); incarner(q); }      /* (toujours la vie et l'arme du premier) */
static int partieCharger(void) {
    cJSON *j = partieLire(JOUEUR), *a, *o; if (!j) return 0;
    joueur2Neuf(); a = cJSON_GetObjectItem(j, "joueur2"); for (int k = 0; k < AL_N; k++) { int v = allureDe(k, jstr(cJSON_GetObjectItem(a, "allure"), AL_ID[k], "")); if (v >= 0) ALLURE2[k] = v; } cJSON_ArrayForEach(o, cJSON_GetObjectItem(a, "sans")) for (int e = 1; e < EM_N; e++) if (o->valuestring && !strcmp(EM_ID[e], o->valuestring)) SUIT2 &= ~(1 << e);
    memset(&P, 0, sizeof P); P.plat = recetteDe(jstr(j, "plat", "")); P.platMira = recetteDe(jstr(j, "platMira", "")); P.habitue = recetteDe(jstr(j, "habitue", "")); for (int i = 0; i < 12; i++) { o = cJSON_GetObjectItem(cJSON_GetObjectItem(j, "clients"), CLIENT_ID[i]); P.cliServis[i] = (int)jnum(o, "servis", 0); P.cliCoeurs[i] = (int)jnum(o, "coeurs", 0); } for (int e = 0; e < EM_N; e++) P.porte[e] = -1;
#define N(k, d) P.k = (int)jnum(j, #k, d)
    N(po, 0); N(niveau, 1); N(xp, 0); N(pv, 100); N(tisanes, 3); N(renom, 0); N(pitie, 0); N(jour, 0); N(descentes, 0); N(record, 0); N(recordJour, 0); N(services, 0); N(service, 1); N(tuto, 0); N(boude, 0); N(heure, RJ.lever * 60); P.heure = ((P.heure % 1440) + 1440) % 1440; MATINAUX.n = 0;
#undef N
    a = cJSON_GetObjectItem(j, "id"); P.id = a ? (unsigned)a->valuedouble : 1;
    cJSON_ArrayForEach(o, cJSON_GetObjectItem(j, "reserve")) { int i = objetDe(o->string); if (i >= 0) P.reserve[i] = o->valueint; }
    cJSON_ArrayForEach(o, cJSON_GetObjectItem(j, "bestiaire")) { int i = monstreDe(o->string); if (i >= 0) P.bete[i] = o->valueint; }
    cJSON_ArrayForEach(o, cJSON_GetObjectItem(j, "teintes")) { int i = teinteDe(o->valuestring); if (i >= 0) P.teinte[i] = 1; }
    cJSON_ArrayForEach(o, cJSON_GetObjectItem(j, "recettes")) { int i = recetteDe(o->valuestring); if (i >= 0) P.recette[i] = 1; }
    cJSON_ArrayForEach(o, cJSON_GetObjectItem(j, "carte")) { int i = recetteDe(o->valuestring); if (i >= 0) P.carte[i] = 1; }
    cJSON_ArrayForEach(o, cJSON_GetObjectItem(j, "travaux")) for (int i = 0; i < NTRA; i++) if (!strcmp(TRA[i].id, o->valuestring)) P.travaux[i] = 1;
    cJSON_ArrayForEach(o, cJSON_GetObjectItem(j, "decor")) for (int i = 0; i < NDEC; i++) if (!strcmp(DEC[i].id, o->valuestring ? o->valuestring : "")) P.decor[i] = 1;
    cJSON_ArrayForEach(o, cJSON_GetObjectItem(j, "amis")) { int i = monstreDe(o->string); if (i >= 0 && o->valueint > 0) P.ami[i] = o->valueint; } P.amiInvite = monstreDe(jstr(j, "amiInvite", "")); P.amiN = (int)jnum(j, "amiN", 0);
    COPIE(P.enseigne, jstr(j, "enseigne", "")); COPIE(P.defiCle, jstr(j, "defiCle", "")); a = cJSON_GetObjectItem(j, "defi"); P.defiJour = (int)jnum(a, "jour", 0); P.defiEtage = (int)jnum(a, "etage", 0); P.defiTues = (int)jnum(a, "tues", 0); P.defiTemps = (int)jnum(a, "temps", 0); P.defiEnvoye = (int)jnum(a, "envoye", 0);
    P.recoltes = (int)jnum(j, "recoltes", 0); for (int i = 0; i < MAX_POT; i++) { const cJSON *k = cJSON_GetArrayItem(cJSON_GetObjectItem(j, "potager"), i); P.potObj[i] = objetDe(jstr(k, "objet", "")) + 1; if (P.potObj[i]) { P.potPousse[i] = (int)jnum(k, "pousse", 0); if (P.potPousse[i] < 0) P.potPousse[i] = 0; P.potEau[i] = jnum(k, "eau", 0) > 0; } }
    for (int s = 0; s < DE_N; s++) { const char *q = jstr(cJSON_GetObjectItem(j, "decorMis"), DE_ID[s], "?"); P.decorMis[s] = -1; for (int i = 0; i < NDEC; i++) if (DEC[i].sorte == s && !strcmp(DEC[i].id, q)) P.decorMis[s] = i; }
    cJSON_ArrayForEach(o, cJSON_GetObjectItem(j, "equipe")) for (int i = 0; i < NEMP; i++) if (!strcmp(EMP[i].id, o->valuestring)) P.equipe[i] = 1;
    cJSON_ArrayForEach(o, cJSON_GetObjectItem(j, "chambres")) for (int i = 0; i < NCHA; i++) if (!strcmp(CHA[i].id, jstr(o, "id", ""))) { P.chOuv[i] = cJSON_IsTrue(cJSON_GetObjectItem(o, "ouverte")); for (int k = 0; k < 3; k++) if (!strcmp(CH_ID[k], jstr(o, "etat", ""))) P.chEtat[i] = k; for (int k = 0; k < 12; k++) if (!strcmp(CLIENT_ID[k], jstr(o, "client", ""))) P.chQui[i] = k; P.chFait[i] = (int)jnum(o, "fait", 0) & 7; P.chSoin[i] = (int)jnum(o, "soin", 0) & 3; }
    a = cJSON_GetObjectItem(j, "banquet"); P.banqN = (int)jnum(a, "reste", 0); P.banqAttente = (int)jnum(a, "attente", 0); for (int k = 0; k < 3; k++) { P.banq[k] = recetteDe(cJSON_GetStringValue(cJSON_GetArrayItem(cJSON_GetObjectItem(a, "plats"), k))); if (P.banq[k] < 0) P.banqN = 0; }
    for (int i = 0; i < 12; i++) { o = cJSON_GetObjectItem(cJSON_GetObjectItem(j, "demandes"), CLIENT_ID[i]); P.quete[i] = (int)jnum(o, "etat", 0); P.queteB[i] = (int)jnum(o, "avant", 0); if (P.quete[i] == 2 && i < NCLI && CLI[i].qRec >= 0) P.recette[CLI[i].qRec] = 1; }      /* (une console au contenu plus ancien a pu perdre la recette) */
    for (int i = 0; i < NEMP; i++) P.eqXp[i] = (int)jnum(cJSON_GetObjectItem(j, "metier"), EMP[i].id, 0);
    a = cJSON_GetObjectItem(j, "ambulant"); P.colJour = (int)jnum(a, "visite", 0); P.colVu = (int)jnum(a, "vendu", 0); P.colRec = recetteDe(jstr(a, "recette", ""));
    a = cJSON_GetObjectItem(j, "menage"); for (int k = 0; k < 2; k++) { o = cJSON_GetArrayItem(a, k); P.menage[k] = o ? o->valueint : 0; }
    cJSON_ArrayForEach(o, cJSON_GetObjectItem(j, "equipement")) { int p = pieceDe(jstr(o, "id", "")); if (p < 0 || P.ninv >= MAX_INV) continue; InvE v; memset(&v, 0, sizeof v); v.e.piece = p; v.e.rarete = rareteDe(jstr(o, "rarete", "")); v.plus = (int)jnum(o, "plus", 0); v.neuf = cJSON_IsTrue(cJSON_GetObjectItem(o, "neuf")); v.prise = cJSON_IsTrue(cJSON_GetObjectItem(o, "prise")); int k = 0; for (int m = 0; m < 4; m++) v.e.aff[m] = -1;
        cJSON *q; cJSON_ArrayForEach(q, cJSON_GetObjectItem(o, "affixes")) { int af = affixeDe(q->string); if (af >= 0 && k < 4) { v.e.aff[k] = af; v.e.val[k++] = q->valueint; } } for (int m = 0; m < 3; m++) { int te = teinteDe(cJSON_GetStringValue(cJSON_GetArrayItem(cJSON_GetObjectItem(o, "teintes"), m))); v.e.teinte[m] = te >= 0 ? te : PIE[p].teinte[m]; }
        if (cJSON_IsTrue(cJSON_GetObjectItem(o, "porte"))) P.porte[PIE[p].em] = P.ninv; if (cJSON_IsTrue(cJSON_GetObjectItem(o, "porte2"))) { PORTE_2[PIE[p].em] = P.ninv; SUIT2 &= ~(1 << PIE[p].em); } P.inv[P.ninv++] = v; }
    cJSON_Delete(AUTRES); AUTRES = j; cJSON_DeleteItemFromObject(j, "plat"); cJSON_DeleteItemFromObject(j, "platMira"); cJSON_DeleteItemFromObject(j, "habitue"); cJSON_DeleteItemFromObject(j, "joueur2");      /* (les seules clés connues qui peuvent manquer) */
    teinteGagner("départ"); statsCalculer(); if (P.pv < 1) P.pv = (int)S.pvMax; return 1;
}
/* un nouveau jour : le donjon se renouvelle, le potager donne, la vie revient */
static int jourVerifier(void) {
    int j = jourDonjon(); ventsDuJour(j); if (P.jour == j) return 0;
    int avant = P.jour; P.jour = j; potagerAvancer(1440); P.heure = RJ.lever * 60; P.descentes = 0; P.recordJour = 0; P.service = 1; statsCalculer(); P.pv = (int)S.pvMax; if (P.tisanes < (travaux("cellier") ? 6 : 3)) P.tisanes = travaux("cellier") ? 6 : 3;
    if (travaux("potager")) { int l = objetDe("legumes"), h = objetDe("herbes"); if (l >= 0) P.reserve[l] += 5; if (h >= 0) P.reserve[h] += 3; } if (NCHA) { int o = MATIN_OR, n = MATIN_N; chambresMatin(); MATIN_OR += o; MATIN_N += n; } else if (travaux("chambres-1")) P.po += 40 + P.renom * 2;      /* (un contenu d'avant les chambres) */
    LISON_OBJ = -1; if (employe("lison")) { int l[MAX_OBJ], n = 0; for (int i = 0; i < NOBJ; i++) { int m = strcmp(OBJ[i].genre, "ingredient") ? -1 : monstreDe(OBJ[i].source); if (m >= 0 && P.bete[m] && !MON[m].boss) l[n++] = i; } unsigned r = djHacher((unsigned)j ^ P.id); if (n) { LISON_OBJ = l[djEntre(&r, 0, n - 1)]; P.reserve[LISON_OBJ] += employe("lison"); } int h = objetDe("herbes"); if (h >= 0) P.reserve[h] += talent("lison"); }
    return avant != 0;
}
