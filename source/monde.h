/* monde.h — l'étage où l'on est : murs, sols, décors, collisions, caméra, particules, nombres et messages */
#pragma once
#define CASE 2.f
static Donjon D; static int ETAGE, DESCENTE; static Bloc BLOCS[64]; static int NBLOCS;
static struct { float x, z, ang, marche, vit, coup, coupT, roule, rdx, rdz, rcool, invul, flash, lent, boucl, regen, ralenti, colle, glx, glz, mort, cloche; int combo, porte, alterne, rouPrete; float comboT; } H;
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
static V3 assombrir(V3 c, float k) { return v3(clampf(c.x * k, 0, 1), clampf(c.y * k, 0, 1), clampf(c.z * k, 0, 1)); }
static void decorPoser(Constr *c0, int biome, float x, float z, unsigned h) {
    Constr k = {0}, *c = &k; int v = (int)(h % 3); float a = (float)(h >> 4 & 255) / 40.f; V3 bois = HX("#8a5f3c"), fer = HX("#4a4650"), cu = HX("#c8743c");
    if (biome == 0) { if (v < 2) { cTronc(c, transfo(v3(0, .3f, 0), v3(0, 0, 0), v3(.55f, .6f, .55f)), .85f, 1, bois, 0, 12); cTronc(c, transfo(v3(0, .9f, 0), v3(0, 0, 0), v3(.55f, .6f, .55f)), 1, .85f, bois, 0, 12); CY(0, .3f, 0, .56f, .07f, fer); CY(0, .95f, 0, .56f, .07f, fer); } else { BT(0, .45f, 0, .6f, .45f, .55f, bois); BT(0, .45f, 0, .62f, .08f, .57f, assombrir(bois, .7f)); SP3(.1f, 1.02f, 0, .25f, .16f, .2f, HX("#d9a45b")); } }
    else if (biome == 1) { V3 ch = v == 0 ? HX("#7a4fa0") : v == 1 ? HX("#c4553f") : HX("#4fae8a"); cTronc(c, transfo(v3(0, .6f, 0), v3(0, 0, 0), v3(.22f, 1.2f, .22f)), 1.3f, .8f, HX("#efe3c8"), 0, 10); cSphere(c, transfo(v3(0, 1.25f, 0), v3(0, 0, 0), v3(.85f, .42f, .85f)), ch, .25f, 14, 7); SP3(.4f, 1.5f, .3f, .14f, .08f, .14f, HX("#fff6e0")); SP3(-.35f, 1.55f, .1f, .16f, .08f, .16f, HX("#fff6e0")); SP3(.5f, .2f, .5f, .22f, .18f, .22f, ch); }
    else if (biome == 2) { if (v) { BT(0, .8f, 0, .8f, .06f, .6f, HX("#d8cdb4")); BT(.6f, .4f, .4f, .06f, .4f, .06f, bois); BT(-.6f, .4f, .4f, .06f, .4f, .06f, bois); BT(.6f, .4f, -.4f, .06f, .4f, .06f, bois); BT(-.6f, .4f, -.4f, .06f, .4f, .06f, bois); CY(.2f, .99f, 0, .25f, .28f, cu); CY(-.35f, .92f, .1f, .2f, .1f, fer); } else { CY(0, .5f, 0, .65f, 1.0f, cu); CY(0, 1, 0, .7f, .08f, assombrir(cu, .7f)); BT(.75f, .8f, 0, .1f, .05f, .15f, fer); BT(-.75f, .8f, 0, .1f, .05f, .15f, fer); } }
    else if (biome == 3) { if (v) { BT(0, .65f, 0, .75f, .65f, .65f, HX("#4b3a3f")); cBoite(c, transfo(v3(0, .5f, .64f), v3(0, 0, 0), v3(.4f, .25f, .03f)), HX("#ff8a2a"), .9f); CY(0, 1.6f, -.3f, .18f, .7f, fer); } else { BT(0, .3f, 0, .3f, .3f, .25f, bois); BT(0, .72f, 0, .6f, .12f, .28f, fer); cTronc(c, transfo(v3(.75f, .74f, 0), v3(0, 0, -90), v3(.12f, .35f, .2f)), 1, 0, fer, 0, 8); } }
    else { if (v) for (int s = 0; s < 4; s++) cTronc(c, transfo(v3(.35f * sinf(s * 1.9f), .55f - s * .08f, .35f * cosf(s * 1.9f)), v3(12 * sinf(s * 2.f), 0, 14 * cosf(s * 3.f)), v3(.28f, 1.3f - s * .2f, .28f)), 1, 0, HX(s & 1 ? "#a9dcf2" : "#d6f1fb"), .2f, 6); else { CY(0, .5f, 0, .45f, 1, HX("#bfe6ee")); CY(0, 1.05f, 0, .48f, .12f, HX("#c04a4a")); SP3(0, .5f, .3f, .2f, .3f, .18f, HX("#e58a5a")); } }
    M4 t = poser3(x, 0, z, a, 1); for (int i = 0; i < k.n; i++) { float *q = k.v + i * VF; cPoint(c0, m4point(t, v3(q[0], q[1], q[2])), m4dir(t, v3(q[3], q[4], q[5])), v3(q[6], q[7], q[8]), q[9]); } free(k.v);
}
static void etageMaillage(void) {
    for (int i = 0; i < NBLOCS; i++) liberer(&BLOCS[i].m);
    Constr k = {0}, *c = &k; int bi = biomeDe(ETAGE); const Biome *b = &BIO[bi]; V3 sol = b->c[0], cl = b->c[1], so = b->c[2];
    for (int z = 0; z < DJ_N; z++) for (int x = 0; x < DJ_N; x++) { int t = D.c[z][x]; unsigned h = djHacher((unsigned)(z * 131 + x) + D.graine); float X = x * CASE, Z = z * CASE; int vois = 0; for (int j = -1; j < 2; j++) for (int i = -1; i < 2; i++) if (z + j >= 0 && x + i >= 0 && z + j < DJ_N && x + i < DJ_N && D.c[z + j][x + i] != DC_VIDE) vois = 1;
        if (t == DC_VIDE || t == DC_FISSURE) { if (!vois) continue; if (t == DC_FISSURE) continue;
            int sud = 0;      /* un mur devant une salle reste bas : il ne cache pas le héros */
            for (int i = -1; i < 2; i++) for (int j = 1; j < 3; j++) if (z >= j && x + i >= 0 && x + i < DJ_N && D.c[z - j][x + i] != DC_VIDE && (j == 1 || !i)) sud = 1;
            int nord = z < DJ_N - 1 && D.c[z + 1][x] != DC_VIDE; float ht = sud ? .55f : 1.9f + (h % 5) * .06f; V3 m = assombrir(vlerp(sol, so, .35f), .82f + (h >> 8) % 5 * .04f);
            cBoite(c, transfo(v3(X + 1, ht / 2, Z + 1), v3(0, 0, 0), v3(1, ht / 2, 1)), m, 0); cBoite(c, transfo(v3(X + 1, ht + .05f, Z + 1), v3(0, 0, 0), v3(1.03f, .06f, 1.03f)), assombrir(so, 1.25f), 0);
            if (nord && ht > 1) { for (int r = 0; r < 3; r++) cBoite(c, transfo(v3(X + .5f + (r % 2) * .9f, .35f + r * .55f, Z + 2.01f), v3(0, 0, 0), v3(.38f, .16f, .03f)), assombrir(m, 1.18f), 0); if (h % 7 == 0) { cTronc(c, transfo(v3(X + 1, 1.15f, Z + 2.12f), v3(0, 0, 0), v3(.07f, .3f, .07f)), .5f, 1, HX("#6b4a2f"), 0, 8); cSphere(c, transfo(v3(X + 1, 1.4f, Z + 2.12f), v3(0, 0, 0), v3(.1f, .17f, .1f)), bi == 4 ? HX("#9fe4ff") : HX("#ffc35a"), 1, 8, 6); } }
            continue; }
        V3 f = assombrir(vlerp(sol, cl, (x + z) % 2 ? .16f : .06f), .92f + (h % 6) * .025f); if (t == DC_COULOIR) f = assombrir(f, .86f); float bas = 0;
        if (t == DC_DANGER) { static const char *DC[5] = {"#d9b04a", "#7a4f9a", "#2f86b8", "#ff6a1f", "#d8f3ff"}; f = HX(DC[bi]); bas = bi == 3 || bi == 2 ? -.12f : 0; }
        cQuad(c, v3(X, bas, Z), v3(X, bas, Z + 2), v3(X + 2, bas, Z + 2), v3(X + 2, bas, Z), f, t == DC_DANGER && bi == 3 ? .8f : t == DC_DANGER && bi == 1 ? .15f : 0);
        if (t != DC_DANGER) cQuad(c, v3(X + .08f, .012f, Z + .08f), v3(X + .08f, .012f, Z + 1.92f), v3(X + 1.92f, .012f, Z + 1.92f), v3(X + 1.92f, .012f, Z + .08f), assombrir(f, 1.1f), 0);
        else if (bi == 0) for (int i = 0; i < 3; i++) cTronc(c, transfo(v3(X + .5f + i * .5f, .02f, Z + 1 + (i % 2) * .4f), v3(0, 0, 0), v3(.2f, .03f, .2f)), 1, 1, assombrir(f, 1.15f), 0, 8);
        else if (bi == 1) for (int i = 0; i < 3; i++) cSphere(c, transfo(v3(X + .4f + i * .6f, .1f, Z + .6f + (i % 2) * .8f), v3(0, 0, 0), v3(.14f, .14f, .14f)), HX("#b7e08a"), .6f, 8, 6);
        if (t == DC_DECOR) decorPoser(c, bi, X + 1, Z + 1, h); }
    /* l'escalier */
    float X = D.sx * CASE + 1, Z = D.sy * CASE + 1; for (int i = 0; i < 4; i++) cBoite(c, transfo(v3(X, .05f - i * .02f, Z - .75f + i * .5f), v3(0, 0, 0), v3(.95f, .06f, .24f)), assombrir(HX("#5a5160"), 1 - i * .2f), 0); cTronc(c, transfo(v3(X - 1.05f, .5f, Z), v3(0, 0, 0), v3(.09f, 1, .09f)), 1, 1, HX("#d9a441"), 0, 8); cTronc(c, transfo(v3(X + 1.05f, .5f, Z), v3(0, 0, 0), v3(.09f, 1, .09f)), 1, 1, HX("#d9a441"), 0, 8);
    NBLOCS = decouperEnBlocs(c, 16, BLOCS, 64, 6, 6);
}
static Ambiance ambianceBiome(int bi) {
    Ambiance a; memset(&a, 0, sizeof a); static const char *C[5] = {"#5b4634", "#2f4a44", "#28506a", "#4a221c", "#6f94b8"}; a.brume = assombrir(HX(C[bi]), .45f); a.ciel = vlerp(HX(C[bi]), v3(1, 1, 1), .55f); a.sol = assombrir(HX(C[bi]), .9f); a.cielHaut = a.brume;
    a.soleil = vnorm(v3(.4f, 1, .55f)); a.soleilC = bi == 3 ? v3(1, .82f, .68f) : bi == 4 ? v3(.92f, .98f, 1) : v3(1, .93f, .8f); a.brumeProche = 15; a.brumeLoin = 30; a.nuit = .1f; return a;
}
static M4 PROJ, VUE;
static void cameraSuivre(float dt) { float k = 1 - expf(-dt * 7); CAMR.x += (H.x - CAMR.x) * k; CAMR.z += (H.z - CAMR.z) * k; CAMR.secoue *= expf(-dt * 8); CAMR.dist = clampf(CAMR.dist * (1 + (IN.zoomPlus + IN.zoomTenu * dt)), 7, 16); }
static V3 cameraPoser(float haut) { float s = CAMR.secoue; V3 c = v3(CAMR.x + sinf(TEMPS * 61) * s, haut + cosf(TEMPS * 53) * s, CAMR.z); V3 o = v3(c.x, c.y + CAMR.dist * .82f, c.z + CAMR.dist * .62f); PROJ = m4persp(.78f, ECR_L / (float)ECR_H, .3f, 70); VUE = m4regard(o, c, v3(0, 1, 0)); return o; }
static Mesh M_CUBE, M_BOULE, M_RAYON;
static void monde3DInit(void) { Constr c = {0}; cBoite(&c, m4id(), v3(1, 1, 1), 0); M_CUBE = envoyerVide(&c); cSphere(&c, m4id(), v3(1, 1, 1), .6f, 10, 7); M_BOULE = envoyerVide(&c); cTronc(&c, m4trans(v3(0, .5f, 0)), 1, .5f, v3(1, 1, 1), 1, 8); M_RAYON = envoyerVide(&c); }
/* une marque au sol, colorée et transparente : l'annonce d'une attaque, une flaque */
static void marque(float x, float z, float l, float h, float ang, int rond, V3 c, float a) {
    glUseProgram(P3); glUniform1f(U3.brut, 1); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
    M4 m = m4mul(m4trans(v3(x, .035f, z)), m4mul(m4rotY(ang), m4echelle(v3(l, .004f, h)))); dessiner(rond ? &OMBRE : &M_CUBE, m, c.x, c.y, c.z, a); glDepthMask(GL_TRUE); glDisable(GL_BLEND); glUniform1f(U3.brut, 0);
}
static void particulesMaj(float dt) { for (int i = 0; i < NPART;) { Part *p = &PART[i]; p->t += dt; p->v.y -= 9 * dt; p->p = vadd(p->p, vmul(p->v, dt)); if (p->p.y < .05f) { p->p.y = .05f; p->v.y *= -.4f; } if (p->t > p->d) PART[i] = PART[--NPART]; else i++; }
    for (int i = 0; i < NNOM;) { NOM[i].t += dt; if (NOM[i].t > .9f) { memmove(NOM + i, NOM + i + 1, sizeof NOM[0] * (NNOM - i - 1)); NNOM--; } else i++; } for (int i = 0; i < 5; i++) if (MSG[i].t > 0) MSG[i].t -= dt; }
static void particulesDessiner(void) { for (int i = 0; i < NPART; i++) { Part *p = &PART[i]; float r = p->r * (1 - p->t / p->d); dessiner(&M_BOULE, m4mul(m4trans(p->p), m4echelle(v3(r, r, r))), p->c.x, p->c.y, p->c.z, 1); } }
