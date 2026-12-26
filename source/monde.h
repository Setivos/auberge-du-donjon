/* monde.h — l'étage où l'on est : murs, sols, décors, collisions, caméra, particules, nombres et messages */
#pragma once
#define CASE 2.f
static Donjon D; static int ETAGE, DESCENTE; static Bloc BLOCS[64]; static int NBLOCS;
static struct { float x, z, ang, marche, vit, coup, coupT, roule, rdx, rdz, rcool, invul, flash, lent, boucl, regen, ralenti, colle, boit, glx, glz, mort, cloche; int combo, porte, alterne, rouPrete; float comboT; } H;
static struct { float x, z, secoue, dist; } CAMR = {0, 0, 0, 11};
typedef struct { V3 p, v; V3 c; float t, d, r; } Part; static Part PART[260]; static int NPART;
typedef struct { float x, y, z, t; char s[24]; unsigned c; float g; } Nombre; static Nombre NOM[48]; static int NNOM;
static struct { char s[120]; unsigned c; float t; } MSG[5];
static void message(unsigned c, const char *f, ...) { memmove(MSG + 1, MSG, sizeof MSG[0] * 4); va_list a; va_start(a, f); vsnprintf(MSG[0].s, sizeof MSG[0].s, f, a); va_end(a); MSG[0].c = c; MSG[0].t = 4; }
static unsigned hexDe(V3 c) { return ((unsigned)(c.x * 255) << 16) | ((unsigned)(c.y * 255) << 8) | (unsigned)(c.z * 255); }
static void etincelles(float x, float y, float z, V3 c, int n, float force) { for (int i = 0; i < n && NPART < 260; i++) { float a = hasard() * 2 * PI, f = force * (.4f + hasard()); Part p = {v3(x, y, z), v3(cosf(a) * f, 1 + hasard() * force, sinf(a) * f), c, 0, .35f + hasard() * .4f, .05f + hasard() * .06f}; PART[NPART++] = p; } }
static void nombre(float x, float y, float z, unsigned c, float g, const char *f, ...) { if (NNOM >= 48) { memmove(NOM, NOM + 1, sizeof NOM[0] * 47); NNOM = 47; } Nombre *n = &NOM[NNOM++]; n->x = x + (hasard() - .5f) * .5f; n->y = y; n->z = z; n->t = 0; n->c = c; n->g = g; va_list a; va_start(a, f); vsnprintf(n->s, sizeof n->s, f, a); va_end(a); }
static int biomeDe(int e) { for (int i = 0; i < NBIO; i++) if (e >= BIO[i].e0 && e <= BIO[i].e1) return i; return NBIO - 1; }
static int caseA(float x, float z) { int i = (int)floorf(x / CASE), j = (int)floorf(z / CASE); return i < 0 || j < 0 || i >= DJ_N || j >= DJ_N ? DC_VIDE : D.c[j][i]; }
static int salleA(float x, float z) { int i = (int)floorf(x / CASE), j = (int)floorf(z / CASE); return i < 0 || j < 0 || i >= DJ_N || j >= DJ_N ? 0 : D.salle[j][i]; }
static int mur(int c) { return c == DC_VIDE || c == DC_DECOR || c == DC_FISSURE; }
/* avance en glissant le long des murs ; renvoie 1 si un mur a bloqué */
static int bouger(float *x, float *z, float dx, float dz, float r) {
    int b = 0; float n = ceilf(fmaxf(fabsf(dx), fabsf(dz)) / .3f); if (n < 1) n = 1; dx /= n; dz /= n; if (r > .95f) r = .95f;
    for (int k = 0; k < (int)n; k++) { float X = *x + dx, s = dx > 0 ? r : -r; if (mur(caseA(X + s, *z - r * .7f)) || mur(caseA(X + s, *z + r * .7f))) b = 1; else *x = X; float Z = *z + dz; s = dz > 0 ? r : -r; if (mur(caseA(*x - r * .7f, Z + s)) || mur(caseA(*x + r * .7f, Z + s))) b = 1; else *z = Z; }
    return b;
}
/* chaque biome a ses murs, son sol, son liseré, ses décors et ses lumières */
static const struct { int mur, sol, haut; float rm, rs; const char *lampe, *flamme; } HAB[5] = {{TX_PIERRE, TX_PAVE, TX_PLANCHES, .7f, .5f, "#6b4a2f", "#ffc35a"}, {TX_ROCHE, TX_TERRE, TX_MOUSSE, .6f, .5f, "#6a5a3a", "#a8f0b0"}, {TX_BRIQUE, TX_CARRELAGE, TX_PAVE, .7f, .5f, "#c8a860", "#8fe8ff"}, {TX_BRIQUE, TX_PAVE, TX_METAL, .7f, .5f, "#4a4650", "#ff8a3a"}, {TX_GLACE, TX_GLACE, TX_CREPI, .5f, .4f, "#7a9ab8", "#9fe4ff"}};
static void champignon(Constr *c, M4 M, float r, float h, V3 ch) { TX(TX_GRAIN, 1.2f); M4 T = m4mul(M, m4echelle(v3(r, h, r))); TOUR(T, HX("#efe3c8"), 14, {0, .34f}, {.25f, .24f}, {.6f, .22f}, {.8f, .3f}); TX(TX_CUIR, 1); TOUR(T, HX("#f6dcc0"), 20, {.74f, .2f}, {.72f, .95f}, {.75f, 1}); cTour(c, T, (const float[6][2]){{.75f, 1}, {.82f, 1.02f}, {.98f, .82f}, {1.1f, .5f}, {1.15f, .22f}, {1.16f, 0}}, 6, ch, .16f, 22); UNI; for (int i = 0; i < 7; i++) { float a = i * 2.4f, k = .3f + .08f * i; cSphere(c, FO(r * k * sinf(a), h * (1.15f - .36f * k * k), r * k * cosf(a), 40 * k * cosf(a), 0, -40 * k * sinf(a), r * .13f, r * .05f, r * .13f), HX("#fff6e0"), .15f, 10, 6); } }
static void cristal(Constr *c, M4 M, float e, V3 a, V3 b, int n) { TX(TX_GLACE, 1); for (int s = 0; s < n; s++) { float t = s * 2.4f, r = s ? .3f * e : 0, h = (s ? .8f - s * .07f : 1.35f) * e; M4 T = m4mul(M, m4mul(m4trans(v3(r * sinf(t), 0, r * cosf(t))), m4mul(m4rotY(t), m4mul(m4rotX(s ? .32f : .04f), m4echelle(v3(.21f * e * (s ? .7f : 1), h, .21f * e * (s ? .7f : 1))))))); cTour(c, T, (const float[4][2]){{0, .7f}, {.62f, 1}, {.72f, .92f}, {1, 0}}, 4, s & 1 ? a : b, .22f, 6); } UNI; }
static void decorPoser(Constr *c, int biome, float x, float z, unsigned h) {
    int v = (int)(h % 3); M4 M = poser3(x, 0, z, (float)(h >> 4 & 255) / 40.f, 1); if (biome != 1 && biome != 4) M = poser3(x, 0, z, ((int)(h >> 4 & 7) - 3) * .09f, 1);
    if (biome == 0) { if (v == 0) { mTonneau(c, m4mul(M, m4trans(v3(-.3f, 0, -.15f))), .5f, 1.15f, BOIS_C); mTonneau(c, m4mul(M, m4trans(v3(.5f, 0, .4f))), .34f, .75f, assombrir(BOIS_C, .88f)); } else if (v == 1) { mCaisse(c, M, .46f, HX("#c89a5e")); mSac(c, m4mul(M, m4trans(v3(.62f, 0, .45f))), 1.1f, HX("#e0c89a")); for (int i = 0; i < 3; i++) MS(-.2f + i * .18f, 1.0f, (i & 1) * .12f, .12f, .09f, .1f, HX("#d9a45b")); } else { mBiblio(c, M, .8f, .85f); mTonneau(c, m4mul(M, m4trans(v3(.55f, 0, .55f))), .28f, .6f, BOIS_C); } }
    else if (biome == 1) { V3 ch = v == 0 ? HX("#9a5fc8") : v == 1 ? HX("#e0604a") : HX("#4fc09a"); champignon(c, M, .78f, 1.45f, ch); champignon(c, m4mul(M, m4trans(v3(.62f, 0, .5f))), .32f, .55f, ch); champignon(c, m4mul(M, m4trans(v3(-.6f, 0, .55f))), .24f, .4f, v3(ch.z, ch.x, ch.y)); }
    else if (biome == 2) { if (v == 0) { TX(TX_MARTELE, 2.2f); TOUR(M, CUIVRE_C, 24, {0, 0}, {0, .55f}, {.08f, .62f}, {.8f, .62f}, {.86f, .67f}, {.92f, .67f}, {.95f, .6f}, {1.05f, .45f}, {1.12f, .2f}, {1.13f, 0}); TX(TX_METAL, 2); MS(0, 1.19f, 0, .08f, .07f, .08f, OR_C); for (int s = -1; s <= 1; s += 2) MD(.7f * s, .68f, 0, .1f, .035f, .15f, .02f, OR_C); }
        else { TX(TX_METAL, 1.2f); MD(0, .78f, 0, .85f, .05f, .6f, .02f, HX("#aab8c0")); MD(0, .3f, 0, .75f, .025f, .5f, .01f, HX("#8898a0")); for (int i = 0; i < 4; i++) cTronc(c, FO(i & 1 ? .76f : -.76f, .38f, i & 2 ? .5f : -.5f, 0, 0, 0, .04f, .78f, .04f), 1, 1, HX("#6a7880"), 0, 8); TX(TX_MARTELE, 1.4f); TOUR(m4mul(M, m4trans(v3(.35f, .83f, -.1f))), CUIVRE_C, 18, {0, 0}, {0, .24f}, {.26f, .26f}, {.28f, .28f}, {.27f, .2f}, {.2f, 0}); UNI; for (int i = 0; i < 5; i++) { M4 T = m4mul(M, m4trans(v3(-.42f, .83f + i * .03f, .1f))); TOUR(T, HX(i & 1 ? "#ffffff" : "#cfe6f2"), 18, {0, .1f}, {.02f, .24f}, {.03f, .24f}, {.012f, 0}); } MS(-.05f, .87f, .3f, .1f, .05f, .07f, HX("#ff9a7a")); TX(TX_VICHY, 1.5f); MDR(.55f, .6f, .61f, 4, 0, 0, .16f, .24f, .012f, .008f, HX("#4f86c6")); } }
    else if (biome == 3) { if (v) { mFourneau(c, m4mul(M, m4echelle(v3(1.3f, 1.15f, 1.35f)))); TX(TX_METAL, 1.2f); cTronc(c, FO(0, 1.75f, -.42f, 0, 0, 0, .16f, 1.0f, .16f), 1, 1, HX("#4a4650"), 0, 14); } else { TX(TX_BOIS, 1.2f); TOUR(M, BOIS_F, 14, {0, .4f}, {.45f, .36f}, {.46f, 0}); TX(TX_METAL, 1); V3 en = HX("#6a6c78"); MD(0, .52f, 0, .26f, .07f, .18f, .02f, en); MD(0, .66f, 0, .16f, .09f, .13f, .02f, en); MD(0, .82f, 0, .46f, .1f, .2f, .03f, en); cTronc(c, FO(-.68f, .85f, 0, 0, 0, 90, .09f, .46f, .15f), 1, .05f, en, 0, 14); UNI; MBR(.1f, .935f, 0, 0, 16, 0, .24f, .018f, .045f, HX("#ff9a3a")); cBoite(c, FO(.1f, .94f, 0, 0, 16, 0, .24f, .018f, .045f), HX("#ff8a2a"), 1); mCaisse(c, m4mul(M, m4trans(v3(.6f, 0, .6f))), .2f, HX("#6a4a3a")); TX(TX_CHARBON, 1.4f); for (int i = 0; i < 5; i++) MS(.5f + i % 3 * .1f, .43f, .55f + i / 3 * .12f, .08f, .06f, .07f, HX("#3a3840")); } }
    else if (v) cristal(c, M, 1.05f, HX("#8fd0f4"), HX("#c8ecff"), 6); else { TX(TX_LAINE, .8f); TX(TX_GRAIN, 1); V3 n = HX("#f4faff"); MS(0, .42f, 0, .52f, .46f, .52f, n); MS(0, 1.02f, 0, .36f, .34f, .36f, n); TX(TX_TISSU, 1.4f); TOUR(m4mul(M, m4trans(v3(0, .72f, 0))), HX("#d8404a"), 18, {0, .3f}, {.02f, .37f}, {.1f, .37f}, {.13f, .28f}); UNI; for (int s = -1; s <= 1; s += 2) MS(.12f * s, 1.1f, .32f, .035f, .045f, .03f, HX("#2a2028")); cTronc(c, FO(0, 1.02f, .42f, 90, 0, 0, .045f, .26f, .045f), 1, 0, HX("#ff9a3a"), 0, 10); mTonneau(c, m4mul(M, m4trans(v3(.62f, 0, -.3f))), .25f, .55f, HX("#9ab0c0")); }
    UNI;
}
static void cSolPave(Constr *c, float X, float Z, V3 f, int bi) { TX(HAB[bi].sol, HAB[bi].rs); cSolT(c, X, Z, X + 2, Z + 2, 0, f, 0); }
static void etageMaillage(void) {
    for (int i = 0; i < NBLOCS; i++) liberer(&BLOCS[i].m);
    Constr k = {0}, *c = &k; int bi = biomeDe(ETAGE); const Biome *b = &BIO[bi]; V3 sol = b->c[0], cl = b->c[1], so = b->c[2]; const Biome *q = b; (void)q; V3 mc = vlerp(vlerp(sol, so, .35f), cl, .28f), sc = vlerp(sol, cl, .42f);
#define ICI(i, j) ((i) >= 0 && (j) >= 0 && (i) < DJ_N && (j) < DJ_N ? D.c[j][i] : DC_VIDE)
    for (int z = 0; z < DJ_N; z++) for (int x = 0; x < DJ_N; x++) { int t = D.c[z][x]; unsigned h = djHacher((unsigned)(z * 131 + x) + D.graine); float X = x * CASE, Z = z * CASE; int vois = 0; for (int j = -1; j < 2; j++) for (int i = -1; i < 2; i++) vois |= ICI(x + i, z + j) != DC_VIDE;
        if (t == DC_VIDE || t == DC_FISSURE) { if (!vois || t == DC_FISSURE) continue;
            int sud = 0;      /* un mur devant une salle reste bas : il ne cache pas le héros */
            for (int i = -1; i < 2; i++) for (int j = 1; j < 3; j++) if (ICI(x + i, z - j) != DC_VIDE && (j == 1 || !i)) sud = 1;
            int nord = ICI(x, z + 1) != DC_VIDE; float ht = sud ? .55f : 1.95f; M4 M = poser3(X + 1, 0, Z + 1, 0, 1); V3 m = assombrir(mc, .92f + (h >> 8) % 4 * .035f);
            /* le mur est cadré sur le monde : ses pierres se suivent d'une case à l'autre ; en haut, un chaperon */
            TX(HAB[bi].mur, HAB[bi].rm); { V3 a = v3(X, 0, Z), d = v3(X + 2, ht, Z + 2); 
#define FACE(A, B, u0, u1) do { float uv[8] = {(u0) * CREP, 0, (u1) * CREP, 0, (u1) * CREP, -ht * CREP, (u0) * CREP, -ht * CREP}; V3 A2 = A, B2 = B; A2.y = B2.y = ht; cQuadUV(c, A, B, B2, A2, m, 0, uv); } while (0)
              if (nord) FACE(v3(a.x, 0, d.z), v3(d.x, 0, d.z), a.x, d.x); if (ICI(x + 1, z) != DC_VIDE || !sud) FACE(v3(d.x, 0, d.z), v3(d.x, 0, a.z), -d.z, -a.z); if (ICI(x - 1, z) != DC_VIDE || !sud) FACE(v3(a.x, 0, a.z), v3(a.x, 0, d.z), a.z, d.z); if (ICI(x, z - 1) != DC_VIDE) FACE(v3(d.x, 0, a.z), v3(a.x, 0, a.z), -d.x, -a.x);
#undef FACE
            }
            V3 hc = bi == 1 ? HX("#6fa84a") : bi == 4 ? HX("#f2faff") : assombrir(vlerp(so, cl, .35f), .84f); TX(HAB[bi].haut, .6f); MD(0, ht + .05f, 0, 1.04f, .08f, 1.04f, .05f, hc);
            if (bi == 4) { TX(TX_GRAIN, .8f); if (h % 3 == 0) MS(.2f, ht + .1f, .3f, .7f, .16f, .6f, HX("#ffffff")); } if (bi == 1 && h % 3 == 0) { TX(TX_MOUSSE, 1); MS(((h >> 5) % 5) * .3f - .6f, ht + .08f, .5f, .5f, .2f, .45f, HX("#84bc5a")); }
            if (nord && ht > 1) { TX(HAB[bi].mur, HAB[bi].rm); MD(0, .14f, 1.03f, 1.0f, .14f, .07f, .03f, assombrir(m, .82f)); if (x % 3 == 0) { MD(-1, ht / 2, 1.04f, .16f, ht / 2, .1f, .04f, assombrir(m, 1.12f)); }
                if (h % 5 == 0) { V3 fl = HX(HAB[bi].flamme); TX(TX_METAL, 1.6f); M4 T = m4mul(M, m4trans(v3(0, 1.12f, 1.14f))); cTronc(c, m4mul(T, transfo(v3(0, .02f, -.02f), v3(18, 0, 0), v3(.045f, .4f, .045f))), .6f, 1, HX(HAB[bi].lampe), 0, 10); TOUR(T, FER_C, 12, {.16f, .05f}, {.2f, .1f}, {.27f, .11f}, {.26f, .07f}); UNI; cSphere(c, m4mul(T, transfo(v3(0, .36f, .0f), v3(0, 0, 0), v3(.095f, .17f, .095f))), fl, 1, 10, 8); cSphere(c, m4mul(T, transfo(v3(0, .32f, .03f), v3(0, 0, 0), v3(.055f, .1f, .08f))), vlerp(fl, v3(1, 1, 1), .7f), 1, 8, 6); }
                else if (h % 11 == 1 && bi != 1 && bi != 4) { TX(TX_TISSU, 1); V3 bc = vlerp(so, HX("#d8303f"), .5f); MD(0, 1.2f, 1.03f, .34f, .5f, .02f, .01f, bc); UNI; cSphere(c, FO(0, 1.25f, 1.06f, 0, 0, 0, .15f, .17f, .012f), HX("#ffd98a"), .1f, 14, 8); TX(TX_METAL, 2); cTronc(c, FO(0, 1.72f, 1.05f, 0, 0, 90, .025f, .84f, .025f), 1, 1, OR_C, 0, 8); }
                else if (h % 11 == 2 && bi == 1) { TX(TX_MOUSSE, 1.4f); for (int i = 0; i < 5; i++) cSphere(c, FO(-.5f + i * .25f, 1.55f - (i % 3) * .22f, 1.03f, 0, 0, 0, .1f, .4f, .05f), HX(i & 1 ? "#7ab84a" : "#5a9a42"), 0, 8, 6); } } 
            UNI; continue; }
        V3 f = assombrir(sc, .96f + (h % 5) * .02f); if (t == DC_COULOIR) f = assombrir(f, .88f); float bas = 0; M4 M = poser3(X + 1, 0, Z + 1, 0, 1);
        if (t == DC_DANGER) { static const char *DC[5] = {"#e8c04a", "#7a4f9a", "#3f9ad0", "#ff6a1f", "#d8f3ff"}; f = HX(DC[bi]); bas = bi == 3 || bi == 2 ? -.1f : .004f; static const int TD[5] = {TX_GRAIN, TX_MOUSSE, TX_GLACE, TX_CHARBON, TX_GLACE}; TX(TD[bi], .5f); cSolT(c, X, Z, X + 2, Z + 2, bas, f, bi == 3 ? .85f : bi == 1 ? .15f : bi == 2 ? .2f : 0); UNI;
            if (bi == 0) for (int i = 0; i < 4; i++) cSphere(c, FO(-.6f + i * .4f, .01f, -.4f + (i * 7 % 3) * .4f, 0, 0, 0, .3f, .04f, .24f), assombrir(f, 1.1f), 0, 12, 6); else if (bi == 1) for (int i = 0; i < 5; i++) { cTronc(c, FO(-.7f + i * .34f, .1f, -.5f + (i * 5 % 4) * .32f, 0, 0, 0, .03f, .2f, .03f), 1, 1, HX("#d8e8b8"), .2f, 7); cSphere(c, FO(-.7f + i * .34f, .22f, -.5f + (i * 5 % 4) * .32f, 0, 0, 0, .13f, .1f, .13f), HX("#b7e08a"), .6f, 10, 7); }
            else if (bi == 3) for (int i = 0; i < 4; i++) cSphere(c, FO(-.6f + i * .42f, -.07f, .5f - (i * 5 % 3) * .5f, 0, 0, 0, .16f, .06f, .12f), HX("#3a2a2a"), 0, 9, 6); }
        else cSolPave(c, X, Z, f, bi);
        /* au pied des murs : de l'herbe, des cailloux, de la neige */
        if (t != DC_DANGER && t != DC_DECOR && ICI(x, z - 1) == DC_VIDE && h % 4 == 0) { float px = ((h >> 6) % 7) * .22f - .66f; if (bi == 4) { TX(TX_GRAIN, 1); MS(px, .02f, -.72f, .42f, .14f, .22f, HX("#ffffff")); } else if (bi == 1) for (int i = 0; i < 5; i++) cSphere(c, FO(px + i * .05f - .1f, .13f, -.8f, 0, 0, (i - 2) * -16.f, .025f, .2f, .02f), HX(i & 1 ? "#8cc85a" : "#6aa84a"), 0, 7, 5); else { TX(TX_ROCHE, 1.2f); for (int i = 0; i < 3; i++) MS(px + i * .17f, .04f, -.8f + (i & 1) * .1f, .1f - i * .02f, .08f - i * .015f, .09f, assombrir(mc, .95f)); } UNI; }
        if (t == DC_DECOR) decorPoser(c, bi, X + 1, Z + 1, h); }
#undef ICI
    /* l'escalier : une arche, des marches qui s'enfoncent */
    { M4 M = poser3(D.sx * CASE + 1, 0, D.sy * CASE + 1, 0, 1); UNI; MB(0, .012f, .1f, .92f, .006f, .92f, HX("#140e1a")); TX(TX_PIERRE, .9f); V3 p = HX("#8a8096"); for (int i = 0; i < 5; i++) MD(0, .1f - i * .017f, -.72f + i * .38f, .84f, .03f, .18f, .015f, assombrir(p, 1.15f - i * .2f)); for (int s = -1; s <= 1; s += 2) { MD(.96f * s, .08f, .08f, .1f, .09f, 1, .03f, p); TX(TX_METAL, 1.5f); TOUR(m4mul(M, m4trans(v3(.96f * s, .15f, -.86f))), OR_C, 14, {0, .11f}, {.06f, .1f}, {.1f, .06f}, {.75f, .05f}, {.8f, .1f}, {.86f, .11f}, {.9f, .05f}); mFlamme(c, M, .96f * s, 1.12f, -.86f, 1.3f); TX(TX_PIERRE, .9f); } MD(0, .08f, -.95f, 1.05f, .09f, .1f, .03f, p); }
    UNI; lisser(c); NBLOCS = decouperEnBlocs(c, 16, BLOCS, 64, 6, 6); OM.refaire = 1;
}
static Ambiance ambianceBiome(int bi) {
    Ambiance a; memset(&a, 0, sizeof a); static const char *C[5] = {"#5b4634", "#2f4a44", "#28506a", "#4a221c", "#6f94b8"}; a.brume = assombrir(HX(C[bi]), .45f); a.ciel = vlerp(HX(C[bi]), v3(1, 1, 1), .8f); a.sol = assombrir(HX(C[bi]), .9f); a.cielHaut = a.brume;
    a.soleil = vnorm(v3(.4f, 1, .55f)); a.soleilC = bi == 3 ? v3(1, .82f, .68f) : bi == 4 ? v3(.92f, .98f, 1) : v3(1, .93f, .8f); a.brumeProche = 15; a.brumeLoin = 30; a.nuit = .1f; return a;
}
static M4 PROJ, VUE;
static void cameraSuivre(float dt) { float k = 1 - expf(-dt * 7); CAMR.x += (H.x - CAMR.x) * k; CAMR.z += (H.z - CAMR.z) * k; CAMR.secoue *= expf(-dt * 8); CAMR.dist = clampf(CAMR.dist * (1 + (IN.zoomPlus + IN.zoomTenu * dt)), 7, 16); }
static V3 cameraPoser(float haut) { float s = CAMR.secoue; V3 c = v3(CAMR.x + sinf(TEMPS * 61) * s, haut + cosf(TEMPS * 53) * s, CAMR.z); V3 o = v3(c.x, c.y + CAMR.dist * .82f, c.z + CAMR.dist * .62f); PROJ = m4persp(.78f, ECR_L / (float)ECR_H, .3f, 70); VUE = m4regard(o, c, v3(0, 1, 0)); return o; }
static Mesh M_CUBE, M_BOULE, M_RAYON;
static void monde3DInit(void) { Constr c = {0}; UNI; cBoite(&c, m4id(), v3(1, 1, 1), 0); M_CUBE = envoyerVide(&c); cSphere(&c, m4id(), v3(1, 1, 1), .6f, 10, 7); M_BOULE = envoyerVide(&c); cTronc(&c, m4trans(v3(0, .5f, 0)), 1, .5f, v3(1, 1, 1), 1, 8); M_RAYON = envoyerVide(&c); }
/* une marque au sol, colorée et transparente : l'annonce d'une attaque, une flaque */
static void marque(float x, float z, float l, float h, float ang, int rond, V3 c, float a) {
    glUseProgram(P3); glUniform1f(U3.brut, 1); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
    M4 m = m4mul(m4trans(v3(x, .035f, z)), m4mul(m4rotY(ang), m4echelle(v3(l, .004f, h)))); dessiner(rond ? &OMBRE : &M_CUBE, m, c.x, c.y, c.z, a); glDepthMask(GL_TRUE); glDisable(GL_BLEND); glUniform1f(U3.brut, 0);
}
static void particulesMaj(float dt) { for (int i = 0; i < NPART;) { Part *p = &PART[i]; p->t += dt; p->v.y -= 9 * dt; p->p = vadd(p->p, vmul(p->v, dt)); if (p->p.y < .05f) { p->p.y = .05f; p->v.y *= -.4f; } if (p->t > p->d) PART[i] = PART[--NPART]; else i++; }
    for (int i = 0; i < NNOM;) { NOM[i].t += dt; if (NOM[i].t > .9f) { memmove(NOM + i, NOM + i + 1, sizeof NOM[0] * (NNOM - i - 1)); NNOM--; } else i++; } for (int i = 0; i < 5; i++) if (MSG[i].t > 0) MSG[i].t -= dt; }
static void particulesDessiner(void) { for (int i = 0; i < NPART; i++) { Part *p = &PART[i]; float r = p->r * (1 - p->t / p->d); dessiner(&M_BOULE, m4mul(m4trans(p->p), m4echelle(v3(r, r, r))), p->c.x, p->c.y, p->c.z, 1); } }
