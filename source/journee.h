/* journee.h — l'heure qui passe à l'auberge, et la vie des clients en dehors du service.
   P.heure compte les minutes du jour (0 à 1439) ; elle avance dans l'auberge et pendant le service, jamais dans un menu. On revient du donjon
   au matin. Qui a pris une chambre dîne, veille, monte se coucher, dort, se lève, paie, déjeune et reprend la route ; des gens de passage
   entrent, mangent, boivent, font leurs courses, bavardent, font la sieste et ressortent, chacun à ses heures. Qui mange
   prend un plat de la carte au garde-manger et le paie en s'asseyant, sans pourboire ; l'équipe le cuisine et l'apporte ; le reste est pour l'œil. Leurs choix se tirent avec djRand, jamais rand() : les robots de l'équilibre n'y voient rien. */
#pragma once
enum { AC_FLANER, AC_MANGER, AC_BOIRE, AC_SIESTE, AC_LIVRE, AC_BAVARDER, AC_COURSES, AC_TABLEAU, AC_CHAT, AC_MUSIQUE, AC_SORTIR, AC_MONTER, AC_N };
enum { V_LIBRE, V_SALLE, V_DEHORS, V_HAUT, V_LIT };
#define VIE_N 18
#define PORTE_X -7.f
#define PORTE_Z 4.8f
#define ESC_BAS 5.15f       /* le pied de l'escalier ; en haut : ESC_HAUT, au bout du couloir */
#define ESC_HAUT 6.25f
typedef struct { int et, type, ch, part, ac, place, la, n, plat, serv; float x, z, ang, gx, gz, ga, t, marche, att; Anim an; SoupleA sa; } VieS;      /* ch : sa chambre, −1 sinon ; part : il a payé, il s'en va après son petit déjeuner ; la : arrivé où il allait ; n : ce qu'il a déjà fait ; serv : son plat ou son verre (R_*), att : depuis quand il l'attend */
enum { R_SERVI, R_COMMANDE, R_AU_FEU, R_PRET, R_PORTE };
static VieS VIE[VIE_N]; static unsigned VIE_R = 12345; static float VIE_T, HEURE_F, FONDU; static Mesh M_CIEL, M_COLLINES, M_ASTRE;

/* ---- l'heure ---- */
static int nuitDort(void) { return P.heure >= RJ.coucher * 60 || P.heure < RJ.lever * 60; }
static const char *momentNom(void) { int h = P.heure / 60; return h < 5 ? "nuit" : h < 11 ? "matin" : h < 14 ? "midi" : h < 18 ? "après-midi" : h < 22 ? "soir" : "nuit"; }
/* la lumière, d'une heure à l'autre */
static const struct { float h; const char *brume, *ciel, *sol, *soleil, *lampe, *vitre; } LUM[] = {
    {0, "#131226", "#6a78b8", "#3c3658", "#4a5a96", "#e09a4a", "#18204a"}, {5, "#131226", "#6a78b8", "#3c3658", "#4a5a96", "#e09a4a", "#18204a"}, {6.7f, "#2a1c2a", "#e0bcc4", "#8a6a68", "#e8a488", "#8a5e2c", "#f0a890"}, {8.5f, "#2b1d24", "#fff0dc", "#b08660", "#ffe6bd", "#593d1a", "#8fc4e8"},
    {17, "#2b1d24", "#fff0dc", "#b08660", "#ffe6bd", "#593d1a", "#8fc4e8"}, {19.5f, "#2c1a20", "#f0b490", "#8e5e4a", "#ff9c5c", "#96602a", "#f08a50"}, {21.5f, "#131226", "#6a78b8", "#3c3658", "#4a5a96", "#e09a4a", "#18204a"}, {24, "#131226", "#6a78b8", "#3c3658", "#4a5a96", "#e09a4a", "#18204a"}};
static float nuitForce(void) { float h = P.heure / 60.f; return 1 - doux(5.2f, 7.8f, h) * (1 - doux(18.5f, 21.3f, h)); }
static V3 lumiere(int quoi) { float h = P.heure / 60.f; int i = 0; while (i < 6 && h >= LUM[i + 1].h) i++; float u = clampf((h - LUM[i].h) / (LUM[i + 1].h - LUM[i].h), 0, 1); const char *a = (&LUM[i].brume)[quoi], *b = (&LUM[i + 1].brume)[quoi]; return vlerp(HX(a), HX(b), u); }
/* le soleil tourne par pas d'un quart d'heure : la carte d'ombre du décor ne se refait qu'à ce moment-là */
static Ambiance ambianceAuberge(void) {
    Ambiance a; memset(&a, 0, sizeof a); a.brume = a.cielHaut = lumiere(0); a.ciel = lumiere(1); a.sol = lumiere(2); a.soleilC = lumiere(3); a.brumeProche = 30; a.brumeLoin = 60; a.nuit = .4f * nuitForce(); if (orage()) { a.ciel = vadd(vmul(a.ciel, .72f), vmul(v3(1.1f, 1.2f, 1.5f), SV.eclair * 2)); a.soleilC = vmul(a.soleilC, .55f); }
    float h = (P.heure / 15) / 4.f; a.soleil = vnorm(h > 6 && h < 20.5f ? v3(.85f * cosf((h - 6) / 14.5f * PI), 1, .6f) : v3(-.4f, 1, .55f)); glClearColor(a.brume.x, a.brume.y, a.brume.z, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); return a;
}
static float ombreForce(void) { return .45f - .13f * nuitForce(); }
static void journeeMaillages(void) {
    if (!AUTOTEST) VIE_R = (unsigned)time(NULL);
    Constr k = {0}, *c = &k; UNI; cBoite(c, m4echelle(v3(1, 1, .02f)), v3(1, 1, 1), 1); M_CIEL = envoyerVide(c);
    { M4 M = m4id(); cSphere(c, FO(-.3f, -.75f, .012f, 0, 0, 0, .6f, .5f, .012f), v3(1, 1, 1), .9f, 16, 9); cSphere(c, FO(.45f, -.85f, .014f, 0, 0, 0, .6f, .45f, .012f), v3(.82f, .86f, .88f), .9f, 16, 9); M_COLLINES = envoyerVide(c); }
    cSphere(c, m4echelle(v3(1, 1, .04f)), v3(1, 1, 1), 1, 14, 9); M_ASTRE = envoyerVide(c);
    TX(TX_BOIS, 2); TOUR(m4id(), HX("#c08a50"), 14, {0, 0}, {0, .055f}, {.15f, .05f}, {.15f, .04f}, {.05f, .038f}); TX(TX_METAL, 2); cTronc(c, transfo(v3(.07f, .08f, 0), v3(0, 0, 0), v3(.014f, .08f, .014f)), 1, 1, FER_C, 0, 6); UNI; cSphere(c, transfo(v3(0, .15f, 0), v3(0, 0, 0), v3(.045f, .02f, .045f)), HX("#fff6e0"), .1f, 10, 6); M_CHOPE = envoyerVide(c);
}
/* ce qu'on voit par les fenêtres : le ciel, les collines, le soleil ou la lune, les étoiles */
static void vitresDessiner(int ou) {
    float n = nuitForce(), h = P.heure / 60.f; V3 ciel = orage() ? vlerp(HX("#3a4258"), HX("#f0f4ff"), clampf(SV.eclair * 3, 0, 1)) : lumiere(5), col = vlerp(HX("#6fa85a"), HX("#1c2c3a"), n); int jour = h > 6 && h < 20.5f; float u = jour ? (h - 6) / 14.5f : fmodf(h + 3.5f, 24) / 9.5f; V3 as = jour ? vlerp(HX("#ff9a5a"), HX("#fff2b8"), doux(0, .45f, sinf(u * PI))) : HX("#f4f0dc");
    for (int i = 0; i < NVIT[ou]; i++) { M4 M = VIT[ou][i].M; float l = VIT[ou][i].l, H1 = VIT[ou][i].h; dessiner(&M_CIEL, m4mul(M, m4echelle(v3(l, H1, 1))), ciel.x, ciel.y, ciel.z, 1); dessiner(&M_COLLINES, m4mul(M, m4echelle(v3(l, H1, 1))), col.x, col.y, col.z, 1);
        float r = jour ? .1f : .085f; dessiner(&M_ASTRE, m4mul(M, m4mul(m4trans(v3(-l * .8f + l * 1.6f * u, H1 * (-.25f + .95f * sinf(u * PI)), .021f)), m4echelle(v3(r, r, 1)))), as.x, as.y, as.z, 1);
        if (orage()) for (int e = 0; e < 7; e++) { float y = 1 - 2 * fmodf(TEMPS * 1.9f + e * .37f + i * .2f, 1); dessiner(&M_CIEL, m4mul(M, m4mul(m4trans(v3(l * (-.85f + e * .28f + y * .06f), H1 * y * .85f, .03f)), m4echelle(v3(.008f, .07f, 1)))), .75f, .82f, .95f, 1); }
        if (n > .75f && !orage()) for (int e = 0; e < 4; e++) { static const float E[4][2] = {{-.7f, .75f}, {-.25f, .4f}, {.3f, .8f}, {.75f, .35f}}; float s = .014f + .004f * sinf(TEMPS * 2 + e * 2 + i); dessiner(&M_ASTRE, m4mul(M, m4mul(m4trans(v3(E[e][0] * l, E[e][1] * H1, .022f)), m4echelle(v3(s, s, 1)))), .9f, .93f, 1, 1); } }
}

/* ---- les repas hors du service ---- */
static struct { int n, po; } REPAS;      /* depuis le lancement ; vieRecaler annonce ce qui s'est ajouté d'un coup */
/* combien de plats de la carte on peut encore faire en tout, les ingrédients communs comptés une fois */
static int platsRestants(void) { static int s[MAX_OBJ]; int n = 0; for (int i = 0; i < NOBJ; i++) s[i] = stockLibre(i); for (int r = 0; r < NREC; r++) if (P.recette[r] && P.carte[r]) { int q = recettePossible(r, s); n += q; for (int i = 0; i < REC[r].n; i++) s[REC[r].ing[i]] -= q * REC[r].qte[i]; } return n; }
/* le plat qu'il prendrait à cette heure, selon ses goûts ; −1 : rien pour lui, ou rien de trop avant le service à venir */
static int repasChoisir(int type) {
    if (SV.on || (P.service && platsRestants() <= RJ.gardes)) return -1; int l[MAX_REC], w[MAX_REC], n = carteListe(l), m = momentDe(P.heure), som = 0;
    for (int i = 0; i < n; i++) { int aime = clientAime(type, l[i]); w[i] = type < NCLI && CLI[type].exigeant && !aime ? 0 : 10 + (aime ? RS.envie : 0) + (m >= 0 && (MOM[m].gouts & REC[l[i]].gouts) ? RS.envieMoment : 0); som += w[i]; } if (!som) return -1;
    int r = djEntre(&VIE_R, 0, som - 1), i = 0; while (r >= w[i]) r -= w[i++]; return l[i];
}
/* il est à table : le plat sort du garde-manger, l'or entre dans la bourse. 0 : il n'y a plus rien */
static int repasServir(VieS *v) {
    if (v->plat < 0 || !carteStock(v->plat)) v->plat = repasChoisir(v->type); if (v->plat < 0) return 0; Recette *r = &REC[v->plat]; for (int i = 0; i < r->n; i++) P.reserve[r->ing[i]] -= r->qte[i];
    int p = v->type == CL_CHAT ? 0 : (r->prix * RJ.repas * (100 + decorEffet(DF_REPAS)) / 100 + 50) / 100; P.po += p; REPAS.n++; REPAS.po += p; if (v->type == 8) amiServir(); return 1;
}

/* le talent d'Octave : chaque verre servi hors du service se paie */
static void verrePayer(VieS *v, int dire) { int p = talent("octave"); if (!p || v->ac != AC_BOIRE || v->type == CL_CHAT) return; P.po += p; if (dire) nombre(v->x, 1.8f, v->z, 0xffd447, 22, "+%d", p); }

/* ---- la vie des clients ---- */
static int vieAssis(int ac) { return ac == AC_MANGER || ac == AC_BOIRE || ac == AC_SIESTE; }
static int viePris(const VieS *v, int ac, int place) { for (int i = 0; i < VIE_N; i++) { VieS *o = &VIE[i]; if (o == v || o->et != V_SALLE || o->place != place) continue; if (o->ac == ac || (vieAssis(ac) && vieAssis(o->ac))) return 1; } return 0; }
static float vieDuree(int ac) { float u = djUn(&VIE_R); return ac == AC_MANGER ? 20 + 10 * u : ac == AC_SIESTE ? 24 + 12 * u : ac == AC_MUSIQUE ? 40 + 20 * u : ac == AC_BOIRE ? 14 + 10 * u : 8 + 9 * u; }
/* se mettre en route vers une activité ; 0 si la place est prise */
static int vieAgir(VieS *v, int ac) {
    int pl = 0; float x = 0, z = 0, a = 0; int plat = -1; if (ac == AC_MANGER && (plat = repasChoisir(v->type)) < 0) return 0; static const float LIBRE[6][2] = {{0, 1.6f}, {-3, -2.3f}, {3, -1.7f}, {0, -1.6f}, {-6, 3.6f}, {3.1f, 3.4f}};
    if (vieAssis(ac)) { int l[12], n = 0; for (int i = 0; i < AUB_TABLES && n < 12; i++) if (!viePris(v, ac, i)) l[n++] = i; if (!n) return 0; pl = l[djEntre(&VIE_R, 0, n - 1)]; tablePos(pl, &x, &z); x -= .85f; a = PI / 2; }
    else if (ac == AC_FLANER) { pl = djEntre(&VIE_R, 0, 5); x = LIBRE[pl][0]; z = LIBRE[pl][1]; a = djUn(&VIE_R) * 2 * PI; }
    else if (ac == AC_BAVARDER) { pl = viePris(v, ac, 0); x = pl ? 3.72f : 2.98f; z = -2.2f; a = pl ? -PI / 2 : PI / 2; }
    else if (ac == AC_LIVRE) { x = 1.9f; z = -3.35f; a = 2.6f; } else if (ac == AC_COURSES) { x = 5.1f; z = 2.25f; a = PI / 2; } else if (ac == AC_TABLEAU) { x = -6.5f; z = .95f; a = -PI / 2; } else if (ac == AC_CHAT) { x = 2.85f; z = 3.85f; a = 1.98f; }
    else if (ac == AC_MUSIQUE) { if (v->type != 9) return 0; if (travaux("scene")) { x = -4.95f; z = 4.6f; } else { x = -3.1f; z = 3.7f; } a = .25f; }
    else if (ac == AC_SORTIR) { x = PORTE_X; z = PORTE_Z; } else if (ac == AC_MONTER) { x = ESC_BAS; z = ESC_Z; }
    if (ac != AC_FLANER && ac < AC_SORTIR && viePris(v, ac, pl)) return 0; v->ac = ac; v->serv = R_SERVI; v->att = 0; v->plat = plat; v->place = pl; v->gx = x; v->gz = z; v->ga = a; v->la = 0; v->marche = 0; v->t = vieDuree(ac); return 1;
}
/* ce qu'on a envie de faire, selon l'heure */
static void vieChoisir(VieS *v) {
    static const unsigned char ENVIE[6][AC_N] = {      /* flâner, manger, boire, sieste, livre, bavarder, courses, tableau, chat, musique, sortir */
        {1, 8, 1, 0, 1, 2, 2, 1, 1, 0, 1}, {1, 0, 2, 0, 2, 3, 4, 2, 1, 1, 3}, {0, 9, 2, 0, 0, 1, 1, 0, 1, 1, 1}, {1, 1, 2, 5, 2, 3, 3, 1, 2, 2, 4}, {0, 6, 5, 0, 0, 4, 0, 0, 1, 14, 0}, {3, 0, 4, 1, 1, 2, 0, 0, 1, 1, 0}};
    int h = P.heure / 60, q = nuitDort() ? 5 : h < 10 ? 0 : h < 12 ? 1 : h < 14 ? 2 : h < 18 ? 3 : 4, w[AC_N] = {0}, som = 0; for (int i = 0; i <= AC_SORTIR; i++) { w[i] = i == v->ac && v->n ? 0 : ENVIE[q][i]; if (i == AC_BAVARDER && viePris(v, i, 0)) w[i] *= 4; if (i == AC_SORTIR && v->ch < 0) w[i] = 0; som += w[i]; }
    for (int essai = 0; essai < 6 && som > 0; essai++) { int r = djEntre(&VIE_R, 0, som - 1), i = 0; while (r >= w[i]) r -= w[i++]; if (vieAgir(v, i)) return; } vieAgir(v, AC_FLANER);
}
static VieS *vieNouveau(int type, int ch) { for (int i = 0; i < VIE_N; i++) if (!VIE[i].et) { VieS *v = &VIE[i]; memset(v, 0, sizeof *v); v->et = V_SALLE; v->type = type; v->ch = ch; v->x = PORTE_X; v->z = PORTE_Z; v->ang = PI / 2; return v; } return NULL; }
static void vieArriver(VieS *v) { if (v->ac == AC_MANGER && !repasServir(v) && !vieAgir(v, AC_BOIRE)) vieAgir(v, AC_FLANER); verrePayer(v, 0); v->x = v->gx; v->z = v->gz; v->ang = v->ga; v->la = 1; }
static VieS *vieDe(int ch) { for (int i = 0; i < VIE_N; i++) if (VIE[i].et && VIE[i].ch == ch && !VIE[i].part) return &VIE[i]; return NULL; }
static int vieAuLit(int ch) { VieS *v = vieDe(ch); return v && v->et == V_LIT; }
/* les gens de passage : combien à cette heure, et lesquels. Avant le premier service, personne ne connaît l'auberge */
static int passants(void) { int n = 0; for (int i = 0; i < VIE_N; i++) n += VIE[i].et == V_SALLE && VIE[i].ch < 0 && !VIE[i].part && VIE[i].ac != AC_SORTIR; return n; }
static int passantsVoulus(void) { int h = P.heure / 60, n = h < 5 ? 1 : h < RJ.lever ? 0 : h < 12 ? 2 : h < 14 ? 4 : h < 18 ? 3 : h < 21 ? 5 : h < 23 ? 2 : 0; if (!P.services || SV.on || SV.fini) return 0; return n < 2 ? n : n + (P.renom >= 60) + (P.renom >= 150); }
static VieS *passantVenir(void) {
    static const int QUI[5][6] = {{0, 6, 7, 2, 0, 0}, {0, 1, 2, 6, 7, 8}, {6, 7, 8, 1, 0, 9}, {9, 0, 2, 1, 8, 7}, {0, 2, 8, 9, 7, 6}}; int h = P.heure / 60, q = h < 11 ? 0 : h < 14 ? 1 : h < 18 ? 2 : h < 21 ? 3 : 4, r = djEntre(&VIE_R, 0, 5); if (h == 18 && !passants()) r = 0;
    for (int k = 0; k < 6; k++) { int t = h < 5 ? CL_FANTOME : QUI[q][(r + k) % 6], deja = 0; for (int i = 0; i < VIE_N; i++) deja |= VIE[i].et && VIE[i].type == t; if (!deja) return vieNouveau(t, -1); } return NULL;
}
/* tout le monde à sa place d'un coup : on entre dans l'auberge, on a passé le temps, le service est fini */
static void equipeRanger(void);
static void vieRecaler(void) {
    int n0 = REPAS.n, p0 = REPAS.po; memset(VIE, 0, sizeof VIE); AUB_TABLES = nbTables(); VIE_T = 4; equipeRanger(); for (int i = 0; i < NCHA; i++) if (P.chEtat[i] == CH_OCCUPEE) { VieS *v = vieNouveau(P.chQui[i] % CL_N, i); if (!v) break; if (nuitDort()) { v->et = V_LIT; continue; } vieChoisir(v); vieArriver(v); if (v->ac == AC_SORTIR) v->et = V_DEHORS; }
    for (int i = 0; i < MATINAUX.n; i++) { VieS *v = vieNouveau(MATINAUX.type[i], -1); if (!v) break; v->part = 1; if (vieAgir(v, AC_MANGER) || vieAgir(v, AC_FLANER)) vieArriver(v); } MATINAUX.n = 0;
    for (int n = passantsVoulus(); n > 0; n--) { VieS *v = passantVenir(); if (!v) break; vieChoisir(v); vieArriver(v); v->t *= .3f + .7f * djUn(&VIE_R); }
    if ((n0 = REPAS.n - n0) > 0) message(0xffd447, n0 > 1 ? "À table : %d plats servis, +%d or" : "À table : %d plat servi, +%d or", n0, REPAS.po - p0);
}
/* la cloche a sonné : ceux qui traînaient laissent leur table */
static void vieService(void) { equipeRanger(); for (int i = 0; i < VIE_N; i++) if (VIE[i].et == V_SALLE) { VIE[i].part = 1; vieAgir(&VIE[i], AC_SORTIR); } }
/* le jour se lève : ceux qui dormaient ont payé (chambresMatin), ils descendent déjeuner et s'en vont */
static void vieLever(void) { for (int i = 0; i < VIE_N; i++) { VieS *v = &VIE[i]; if (v->ch < 0 || !v->et) continue; v->part = 1; if (v->et == V_LIT) { v->et = V_HAUT; tachePos(v->ch, 0, &v->x, &v->z); v->ang = 0; v->t = 1.5f + v->ch * 1.6f; } else if (v->et == V_DEHORS) v->et = V_LIBRE; } MATINAUX.n = 0; }
static void vieMarcher(VieS *v, float dt, float vit) {
    float dx = v->gx - v->x, dz = v->gz - v->z, l = hypotf(dx, dz), p = fminf(l, vit * dt); if (l < 1e-4f) return; dx /= l; dz /= l; v->x += dx * p; v->z += dz * p; v->ang = angleVers(v->ang, atan2f(dx, dz), 1 - expf(-dt * 10)); if (v->et != V_SALLE || l < .3f) return;
    for (int i = 0; i < AUB_TABLES; i++) { float tx, tz; tablePos(i, &tx, &tz); float ex = v->x - tx, ez = v->z - tz, e = hypotf(ex, ez); if (e < .8f && e > .01f) { float c = ex * dz - ez * dx > 0 ? 1 : -1; v->x = tx + ex / e * .8f + dz * c * p * .6f; v->z = tz + ez / e * .8f - dx * c * p * .6f; } }
}
/* ---- l'équipe, hors du service : Mirabelle cuisine (sauf si elle boude), Octave remplit les chopes, Gaspard apporte ; sans lui, c'est Mirabelle ---- */
static int cuisiniere(void) { return employe("mirabelle") && !P.boude; }
static int porteur(void) { return employe("gaspard") ? EP_GASPARD : cuisiniere() ? EP_MIRABELLE : -1; }
static void porteurChez(int q, float *x, float *z) { *x = q == EP_MIRABELLE ? mirabelleX() : -2.1f; *z = q == EP_MIRABELLE ? -4 : -2.7f; }
static void equipeRanger(void) { EQU.qui = porteur(); EQU.cl = EQU.cuit = -1; EQU.porte = EQU.chope = 0; EQU.ang = 0; porteurChez(EQU.qui, &EQU.x, &EQU.z); }
/* il vient de s'asseoir : quelqu'un s'occupe de lui, ou il a déjà ce qu'il faut */
static void repasCommander(VieS *v) { v->att = 0; v->serv = porteur() >= 0 && (v->ac == AC_MANGER || (v->ac == AC_BOIRE && employe("octave"))) ? R_COMMANDE : R_SERVI; }
static int attendA(int i, int serv) { return i >= 0 && VIE[i].et == V_SALLE && VIE[i].la && VIE[i].serv == serv; }
static int attendLePlus(int serv, int plat) { int b = -1; for (int i = 0; i < VIE_N; i++) if (attendA(i, serv) && (!plat || VIE[i].ac == AC_MANGER) && (b < 0 || VIE[i].att > VIE[b].att)) b = i; return b; }
static float fourMirabelle(void) { return -6.7f + (nbFours() - 1) * 1.25f; }
/* un pas vers un point en contournant les tables ; 1 : on y est */
static int equipeMarcher(float gx, float gz, float p) {
    float dx = gx - EQU.x, dz = gz - EQU.z, l = hypotf(dx, dz); if (l < .06f) return 1; p = fminf(l, p); dx /= l; dz /= l; EQU.x += dx * p; EQU.z += dz * p; EQU.ang = angleVers(EQU.ang, atan2f(dx, dz), fminf(1, p * 3));
    for (int i = 0; i < AUB_TABLES; i++) { float tx, tz; tablePos(i, &tx, &tz); float ex = EQU.x - tx, ez = EQU.z - tz, e = hypotf(ex, ez); if (e < .78f && e > .01f) { float c = ex * dz - ez * dx > 0 ? 1 : -1; EQU.x = tx + ex / e * .78f + dz * c * p * .5f; EQU.z = tz + ez / e * .78f - dx * c * p * .5f; } } return 0;
}
static void equipeRepas(float dt) {
    int q = porteur(), mira = cuisiniere(); if (q != EQU.qui) equipeRanger(); if (q < 0) { for (int i = 0; i < VIE_N; i++) VIE[i].serv = R_SERVI; return; }
    for (int i = 0; i < VIE_N; i++) { VieS *v = &VIE[i]; if (v->et != V_SALLE || !v->la || !v->serv) continue; v->att += dt; if (v->att > 45) v->serv = R_SERVI; else if (v->serv == R_COMMANDE && (v->ac == AC_BOIRE || !mira) && v->att > 1.5f) v->serv = R_PRET; }
    if (!attendA(EQU.cuit, R_AU_FEU)) EQU.cuit = -1; int auFeu = q != EP_MIRABELLE || EQU.cl < 0;
    if (mira && auFeu && EQU.cuit < 0 && (EQU.cuit = attendLePlus(R_COMMANDE, 1)) >= 0) { VIE[EQU.cuit].serv = R_AU_FEU; EQU.t = 0; EQU.d = 2.6f + REC[VIE[EQU.cuit].plat].etoiles * .5f; }
    if (EQU.cuit >= 0 && auFeu && (EQU.t += dt) >= EQU.d) { VIE[EQU.cuit].serv = R_PRET; EQU.cuit = -1; }
    if (!attendA(EQU.cl, EQU.porte ? R_PORTE : R_PRET)) { EQU.cl = -1; EQU.porte = 0; } if (EQU.cl < 0 && (q != EP_MIRABELLE || EQU.cuit < 0)) EQU.cl = attendLePlus(R_PRET, 0);
    float x, z, p = (q == EP_GASPARD ? 5.6f * employe("gaspard") / 100 : 2.6f) * dt, mx; porteurChez(q, &x, &z); mx = x; VieS *v = EQU.cl >= 0 ? &VIE[EQU.cl] : NULL;
    if (v && EQU.porte) { x = v->x - .5f; z = v->z + .12f; } else if (v) { EQU.chope = v->ac == AC_BOIRE; x = EQU.chope ? .68f : fourMirabelle(); z = -3.1f; }
    if (q == EP_MIRABELLE) { if (EQU.z < -3.15f && (v || fabsf(EQU.x - mx) > .1f)) { equipeMarcher(EQU.x, -3.1f, p); return; } if (!v && fabsf(EQU.x - mx) > .1f) z = -3.1f; }      /* elle sort de derrière ses fourneaux, et y rentre, sans passer dans le comptoir */
    if (!equipeMarcher(x, z, p) && !(v && EQU.porte && hypotf(x - EQU.x, z - EQU.z) < .3f)) return;
    if (v && EQU.porte) { v->serv = R_SERVI; EQU.cl = -1; EQU.porte = 0; if (!dehors()) sfx_item(); } else if (v) { v->serv = R_PORTE; EQU.porte = 1; EQU.ang = PI; } else EQU.ang = angleVers(EQU.ang, q == EP_MIRABELLE ? -.35f : 0, dt * 6);
}
static void vieHaut(VieS *v, float dt) {      /* à l'étage : de l'escalier à son lit, ou l'inverse, en passant par la porte */
    int r0 = chambreA(v->x, v->z), f; float X, Z, px = porteX(v->ch); chambrePos(v->ch, &X, &Z, &f); if (v->part && v->t > 0) { v->t -= dt; return; }
    if (v->part) { if (r0 >= 0) { v->gx = px; v->gz = fabsf(v->x - px) > .12f ? v->z : -.1f; } else { v->gx = ESC_HAUT; v->gz = -.1f; } } else if (r0 == v->ch) tachePos(v->ch, 0, &v->gx, &v->gz); else { v->gx = px; v->gz = fabsf(v->x - px) > .12f ? -.1f : f ? ET_Z0 - .6f : ET_Z1 + .6f; }
    vieMarcher(v, dt, 1.7f); if (hypotf(v->gx - v->x, v->gz - v->z) > .06f) return;
    if (v->part && r0 < 0 && fabsf(v->x - ESC_HAUT) < .1f) { v->et = V_SALLE; v->x = ESC_BAS; v->z = ESC_Z; v->an.pret = 0; v->ch = -1; if (!vieAgir(v, AC_MANGER)) vieAgir(v, AC_SORTIR); } else if (!v->part && r0 == v->ch) { v->et = V_LIT; v->an.pret = 0; }
}
static void vieMaj(float dt) {
    if (!SV.on) equipeRepas(dt);
    if ((VIE_T -= dt) <= 0) { VIE_T = 3 + 4 * djUn(&VIE_R); if (passants() < passantsVoulus()) { VieS *v = passantVenir(); if (v) vieChoisir(v); } }
    for (int i = 0; i < VIE_N; i++) { VieS *v = &VIE[i]; if (v->et == V_HAUT) { vieHaut(v, dt); continue; }
        if (v->et == V_DEHORS) { if (nuitDort()) v->t = fminf(v->t, 2 + v->ch); if ((v->t -= dt) <= 0) { v->et = V_SALLE; v->x = PORTE_X; v->z = PORTE_Z; v->an.pret = 0; if (nuitDort()) vieAgir(v, AC_MONTER); else vieChoisir(v); } continue; }
        if (v->et != V_SALLE) continue;
        if (!v->la) { v->marche += dt; vieMarcher(v, dt, v->type == CL_FANTOME ? 1.2f : 2.1f); if (hypotf(v->gx - v->x, v->gz - v->z) < .08f || v->marche > 14) { v->la = 1; v->x = v->gx; v->z = v->gz; if (v->ac == AC_MANGER) { int p0 = REPAS.po; if (!repasServir(v)) { if (v->part) vieAgir(v, AC_SORTIR); else vieChoisir(v); } else if (!dehors()) { if (REPAS.po > p0) { nombre(v->x, 1.8f, v->z, 0xffd447, 24, "+%d", REPAS.po - p0); etincelles(v->x, 1.4f, v->z, HX("#ffd447"), 5, 1.6f); } sfx_achat(); } } if (v->la && vieAssis(v->ac)) { repasCommander(v); verrePayer(v, !HAUT.on); } if (v->ac == AC_SORTIR) { if (v->ch >= 0 && !v->part) { v->et = V_DEHORS; v->t = 14 + 22 * djUn(&VIE_R); v->n++; } else v->et = V_LIBRE; } if (v->ac == AC_MONTER) { v->et = V_HAUT; v->x = ESC_HAUT; v->z = -.1f; v->an.pret = 0; } } continue; }
        v->ang = angleVers(v->ang, v->ga, 1 - expf(-dt * 8)); if (v->serv || (v->t -= dt) > 0) continue; v->n++;
        if (v->part || (v->ch < 0 && (v->n >= 3 || passants() > passantsVoulus()))) vieAgir(v, AC_SORTIR); else if (v->ch >= 0 && nuitDort()) vieAgir(v, AC_MONTER); else vieChoisir(v); }
}
/* coule : l'horloge tourne (ni menu, ni question, ni bilan) */
static int vieQuelquun(void); static void matinDire(void);
static void journeeMaj(float dt, int coule) {
    FONDU = fmaxf(0, FONDU - dt * 1.3f); vieMaj(dt); if (!coule) return; HEURE_F += dt * 60 / RJ.secondes; while (HEURE_F >= 1) { HEURE_F -= 1; potagerAvancer(1); P.heure = (P.heure + 1) % 1440;
        if (P.heure == RJ.lever * 60) { chambresMatin(); vieLever(); message(0xffd7a0, "Le jour se lève."); matinDire(); sauvegarder(); } else if (P.heure == RJ.coucher * 60) message(0xb8c4ff, vieQuelquun() ? "La nuit tombe : les clients montent se coucher." : "La nuit tombe."); }
}
/* on attend, ou l'on dort, jusqu'à cette heure-là (en minutes) */
static void tempsPasser(int but) {
    int d = (but - P.heure + 1440) % 1440, m = (RJ.lever * 60 - P.heure + 1440) % 1440; if (!d) return; if (!m) m = 1440; if (d >= 120 || m <= d) menageFinir(); if (m <= d) { chambresMatin(); if (d - m >= 30) MATINAUX.n = 0; if (d - m >= 120) menageFinir(); }
    potagerAvancer((but - P.heure + 1440) % 1440); P.heure = but; HEURE_F = 0; FONDU = 1; HAUT.geste = JAR.geste = 0; vieRecaler(); matinDire(); sauvegarder();
}
static int vieQuelquun(void) { for (int i = 0; i < NCHA; i++) if (P.chEtat[i] == CH_OCCUPEE) return 1; return 0; }
static const char *vieDire(const VieS *v) {
    static const char *T[AC_N] = {"flâne", "mange", "boit un verre", "fait la sieste", "feuillette le grand livre", "bavarde", "fait ses courses", "lit le tableau", "caresse le chat", "joue un air", "sort", "monte se coucher"};
    if (v->et == V_HAUT) return v->part ? "descend déjeuner" : "va se coucher"; if (v->ac == AC_SORTIR) return v->ch >= 0 && !v->part ? "va prendre l'air" : "s'en va"; if (v->ac == AC_MONTER) return T[AC_MONTER]; if (!v->la) return NULL; if (v->ac == AC_FLANER && v->type == CL_FANTOME) return "hante la salle, très poliment"; if (v->serv) { static char a[120]; snprintf(a, sizeof a, "attend : %s", v->ac == AC_MANGER && v->plat >= 0 ? REC[v->plat].nom : "un verre"); return a; } if (v->ac == AC_MANGER) { static char b[120]; int h = P.heure / 60; snprintf(b, sizeof b, "%s : %s", h < 11 ? "petit déjeuner" : h < 17 ? "déjeune" : "dîne", v->plat >= 0 ? REC[v->plat].nom : "..."); return b; } if (v->ac == AC_BAVARDER && !viePris(v, AC_BAVARDER, !v->place)) return "attend quelqu'un"; return T[v->ac];
}
static void vieDessiner(int haut) {
    for (int i = 0; i < VIE_N; i++) { VieS *v = &VIE[i]; if (v->et != (haut ? V_HAUT : V_SALLE)) continue; Etat e = ETAT0; float y = 0; int la = v->la && !haut; if (la) {
            e.assis = vieAssis(v->ac); e.siege = .47f; e.mange = v->ac == AC_MANGER && !v->serv; e.somme = v->ac == AC_SIESTE; float c = fmodf(TEMPS + i * 1.7f, 4.6f);
            if (v->ac == AC_BOIRE) { if (c < 1.1f && !v->serv) e.geste = GS_BOIRE; else v->an.geste = 0; } if (v->ac == AC_BAVARDER && viePris(v, v->ac, !v->place) && (fmodf(TEMPS, 6) < 3) == !v->place) e.geste = GS_APPELER; if (v->ac == AC_COURSES && c < 1.6f) e.geste = GS_SALUER; if (v->ac == AC_CHAT) e.geste = GS_LAVER; if (v->ac == AC_MUSIQUE) { e.geste = GS_JOUER; if (travaux("scene")) y = .2f; if (djUn(&VIE_R) < .02f) etincelles(v->x, 1.7f, v->z, HX("#ffd0f0"), 1, .8f); } }
        else if (haut && v->part && v->t > 0) e.geste = GS_SALUER;      /* il s'étire */
        dessinerOmbre(v3(v->x, y, v->z), .35f); persoDessiner(&GENS_C[v->type], &v->an, &e, v->x, y, v->z, v->ang, .95f, 1, 1, 1, NULL); if (la && !v->serv && v->ac == AC_MANGER) dessinerM(&M_ASSIETTE, poser3(v->x + .5f, .78f, v->z, 0, 1)); if (la && !v->serv && (v->ac == AC_BOIRE || v->ac == AC_SIESTE)) dessinerM(&M_CHOPE, poser3(v->x + .52f, .78f, v->z + .14f, 1, 1)); }
}
