/* personnages.h — les gens : un seul squelette (19 os), des membres qui plient, un visage, des habits, et tous leurs mouvements.
   Un modèle (Perso) se construit une fois ; chacun a son Anim (où il en est de son geste), et on dit chaque image ce qu'il fait (Etat).
   La vitesse se mesure toute seule d'après sa place : personne n'a à dire « il marche ». Il regarde vers +z, les pieds à y = 0.
   k = 0 : le côté +x (sa gauche) ; k = 1 : le côté −x (sa droite, la main qui tient l'arme). */
#pragma once
enum { B_BASSIN, B_TORSE, B_TETE, B_YEUX, B_MECHE, B_PANAV, B_PANAR, B_BRAS, B_AVB = 9, B_MAIN = 11, B_CUI = 13, B_TIB = 15, B_PIED = 17, B_N = 19 };
static const signed char B_PAR[B_N] = {-1, B_BASSIN, B_TORSE, B_TETE, B_TETE, B_BASSIN, B_BASSIN, B_TORSE, B_TORSE, B_BRAS, B_BRAS + 1, B_AVB, B_AVB + 1, B_BASSIN, B_BASSIN, B_CUI, B_CUI + 1, B_TIB, B_TIB + 1};
typedef struct { Mesh m, loin; V3 piv[B_N]; } Perso;      /* loin : le même en plus léger, pour la salle et l'étage (PERSO_LOIN) */
static int PERSO_LOIN;
enum { GS_RIEN, GS_REMUER, GS_MARTEAU, GS_ARROSER, GS_COUDRE, GS_SECOUER, GS_LAVER, GS_BALAYER, GS_SALUER, GS_APPELER, GS_EPOUSSETER, GS_JOUER, GS_BOIRE };
typedef struct { int pret, geste; float der, t, ph, v, cour, assis, porte, mange, gw, gt, tourne, ang, x, z, mv[2], ms[2]; V3 r[B_N], dep; float arme; M4 os[B_N]; } Anim;
typedef struct { int assis, porte, mange, geste, combo, style; float coup, roule, mort, touche, siege; int tient, dort, somme; } Etat;      /* coup, roule : 0 à 1, −1 : non ; style : 0 trancher, 1 abattre, 2 piquer, 3 lancer ; tient : une arme en main ; somme : il pique du nez, assis */
static const Etat ETAT0 = {0, 0, 0, 0, 0, 0, -1, -1, 0, 0, .45f, 0};
static float doux(float a, float b, float x) { float t = clampf((x - a) / (b - a), 0, 1); return t * t * (3 - 2 * t); }

/* ================================================================ construire : des formes, et à quel os tient chaque sommet */
static struct { Constr c; float (*w)[8]; int n, cap; V3 piv[B_N]; } PX;
enum { PM_VETEMENT = 100, PM_BRAS, PM_JAMBE = 104, PM_CAPE = 107 };      /* ou un numéro d'os : la forme y tient toute entière */
static void pPoids(int mode) {
    if (PX.cap < PX.c.n) { PX.cap = PX.c.n * 2; PX.w = realloc(PX.w, sizeof *PX.w * PX.cap); }
    for (; PX.n < PX.c.n; PX.n++) { float *w = PX.w[PX.n], *q = PX.c.v + (size_t)PX.n * VF; V3 v = v3(q[0], q[1], q[2]); memset(w, 0, sizeof *PX.w);
        if (mode < B_N) { w[0] = mode; w[4] = 1; continue; }
        if (mode == PM_BRAS || mode == PM_BRAS + 1 || mode == PM_JAMBE || mode == PM_JAMBE + 1) { int k = (mode - PM_BRAS) & 1, j = mode >= PM_JAMBE; if (j) k = mode - PM_JAMBE; int b0 = j ? B_BASSIN : B_TORSE, b1 = (j ? B_CUI : B_BRAS) + k, b2 = (j ? B_TIB : B_AVB) + k, b3 = (j ? B_PIED : B_MAIN) + k; V3 A = PX.piv[b1], B = PX.piv[b2], C = PX.piv[b3];
            float a = doux(j ? -.03f : -.035f, j ? .07f : .045f, vdot(vsub(v, A), vnorm(vsub(B, A)))), e = doux(-.045f, .045f, vdot(vsub(v, B), vnorm(vsub(C, A)))), h = doux(-.02f, .02f, vdot(vsub(v, C), vnorm(vsub(C, B))));
            w[0] = b0; w[4] = 1 - a; w[1] = b1; w[5] = a * (1 - e); w[2] = b2; w[6] = a * e * (1 - h); w[3] = b3; w[7] = a * e * h; continue; }
        float yb = PX.piv[B_BASSIN].y, a = doux(yb - .01f, yb + .14f, v.y), d = mode == PM_CAPE ? doux(yb + .24f, yb - .1f, v.y) : doux(yb + .01f, yb - .16f, v.y), f = doux(-.09f, .09f, v.z); if (mode == PM_CAPE) f = 0;
        w[0] = B_BASSIN; w[4] = (1 - a) * (1 - d); w[1] = B_TORSE; w[5] = a * (1 - d); w[2] = B_PANAV; w[6] = d * f; w[3] = B_PANAR; w[7] = d * (1 - f); }
}
/* un tube le long de points : rayons rx (de côté) et rz (devant) ; a0 à a1 : une partie du tour seulement (un tablier, une cape), vue des deux côtés */
typedef struct { float x, y, z, rx, rz; } Anneau;
static void triDehors(Constr *c, V3 a, V3 b, V3 d, V3 o, V3 col, float lum, const float *uv) {
    V3 n = vcross(vsub(b, a), vsub(d, a)); if (vdot(n, n) < 1e-14f) return; V3 m = vmul(vadd(a, vadd(b, d)), 1 / 3.f);
    if (vdot(n, vsub(m, o)) >= 0) cTriUV(c, a, b, d, col, lum, uv); else { float w[6] = {uv[0], uv[1], uv[4], uv[5], uv[2], uv[3]}; cTriUV(c, a, d, b, col, lum, w); }
}
static void cTube(Constr *c, const Anneau *p, int n, int seg, V3 col, float lum, float a0, float a1) {
    seg = facettes(seg);
    V3 U[24], W[24], O[24]; float rm = 0, v = 0; int part = a1 - a0 < 2 * PI - .01f; if (n > 24) n = 24;
    for (int i = 0; i < n; i++) { const Anneau *q = &p[i], *b = &p[i ? i - 1 : 0], *h = &p[i < n - 1 ? i + 1 : i]; V3 t = vnorm(v3(h->x - b->x, h->y - b->y, h->z - b->z)); if (t.y < 0) t = vmul(t, -1); V3 z = fabsf(t.z) > .9f ? v3(0, 1, 0) : v3(0, 0, 1); U[i] = vnorm(vcross(t, z)); W[i] = vcross(U[i], t); O[i] = v3(q->x, q->y, q->z); rm = fmaxf(rm, (q->rx + q->rz) / 2); }
    for (int i = 0; i + 1 < n; i++) { float l = fmaxf(vlen(vsub(O[i + 1], O[i])), fabsf(p[i + 1].rx - p[i].rx)); V3 o = vmul(vadd(O[i], O[i + 1]), .5f);
        for (int k = 0; k < seg; k++) { float t0 = a0 + (a1 - a0) * k / seg, t1 = a0 + (a1 - a0) * (k + 1) / seg, u0 = t0 * rm, u1 = t1 * rm;
#define PT(j, t) vadd(O[j], vadd(vmul(U[j], -sinf(t) * p[j].rx), vmul(W[j], cosf(t) * p[j].rz)))
            V3 A = PT(i, t0), B = PT(i, t1), C = PT(i + 1, t1), D = PT(i + 1, t0);
#undef PT
            float uv1[6] = {u0, -v, u1, -v, u1, -v - l}, uv2[6] = {u0, -v, u1, -v - l, u0, -v - l}; triDehors(c, A, B, C, o, col, lum, uv1); triDehors(c, A, C, D, o, col, lum, uv2);
            if (part) { V3 loin = vadd(o, vmul(vsub(vmul(vadd(A, C), .5f), o), 9)); triDehors(c, A, B, C, loin, assombrir(col, .75f), lum, uv1); triDehors(c, A, C, D, loin, assombrir(col, .75f), lum, uv2); } }
        v += l; }
}
#define TUBE(col, seg, ...) do { const Anneau P_[] = {__VA_ARGS__}; cTube(c, P_, (int)(sizeof P_ / sizeof *P_), seg, col, 0, 0, 2 * PI); } while (0)
#define PAN(col, seg, d0, d1, ...) do { const Anneau P_[] = {__VA_ARGS__}; cTube(c, P_, (int)(sizeof P_ / sizeof *P_), seg, col, 0, (d0) * PI / 180, (d1) * PI / 180); } while (0)
/* une calotte de cheveux ou de capuche : jusqu'où elle descend devant, sur les côtés, derrière (degrés depuis le sommet) */
static void cCalotte(Constr *c, V3 o, V3 r, float dv, float co, float de, V3 col, int lon, int lat) {
    for (int i = 0; i < lon; i++) for (int j = 0; j < lat; j++) { V3 q[4]; float uv[8]; for (int s = 0; s < 4; s++) { int ii = i + (s == 1 || s == 2), jj = j + (s >= 2); float p = 2 * PI * ii / lon, f = cosf(p), m = (f > 0 ? lerpf(co, dv, doux(.25f, .95f, f)) : lerpf(co, de, -f)) * PI / 180, u = (float)jj / lat, t = m * u, k = 1 - .1f * doux(.86f, 1, u); q[s] = v3(o.x + r.x * k * sinf(t) * sinf(p), o.y + r.y * k * cosf(t), o.z + r.z * k * sinf(t) * f); uv[s * 2] = p * r.x; uv[s * 2 + 1] = t * r.y; }
        float a[6] = {uv[0], uv[1], uv[2], uv[3], uv[4], uv[5]}, b[6] = {uv[0], uv[1], uv[4], uv[5], uv[6], uv[7]}; triDehors(c, q[0], q[1], q[2], o, col, 0, a); triDehors(c, q[0], q[2], q[3], o, col, 0, b); }
}
#define BOULE(px, py, pz, tx, ty, tz, col, a, b) cSphere(c, transfo(v3(px, py, pz), v3(0, 0, 0), v3(tx, ty, tz)), col, 0, a, b)
#define BOULER(px, py, pz, ax, ay, az, tx, ty, tz, col, a, b) cSphere(c, transfo(v3(px, py, pz), v3(ax, ay, az), v3(tx, ty, tz)), col, 0, a, b)

enum { CO_CHAUVE, CO_COURT, CO_EPIS, CO_LONG, CO_TRESSES, CO_CHIGNON, CO_QUEUE, CO_BOUCLES };
enum { CH_RIEN, CH_TOQUE, CH_ETOILE, CH_MARMITE, CH_BONNET, CH_LUNETTES, CH_CAPUCHE, CH_COURONNE, CH_HAUT, CH_PAILLE, CH_SORCIERE, CH_BERET, CH_BANDEAU, CH_COIFFE, CH_PLUME, CH_CASQUE };
enum { TE_TABLIER = 1, TE_ROBE = 2, TE_CAPE = 4, TE_COURTES = 8, TE_CEINTURE = 16, TE_PLASTRON = 32, TE_NOEUD = 64, TE_ECHARPE = 128, TE_MANTEAU = 256, TE_BOUTONS = 512, TE_EPAULES = 1024, TE_GANTS = 2048, TE_BRETELLES = 4096, TE_FLOTTE = 8192 };
typedef struct { V3 peau, chev, oeil, haut, bas, tab, acc, pied, ch1, ch2, ch3; int coiffure, chapeau, tenue, barbe, txHaut; float gros, joues; } Allure;      /* barbe : 0 non, 1 moustache, 2 barbe, 3 longue barbe ; joues : 0 à 1 */

static void persoPivots(float g) {
    static const float P[B_N][3] = {{0, .41f, 0}, {0, .47f, 0}, {0, .8f, 0}, {0, 1.015f, 0}, {0, 1.2f, -.03f}, {0, .43f, .06f}, {0, .43f, -.06f}, {.178f, .715f, 0}, {-.178f, .715f, 0}, {.232f, .575f, 0}, {-.232f, .575f, 0}, {.272f, .44f, .012f}, {-.272f, .44f, .012f}, {.082f, .395f, 0}, {-.082f, .395f, 0}, {.09f, .225f, .005f}, {-.09f, .225f, .005f}, {.094f, .075f, -.01f}, {-.094f, .075f, -.01f}};
    float e = (g - 1) * .17f; for (int i = 0; i < B_N; i++) { PX.piv[i] = v3(P[i][0], P[i][1], P[i][2]); if (i >= B_BRAS && i < B_CUI) PX.piv[i].x += P[i][0] > 0 ? e : -e; if (i >= B_CUI) PX.piv[i].x *= 1 + (g - 1) * .6f; }
}
/* le visage : des yeux qui clignent (B_YEUX), sourcils, nez, bouche, joues */
static float surTete(float x, float y) { float a = x / .262f, b = (y - 1.02f) / .25f; return .24f * sqrtf(fmaxf(0, 1 - a * a - b * b)); }
/* un sourire, un sourcil : un trait arrondi posé sur la peau, de x0 à x1, qui monte de « courbe » aux bouts */
static void trait(float xc, float yc, float l, float courbe, float pente, float ep, float av, V3 col, int n) { Constr *c = &PX.c; for (int i = 0; i < n; i++) { float t = n > 1 ? 2.f * i / (n - 1) - 1 : 0, x = xc + l * t, y = yc + courbe * t * t + pente * t, f = 1 - .35f * t * t, an = atan2f(2 * courbe * t + pente, l) * 180 / PI; BOULER(x, y, surTete(x, y) + av, 0, x * 190, an, l / (n - 1) * 1.5f, ep * f, ep * .8f, col, 8, 5); } }
static void visage(const Allure *a) {
    Constr *c = &PX.c; V3 n = HX("#241a24"), bl = HX("#ffffff"); UNI; float ye = 1.012f, xe = .104f, ze = surTete(xe, ye);
    /* l'œil, du fond vers l'avant : le contour sombre, le blanc, l'iris (sombre en haut, clair en bas), la pupille, deux éclats */
    for (int s = -1; s <= 1; s += 2) { float r = 23 * s, x = xe * s; V3 d = v3(sinf(r * PI / 180), 0, cosf(r * PI / 180)); 
#define OEIL(dx, dy, av, rx, ry, rz, col, l) cSphere(c, transfo(v3(x + (dx) * d.z + d.x * (av), ye + (dy), ze - .014f + d.z * (av)), v3(0, r, 0), v3(rx, ry, rz)), col, l, 16, 10)
        OEIL(0, .004f, -.002f, .061f, .08f, .018f, n, 0); OEIL(0, -.003f, .002f, .055f, .072f, .0195f, bl, .25f); OEIL(-.004f * s, -.004f, .006f, .044f, .062f, .0185f, assombrir(a->oeil, .62f), 0); OEIL(-.004f * s, -.02f, .0085f, .037f, .043f, .0175f, assombrir(a->oeil, 1.5f), .25f); OEIL(-.004f * s, .002f, .0125f, .022f, .036f, .0155f, n, 0);
        OEIL(.014f, .029f, .0185f, .0155f, .019f, .012f, bl, 1); OEIL(-.017f, -.026f, .0185f, .0085f, .01f, .01f, bl, .9f); 
#undef OEIL
        for (int k = 0; k < 2; k++) BOULER((xe + .052f + k * .008f) * s, ye + .045f - k * .022f, ze - .026f - k * .006f, 0, 38 * s, 28 * s, .02f, .0065f, .008f, n, 7, 4); }        /* deux cils */
    pPoids(B_YEUX);
    V3 so = assombrir(a->chev, .72f); for (int s = -1; s <= 1; s += 2) trait(.108f * s, 1.128f, .042f, -.01f, -.006f * s, .0105f, .006f, so, 9); pPoids(B_TETE);
    V3 pf = vlerp(a->peau, HX("#d8705a"), .22f); BOULE(0, .962f, surTete(0, .962f) + .006f, .02f, .016f, .018f, pf, 10, 6); if (a->joues > 0) for (int s = -1; s <= 1; s += 2) BOULER(.168f * s, .938f, surTete(.168f, .938f) - .008f, 0, 42 * s, 0, .038f, .025f, .011f, vlerp(a->peau, HX("#ff6a6a"), .48f * a->joues), 12, 7);
    if (a->barbe < 2) trait(0, .902f, .038f, .015f, 0, .0075f, .0045f, HX("#8a2f34"), 11);
    if (a->peau.x >= 0) for (int s = -1; s <= 1; s += 2) { BOULE(.262f * s, .99f, -.015f, .028f, .046f, .036f, a->peau, 12, 8); BOULE(.28f * s, .99f, -.005f, .012f, .026f, .019f, pf, 8, 5); }
    if (a->barbe) for (int s = -1; s <= 1; s += 2) { BOULER(.045f * s, .93f, surTete(.045f, .93f) + .008f, 0, 10 * s, -14 * s, .055f, .021f, .022f, a->chev, 12, 7); if (a->barbe == 1) BOULER(.098f * s, .938f, surTete(.098f, .938f) + .009f, 0, 20 * s, 34 * s, .026f, .012f, .014f, a->chev, 9, 5); }
    pPoids(B_TETE);
    if (a->barbe >= 2) { float l = a->barbe == 3 ? .2f : .07f; cCalotte(c, v3(0, .98f, .005f), v3(.268f, -.22f, .25f), 62, 84, 40, a->chev, 20, 6); TUBE(a->chev, 14, {0, .88f, .14f, .17f, .1f}, {0, .84f - l * .3f, .165f, .14f, .085f}, {0, .82f - l * .7f, .18f, .08f, .055f}, {0, .8f - l, .185f, 0, 0}); for (int i = -2; i <= 2; i++) TUBE(assombrir(a->chev, i & 1 ? 1.14f : .92f), 7, {i * .055f, .885f, .2f - i * i * .012f, .03f, .02f}, {i * .045f, .84f - l * .4f, .235f - i * i * .012f, .034f, .022f}, {i * .026f, .81f - l * (.95f - .1f * (i & 1)), .215f, 0, 0}); pPoids(B_TETE); }
}
/* une mèche : un ruban épais qui suit le crâne de (azimut p0, angle t0 depuis le sommet) à (p1, t1), en degrés, et finit en pointe ; « leve » : la pointe s'écarte */
static void meche(float p0, float t0, float p1, float t1, float w, float ep, float leve, V3 col) {
    enum { NM = 7, SG = 8 }; static const float PR[NM + 1] = {.45f, .82f, 1, 1, .9f, .7f, .4f, 0}; Constr *c = &PX.c; V3 o = v3(0, 1.03f, -.012f), P[NM + 1], B[NM + 1], N[NM + 1];
    for (int i = 0; i <= NM; i++) { float u = (float)i / NM, t = lerpf(t0, t1, u) * PI / 180, p = lerpf(p0, p1, u * u * .4f + u * .6f) * PI / 180, k = 1 + leve * u * u + .012f * sinf(u * PI); float b = t > PI * .55f ? .045f * (t - PI * .55f) : 0; P[i] = v3(o.x + (.287f - b) * k * sinf(t) * sinf(p), o.y + .272f * k * cosf(t), o.z + (.27f - b) * k * sinf(t) * cosf(p)); }
    for (int i = 0; i <= NM; i++) { V3 T = vnorm(vsub(P[i < NM ? i + 1 : NM], P[i ? i - 1 : 0])), n = vnorm(vsub(P[i], o)); n = vnorm(vsub(n, vmul(T, vdot(n, T)))); N[i] = n; B[i] = vcross(T, n); }
    for (int i = 0; i < NM; i++) { V3 m = vmul(vadd(P[i], P[i + 1]), .5f); for (int k = 0; k < SG; k++) { V3 q[4]; for (int s = 0; s < 4; s++) { int ii = i + (s >= 2); float t = 2 * PI * (k + (s == 1 || s == 2)) / SG; q[s] = vadd(P[ii], vadd(vmul(B[ii], cosf(t) * w * PR[ii]), vmul(N[ii], sinf(t) * ep * (.3f + .7f * PR[ii]) * (ii < NM)))); } float uv[6] = {0}; V3 cc = k == 1 || k == 2 ? assombrir(col, 1.1f) : col; triDehors(c, q[0], q[1], q[2], m, cc, 0, uv); triDehors(c, q[0], q[2], q[3], m, cc, 0, uv); } }
}
static void coiffure(const Allure *a) {
    Constr *c = &PX.c; V3 h = a->chev, o = v3(0, 1.03f, -.012f), h2 = vlerp(assombrir(h, 1.28f), HX("#ffe8c0"), .1f), h3 = assombrir(h, .86f); int cache = a->chapeau && a->chapeau != CH_LUNETTES && a->chapeau != CH_COURONNE && a->chapeau != CH_BANDEAU, lg = a->coiffure == CO_LONG; UNI; if (a->coiffure == CO_CHAUVE || a->chapeau == CH_CAPUCHE) return;
    cCalotte(c, o, v3(.281f, .266f, .265f), 54, lg ? 108 : 88, lg ? 140 : 118, h3, 24, 9); pPoids(B_TETE); if (a->coiffure == CO_BOUCLES) {
        for (int i = 0; i < 18; i++) { float p = .85f + i * (2 * PI - 1.7f) / 17, y = 1.02f + (i % 3) * (cache ? .05f : .1f); BOULE(.265f * sinf(p), y - .05f * (i & 1), .25f * cosf(p) - .015f, .078f, .078f, .072f, i % 3 == 0 ? h2 : i % 3 == 1 ? h : assombrir(h, 1.12f), 11, 8); } if (!cache) for (int i = 0; i < 9; i++) BOULE(.15f * sinf(i * .7f), 1.27f, .14f * cosf(i * .7f) - .02f, .085f, .075f, .085f, i % 3 ? h : h2, 11, 8);
        for (int i = -2; i <= 2; i++) BOULE(i * .075f, 1.195f - i * i * .008f, .2f - i * i * .014f, .058f, .052f, .045f, i & 1 ? h2 : h, 11, 8); pPoids(B_TETE); return; }
    float haut = cache ? 42 : 6;
    /* la frange, balayée d'un côté, avec une mèche claire */
    { static const float F[8][5] = {{-66, -74, 96, .052f, 0}, {-46, -58, 76, .056f, 1}, {-27, -44, 69, .054f, 0}, {-9, -25, 66, .056f, 2}, {10, -3, 63, .055f, 0}, {28, 27, 67, .056f, 1}, {47, 53, 77, .056f, 0}, {66, 74, 97, .052f, 0}}; for (int i = 0; i < 8; i++) meche(F[i][0] * (cache ? 1 : .8f), haut + 4, F[i][1], F[i][2], F[i][3], .026f, .05f, F[i][4] > 1 ? h2 : F[i][4] > 0 ? assombrir(h, 1.13f) : h); }
    /* les côtés et la nuque */
    int nn = lg ? 9 : 11; for (int i = 0; i < nn; i++) { float p = 88 + i * 184.f / (nn - 1); if (lg) { float s = p > 180 ? -1 : 1; (void)s; meche(p, haut, p, 118, .066f, .03f, .02f, i % 3 == 1 ? h2 : i & 1 ? assombrir(h, 1.1f) : h); } else meche(p + 8 * (i & 1 ? 1 : -1) * .5f, haut + (i & 1) * 8, p + (i & 1 ? 6 : -5), 112 + (i % 3) * 7 + (p > 130 && p < 230 ? 10 : 0), .064f, .03f, a->coiffure == CO_EPIS ? .2f : .07f, i % 4 == 1 ? h2 : i & 1 ? assombrir(h, 1.1f) : h); }
    pPoids(B_TETE);
    if (a->coiffure == CO_EPIS && !cache) { static const float E[9][4] = {{-20, 38, .42f, 0}, {25, 42, .4f, 2}, {70, 48, .4f, 1}, {-72, 48, .42f, 0}, {115, 58, .38f, 2}, {-118, 58, .38f, 1}, {160, 62, .36f, 0}, {-160, 66, .36f, 2}, {5, 28, .5f, 1}}; for (int i = 0; i < 9; i++) meche(E[i][0], 4, E[i][0] * 1.05f, E[i][1], .07f, .045f, E[i][2], E[i][3] > 1 ? h2 : E[i][3] > 0 ? assombrir(h, 1.12f) : h); pPoids(B_MECHE); }
    else if (!cache) { meche(-160, 4, -35, 34, .05f, .03f, .16f, h2); meche(170, 6, 40, 30, .045f, .028f, .2f, h); pPoids(B_MECHE); }
    if (lg) { PAN(h3, 16, 95, 265, {0, 1.02f, -.02f, .275f, .26f}, {0, .88f, -.03f, .268f, .262f}, {0, .72f, -.04f, .24f, .23f}, {0, .62f, -.04f, .19f, .18f}); for (int i = 0; i < 8; i++) { float t = (100 + i * 160.f / 7) * PI / 180, x = sinf(t), z = cosf(t), y = .56f - .035f * (i & 1) - .03f * fabsf(z); TUBE(i % 3 == 1 ? h2 : i & 1 ? assombrir(h, 1.1f) : h, 9, {.272f * x, 1.03f, .262f * z - .02f, .058f, .04f}, {.283f * x, .88f, .275f * z - .03f, .066f, .046f}, {.26f * x, .72f, .255f * z - .04f, .06f, .042f}, {.235f * x, .63f, .235f * z - .04f, .04f, .03f}, {.225f * x, y, .235f * z - .04f, 0, 0}); }
        for (int s = -1; s <= 1; s += 2) TUBE(h, 9, {.25f * s, 1.05f, .1f, .03f, .035f}, {.275f * s, .95f, .105f, .038f, .045f}, {.262f * s, .82f, .1f, .032f, .038f}, {.24f * s, .72f, .1f, 0, 0}); pPoids(B_TETE); }
    if (a->coiffure == CO_TRESSES) for (int s = -1; s <= 1; s += 2) { for (int i = 0; i < 5; i++) BOULER(.266f * s + s * i * .006f, .9f - i * .064f, .03f + i * .012f, 0, 0, (i & 1 ? 26 : -26), .053f - i * .003f, .044f, .052f - i * .003f, i % 3 == 1 ? h2 : i & 1 ? h : assombrir(h, 1.1f), 11, 7); pPoids(B_TETE); BOULE(.292f * s, .578f, .08f, .038f, .022f, .038f, a->acc, 10, 6); for (int k = -1; k <= 1; k++) BOULER(.294f * s + k * .016f, .535f, .085f, 0, 0, k * 16, .018f, .042f, .024f, k ? h : h2, 8, 6); pPoids(B_TETE); }
    if (a->coiffure == CO_CHIGNON) { BOULE(0, 1.33f, -.1f, .115f, .105f, .115f, h, 16, 10); for (int i = 0; i < 5; i++) { float t = i * 1.257f; BOULER(.075f * sinf(t), 1.34f + .02f * cosf(t * 2), -.1f + .075f * cosf(t), 20 * cosf(t), t * 57.3f, 35, .075f, .04f, .06f, i & 1 ? h2 : assombrir(h, 1.1f), 11, 7); } BOULER(0, 1.255f, -.085f, 8, 0, 0, .085f, .022f, .085f, a->acc, 16, 6); pPoids(B_MECHE); }
    if (a->coiffure == CO_QUEUE) { BOULE(0, 1.17f, -.285f, .05f, .05f, .035f, a->acc, 12, 7); pPoids(B_TETE); for (int k = -1; k <= 1; k++) TUBE(k ? h : h2, 10, {k * .02f, 1.18f, -.28f, .03f, .03f}, {k * .05f, 1.15f, -.35f, .05f, .055f}, {k * .06f, 1.03f, -.39f, .055f, .055f}, {k * .05f, .89f, -.385f, .04f, .04f}, {k * .025f, .77f + .03f * (k != 0), -.35f, 0, 0}); pPoids(B_MECHE); }
    UNI;
}
static void chapeauFormes(int type, V3 a, V3 b, V3 d) {
    Constr *c = &PX.c;
    switch (type) {
    case CH_TOQUE: case CH_ETOILE: UNI; TUBE(b, 24, {0, 1.215f, -.035f, .232f, .222f}, {0, 1.22f, -.035f, .25f, .24f}, {0, 1.295f, -.04f, .236f, .228f}, {0, 1.3f, -.04f, .21f, .2f}); if (type == CH_ETOILE) for (int s = 0; s < 5; s++) { float t = s * .5f - 1.f; BOULER(.244f * sinf(t), 1.258f, -.037f + .235f * cosf(t), 0, t * 57, 45, .024f, .024f, .012f, d, 6, 4); } pPoids(B_TETE);
        TUBE(a, 24, {0, 1.285f, -.04f, .215f, .208f}, {0, 1.33f, -.04f, .222f, .216f}, {0, 1.39f, -.045f, .262f, .254f}, {0, 1.46f, -.045f, .272f, .264f}, {0, 1.51f, -.045f, .2f, .195f}, {0, 1.525f, -.045f, 0, 0}); for (int i = 0; i < 8; i++) { float t = i * PI / 4; BOULE(.17f * sinf(t), 1.46f + .012f * (i & 1), -.045f + .165f * cosf(t), .1f, .078f, .1f, assombrir(a, i & 1 ? 1 : .96f), 14, 9); } BOULE(0, 1.5f, -.045f, .13f, .065f, .13f, a, 14, 9); for (int i = 0; i < 12; i++) { float t = i * PI / 6 + .2f; BOULE(.226f * sinf(t), 1.335f, -.04f + .22f * cosf(t), .008f, .045f, .008f, assombrir(a, .86f), 6, 5); } pPoids(B_MECHE); break;
    case CH_MARMITE: TX(TX_MARTELE, 1.6f); TUBE(a, 20, {0, 1.12f, -.02f, .3f, .29f}, {0, 1.14f, -.02f, .315f, .305f}, {0, 1.3f, -.02f, .31f, .3f}, {0, 1.37f, -.02f, .26f, .25f}, {0, 1.4f, -.02f, .12f, .12f}, {0, 1.405f, -.02f, 0, 0}); TX(TX_METAL, 1.5f); TUBE(b, 20, {0, 1.1f, -.02f, .3f, .29f}, {0, 1.1f, -.02f, .335f, .325f}, {0, 1.135f, -.02f, .335f, .325f}, {0, 1.14f, -.02f, .31f, .3f}); for (int s = -1; s <= 1; s += 2) TUBE(b, 7, {.3f * s, 1.26f, .05f, .018f, .018f}, {.37f * s, 1.27f, .04f, .02f, .02f}, {.385f * s, 1.27f, -.02f, .02f, .02f}, {.37f * s, 1.27f, -.08f, .02f, .02f}, {.3f * s, 1.26f, -.09f, .018f, .018f}); BOULE(0, 1.43f, -.02f, .045f, .045f, .045f, d, 10, 7); pPoids(B_TETE); break;
    case CH_BONNET: TX(TX_LAINE, 1.5f); TUBE(b, 20, {0, 1.13f, -.02f, .28f, .27f}, {0, 1.13f, -.02f, .305f, .295f}, {0, 1.21f, -.02f, .305f, .295f}, {0, 1.22f, -.02f, .28f, .27f}); pPoids(B_TETE); TUBE(a, 20, {0, 1.2f, -.02f, .285f, .275f}, {0, 1.3f, -.03f, .33f, .32f}, {0, 1.38f, -.04f, .28f, .27f}, {0, 1.44f, -.06f, .15f, .15f}, {0, 1.46f, -.07f, 0, 0}); UNI; BOULE(.19f, 1.36f, .15f, .055f, .04f, .05f, d, 9, 6); BOULE(-.15f, 1.4f, .1f, .06f, .035f, .055f, d, 9, 6); BOULE(.02f, 1.43f, -.16f, .06f, .035f, .055f, d, 9, 6); pPoids(B_MECHE); break;
    case CH_LUNETTES: TX(TX_CUIR, 1.5f); TUBE(b, 20, {0, 1.13f, -.012f, .26f, .245f}, {0, 1.135f, -.012f, .284f, .27f}, {0, 1.18f, -.012f, .264f, .25f}, {0, 1.185f, -.012f, .24f, .23f}); TX(TX_METAL, 1); for (int s = -1; s <= 1; s += 2) { cTronc(c, transfo(v3(.095f * s, 1.17f, .265f), v3(72, 18 * s, 0), v3(.078f, .05f, .078f)), 1.05f, 1, a, 0, 16); cTronc(c, transfo(v3(.098f * s, 1.176f, .287f), v3(72, 18 * s, 0), v3(.06f, .02f, .06f)), 1, 1, d, .35f, 16); } UNI; pPoids(B_TETE); break;
    case CH_CAPUCHE: TX(TX_TISSU, 1.4f); cCalotte(c, v3(0, 1.035f, -.03f), v3(.325f, .31f, .31f), 56, 100, 150, a, 24, 9); PAN(a, 20, 40, 320, {0, .74f, -.01f, .2f, .17f}, {0, .8f, -.02f, .24f, .2f}, {0, .9f, -.03f, .3f, .28f}); pPoids(B_TETE); TUBE(a, 10, {0, 1.24f, -.2f, .15f, .13f}, {0, 1.28f, -.32f, .09f, .08f}, {0, 1.26f, -.43f, .04f, .04f}, {0, 1.2f, -.5f, 0, 0}); pPoids(B_MECHE); UNI; BOULE(0, .765f, .2f, .035f, .035f, .02f, d, 10, 6); pPoids(B_TORSE); break;
    case CH_COURONNE: TX(TX_MARTELE, 1.5f); TUBE(a, 18, {0, 1.21f, -.02f, .195f, .185f}, {0, 1.21f, -.02f, .222f, .212f}, {0, 1.31f, -.02f, .225f, .215f}, {0, 1.31f, -.02f, .207f, .197f}, {0, 1.22f, -.02f, .195f, .185f}); for (int s = 0; s < 6; s++) { float t = s * 1.047f; cTronc(c, transfo(v3(.215f * sinf(t), 1.355f, -.02f + .205f * cosf(t)), v3(0, 0, 0), v3(.05f, .1f, .03f)), 1, 0, a, .08f, 6); cSphere(c, transfo(v3(.218f * sinf(t), 1.415f, -.02f + .208f * cosf(t)), v3(0, 0, 0), v3(.022f, .022f, .022f)), d, .3f, 7, 5); } UNI; BOULE(0, 1.265f, .2f, .032f, .036f, .018f, d, 8, 6); pPoids(B_TETE); break;
    case CH_HAUT: TX(TX_TISSU, 1.4f); TUBE(a, 20, {0, 1.225f, -.02f, .2f, .2f}, {0, 1.225f, -.02f, .36f, .33f}, {0, 1.245f, -.02f, .36f, .33f}, {0, 1.25f, -.02f, .22f, .215f}, {0, 1.4f, -.02f, .205f, .2f}, {0, 1.55f, -.02f, .225f, .22f}, {0, 1.56f, -.02f, .2f, .2f}, {0, 1.56f, -.02f, 0, 0}); UNI; TUBE(b, 20, {0, 1.25f, -.02f, .226f, .22f}, {0, 1.31f, -.02f, .22f, .214f}); pPoids(B_TETE); break;
    case CH_PAILLE: TX(TX_PAILLE, 1.6f); TUBE(a, 22, {0, 1.17f, -.01f, .2f, .2f}, {0, 1.13f, -.01f, .46f, .43f}, {0, 1.15f, -.01f, .46f, .43f}, {0, 1.21f, -.01f, .29f, .28f}, {0, 1.34f, -.02f, .24f, .23f}, {0, 1.38f, -.02f, .15f, .15f}, {0, 1.39f, -.02f, 0, 0}); TX(TX_TISSU, 1.5f); TUBE(b, 22, {0, 1.205f, -.01f, .296f, .286f}, {0, 1.265f, -.015f, .276f, .266f}); UNI; for (int i = 0; i < 5; i++) BOULE(.2f + .035f * sinf(i * 1.257f), 1.25f + .035f * cosf(i * 1.257f), .2f, .026f, .026f, .018f, d, 8, 5); BOULE(.2f, 1.25f, .215f, .018f, .018f, .014f, HX("#ffd447"), 8, 5); pPoids(B_TETE); break;
    case CH_SORCIERE: TX(TX_TISSU, 1.4f); TUBE(a, 22, {0, 1.2f, -.02f, .2f, .2f}, {0, 1.17f, -.02f, .43f, .4f}, {0, 1.19f, -.02f, .43f, .4f}, {0, 1.225f, -.02f, .25f, .24f}, {0, 1.35f, -.03f, .18f, .175f}); UNI; TUBE(b, 22, {0, 1.225f, -.02f, .257f, .247f}, {0, 1.28f, -.025f, .232f, .224f}); BT(0, 1.253f, .226f, .035f, .03f, .01f, d); pPoids(B_TETE); TX(TX_TISSU, 1.4f); TUBE(a, 14, {0, 1.34f, -.03f, .185f, .18f}, {0, 1.48f, -.06f, .11f, .11f}, {.03f, 1.6f, -.12f, .06f, .06f}, {.07f, 1.66f, -.21f, .03f, .03f}, {.09f, 1.65f, -.27f, 0, 0}); pPoids(B_MECHE); break;
    case CH_BERET: TX(TX_LAINE, 1.5f); TUBE(a, 20, {0, 1.21f, -.05f, .24f, .23f}, {.015f, 1.25f, -.055f, .3f, .29f}, {.025f, 1.29f, -.06f, .295f, .285f}, {.035f, 1.33f, -.065f, .2f, .19f}, {.04f, 1.345f, -.065f, 0, 0}); BOULE(.04f, 1.36f, -.065f, .02f, .03f, .02f, a, 7, 5); pPoids(B_TETE); break;
    case CH_BANDEAU: TX(TX_TISSU, 1.5f); TUBE(a, 20, {0, 1.13f, -.012f, .26f, .245f}, {0, 1.135f, -.012f, .284f, .27f}, {0, 1.2f, -.012f, .252f, .24f}, {0, 1.205f, -.012f, .225f, .215f}); BOULE(.03f, 1.17f, -.3f, .04f, .035f, .03f, a, 8, 6); BOULER(.07f, 1.1f, -.31f, 20, 0, 25, .025f, .075f, .012f, a, 8, 5); BOULER(-.01f, 1.09f, -.31f, 20, 0, -12, .025f, .08f, .012f, a, 8, 5); pPoids(B_TETE); break;
    case CH_COIFFE: TX(TX_TISSU, 1.5f); TUBE(a, 20, {0, 1.2f, -.03f, .27f, .26f}, {0, 1.28f, -.04f, .28f, .27f}, {0, 1.36f, -.05f, .2f, .2f}, {0, 1.38f, -.05f, 0, 0}); for (int i = 0; i < 15; i++) { float t = i * 2 * PI / 15; BOULE(.275f * sinf(t), 1.195f, -.028f + .265f * cosf(t), .05f, .034f, .042f, b, 8, 5); } pPoids(B_TETE); break;
    case CH_PLUME: TX(TX_TISSU, 1.4f); TUBE(a, 20, {0, 1.2f, -.02f, .2f, .2f}, {0, 1.19f, -.02f, .37f, .35f}, {0, 1.21f, -.02f, .37f, .35f}, {0, 1.225f, -.02f, .25f, .24f}, {0, 1.34f, -.03f, .21f, .2f}, {0, 1.35f, -.03f, 0, 0}); pPoids(B_TETE); TX(TX_PLUMES, 2); TUBE(d, 8, {.24f, 1.24f, .02f, .02f, .03f}, {.3f, 1.36f, -.06f, .025f, .06f}, {.32f, 1.47f, -.18f, .025f, .065f}, {.3f, 1.5f, -.32f, .02f, .04f}, {.28f, 1.47f, -.4f, 0, 0}); pPoids(B_MECHE); break;
    case CH_CASQUE: TX(TX_METAL, 1.4f); cCalotte(c, v3(0, 1.04f, -.015f), v3(.31f, .3f, .3f), 60, 96, 118, a, 22, 7); TX(TX_MARTELE, 1.4f); BOULER(0, 1.17f, .245f, -20, 0, 0, .025f, .11f, .025f, b, 8, 6); pPoids(B_TETE); TX(TX_PLUMES, 2); for (int i = 0; i < 6; i++) BOULE(0, 1.36f + .03f * sinf(i * .6f), .1f - i * .07f, .035f, .075f, .06f, d, 8, 6); pPoids(B_MECHE); break;
    }
    UNI;
}
static void persoDebut(float g) { PX.n = 0; PX.c.n = 0; persoPivots(g); UNI; }
static void persoFin(Perso *q) {
    lisser(&PX.c); int n = PX.c.n; float *v = (float *)malloc(sizeof(float) * VFOS * (size_t)(n + 1)); liberer(&q->m);
    for (int i = 0; i < n; i++) { memcpy(v + (size_t)i * VFOS, PX.c.v + (size_t)i * VF, sizeof(float) * VF); memcpy(v + (size_t)i * VFOS + VF, PX.w[i], sizeof(float) * 8); }
    q->m = envoyerOs(v, n); free(v); memcpy(q->piv, PX.piv, sizeof PX.piv); PX.c.n = PX.n = 0; UNI;
}
static void persoHumain(const Allure *a) {
    Constr *c = &PX.c; float g = a->gros, h = (g - 1) * .17f; V3 fonce = assombrir(a->haut, .82f); int tx = a->txHaut ? a->txHaut : TX_TISSU, te = a->tenue; persoDebut(g);
    /* les jambes, les chaussures */
    for (int k = 0; k < 2; k++) { float s = k ? -1 : 1, x = PX.piv[B_CUI + k].x, x1 = PX.piv[B_TIB + k].x, x2 = PX.piv[B_PIED + k].x, j = 1 + (g - 1) * .5f; TX(TX_TISSU, 1.4f);
        TUBE(a->bas, 12, {x * .8f, .45f, 0, .06f * j, .07f * j}, {x, .4f, 0, .082f * j, .088f * j}, {x, .33f, .002f, .078f * j, .082f * j}, {x1, .25f, .006f, .066f * j, .068f * j}, {x1, .2f, .004f, .063f * j, .064f * j}, {x2, .12f, -.006f, .058f * j, .06f * j}, {x2, .095f, -.008f, .06f * j, .062f * j}, {x2, .09f, -.008f, .04f, .04f}); pPoids(PM_JAMBE + k);
        TX(TX_CUIR, 2); V3 p2 = assombrir(a->pied, .68f); TUBE(a->pied, 12, {x2, .05f, -.015f, .055f, .06f}, {x2, .1f, -.012f, .058f, .062f}, {x2, .15f, -.008f, .068f, .07f}, {x2, .155f, -.008f, .05f, .05f}); int n0 = c->n; BOULE(x2 + s * .004f, .052f, .03f, .066f, .054f, .112f, a->pied, 14, 8); for (int i = n0; i < c->n; i++) { float *q = c->v + (size_t)i * VF; if (q[1] < .014f) q[1] = .014f; } TUBE(p2, 14, {x2 + s * .004f, 0, .03f, .04f, .08f}, {x2 + s * .004f, .001f, .03f, .07f, .117f}, {x2 + s * .004f, .024f, .03f, .07f, .117f}, {x2 + s * .004f, .026f, .03f, .05f, .09f}); pPoids(B_PIED + k); }
    /* le corps */
    TX(tx, 1.4f); float ve = h * .6f; TUBE(a->haut, 18, {0, .35f, 0, .1f, .09f}, {0, .37f, 0, .158f + h, .138f + h}, {0, .43f, ve * .4f, .166f + h, .144f + h}, {0, .52f, ve, .158f + h, .136f + h}, {0, .61f, ve * .7f, .166f + h * .9f, .137f + h * .8f}, {0, .69f, .002f, .17f + h * .8f, .13f + h * .5f}, {0, .745f, 0, .135f + h * .5f, .105f}, {0, .79f, 0, .075f, .072f}); pPoids(PM_VETEMENT);
    if (te & TE_ROBE) { TX(tx, 1.4f); TUBE(a->bas, 22, {0, .47f, ve, .15f + h, .13f + h}, {0, .44f, ve * .5f, .175f + h, .155f + h}, {0, .34f, 0, .22f + h, .2f + h}, {0, .2f, 0, .27f + h, .25f + h}, {0, .09f, 0, .295f + h, .275f + h}, {0, .085f, 0, .27f + h, .25f + h}); UNI; TUBE(a->acc, 22, {0, .125f, 0, .291f + h, .271f + h}, {0, .095f, 0, .3f + h, .28f + h}); pPoids(PM_VETEMENT); }
    if (te & TE_MANTEAU) { TX(tx, 1.4f); PAN(fonce, 20, 24, 336, {0, .75f, 0, .14f + h * .5f, .115f}, {0, .69f, 0, .184f + h * .8f, .146f + h * .5f}, {0, .52f, ve, .176f + h, .154f + h}, {0, .42f, ve * .4f, .19f + h, .17f + h}, {0, .28f, 0, .215f + h, .2f + h}, {0, .17f, 0, .235f + h, .215f + h}); pPoids(PM_VETEMENT); }
    if (te & TE_TABLIER) { TX(TX_TISSU, 1.2f); PAN(a->tab, 16, -44, 44, {0, .705f, .002f, .182f + h * .8f, .141f + h * .5f}, {0, .66f, .002f + ve * .3f, .182f + h * .85f, .148f + h * .6f}, {0, .61f, ve * .7f, .18f + h * .9f, .151f + h * .8f}, {0, .52f, ve, .176f + h, .154f + h}); float rj = te & TE_ROBE ? 1 : 0; PAN(a->tab, 18, rj ? -72 : -98, rj ? 72 : 98, {0, .525f, ve, .176f + h, .154f + h}, {0, .43f, ve * .4f, .184f + h + .014f * rj, .162f + h + .012f * rj}, {0, .33f, 0, .2f + h + .036f * rj, .19f + h + .026f * rj}, {0, .235f, 0, .215f + h + .055f * rj, .21f + h + .044f * rj}); PAN(a->acc, 18, rj ? -73 : -99, rj ? 73 : 99, {0, .25f, 0, .214f + h + .053f * rj, .21f + h + .042f * rj}, {0, .228f, 0, .22f + h + .058f * rj, .215f + h + .047f * rj});
        TX(TX_TISSU, 1.2f); PAN(assombrir(a->tab, .93f), 6, -24, 24, {0, .4f, .012f, .185f + h + .02f * rj, .17f + h + .016f * rj}, {0, .31f, .012f, .204f + h + .04f * rj, .195f + h + .03f * rj}); PAN(a->acc, 22, 0, 360, {0, .497f, ve, .182f + h, .16f + h}, {0, .533f, ve, .181f + h, .159f + h}); for (int s = -1; s <= 1; s += 2) BOULER(.045f * s, .515f, -.158f - h + ve, 0, 0, 25 * s, .045f, .026f, .02f, a->acc, 8, 5); pPoids(PM_VETEMENT); }
    if (te & TE_CEINTURE) { TX(TX_CUIR, 2); TUBE(HX("#5a3a24"), 20, {0, .435f, ve * .4f, .16f + h, .14f + h}, {0, .438f, ve * .4f, .178f + h, .157f + h}, {0, .478f, ve * .7f, .175f + h, .154f + h}, {0, .48f, ve * .7f, .15f + h, .13f + h}); UNI; BT(0, .458f, .156f + h + ve * .6f, .03f, .024f, .008f, a->acc); pPoids(PM_VETEMENT); }
    if (te & TE_PLASTRON) { TX(TX_METAL, 1.4f); TUBE(a->tab, 18, {0, .5f, ve, .16f + h, .14f + h}, {0, .5f, ve, .178f + h, .16f + h}, {0, .6f, ve * .7f, .186f + h, .168f + h * .8f}, {0, .69f, 0, .182f + h * .8f, .15f + h * .5f}, {0, .74f, 0, .14f + h * .5f, .115f}); UNI; BOULE(0, .62f, .168f + h, .025f, .035f, .012f, a->acc, 8, 6); pPoids(PM_VETEMENT); }
    if (te & TE_BOUTONS) { UNI; for (int i = 0; i < 4; i++) { float y = .69f - i * .075f; BOULE(0, y, .136f + h * .7f + (y < .6f ? ve : 0) + (i == 1 ? .004f : 0), .013f, .013f, .009f, a->acc, 8, 5); } pPoids(PM_VETEMENT); }
    if (te & TE_BRETELLES) { UNI; for (int s = -1; s <= 1; s += 2) TUBE(a->acc, 6, {.07f * s, .45f, .142f + h, .016f, .008f}, {.075f * s, .6f, .138f + h, .016f, .008f}, {.09f * s, .72f, .1f + h * .4f, .016f, .008f}, {.09f * s, .762f, .02f, .016f, .012f}, {.085f * s, .72f, -.105f - h * .4f, .016f, .008f}, {.06f * s, .5f, -.135f - h, .016f, .008f}); pPoids(PM_VETEMENT); }
    /* le cou, le col */
    UNI; TUBE(a->peau, 12, {0, .74f, 0, .06f, .058f}, {0, .86f, 0, .06f, .058f}); pPoids(B_TORSE); TX(tx, 1.4f); TUBE(te & TE_TABLIER ? a->tab : fonce, 16, {0, .765f, 0, .09f, .083f}, {0, .8f, 0, .1f, .094f}, {0, .803f, 0, .085f, .08f}, {0, .78f, 0, .07f, .066f}); pPoids(B_TORSE);
    if (te & TE_NOEUD) { UNI; for (int s = -1; s <= 1; s += 2) BOULER(.042f * s, .765f, .108f, 0, 0, 14 * s, .04f, .028f, .018f, a->acc, 8, 6); BOULE(0, .765f, .115f, .015f, .016f, .014f, assombrir(a->acc, .8f), 8, 5); pPoids(B_TORSE); }
    if (te & TE_ECHARPE) { TX(TX_LAINE, 1.6f); TUBE(a->acc, 18, {0, .755f, 0, .1f, .095f}, {0, .765f, .005f, .135f, .125f}, {0, .81f, .005f, .135f, .125f}, {0, .83f, 0, .1f, .095f}); BOULER(.07f, .67f, .145f, -6, 0, 6, .038f, .1f, .016f, a->acc, 9, 6); pPoids(B_TORSE); }
    /* les bras et les mains */
    for (int k = 0; k < 2; k++) { float s = k ? -1 : 1; V3 A = PX.piv[B_BRAS + k], B = PX.piv[B_AVB + k], C = PX.piv[B_MAIN + k]; int cs = (te & TE_COURTES) != 0; float j = 1 + (g - 1) * .35f; TX(tx, 1.4f);
        if (cs) { TUBE(a->haut, 12, {A.x - s * .055f, A.y + .03f, 0, .02f, .03f}, {A.x - s * .02f, A.y + .022f, 0, .055f * j, .06f * j}, {A.x + s * .012f, A.y - .02f, 0, .064f * j, .066f * j}, {(A.x + B.x) / 2, (A.y + B.y) / 2, 0, .066f * j, .067f * j}, {B.x - s * .01f, B.y + .03f, 0, .07f * j, .07f * j}, {B.x - s * .008f, B.y + .026f, 0, .045f, .045f}); UNI; TUBE(a->peau, 12, {B.x - s * .02f, B.y + .06f, 0, .046f * j, .047f * j}, {B.x, B.y, 0, .046f * j, .046f * j}, {(B.x + C.x) / 2, (B.y + C.y) / 2, .006f, .044f * j, .044f * j}, {C.x, C.y, .012f, .036f, .036f}, {C.x + s * .005f, C.y - .02f, .012f, .034f, .034f}); }
        else { TUBE(a->haut, 12, {A.x - s * .055f, A.y + .03f, 0, .02f, .03f}, {A.x - s * .02f, A.y + .022f, 0, .055f * j, .06f * j}, {A.x + s * .012f, A.y - .02f, 0, .062f * j, .064f * j}, {(A.x + B.x) / 2, (A.y + B.y) / 2, 0, .058f * j, .06f * j}, {B.x, B.y, 0, .056f * j, .057f * j}, {(B.x + C.x) / 2, (B.y + C.y) / 2, .006f, .055f * j, .055f * j}, {C.x - s * .003f, C.y + .012f, .012f, .056f * j, .056f * j}, {C.x - s * .003f, C.y + .008f, .012f, .035f, .035f}); UNI; TUBE(te & TE_TABLIER ? a->acc : fonce, 12, {C.x - s * .006f, C.y + .035f, .011f, .059f * j, .059f * j}, {C.x - s * .002f, C.y + .008f, .012f, .06f * j, .06f * j}, {C.x - s * .002f, C.y + .006f, .012f, .035f, .035f}); }
        pPoids(PM_BRAS + k); V3 m = te & TE_GANTS ? a->acc : a->peau; BOULER(C.x + s * .012f, C.y - .045f, .014f, 0, 0, 14 * s, .04f, .052f, .046f, m, 12, 8); BOULER(C.x - s * .012f, C.y - .032f, .05f, 40, 0, 0, .017f, .032f, .018f, m, 8, 6); for (int i = 0; i < 3; i++) BOULER(C.x + s * .022f, C.y - .078f, -.012f + i * .026f, 0, 0, 10 * s, .02f, .028f, .0145f, m, 7, 5); pPoids(B_MAIN + k);
        if (te & TE_EPAULES) { TX(TX_METAL, 1.4f); BOULER(A.x + s * .012f, A.y + .018f, 0, 0, 0, -24 * s, .088f, .062f, .088f, te & TE_PLASTRON ? a->tab : a->haut, 14, 8); UNI; BOULE(A.x + s * .05f, A.y + .05f, 0, .016f, .016f, .016f, a->acc, 7, 5); pPoids(B_BRAS + k); } }
    if (te & TE_CAPE) { TX(TX_TISSU, 1.2f); PAN(a->acc, 18, 82, 278, {0, .775f, 0, .11f, .1f}, {0, .73f, -.004f, .19f + h, .15f + h}, {0, .56f, -.03f, .225f + h, .175f + h}, {0, .36f, -.05f, .25f + h, .2f + h}, {0, .16f, -.07f, .28f + h, .23f + h}); pPoids(PM_CAPE); }
    /* la tête : des joues rondes, un petit menton */
    UNI; { int n0 = c->n; BOULE(0, 1.02f, 0, .262f, .25f, .24f, a->peau, 24, 16); for (int i = n0; i < c->n; i++) { float *q = c->v + (size_t)i * VF, d = (q[1] - 1.02f) / .25f; if (d < 0) { float r = 1 + .05f * sinf(-d * PI) - .1f * d * d * d * d; q[0] *= r; q[2] *= r; } } pPoids(B_TETE); }
    visage(a); coiffure(a); if (a->chapeau) chapeauFormes(a->chapeau, a->ch1, a->ch2, a->ch3);
}

/* ================================================================ bouger */
#define R(b) (q->r[b])
#define ANGLE(b, X, Y, Z, w) (R(b) = vlerp(R(b), v3(X, Y, Z), w))
/* les deux bras d'un métier ; t : le temps du geste */
static void gesteBras(int g, float t, float w, V3 *r) {
    struct { V3 *r; } Q = {r}, *q = &Q; float s = sinf(t * 5), c = cosf(t * 5), f = sinf(t * 9);
    switch (g) {
    case GS_REMUER: ANGLE(B_BRAS + 1, -.95f + .12f * c, .25f + .2f * s, -.1f, w); ANGLE(B_AVB + 1, -.75f + .12f * c, .2f * s, 0, w); ANGLE(B_BRAS, -.5f, -.2f, .25f, w); ANGLE(B_AVB, -.9f, -.4f, 0, w); R(B_TORSE) = vadd(R(B_TORSE), v3(.1f * w, .06f * s * w, 0)); R(B_TETE).x += .16f * w; break;
    case GS_MARTEAU: { float u = fmodf(t * 1.25f, 1), h = u < .6f ? doux(0, .5f, u) : 1 - doux(.6f, .72f, u); ANGLE(B_BRAS + 1, -.75f - 1.5f * h, .15f, -.12f, w); ANGLE(B_AVB + 1, -.35f - .8f * h, 0, 0, w); ANGLE(B_BRAS, -.75f, .05f, .1f, w); ANGLE(B_AVB, -.45f, -.35f, 0, w); R(B_TORSE).x += (.16f - .24f * h) * w; R(B_TORSE).y -= .22f * h * w; R(B_TETE).x += .16f * w; break; }
    case GS_ARROSER: ANGLE(B_BRAS + 1, -.85f, .3f + .3f * sinf(t * .9f), -.18f, w); ANGLE(B_AVB + 1, -.5f + .07f * s, 0, 0, w); ANGLE(B_MAIN + 1, .55f, 0, 0, w); ANGLE(B_BRAS, .1f, 0, .3f, w); ANGLE(B_AVB, -.5f, 0, 0, w); R(B_TORSE).x += .16f * w; R(B_TORSE).y += .15f * sinf(t * .9f) * w; R(B_TETE).x += .14f * w; break;
    case GS_COUDRE: { float u = .5f + .5f * sinf(t * 3.4f); ANGLE(B_BRAS, -.75f, -.35f, .05f, w); ANGLE(B_AVB, -1.05f, -.45f, 0, w); ANGLE(B_BRAS + 1, -.7f - .35f * u, .3f - .5f * u, -.08f - .25f * u, w); ANGLE(B_AVB + 1, -1.1f - .5f * u, .4f, 0, w); R(B_TETE).x += .26f * w; R(B_TETE).z += .06f * sinf(t * 1.7f) * w; break; }
    case GS_SECOUER: ANGLE(B_BRAS + 1, -1.6f + .16f * f, .1f, -.25f, w); ANGLE(B_AVB + 1, -1.25f + .3f * f, 0, 0, w); ANGLE(B_BRAS, -1.5f + .16f * f, -.2f, .2f, w); ANGLE(B_AVB, -1.35f + .3f * f, 0, 0, w); R(B_TETE).z += .06f * f * w; break;
    case GS_LAVER: ANGLE(B_BRAS, -.95f + .08f * c, -.1f, .1f, w); ANGLE(B_AVB, -.35f, -.3f, 0, w); ANGLE(B_BRAS + 1, -.95f + .2f * s, .15f + .2f * c, -.05f, w); ANGLE(B_AVB + 1, -.4f - .2f * s, .25f * c, 0, w); R(B_TORSE).x += (.2f + .03f * s) * w; R(B_TETE).x += .14f * w; break;
    case GS_BALAYER: { float u = sinf(t * 3.2f); ANGLE(B_BRAS + 1, -.72f - .1f * u, .1f + .3f * u, -.12f, w); ANGLE(B_AVB + 1, -.5f, .2f * u, 0, w); ANGLE(B_BRAS, -.95f, -.45f + .25f * u, .05f, w); ANGLE(B_AVB, -.75f, -.5f, 0, w); R(B_TORSE).y += .28f * u * w; R(B_TORSE).x += .12f * w; R(B_TETE).x += .12f * w; R(B_TETE).y -= .18f * u * w; break; }
    case GS_SALUER: ANGLE(B_BRAS, -.4f, 0, 2.3f, w); ANGLE(B_AVB, -.35f, 0, .45f * sinf(t * 8), w); R(B_TETE).z -= .1f * w; break;
    case GS_APPELER: { float u = doux(-.2f, .6f, sinf(t * 1.1f)); ANGLE(B_BRAS, -.6f - .3f * u, -.2f, .35f + 1.5f * u, w); ANGLE(B_AVB, -.9f + .4f * u, 0, .35f * u * sinf(t * 7), w); ANGLE(B_BRAS + 1, .1f, 0, -.42f, w); ANGLE(B_AVB + 1, -1.35f, 1.1f, 0, w); R(B_TETE).z += .08f * sinf(t * 2.2f) * w; break; }
    case GS_EPOUSSETER: ANGLE(B_BRAS + 1, -1.9f + .22f * c, .1f + .4f * sinf(t * 2.2f), -.15f, w); ANGLE(B_AVB + 1, -.55f, 0, 0, w); ANGLE(B_MAIN + 1, .3f * f, 0, .4f * f, w); ANGLE(B_BRAS, .1f, 0, .4f, w); ANGLE(B_AVB, -1.3f, -1.1f, 0, w); R(B_TETE).x -= .16f * w; break;
    case GS_JOUER: ANGLE(B_BRAS, -.75f, .25f, .3f, w); ANGLE(B_AVB, -1.35f, -.35f + .08f * s, 0, w); ANGLE(B_BRAS + 1, -.45f, 0, -.22f, w); ANGLE(B_AVB + 1, -1.15f, .65f + .3f * sinf(t * 10), 0, w); R(B_BASSIN).z += .04f * s * w; R(B_TETE).z += .09f * sinf(t * 2.5f) * w; break;
    case GS_BOIRE: { float u = doux(0, .3f, t) * (1 - doux(.75f, 1, t)); ANGLE(B_BRAS, -1.25f * u, -.35f * u, .1f, w); ANGLE(B_AVB, -1.9f * u, -.2f * u, 0, w); R(B_TETE).x -= .28f * u * w; break; }
    }
}
#undef R
/* un coup : des poses clés (temps, torse y, torse x, bras x, bras y, bras z, coude, arme, avancée) que l'on enchaîne en douceur */
typedef struct { float t, ty, tx, bx, by, bz, co, ar, av; } Cle;
static const Cle COUPS[6][5] = {
    {{0, 0, .05f, -.35f, 0, -.15f, -.5f, 1.15f, 0}, {.2f, -.75f, -.05f, -1.25f, -1.15f, -.1f, -.75f, 2.1f, -.02f}, {.42f, .65f, .16f, -1.45f, .85f, 0, -.08f, 2.95f, .1f}, {.62f, .8f, .14f, -1.2f, 1.15f, 0, -.35f, 2.7f, .09f}, {1, 0, .05f, -.35f, 0, -.15f, -.5f, 1.15f, 0}},
    {{0, 0, .05f, -.35f, 0, -.15f, -.5f, 1.15f, 0}, {.2f, .75f, .02f, -1.35f, 1.1f, 0, -1.05f, 2.2f, 0}, {.42f, -.6f, .14f, -1.45f, -1.05f, -.05f, -.06f, 2.95f, .1f}, {.62f, -.75f, .1f, -1.15f, -1.3f, -.1f, -.3f, 2.6f, .08f}, {1, 0, .05f, -.35f, 0, -.15f, -.5f, 1.15f, 0}},
    {{0, 0, .05f, -.35f, 0, -.15f, -.5f, 1.15f, 0}, {.24f, -.3f, -.28f, -2.95f, .1f, -.1f, -.8f, 1.9f, -.04f}, {.42f, .2f, .48f, -.95f, .15f, 0, -.05f, 2.75f, .16f}, {.66f, .2f, .5f, -.75f, .15f, 0, -.1f, 2.6f, .16f}, {1, 0, .05f, -.35f, 0, -.15f, -.5f, 1.15f, 0}},
    {{0, -.2f, .05f, .1f, 0, -.15f, -1.35f, 2.8f, 0}, {.22f, -.8f, .02f, .55f, 0, -.2f, -1.95f, 2.95f, -.08f}, {.4f, .6f, .2f, -1.45f, .1f, 0, -.04f, 3.1f, .22f}, {.56f, .55f, .18f, -1.35f, .1f, 0, -.15f, 3.1f, .18f}, {1, -.2f, .05f, .1f, 0, -.15f, -1.35f, 2.8f, 0}},
    {{0, 0, .05f, -.35f, 0, -.15f, -.5f, 1.15f, 0}, {.22f, -.45f, -.16f, -2.6f, -.2f, -.15f, -.9f, 1.7f, -.03f}, {.42f, .35f, .22f, -1.5f, .15f, 0, -.05f, 2.7f, .1f}, {.6f, .3f, .2f, -1.35f, .15f, 0, -.1f, 2.6f, .08f}, {1, 0, .05f, -.35f, 0, -.15f, -.5f, 1.15f, 0}},
    {{0, 0, .05f, -.35f, 0, -.15f, -.5f, 1.15f, 0}, {.26f, -.55f, -.2f, -2.75f, -.35f, -.1f, -.9f, 1.8f, -.04f}, {.42f, .4f, .42f, -1.05f, .35f, 0, -.05f, 2.8f, .14f}, {.64f, .45f, .42f, -.8f, .45f, 0, -.1f, 2.6f, .14f}, {1, 0, .05f, -.35f, 0, -.15f, -.5f, 1.15f, 0}}};
static void persoPoser(const Perso *p, Anim *q, const Etat *e, float x, float z, float ang) {
    if (!q->pret) { memset(q, 0, sizeof *q); q->pret = 1; q->der = TEMPS; q->x = x; q->z = z; q->ang = ang; q->t = fmodf(fabsf(x * 7.3f + z * 3.1f), 9); }
    float dt = clampf(TEMPS - q->der, 0, .06f); q->der = TEMPS; q->t += dt; float d = hypotf(x - q->x, z - q->z), vm = dt > 1e-4f ? d / dt : 0; if (vm > 14) vm = 0; q->x = x; q->z = z;
    float da = atan2f(sinf(ang - q->ang), cosf(ang - q->ang)); q->ang = ang; if (dt > 1e-4f) q->tourne += (clampf(da / dt, -9, 9) - q->tourne) * fminf(1, dt * 9);
#define VERSK(var, but, vit) var += ((but) - var) * (1 - expf(-dt * (vit)))
    float av = q->v; VERSK(q->v, vm, 13); q->ph += q->v * dt * (3.9f - clampf(q->v, 0, 5) * .16f); VERSK(q->cour, doux(2.6f, 4.8f, q->v), 9); VERSK(q->assis, e->assis ? 1 : 0, 8); VERSK(q->porte, e->porte ? 1 : 0, 10); VERSK(q->mange, e->mange ? 1 : 0, 7);
    if (e->geste) { if (e->geste != q->geste) { q->geste = e->geste; q->gt = 0; } VERSK(q->gw, 1, 9); } else VERSK(q->gw, 0, 9); q->gt += dt;
    float m = clampf(q->v / 1.1f, 0, 1) * (1 - q->assis), cr = q->cour * m, t = q->t, s = sinf(q->ph), c = cosf(q->ph), repos = 1 - m; V3 r[B_N], dep = v3(0, 0, 0); memset(r, 0, sizeof r); float arme = 1.15f;
    /* debout : il respire, passe d'un pied sur l'autre, regarde autour ; en marche : le bassin tourne, le torse compense, les bras balancent */
    float res = sinf(t * 1.9f), bal = sinf(t * .7f) * repos * (1 - q->assis); r[B_BASSIN] = v3(.02f * m, .13f * s * m, .035f * bal + .045f * c * m); dep.x = -.012f * bal; r[B_TORSE] = v3(.012f * res * repos + .07f * m + .2f * cr, -.24f * s * m, -.05f * bal - .06f * c * m - clampf(q->tourne * q->v, -30, 30) * .006f);
    r[B_TETE] = v3(-.03f * m - .14f * cr + .02f * sinf(t * 1.9f - .5f) * repos, .12f * s * m + (.34f * sinf(t * .43f) * doux(.1f, .7f, sinf(t * .29f + 1)) - .3f * doux(.3f, .8f, sinf(t * .21f + 3))) * repos, .02f * bal + .02f * c * m);
    for (int k = 0; k < 2; k++) { float g = k ? -1 : 1, sk = s * g, ck = c * g, amp = .55f + .4f * cr, flex = fmaxf(0, ck); int B = B_BRAS + k;
        r[B_CUI + k] = v3(-(sk * amp + .1f * cr) * m - .02f * repos, 0, g * .03f * repos); r[B_TIB + k] = v3((.1f + flex * (.75f + .65f * cr) + .25f * cr) * m + .03f * repos, 0, 0); r[B_PIED + k] = v3((sk * amp * .55f - flex * .25f + fmaxf(0, -sk) * fmaxf(0, ck) * .7f) * m, 0, 0);
        r[B] = v3((sk * (.5f + .45f * cr)) * m + .03f * res * repos, 0, g * (.1f + .015f * res + .09f * cr)); r[B + 2] = v3(-.16f - (.22f + .95f * cr + .12f * fmaxf(0, -sk)) * m, 0, 0); }
    if (e->tient) { r[B_BRAS + 1] = vlerp(r[B_BRAS + 1], v3(-.35f + .16f * -s * m, 0, -.15f), .8f); r[B_AVB + 1] = v3(-.5f - .15f * cr, 0, 0); }
    if (e->style == 2 && e->tient) { r[B_BRAS + 1] = v3(.1f - .1f * s * m, 0, -.15f); r[B_AVB + 1] = v3(-1.35f, 0, 0); arme = 2.35f; }
    /* assis */
    if (q->assis > .002f) { float a = q->assis; dep.y = lerpf(0, e->siege - .345f, a); for (int k = 0; k < 2; k++) { float g = k ? -1 : 1; r[B_CUI + k] = vlerp(r[B_CUI + k], v3(-1.42f, g * .14f, g * .05f), a); r[B_TIB + k] = vlerp(r[B_TIB + k], v3(1.3f + .12f * sinf(t * 2.1f + k * 2), 0, 0), a); r[B_PIED + k] = vlerp(r[B_PIED + k], v3(.1f, 0, 0), a); r[B_BRAS + k] = vlerp(r[B_BRAS + k], v3(-.62f, -g * .15f, g * .16f), a); r[B_AVB + k] = vlerp(r[B_AVB + k], v3(-.85f, -g * .45f, 0), a); } r[B_TORSE].x += .08f * a; }
    if (q->mange > .002f) { float a = q->mange, u = .5f + .5f * sinf(t * 5.2f); u = u * u * (3 - 2 * u); r[B_BRAS + 1] = vlerp(r[B_BRAS + 1], v3(-.75f - .3f * u, .25f, -.12f - .12f * u), a); r[B_AVB + 1] = vlerp(r[B_AVB + 1], v3(-.65f - 1.35f * u, .35f, 0), a); r[B_TETE].x += (.2f - .12f * u) * a; r[B_TORSE].x += .1f * (1 - u) * a; }
    if (e->somme) { r[B_TETE] = v3(.52f + .05f * sinf(t * 1.3f), .1f, .22f); r[B_TORSE].x += .2f + .02f * sinf(t * 1.3f); for (int k = 0; k < 2; k++) { float g = k ? -1 : 1; r[B_BRAS + k] = v3(-.85f, -g * .3f, g * .12f); r[B_AVB + k] = v3(-1.15f, -g * .8f, 0); } }
    if (q->porte > .002f) for (int k = 0; k < 2; k++) { float g = k ? -1 : 1; if (e->porte == 1 && !k) continue; r[B_BRAS + k] = vlerp(r[B_BRAS + k], v3(-.72f, 0, g * .22f), q->porte); r[B_AVB + k] = vlerp(r[B_AVB + k], v3(-.95f + .03f * s * m, 0, 0), q->porte); r[B_MAIN + k] = vlerp(r[B_MAIN + k], v3(.1f, 0, 0), q->porte); }
    if (q->gw > .002f) gesteBras(q->geste, q->gt, q->gw, r);
    float net = 30;      /* à quelle vitesse on rejoint la pose */
    if (e->coup >= 0) { const Cle *K = COUPS[e->style == 2 ? 3 : e->style == 3 ? 4 : e->combo % 3 == 2 ? 2 : e->style == 1 && e->combo % 3 == 0 ? 5 : e->combo % 3]; int i = 0; while (i < 3 && e->coup > K[i + 1].t) i++; float u = clampf((e->coup - K[i].t) / (K[i + 1].t - K[i].t), 0, 1); u = i == 1 ? 1 - (1 - u) * (1 - u) : u * u * (3 - 2 * u);
#define KL(f) lerpf(K[i].f, K[i + 1].f, u)
        r[B_TORSE] = v3(KL(tx), KL(ty), 0); r[B_BASSIN].y += KL(ty) * .3f; r[B_TETE] = v3(-KL(tx) * .5f, -KL(ty) * .85f, 0); r[B_BRAS + 1] = v3(KL(bx), KL(by), KL(bz)); r[B_AVB + 1] = v3(KL(co), 0, 0); r[B_MAIN + 1] = v3(0, 0, 0); arme = KL(ar); dep.z += KL(av); float a = KL(av) * 4;
        r[B_BRAS] = v3(.35f + a * .4f, 0, .5f); r[B_AVB] = v3(-.9f, 0, 0); if (m < .3f) { r[B_CUI + 1] = v3(.12f + a * .5f, 0, -.05f); r[B_CUI] = v3(-.18f - a * .75f, 0, .05f); r[B_TIB] = v3(.2f + fabsf(a) * .7f, 0, 0); r[B_TIB + 1] = v3(.12f, 0, 0); r[B_PIED + 1] = v3(-.1f - a * .3f, 0, 0); } net = 60; }
#undef KL
    if (e->touche > 0) { float u = clampf(e->touche * 5, 0, 1); r[B_TORSE].x -= .38f * u; r[B_TETE].x -= .25f * u; for (int k = 0; k < 2; k++) if (e->coup < 0) r[B_BRAS + k] = vlerp(r[B_BRAS + k], v3(-.7f, 0, k ? -.8f : .8f), u); }
    if (e->roule >= 0) { float u = doux(0, .18f, e->roule) * (1 - doux(.78f, 1, e->roule)); for (int k = 0; k < 2; k++) { float g = k ? -1 : 1; r[B_CUI + k] = vlerp(r[B_CUI + k], v3(-2.05f, 0, 0), u); r[B_TIB + k] = vlerp(r[B_TIB + k], v3(2.2f, 0, 0), u); r[B_BRAS + k] = vlerp(r[B_BRAS + k], v3(-1.15f, 0, g * .12f), u); r[B_AVB + k] = vlerp(r[B_AVB + k], v3(-1.35f, -g * .5f, 0), u); } r[B_TORSE] = vlerp(r[B_TORSE], v3(.75f, 0, 0), u); r[B_TETE] = vlerp(r[B_TETE], v3(.55f, 0, 0), u); net = 45; }
    if (e->mort > 0) { float u = doux(0, .5f, e->mort); for (int k = 0; k < 2; k++) { float g = k ? -1 : 1; r[B_BRAS + k] = vlerp(r[B_BRAS + k], e->dort ? v3(-.2f, 0, g * .02f) : v3(-.3f, 0, g * 1.25f), u); r[B_AVB + k] = vlerp(r[B_AVB + k], v3(-.35f, 0, 0), u); r[B_CUI + k] = vlerp(r[B_CUI + k], v3(k ? -.35f : .05f, 0, g * .22f), u); r[B_TIB + k] = vlerp(r[B_TIB + k], v3(k ? .6f : .1f, 0, 0), u); } r[B_TETE] = vlerp(r[B_TETE], v3(-.1f, .4f, .1f), u); r[B_TORSE] = vlerp(r[B_TORSE], v3(0, 0, 0), u); }
    /* les étoffes suivent les jambes ; les mèches et les plumets ont du retard (un ressort) */
    float cu0 = r[B_CUI].x, cu1 = r[B_CUI + 1].x; r[B_PANAV] = v3(fminf(fminf(cu0, cu1), 0) * (.92f - .27f * q->assis), 0, 0); r[B_PANAR] = v3(q->assis > .5f ? 0 : fmaxf(fmaxf(cu0, cu1), 0) * .7f + .16f * cr + .03f * res * repos, 0, 0);
    float acc = dt > 1e-4f ? clampf((q->v - av) / dt, -30, 30) : 0, but[2] = {-.012f * acc - .1f * cr + .07f * sinf(q->ph * 2) * m, -.03f * q->tourne + .05f * bal}; for (int i = 0; i < 2; i++) { q->mv[i] += ((but[i] - q->ms[i]) * 130 - q->mv[i] * 9) * dt; q->ms[i] = clampf(q->ms[i] + q->mv[i] * dt, -.5f, .5f); } r[B_MECHE] = v3(q->ms[0], 0, q->ms[1]);
    float cl = fmodf(t * .9f + 1.7f, 3.4f), oeil = e->mort > .3f || e->somme ? .08f : cl < .13f ? .1f + .9f * fabsf(cl / .065f - 1) : e->touche > 0 ? .35f : 1;
    float k = q->pret == 1 ? 1 : 1 - expf(-dt * net); q->pret = 2; for (int i = 0; i < B_N; i++) q->r[i] = vlerp(q->r[i], r[i], k); q->dep = vlerp(q->dep, dep, k); q->arme = lerpf(q->arme, arme, k);
    /* la chaîne des os, puis le pied le plus bas posé par terre */
    for (int i = 0; i < B_N; i++) { V3 v = q->r[i], o = p->piv[i]; M4 a = m4mul(m4trans(o), m4mul(m4rotY(v.y), m4mul(m4rotX(v.x), m4rotZ(v.z)))); if (i == B_YEUX) a = m4mul(a, m4echelle(v3(1, oeil, 1))); if (i == B_TORSE) a = m4mul(a, m4echelle(v3(1 + .008f * res, 1, 1 + .014f * res))); if (e->dort && (i == B_MAIN || i == B_MAIN + 1 || i == B_CUI || i == B_CUI + 1 || i == B_PANAV || i == B_PANAR)) a = m4mul(a, m4echelle(v3(.001f, .001f, .001f)));      /* au lit, les mains, ce qu'elles tiennent et les jupes sont sous la couette */
        a = m4mul(a, m4trans(vmul(o, -1))); q->os[i] = i ? m4mul(q->os[B_PAR[i]], a) : m4mul(m4trans(q->dep), a); }
    float bas = 9; for (int k2 = 0; k2 < 2; k2++) for (int j = 0; j < 2; j++) bas = fminf(bas, m4point(q->os[B_PIED + k2], v3(p->piv[B_PIED + k2].x, .004f, j ? .13f : -.06f)).y);
    float mo = (1 - q->assis) * (e->roule >= 0 || e->mort > 0 ? 0 : 1), y = -bas * mo + fabsf(s) * .045f * cr; for (int i = 0; i < B_N; i++) q->os[i].m[13] += y;
}
static void persoDessiner(const Perso *p, Anim *q, const Etat *e, float x, float y, float z, float ang, float ech, float r, float g, float b, M4 *monde) {
    persoPoser(p, q, e, x, z, ang); M4 m = poser3(x, y, z, ang, ech);
    if (e->roule >= 0) m = m4mul(m, m4mul(m4trans(v3(0, .42f, 0)), m4mul(m4rotX(doux(0, 1, e->roule) * 2 * PI), m4trans(v3(0, -.5f, 0)))));
    if (e->mort > 0) { float u = clampf(e->mort / .45f, 0, 1); u = u * u; m = m4mul(m, m4mul(m4trans(v3(0, .13f * u, 0)), m4rotX(-1.5f * u + (u >= 1 ? .06f * sinf(fminf(e->mort - .45f, .3f) * 21) : 0)))); }
    float os[B_N * 12]; for (int i = 0; i < B_N; i++) for (int l = 0; l < 3; l++) for (int c = 0; c < 4; c++) os[i * 12 + l * 4 + c] = q->os[i].m[c * 4 + l];
    dessinerOs(PERSO_LOIN && p->loin.n ? &p->loin : &p->m, m, os, B_N, r, g, b, 1); if (monde) *monde = m;
}
/* le repère d'une main : l'origine dans la paume */
static M4 persoMain(const Perso *p, const Anim *q, M4 monde, int k) { V3 o = p->piv[B_MAIN + k]; return m4mul(monde, m4mul(q->os[B_MAIN + k], m4trans(v3(o.x + (k ? -.014f : .014f), o.y - .055f, .02f)))); }
