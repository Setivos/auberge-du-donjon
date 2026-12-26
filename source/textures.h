/* textures.h — les textures du jeu, calculées au démarrage (rien à télécharger, rien à charger) : bois, crépi, pierre, tissu, fourrure…
   Chacune occupe une case de 128 x 128 de l'atlas TEX_MODELES (rendu.h) et se répète sans raccord. Elles sont claires et presque sans
   couleur : c'est la couleur de la forme qui les teinte (une pièce d'équipement teintée garde donc sa teinte).
   Emploi, avant les formes : TX(TX_BOIS, 1.2f) — la texture, puis ses répétitions par mètre — et UNI pour revenir à une couleur unie.
   Un monstre choisit la sienne dans monstres.json (« tx », les noms de TX_ID).
   Aussi ici : lisser() (des arrondis sans facettes) et cTour() (une forme tournée, comme au tour de potier). */
#pragma once
enum { TX_PLANCHES, TX_BOIS, TX_CREPI, TX_PIERRE, TX_PAVE, TX_BRIQUE, TX_METAL, TX_MARTELE, TX_TISSU, TX_VICHY, TX_CUIR, TX_MOUSSE, TX_TERRE, TX_CARRELAGE, TX_CHARBON, TX_GLACE,
       TX_PAILLE, TX_FOURRURE, TX_ECAILLES, TX_CROUTE, TX_TAPIS, TX_ROCHE, TX_LAINE, TX_GRAIN, TX_LIVRES, TX_RAYURES, TX_FLEURS, TX_PLUMES, TX_N };
static const char *TX_ID[TX_N] = {"planches", "bois", "crepi", "pierre", "pave", "brique", "metal", "martele", "tissu", "vichy", "cuir", "mousse", "terre", "carrelage", "charbon", "glace",
       "paille", "fourrure", "ecailles", "croute", "tapis", "roche", "laine", "grain", "livres", "rayures", "fleurs", "plumes"};
#define TX(t, r) (CTEX = (float)(t), CREP = (r))
#define UNI (CTEX = -1, CREP = 1)

/* ---- un bruit qui se répète tous les p carreaux ---- */
static unsigned txH(int x, int y, int g) { unsigned h = (unsigned)x * 374761393u + (unsigned)y * 668265263u + (unsigned)g * 2246822519u; h = (h ^ (h >> 13)) * 1274126177u; return h ^ (h >> 16); }
static float txA(int x, int y, int g) { return (txH(x, y, g) & 0xffff) / 65535.f; }
static float txDoux(float a, float b, float x) { float t = clampf((x - a) / (b - a), 0, 1); return t * t * (3 - 2 * t); }
static float txBruit(float u, float v, int px, int py, int g) {
    float x = u * px, y = v * py; int i = (int)floorf(x), j = (int)floorf(y); float fx = x - i, fy = y - j; fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
#define A(a, b) txA((((i + a) % px) + px) % px, (((j + b) % py) + py) % py, g)
    float r = lerpf(lerpf(A(0, 0), A(1, 0), fx), lerpf(A(0, 1), A(1, 1), fx), fy);
#undef A
    return r;
}
static float txFbm(float u, float v, int p, int g) { float s = 0, a = .5f; for (int k = 0; k < 4; k++) { s += a * txBruit(u, v, p, p, g + k); p *= 2; a *= .5f; } return s / .9375f; }
/* des cellules : la distance au bord entre les deux plus proches (0 au joint) ; *id : laquelle */
static float txCellules(float u, float v, int p, int g, unsigned *id) {
    float x = u * p, y = v * p, d1 = 9, d2 = 9; int i = (int)floorf(x), j = (int)floorf(y);
    for (int b = -1; b <= 1; b++) for (int a = -1; a <= 1; a++) { int ci = ((i + a) % p + p) % p, cj = ((j + b) % p + p) % p; float dx = i + a + .5f + (txA(ci, cj, g) - .5f) * .7f - x, dy = j + b + .5f + (txA(ci, cj, g + 9) - .5f) * .7f - y, d = sqrtf(dx * dx + dy * dy);
        if (d < d1) { d2 = d1; d1 = d; if (id) *id = txH(ci, cj, g + 5); } else if (d < d2) d2 = d; }
    return d2 - d1;
}
/* des blocs en quinconce : l rangées, n par rangée ; renvoie 0 au joint, 1 dans le bloc, avec un bord clair en haut et sombre en bas (*rel) */
static float txBlocs(float u, float v, int n, int l, float joint, unsigned *id, float *rel) {
    float y = v * l; int j = (int)floorf(y); float x = u * n + (j & 1 ? .5f : 0); int i = (int)floorf(x); float fx = x - i, fy = y - j; *id = txH(((i % n) + n) % n, j, 77);
    float dx = fminf(fx, 1 - fx) / n, dy = fminf(fy, 1 - fy) / l, d = fminf(dx, dy); *rel = (txDoux(.03f, 0, fy / l) - txDoux(.03f, 0, (1 - fy) / l)) * .5f; return txDoux(joint * .5f, joint, d);
}
static V3 txGris(float g) { return v3(g, g, g); }
static V3 txPixel(int t, float u, float v) {
    unsigned id = 0; float rel = 0, n = txFbm(u, v, 4, 3 + t * 11);
    switch (t) {
    case TX_PLANCHES: {        /* quatre lames par case, le fil dans le sens de u, des clous aux bouts */
        float y = v * 4; int j = (int)y; float fy = y - j, dec = txA(j, 0, 5), x = u + dec; x -= floorf(x); float ton = .84f + .16f * txA(j, 1, 6), fil = txBruit(u, v, 3, 64, 21) * .5f + txBruit(u, v, 6, 32, 22) * .5f;
        float k = ton * (.86f + .16f * fil), bord = txDoux(0, .05f, fy) * txDoux(0, .05f, 1 - fy), bout = txDoux(0, .008f, fminf(x, 1 - x)); k *= (.55f + .45f * bord) * (.6f + .4f * bout);
        for (int c = 0; c < 2; c++) { float dx = fminf(fabsf(x - .03f), fabsf(x - .97f)) * 4, dy = fy - (c ? .78f : .22f); if (dx * dx + dy * dy < .0045f) k *= .55f; } return v3(k, k * .985f, k * .96f); }
    case TX_BOIS: { float o = txBruit(u, v, 4, 2, 31) * 5, f = .5f + .5f * sinf((u * 7 + o * .35f) * 2 * PI), g = txBruit(u, v, 48, 3, 32); float k = .82f + .1f * f + .1f * g; return v3(k, k * .985f, k * .955f); }
    case TX_CREPI: { float g = txFbm(u, v, 9, 41); float k = .88f + .1f * n + .06f * (g - .5f); if (txBruit(u, v, 26, 26, 42) > .86f) k -= .045f; return v3(k, k * .995f, k * .98f); }
    case TX_PIERRE: { float d = txBlocs(u, v, 2, 4, .02f, &id, &rel); float k = (.78f + (id & 255) / 255.f * .18f) * (.86f + .2f * n) + rel * .16f; return txGris(lerpf(.5f, clampf(k, .3f, 1), d)); }
    case TX_PAVE: { float d = txCellules(u, v, 4, 51, &id); float k = (.78f + (id & 255) / 255.f * .18f) * (.88f + .18f * n); k = lerpf(.55f, k, txDoux(.02f, .11f, d)) + .05f * txDoux(.2f, .1f, d) * txDoux(.05f, .1f, d); return txGris(k); }
    case TX_BRIQUE: { float d = txBlocs(u, v, 4, 8, .011f, &id, &rel); float k = (.74f + (id & 255) / 255.f * .22f) * (.88f + .18f * n) + rel * .1f; V3 b = v3(k, k * (.93f + (id >> 8 & 63) / 900.f), k * .9f); return vlerp(txGris(.72f), b, d); }
    case TX_METAL: { float k = .86f + .1f * txBruit(u, v, 2, 90, 61) + .05f * n; return v3(k * .985f, k * .99f, k); }
    case TX_MARTELE: { float d = txCellules(u, v, 9, 71, &id); float k = .8f + .2f * txDoux(0, .5f, d) + ((id & 63) / 63.f - .5f) * .07f; return txGris(k); }
    case TX_TISSU: { float a = sinf(u * 20 * 2 * PI), b = sinf(v * 20 * 2 * PI); float k = .91f + .014f * (a + b) + .13f * (n - .5f); return txGris(k); }
    case TX_VICHY: { int a = ((int)(u * 8)) & 1, b = ((int)(v * 8)) & 1; float f = .5f + .5f * sinf((u + v) * 48 * 2 * PI); V3 cl = v3(1.6f, 1.6f, 1.6f); float k = (a + b) * .5f; V3 c = a + b == 1 ? vlerp(cl, v3(1, 1, 1), .45f + .15f * f) : vlerp(cl, v3(1, 1, 1), k); (void)c; float q = a + b == 2 ? .62f : a + b == 1 ? .8f + .03f * f : 1; return txGris(q * (.97f + .04f * n)); }
    case TX_CUIR: { float d = txCellules(u, v, 14, 81, NULL); return txGris((.8f + .14f * txDoux(0, .25f, d)) * (.9f + .14f * n)); }
    case TX_MOUSSE: { float g = txFbm(u, v, 14, 91); float k = .68f + .5f * g * (.6f + .5f * n); return v3(k * .97f, k, k * .9f); }
    case TX_TERRE: { float k = .8f + .22f * n; unsigned c; float d = txCellules(u, v, 10, 95, &c); if ((c & 7) == 0) k += .1f * txDoux(.25f, .5f, d); return v3(k, k * .98f, k * .95f); }
    case TX_CARRELAGE: { float x = u * 4, y = v * 4, fx = x - floorf(x), fy = y - floorf(y), d = fminf(fminf(fx, 1 - fx), fminf(fy, 1 - fy)); int i = (int)x, j = (int)y; float k = .86f + .12f * txA(i, j, 101) + .05f * n; k += .06f * txDoux(.14f, .05f, fminf(fx, fy)) - .06f * txDoux(.14f, .05f, fminf(1 - fx, 1 - fy)); return txGris(lerpf(.56f, fminf(k, 1), txDoux(.02f, .045f, d))); }
    case TX_CHARBON: { float d = txCellules(u, v, 5, 111, &id); float k = (.68f + (id & 255) / 255.f * .3f) * (.8f + .3f * n); return txGris(lerpf(.35f, k, txDoux(.01f, .09f, d))); }
    case TX_GLACE: { float d = txCellules(u, v, 4, 121, &id); float k = .84f + (id & 255) / 255.f * .12f + .05f * n + .14f * txDoux(.05f, 0, d); return v3(k * .97f, k * .99f, fminf(1, k * 1.02f)); }
    case TX_PAILLE: { float a = txBruit(u, v, 40, 5, 131), b = txBruit(u, v, 5, 40, 132); int q = (((int)(u * 8)) + ((int)(v * 8))) & 1; float k = .78f + .24f * (q ? a : b); return v3(k, k * .98f, k * .9f); }
    case TX_FOURRURE: { float o = txBruit(u, v, 6, 6, 141) * .12f, k = .76f + .16f * txBruit(u + o, v, 40, 9, 142) + .12f * txBruit(u + o, v, 20, 5, 143); return txGris(k); }
    case TX_ECAILLES: { float y = v * 10; float m = 0, best = -9; for (int r = 0; r < 2; r++) { int j = (int)floorf(y) + r; float x = u * 10 + (j & 1 ? .5f : 0), fx = x - floorf(x) - .5f, fy = y - j + .5f, d = sqrtf(fx * fx + (fy - .5f) * (fy - .5f)); if (fy >= 0 && d < .62f && -j > best) { best = -j; m = d; } } return txGris(.96f - .34f * txDoux(.3f, .62f, m) + .06f * (n - .5f)); }
    case TX_CROUTE: { float g = txFbm(u, v, 6, 151), k = .8f + .22f * g; if (g > .62f) k += .06f; V3 c = v3(k, k * (.96f + .04f * g), k * (.88f + .1f * g)); if (txBruit(u, v, 40, 40, 152) > .9f) c = vmul(c, 1.08f); return c; }
    case TX_TAPIS: { float x = fabsf(u - .5f) * 2, y = fabsf(v - .5f) * 2, m = fmaxf(x, y), l = x + y; float k = m > .92f ? .7f : m > .86f ? 1 : m > .74f ? .8f : m > .7f ? 1 : .86f; if (m < .7f) { float q = l * 4; q -= floorf(q); if (l < 1.25f && q < .28f) k = 1; if (l < .3f) k = .66f; } int d = ((int)(u * 64) + (int)(v * 64)) & 1; return txGris(k * (d ? .97f : 1)); }
    case TX_ROCHE: { float g = txFbm(u, v, 5, 161), r = fabsf(txFbm(u, v, 3, 162) - .5f); float k = .72f + .34f * g; k *= .8f + .2f * txDoux(0, .035f, r); return txGris(k); }
    case TX_LAINE: { float y = v * 16, x = u * 16; float fx = x - floorf(x) - .5f, z = y + fabsf(fx) * .9f; z -= floorf(z); return txGris(.8f + .18f * sinf(z * PI) - .1f * txDoux(.4f, .5f, fabsf(fx))); }
    case TX_LIVRES: { float x = u * 9 + txA((int)(v * 2), 3, 171) * 3; int i = (int)x; float fx = x - i, y = v * 2; int j = (int)y; float fy = y - j; unsigned h = txH(i % 9, j, 172); static const float C[6][3] = {{.72f, .2f, .2f}, {.22f, .38f, .55f}, {.28f, .5f, .32f}, {.62f, .45f, .2f}, {.42f, .27f, .5f}, {.85f, .76f, .58f}}; const float *c = C[h % 6]; float haut = .72f + (h >> 8 & 63) / 250.f; V3 r = v3(c[0], c[1], c[2]); if (1 - fy > haut || fy > .97f) return v3(.24f, .15f, .1f); float b = .75f + .35f * sinf(fx * PI); if (fabsf(1 - fy - .5f) < .03f || fabsf(1 - fy - .14f) < .015f) r = v3(.95f, .82f, .45f); return vmul(r, b); }
    case TX_RAYURES: { float x = u * 8; int i = (int)x; float d = ((int)(u * 64) + (int)(v * 64)) & 1 ? .98f : 1; return txGris((i & 1 ? .74f : 1) * d); }
    case TX_FLEURS: { unsigned c; float x = u * 4, y = v * 4; int i = (int)x, j = (int)y; float fx = x - i - .5f - (j & 1 ? 0 : .12f), fy = y - j - .5f + (i & 1 ? .1f : -.1f), d = sqrtf(fx * fx + fy * fy), a = atan2f(fy, fx); c = txH(i, j, 181); float k = .93f + .05f * n, pe = .17f + .05f * cosf(a * 5 + (c & 7)); if (d < .06f) return v3(1, .85f, .45f); if (d < pe) return v3(k * .8f, k * .62f, k * .66f); if (fabsf(fx - fy) < .025f && d < .36f) return v3(k * .72f, k * .82f, k * .66f); return txGris(k); }
    case TX_PLUMES: { float y = v * 8; float m = 1; for (int r = 0; r < 2; r++) { int j = (int)floorf(y) + r; float x = u * 8 + (j & 1 ? .5f : 0), fx = x - floorf(x) - .5f, fy = y - j + 1; if (fy >= 0 && fy < 1.2f) { float w = .5f * sqrtf(clampf(1 - fy * fy / 1.44f, 0, 1)); if (fabsf(fx) < w) { m = .84f + .16f * txDoux(w, w * .5f, fabsf(fx)) - .1f * txDoux(.03f, 0, fabsf(fx)); break; } } } return txGris(m * (.95f + .08f * n)); }
    default: return txGris(.88f + .16f * n);        /* TX_GRAIN : une matière un peu irrégulière */
    }
}
static void texturesInit(void) {
    int L = 2048; unsigned char *a = (unsigned char *)malloc((size_t)L * L * 4); if (!a) return; memset(a, 255, (size_t)L * L * 4);
    for (int t = 0; t < TX_N; t++) for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) { V3 c = txPixel(t, (x + .5f) / 128, (y + .5f) / 128); unsigned char *p = a + (((size_t)(t / 16) * 128 + y) * L + (t % 16) * 128 + x) * 4; p[0] = (unsigned char)(clampf(c.x, 0, 1) * 255); p[1] = (unsigned char)(clampf(c.y, 0, 1) * 255); p[2] = (unsigned char)(clampf(c.z, 0, 1) * 255); }
    glGenTextures(1, &TEX_MODELES); glBindTexture(GL_TEXTURE_2D, TEX_MODELES); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, L, L, 0, GL_RGBA, GL_UNSIGNED_BYTE, a); free(a);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}
static int texNom(const char *n) { for (int i = 0; i < TX_N && n && *n; i++) if (!strcmp(TX_ID[i], n)) return i; return -1; }

/* ---- lisser : les sommets au même endroit partagent leur normale, sauf aux arêtes vives (plus de 50°) ; à partir du sommet i0 ---- */
static void lisserDe(Constr *c, int i0) {
    int n = c->n - i0; if (n < 3) return; int cap = 1024; while (cap < n) cap *= 2; int *tete = (int *)malloc(sizeof(int) * cap), *suiv = (int *)malloc(sizeof(int) * n); V3 *nn = (V3 *)malloc(sizeof(V3) * n);
    if (!tete || !suiv || !nn) { free(tete); free(suiv); free(nn); return; } memset(tete, 0xff, sizeof(int) * cap);
#define CLE(p) ((((unsigned)lroundf((p)[0] * 1500) * 73856093u) ^ ((unsigned)lroundf((p)[1] * 1500) * 19349663u) ^ ((unsigned)lroundf((p)[2] * 1500) * 83492791u)) & (unsigned)(cap - 1))
    for (int i = 0; i < n; i++) { unsigned h = CLE(c->v + (size_t)(i0 + i) * VF); suiv[i] = tete[h]; tete[h] = i; }
    for (int i = 0; i < n; i++) { const float *a = c->v + (size_t)(i0 + i) * VF; V3 s = v3(0, 0, 0);
        for (int k = tete[CLE(a)]; k >= 0; k = suiv[k]) { const float *b = c->v + (size_t)(i0 + k) * VF; if (fabsf(a[0] - b[0]) < 4e-4f && fabsf(a[1] - b[1]) < 4e-4f && fabsf(a[2] - b[2]) < 4e-4f && a[3] * b[3] + a[4] * b[4] + a[5] * b[5] > .62f) s = vadd(s, v3(b[3], b[4], b[5])); }
        nn[i] = vnorm(s); }
#undef CLE
    for (int i = 0; i < n; i++) { float *a = c->v + (size_t)(i0 + i) * VF; a[3] = nn[i].x; a[4] = nn[i].y; a[5] = nn[i].z; }
    free(tete); free(suiv); free(nn);
}
static void lisser(Constr *c) { lisserDe(c, 0); }
/* une forme tournée : n points (hauteur, rayon) de bas en haut, dans le repère m */
static void cTour(Constr *c, M4 m, const float (*p)[2], int n, V3 col, float lum, int seg) {
    seg = facettes(seg);
    V3 L = m4axes(m); float rm = 0, v = 0; for (int i = 0; i < n; i++) rm = fmaxf(rm, p[i][1]); float tour = PI * (L.x + L.z) * rm;
    for (int i = 0; i + 1 < n; i++) { float y0 = p[i][0], r0 = p[i][1], y1 = p[i + 1][0], r1 = p[i + 1][1], l = hypotf((y1 - y0) * L.y, (r1 - r0) * L.x);
        for (int k = 0; k < seg; k++) { float a0 = 2 * PI * k / seg, a1 = 2 * PI * (k + 1) / seg, u0 = tour * k / seg, u1 = tour * (k + 1) / seg;
            V3 b0 = m4point(m, v3(sinf(a0) * r0, y0, cosf(a0) * r0)), b1 = m4point(m, v3(sinf(a1) * r0, y0, cosf(a1) * r0)), h0 = m4point(m, v3(sinf(a0) * r1, y1, cosf(a0) * r1)), h1 = m4point(m, v3(sinf(a1) * r1, y1, cosf(a1) * r1));
            if (r0 > 1e-5f) { float uv[6] = {u0, -v, u1, -v, u1, -v - l}; cTriUV(c, b0, b1, h1, col, lum, uv); } if (r1 > 1e-5f) { float uv[6] = {u0, -v, u1, -v - l, u0, -v - l}; cTriUV(c, b0, h1, h0, col, lum, uv); } }
        v += l; }
}
#define TOUR(m, col, seg, ...) do { static const float P_[][2] = {__VA_ARGS__}; cTour(c, m, P_, (int)(sizeof P_ / sizeof *P_), col, 0, seg); } while (0)
/* un quadrilatère au sol ou au mur, texturé d'après sa place dans le monde (les cases voisines se raccordent) */
static void cSolT(Constr *c, float x0, float z0, float x1, float z1, float y, V3 col, float lum) { float uv[8] = {x0, z0, x0, z1, x1, z1, x1, z0}; cQuadUV(c, v3(x0, y, z0), v3(x0, y, z1), v3(x1, y, z1), v3(x1, y, z0), col, lum, uv); }
