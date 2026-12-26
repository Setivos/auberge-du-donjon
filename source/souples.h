/* souples.h — les corps qui ne sont pas des gens : les monstres, le chat, le griffon, la pieuvre. Un squelette de 21 os trouvé tout seul
   d'après la place des formes de monstres.json : ce qui touche le sol marche, ce qui dépasse sur les côtés frappe ou bat des ailes, ce qui
   traîne derrière remue, les yeux clignent, et le reste du corps plie en douceur du bas vers le haut.
   Une forme peut dire son os elle-même (« os » : corps, yeux, front, queue, oreille, bras, aile, jambe) et sa texture (« tx » : textures.h). */
#pragma once
enum { SO_CORPS, SO_HAUT, SO_YEUX, SO_FRONT, SO_QUEUE, SO_QUEUE2, SO_OREILLE, SO_BRAS = 8, SO_AILE = 10, SO_JAMBE = 12, SO_N = 20 };
typedef struct { Mesh m; V3 piv[SO_N]; float h, jph[8]; int nj, vole, mou, vrille; } Souple;
typedef struct { int pret; float der, t, ph, v, x, z, ang, tourne, ann, frap, ms[2], mv[2]; } SoupleA;
static struct { V3 piv[SO_N]; float h; } SX;
static void sPoids(int mode) {
    if (PX.cap < PX.c.n) { PX.cap = PX.c.n * 2; PX.w = realloc(PX.w, sizeof *PX.w * PX.cap); }
    for (; PX.n < PX.c.n; PX.n++) { float *w = PX.w[PX.n], *q = PX.c.v + (size_t)PX.n * VF; memset(w, 0, sizeof *PX.w);
        if (mode == SO_CORPS) { float a = doux(.12f, .95f, q[1] / SX.h); w[0] = SO_CORPS; w[4] = 1 - a; w[1] = SO_HAUT; w[5] = a; }
        else if (mode == SO_QUEUE) { float a = doux(.05f, .5f, SX.piv[SO_QUEUE].z - q[2]), b = doux(0, .12f, SX.piv[SO_QUEUE].z - q[2]); w[0] = SO_CORPS; w[4] = 1 - b; w[1] = SO_QUEUE; w[5] = b * (1 - a); w[2] = SO_QUEUE2; w[6] = b * a; }
        else { w[0] = mode; w[4] = 1; } }
}
static void soupleFin(Souple *s) { Perso p; memset(&p, 0, sizeof p); lisser(&PX.c); int n = PX.c.n; float *v = (float *)malloc(sizeof(float) * VFOS * (size_t)(n + 1)); liberer(&s->m); for (int i = 0; i < n; i++) { memcpy(v + (size_t)i * VFOS, PX.c.v + (size_t)i * VF, sizeof(float) * VF); memcpy(v + (size_t)i * VFOS + VF, PX.w[i], sizeof(float) * 8); } s->m = envoyerOs(v, n); free(v); memcpy(s->piv, SX.piv, sizeof SX.piv); s->h = SX.h; PX.c.n = PX.n = 0; UNI; }
static void soupleDebut(float h) { PX.c.n = PX.n = 0; memset(&SX, 0, sizeof SX); SX.h = h; SX.piv[SO_HAUT] = v3(0, h * .2f, 0); UNI; }
/* les formes de monstres.json */
static void soupleFormes(Souple *s, cJSON *formes, V3 c1, V3 c2, const char *sq, int tx1, int tx2) {
    typedef struct { V3 p, t, r, e; const char *g; V3 col; float lum, haut; int os, tx, k, oeil; } F; static F f[160]; int n = 0; float H = .2f, bas = 9; cJSON *j; Constr *c = &PX.c;
    int slime = !strcmp(sq, "slime"), insecte = !strcmp(sq, "insecte"), roulant = !strcmp(sq, "roulant"), serpent = !strcmp(sq, "serpent"), oiseau = !strcmp(sq, "oiseau"), aile = oiseau || !strcmp(sq, "griffon") || !strcmp(sq, "dragon"); float yo = -1;
    cJSON_ArrayForEach(j, formes) for (int m = 0; m < (cJSON_IsTrue(cJSON_GetObjectItem(j, "miroir")) ? 2 : 1) && n < 160; m++) { F *q = &f[n++]; const char *k = jstr(j, "c", "1"); q->g = jstr(j, "f", "sphere"); q->p = jv3(cJSON_GetObjectItem(j, "p"), 0); q->t = jv3(cJSON_GetObjectItem(j, "t"), .1f); q->r = jv3(cJSON_GetObjectItem(j, "r"), 0); if (m) { q->p.x = -q->p.x; q->r.y = -q->r.y; q->r.z = -q->r.z; }
        q->col = !strcmp(k, "1") ? c1 : !strcmp(k, "2") ? c2 : couleurHex(k); q->lum = jnum(j, "lum", 0); q->haut = jnum(j, "haut", q->t.x) / (q->t.x > .001f ? q->t.x : 1); q->tx = texNom(jstr(j, "tx", "")); if (q->tx < 0) q->tx = !strcmp(k, "1") ? tx1 : !strcmp(k, "2") ? tx2 : TX_GRAIN;
        M4 mt = transfo(v3(0, 0, 0), q->r, q->t); float dy = !strcmp(q->g, "cylindre") || !strcmp(q->g, "cone") ? .5f : 1; q->e = v3(fabsf(mt.m[0]) + fabsf(mt.m[4]) * dy + fabsf(mt.m[8]), fabsf(mt.m[1]) + fabsf(mt.m[5]) * dy + fabsf(mt.m[9]), fabsf(mt.m[2]) + fabsf(mt.m[6]) * dy + fabsf(mt.m[10])); if (!strcmp(q->g, "sphere")) q->e = v3(hypotf(hypotf(mt.m[0], mt.m[4]), mt.m[8]), hypotf(hypotf(mt.m[1], mt.m[5]), mt.m[9]), hypotf(hypotf(mt.m[2], mt.m[6]), mt.m[10]));
        H = fmaxf(H, q->p.y + q->e.y); bas = fminf(bas, q->p.y - q->e.y); q->k = cJSON_IsTrue(cJSON_GetObjectItem(j, "miroir")); float tm = fmaxf(q->t.x, fmaxf(q->t.y, q->t.z)); int blanc = !strcasecmp(k, "#fffaf0"), noir = !strcasecmp(k, "#2a2028"); q->oeil = tm < .17f && q->k && (blanc || noir) ? (blanc ? 2 : 1) : 0; if (q->oeil == 2 && yo < 0) yo = q->p.y;
        static const struct { const char *n; int o; } OS[] = {{"corps", SO_CORPS}, {"yeux", SO_YEUX}, {"front", SO_FRONT}, {"queue", SO_QUEUE}, {"oreille", SO_OREILLE}, {"bras", SO_BRAS}, {"aile", SO_AILE}, {"jambe", SO_JAMBE}}; q->os = -1; const char *o = jstr(j, "os", ""); for (int i = 0; i < 8; i++) if (!strcmp(o, OS[i].n)) q->os = OS[i].o; }
    V3 iris = vnorm(vlerp(c2, c1, c2.x + c2.y + c2.z > 2.2f ? .8f : .15f)); iris = v3(clampf(iris.x * 1.05f + .1f, 0, 1), clampf(iris.y * 1.05f + .1f, 0, 1), clampf(iris.z * 1.05f + .1f, 0, 1)); soupleDebut(H); s->nj = 0; s->vole = bas > .22f; s->mou = slime; s->vrille = serpent && H > .8f; float zq = -9, yq = 0; int nq = 0;
    for (int i = 0; i < n; i++) { F *q = &f[i]; float ax = fabsf(q->p.x), b = q->p.y - q->e.y, h = q->p.y + q->e.y, tm = fmaxf(q->t.x, fmaxf(q->t.y, q->t.z)), ti = fminf(q->t.x, fminf(q->t.y, q->t.z)); int cy = !strcmp(q->g, "cylindre"), bo = !strcmp(q->g, "boite");
        if (q->os >= 0) { }
        else if (q->oeil && yo > 0 && fabsf(q->p.y - yo) < .125f) q->os = bo ? SO_FRONT : SO_YEUX; else if (q->oeil && bo) q->os = SO_FRONT;
        else if (!slime && !serpent && b < .22f * H && h < .52f * H && hypotf(q->p.x, q->p.z) > .1f && (ax > .05f || !strcmp(sq, "tentacules")) && ax < (cy ? .6f : .42f) && tm < (cy ? .75f : .3f)) q->os = SO_JAMBE;
        else if ((serpent ? q->p.z < -.2f : !insecte && !roulant && !slime && ((ax < .08f && q->p.z < -.38f) || (oiseau && ax < .2f && q->p.z < -.3f))) && tm < .45f) q->os = SO_QUEUE;
        else if (!roulant && !slime && !serpent && ax >= .255f && q->p.y > .18f * H && q->p.y < (s->vole || aile ? 1.f : .86f) * H && !(bo && q->k && tm < .15f)) q->os = aile && q->k && tm > 2.5f * ti && tm > .15f ? SO_AILE : SO_BRAS;
        else if (q->k && q->p.y > .72f * H && ax < .26f && ax > .04f && tm < .32f && !slime && !q->oeil) q->os = SO_OREILLE; else q->os = SO_CORPS;
        int cote = q->p.x < 0; if (q->os == SO_QUEUE) { if (q->p.z + q->e.z * .8f > zq) { zq = q->p.z + q->e.z * .8f; yq = q->p.y; } nq++; }
        if (q->os == SO_OREILLE || q->os == SO_BRAS || q->os == SO_AILE) { int o = q->os += cote; V3 *v = &SX.piv[o]; float in = ax - q->e.x * .85f; if (o >= SO_BRAS && !v->y) *v = v3(ax, 0, 0); if (o < SO_BRAS) *v = v3(q->p.x * .8f, q->p.y - q->e.y * .8f, q->p.z); else { float x = fminf(fabsf(v->x), fmaxf(in, .12f)); *v = v3(cote ? -x : x, fmaxf(v->y, q->p.y + (o >= SO_AILE ? 0 : q->e.y * .55f)), v->z ? v->z : q->p.z * .4f); } }
        if (q->os == SO_JAMBE) { int o = -1; for (int l = 0; l < s->nj; l++) if (hypotf(SX.piv[SO_JAMBE + l].x - q->p.x * (cy && ax > .4f ? .55f : 1), SX.piv[SO_JAMBE + l].z - q->p.z) < .07f) o = l; if (o < 0 && s->nj < 8) { o = s->nj++; int loin = cy && ax > .4f; SX.piv[SO_JAMBE + o] = v3(q->p.x * (loin ? .55f : 1), loin ? h : fmaxf(h, H * .22f), q->p.z); s->jph[o] = insecte ? (cote ? PI : 0) + q->p.z * 5 : (cote ? PI : 0) + (q->p.z < -.12f ? PI : 0); if (!strcmp(sq, "tentacules")) s->jph[o] = atan2f(q->p.x, q->p.z); } q->os = o < 0 ? SO_CORPS : SO_JAMBE + o; } }
    if (yo > 0) SX.piv[SO_YEUX] = SX.piv[SO_FRONT] = v3(0, yo, 0); else SX.piv[SO_YEUX] = SX.piv[SO_FRONT] = v3(0, H * .7f, 0); SX.piv[SO_QUEUE] = v3(0, yq, zq); SX.piv[SO_QUEUE2] = v3(0, yq, zq - .3f); (void)nq;
    for (int i = 0; i < n; i++) { F *q = &f[i]; M4 mt = transfo(q->p, q->r, q->t); float gr = fmaxf(q->t.x, fmaxf(q->t.y, q->t.z)); if (q->oeil || q->lum > 0) UNI; else TX(q->tx, 1.3f);
        if (q->oeil && !strcmp(q->g, "sphere") && gr > .03f) { V3 d = vnorm(v3(q->p.x * .5f, 0, 1)), p = vsub(q->p, vmul(d, q->t.z * (q->oeil == 2 ? .22f : .12f))); float e = q->oeil == 2 ? 1.13f : 1.3f; cSphere(c, transfo(p, q->r, v3(q->t.x * e, q->t.y * (q->oeil == 2 ? 1.1f : 1.2f), q->t.z)), q->oeil == 2 ? HX("#2a2028") : iris, q->oeil == 2 ? 0 : .2f, 14, 9); }        /* le contour de l'œil, l'iris */
        if (!strcmp(q->g, "boite") && q->lum <= 0) mDoux(c, transfo(q->p, q->r, v3(1, 1, 1)), q->t, fminf(.045f, fminf(q->t.x, fminf(q->t.y, q->t.z)) * .45f), q->col); else if (!strcmp(q->g, "boite")) cBoite(c, mt, q->col, q->lum); else if (!strcmp(q->g, "cylindre")) { if (q->haut > .5f && q->haut < 1.6f && q->t.x > .09f && q->t.y > .1f) { float a = .06f; const float P_[][2] = {{-.5f, 0}, {-.5f, 1 - a * 2}, {-.5f + a, 1}, {.5f - a, q->haut}, {.5f, q->haut * (1 - a * 2)}, {.5f, 0}}; cTour(c, mt, P_, 6, q->col, q->lum, 20); } else cTronc(c, mt, 1, q->haut, q->col, q->lum, 18); } else if (!strcmp(q->g, "cone")) cTronc(c, mt, 1, 0, q->col, q->lum, 18); else if (!strcmp(q->g, "prisme")) cPrisme(c, mt, q->col, q->lum);
        else cSphere(c, mt, q->col, q->lum, gr > .2f ? 22 : gr > .08f ? 14 : 8, gr > .2f ? 14 : gr > .08f ? 9 : 6); sPoids(q->os); }
    soupleFin(s);
}
/* ce qu'il fait : ann = il annonce un coup, frap = il frappe, etour = assommé, fige = gelé (rien ne bouge) */
static void soupleDessiner(const Souple *s, SoupleA *q, int ann, int frap, int etour, int fige, float x, float y, float z, float ang, float ech, float r, float g, float b) {
    if (!q->pret) { memset(q, 0, sizeof *q); q->pret = 1; q->der = TEMPS; q->x = x; q->z = z; q->ang = ang; q->t = fmodf(fabsf(x * 3.7f + z * 5.3f), 7); }
    float dt = clampf(TEMPS - q->der, 0, .06f); q->der = TEMPS; if (fige) dt = 0; q->t += dt; float vm = dt > 1e-4f ? hypotf(x - q->x, z - q->z) / dt / fmaxf(.5f, ech) : 0; if (vm > 14) vm = 0; q->x = x; q->z = z;
    float da = atan2f(sinf(ang - q->ang), cosf(ang - q->ang)), av = q->v; q->ang = ang; if (dt > 1e-4f) q->tourne += (clampf(da / dt, -8, 8) - q->tourne) * fminf(1, dt * 8);
    VERSK(q->v, vm, 10); q->ph += (q->v * 3.6f + .001f) * dt; VERSK(q->ann, ann, ann ? 13 : 8); VERSK(q->frap, frap, frap ? 26 : 7);
    float m = clampf(q->v / 1.2f, 0, 1), t = q->t, st = sinf(q->ph), a = q->ann, f = q->frap, acc = dt > 1e-4f ? clampf((q->v - av) / dt, -25, 25) : 0; M4 M[SO_N]; float sy = 1 + .022f * sinf(t * 2.3f), dy = 0;
    if (s->mou) { float u = sinf(q->ph * .8f); sy += .15f * u * m; dy = fmaxf(0, u) * .16f * m; } else dy = fabsf(st) * .05f * m; if (s->vole) dy += .1f + .07f * sinf(t * 3.1f); sy *= 1 - .15f * a + .13f * f * (1 - a); if (a > .1f) sy += .015f * sinf(TEMPS * 45) * a; float sx = 1 / sqrtf(sy);
    V3 but = v3(.05f * sinf(t * 1.6f) + .1f * m - .42f * a + .5f * f * (1 - a) - .008f * acc, (s->vrille ? .5f * sinf(t * 2.6f) + 1.5f * a : .06f * sinf(t * .7f)), .045f * sinf(t * 1.25f) + (s->mou ? 0 : .09f * st * m) + .035f * q->tourne * m); if (etour) but = vadd(but, v3(.12f * sinf(TEMPS * 7), 0, .16f * sinf(TEMPS * 5.3f)));
    for (int i = 0; i < 2; i++) { float bu = i ? but.z : but.x; q->mv[i] += ((bu - q->ms[i]) * 190 - q->mv[i] * 15) * dt; q->ms[i] = clampf(q->ms[i] + q->mv[i] * dt, -.8f, .8f); }
#define AUT(P, L) m4mul(m4trans(P), m4mul(L, m4trans(vmul(P, -1))))
    M[SO_CORPS] = m4mul(m4trans(v3(0, dy, 0)), m4mul(m4rotX(.1f * (f * (1 - a) - a)), m4echelle(v3(sx, sy, sx)))); M[SO_HAUT] = m4mul(M[SO_CORPS], AUT(s->piv[SO_HAUT], m4mul(m4rotY(but.y), m4mul(m4rotX(q->ms[0] * .8f), m4rotZ(q->ms[1])))));
    float cl = fmodf(t * .85f + 1, 3.1f), oe = etour ? .25f : cl < .14f ? .1f + .9f * fabsf(cl / .07f - 1) : 1 - .25f * a;
    for (int i = SO_YEUX; i < SO_N; i++) { V3 p = s->piv[i]; float w = doux(.12f, .95f, p.y / s->h); M4 B; for (int k = 0; k < 16; k++) B.m[k] = lerpf(M[SO_CORPS].m[k], M[SO_HAUT].m[k], w); int k = i & 1; float g = k ? -1 : 1; M4 L = m4id();
        if (i == SO_YEUX) L = m4echelle(v3(1, oe, 1)); else if (i == SO_FRONT) L = m4trans(v3(0, -.022f * a + .012f * sinf(t * .9f), 0)); else if (i == SO_QUEUE) L = m4mul(m4rotY(.32f * sinf(t * 3 + q->ph) * (1 + .5f * m) - .05f * q->tourne), m4rotX(.1f * sinf(t * 1.7f) + .35f * a)); else if (i == SO_QUEUE2) { M[i] = m4mul(M[SO_QUEUE], AUT(p, m4mul(m4rotY(.45f * sinf(t * 3 + q->ph - 1.1f) * (1 + .4f * m)), m4rotX(.15f * sinf(t * 1.7f - .8f))))); continue; }
        else if (i < SO_BRAS) L = m4mul(m4rotX(-1.2f * (q->ms[0] - .1f * m)), m4rotZ(g * (-.06f * sinf(t * 2.1f + k) - .3f * a) + (fmodf(t + k, 2.9f) < .16f ? g * .22f : 0)));
        else if (i < SO_AILE) L = m4mul(m4rotX((k ? -st : st) * .55f * m + .07f * sinf(t * 1.9f + k) - 1.75f * a - (1.15f - 1.9f * a) * f), m4rotZ(g * (.05f + .05f * sinf(t * 1.9f) + .35f * a - .15f * f)));
        else if (i < SO_JAMBE) { float vb = s->vole ? 13 : 2.2f + 9 * m; L = m4rotZ(g * ((s->vole ? .55f : .06f + .4f * m) * sinf(t * vb) + .75f * a - .5f * f)); }
        else { int j = i - SO_JAMBE; float u = q->ph + s->jph[j]; if (j >= s->nj) { M[i] = B; continue; } L = m4mul(m4trans(v3(0, fmaxf(0, cosf(u)) * .07f * m - dy, 0)), m4mul(m4rotX(-sinf(u) * .6f * m + .06f * sinf(t * 2 + j)), m4rotZ(.05f * sinf(t * 2.3f + j * 1.9f)))); B = M[SO_CORPS]; }
        M[i] = m4mul(B, AUT(p, L)); }
#undef AUT
    float os[SO_N * 12]; for (int i = 0; i < SO_N; i++) for (int l = 0; l < 3; l++) for (int c = 0; c < 4; c++) os[i * 12 + l * 4 + c] = M[i].m[c * 4 + l]; dessinerOs(&s->m, poser3(x, y, z, ang, ech), os, SO_N, r, g, b, 1);
}
