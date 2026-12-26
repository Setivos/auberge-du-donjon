/* modeles.h — les modèles 3D : monstres (« formes » de monstres.json), héros et armes aux trois couleurs choisies, décors de chaque biome */
#pragma once
static M4 poser3(float x, float y, float z, float a, float e) { return m4mul(m4trans(v3(x, y, z)), m4mul(m4rotY(a), m4echelle(v3(e, e, e)))); }
static V3 jv3(cJSON *a, float d) { return a ? v3((float)cJSON_GetArrayItem(a, 0)->valuedouble, (float)cJSON_GetArrayItem(a, 1)->valuedouble, (float)cJSON_GetArrayItem(a, 2)->valuedouble) : v3(d, d, d); }
static void formesAjouter(Constr *c, cJSON *formes, V3 c1, V3 c2) {
    cJSON *f; cJSON_ArrayForEach(f, formes) {
        V3 p = jv3(cJSON_GetObjectItem(f, "p"), 0), t = jv3(cJSON_GetObjectItem(f, "t"), .1f), r = jv3(cJSON_GetObjectItem(f, "r"), 0); const char *g = jstr(f, "f", "sphere"), *k = jstr(f, "c", "1");
        V3 col = !strcmp(k, "1") ? c1 : !strcmp(k, "2") ? c2 : couleurHex(k); float lum = jnum(f, "lum", 0), haut = jnum(f, "haut", t.x) / (t.x > .001f ? t.x : 1);
        for (int m = 0; m < (cJSON_IsTrue(cJSON_GetObjectItem(f, "miroir")) ? 2 : 1); m++) { if (m) { p.x = -p.x; r.y = -r.y; r.z = -r.z; } M4 mt = transfo(p, r, t); float gr = fmaxf(t.x, fmaxf(t.y, t.z));
            if (!strcmp(g, "boite")) cBoite(c, mt, col, lum); else if (!strcmp(g, "cylindre")) cTronc(c, mt, 1, haut, col, lum, 12); else if (!strcmp(g, "cone")) cTronc(c, mt, 1, 0, col, lum, 8); else if (!strcmp(g, "prisme")) cPrisme(c, mt, col, lum);
            else cSphere(c, mt, col, lum, gr > .2f ? 14 : gr > .08f ? 10 : 6, gr > .2f ? 9 : gr > .08f ? 6 : 4); } }
}
static Mesh envoyerVide(Constr *c) { Mesh m = envoyer(c); free(c->v); c->v = NULL; c->n = c->cap = 0; return m; }
static Mesh *monstreMesh(int i) { MonstreT *m = &MON[i]; if (!m->mesh.vbo) { Constr c = {0}; formesAjouter(&c, m->formes, m->c1, m->c2); m->mesh = envoyerVide(&c); } return &m->mesh; }

#define HX(h) couleurHex(h)
#define BT(px,py,pz,tx,ty,tz,col) cBoite(c, transfo(v3(px,py,pz), v3(0,0,0), v3(tx,ty,tz)), col, 0)
#define SP3(px,py,pz,tx,ty,tz,col) cSphere(c, transfo(v3(px,py,pz), v3(0,0,0), v3(tx,ty,tz)), col, 0, 12, 8)
#define CY(px,py,pz,r,h,col) cTronc(c, transfo(v3(px,py,pz), v3(0,0,0), v3(r,h,r)), 1, 1, col, 0, 12)
static V3 teinteV(const InvE *i, int k) { return i ? TEI[i->e.teinte[k]].c : v3(.8f, .8f, .8f); }
/* l'arme, tenue par le manche à l'origine, pointée vers +y */
static void armeFormes(Constr *c, const InvE *i) {
    if (!i) return; const Piece *p = &PIE[i->e.piece]; V3 a = teinteV(i, 0), b = teinteV(i, 1), d = teinteV(i, 2); float g = 1 + p->niv * .012f; float lum = i->e.rarete >= RA_EPIQUE ? .25f : 0;
    CY(0, 0, 0, .035f, .26f, b);
    switch (p->fam) {
    case FM_COUTEAU: cBoite(c, transfo(v3(0, .36f * g, 0), v3(0, 0, 0), v3(.02f, .24f * g, .06f)), a, lum); BT(0, .34f * g, .062f, .012f, .2f * g, .012f, d); cPrisme(c, transfo(v3(0, .66f * g, 0), v3(0, 90, 0), v3(.06f, .07f, .02f)), a, lum); break;
    case FM_HACHOIR: cBoite(c, transfo(v3(0, .4f, .1f), v3(0, 0, 0), v3(.025f, .22f * g, .17f * g)), a, lum); BT(0, .5f, .2f, .032f, .03f, .03f, d); BT(0, .1f, 0, .04f, .03f, .04f, d); break;
    case FM_ROULEAU: cTronc(c, transfo(v3(0, .48f * g, 0), v3(0, 0, 0), v3(.11f * g, .56f * g, .11f * g)), 1, 1, a, lum, 12); CY(0, .24f * g, 0, .118f * g, .05f, d); CY(0, .72f * g, 0, .118f * g, .05f, d); CY(0, .82f * g, 0, .035f, .16f, b); break;
    case FM_BROCHE: CY(0, .4f, 0, .03f, 1.2f, b); cTronc(c, transfo(v3(0, 1.17f, 0), v3(0, 0, 0), v3(.08f * g, .36f * g, .08f * g)), 1, 0, a, lum, 6); SP3(0, .96f, 0, .07f, .05f, .07f, d); break;
    case FM_POELE: cTronc(c, transfo(v3(0, .5f * g, 0), v3(90, 0, 0), v3(.24f * g, .07f, .24f * g)), 1, 1.1f, a, lum, 14); cTronc(c, transfo(v3(0, .5f * g, .045f), v3(90, 0, 0), v3(.2f * g, .02f, .2f * g)), 1, 1, d, 0, 14); break;
    default: CY(0, .3f, 0, .025f, .5f, b); cSphere(c, transfo(v3(0, .66f, .02f), v3(0, 0, 0), v3(.12f * g, .1f * g, .12f * g)), a, lum, 12, 8); cSphere(c, transfo(v3(0, .72f, .05f), v3(0, 0, 0), v3(.07f, .07f, .07f)), d, .8f, 10, 6); }
}
static struct { Mesh corps, jambe, arme, bras; } HM;
static void herosRefaire(void) {
    liberer(&HM.corps); liberer(&HM.jambe); liberer(&HM.arme); liberer(&HM.bras);
    InvE *t = porteE(EM_TETE), *co = porteE(EM_CORPS), *pi = porteE(EM_PIEDS), *bi = porteE(EM_BIJOU); V3 peau = HX("#f2c39c"), noir = HX("#2a2028"), ch = HX("#8a4a2a"), c1 = teinteV(co, 0), c2 = teinteV(co, 1), c3 = teinteV(co, 2);
    Constr k = {0}, *c = &k;
    cTronc(c, transfo(v3(0, .56f, 0), v3(0, 0, 0), v3(.24f, .44f, .19f)), 1.05f, .8f, c2, 0, 14);                       /* le corps, et le tablier devant */
    cTronc(c, transfo(v3(0, .52f, .035f), v3(0, 0, 0), v3(.235f, .4f, .185f)), 1.05f, .72f, c1, 0, 14); BT(0, .6f, .215f, .03f, .03f, .015f, c3); BT(0, .5f, .23f, .03f, .03f, .015f, c3);
    if (co && PIE[co->e.piece].niv >= 12) { SP3(.23f, .76f, 0, .12f, .08f, .13f, c1); SP3(-.23f, .76f, 0, .12f, .08f, .13f, c1); }
    SP3(0, 1.03f, 0, .27f, .26f, .25f, peau); SP3(0, 1.1f, -.06f, .285f, .25f, .24f, ch); SP3(.1f, 1.02f, .225f, .045f, .06f, .03f, noir); SP3(-.1f, 1.02f, .225f, .045f, .06f, .03f, noir); SP3(.115f, 1.045f, .252f, .014f, .018f, .01f, HX("#ffffff")); SP3(-.085f, 1.045f, .252f, .014f, .018f, .01f, HX("#ffffff"));
    SP3(.17f, .94f, .19f, .04f, .025f, .02f, HX("#ff9d8a")); SP3(-.17f, .94f, .19f, .04f, .025f, .02f, HX("#ff9d8a")); SP3(0, .94f, .245f, .03f, .012f, .01f, HX("#b0503c"));
    if (t) { V3 a = teinteV(t, 0), b = teinteV(t, 1), d = teinteV(t, 2); const char *id = PIE[t->e.piece].id;
        if (strstr(id, "toque")) { CY(0, 1.32f, -.02f, .21f, .14f, b); CY(0, 1.42f, -.02f, .2f, .12f, a); SP3(0, 1.55f, -.02f, .29f, .15f, .28f, a); SP3(.14f, 1.6f, .08f, .13f, .11f, .13f, a); if (strstr(id, "etoil")) for (int s = 0; s < 5; s++) SP3(.21f * sinf(s * 1.25f - 2.5f), 1.33f, -.02f + .21f * cosf(s * 1.25f - 2.5f), .03f, .03f, .03f, d); }
        else if (strstr(id, "marmite") || strstr(id, "heaume")) { cTronc(c, transfo(v3(0, 1.26f, -.02f), v3(0, 0, 0), v3(.31f, .24f, .3f)), 1, .92f, a, 0, 14); CY(0, 1.15f, -.02f, .33f, .04f, b); BT(.34f, 1.26f, 0, .05f, .03f, .06f, b); BT(-.34f, 1.26f, 0, .05f, .03f, .06f, b); SP3(0, 1.41f, 0, .05f, .05f, .05f, d); }
        else if (strstr(id, "bonnet")) { SP3(0, 1.28f, -.02f, .37f, .2f, .36f, a); SP3(.2f, 1.38f, .15f, .06f, .05f, .06f, d); SP3(-.14f, 1.42f, .1f, .07f, .05f, .07f, d); CY(0, 1.17f, -.02f, .27f, .05f, b); }
        else if (strstr(id, "lunettes")) { cTronc(c, transfo(v3(.11f, 1.12f, .25f), v3(80, 0, 0), v3(.08f, .05f, .08f)), 1, 1, a, 0, 12); cTronc(c, transfo(v3(-.11f, 1.12f, .25f), v3(80, 0, 0), v3(.08f, .05f, .08f)), 1, 1, a, 0, 12); CY(0, 1.13f, -.01f, .285f, .05f, b); }
        else if (strstr(id, "capuche")) { SP3(0, 1.12f, -.09f, .33f, .32f, .27f, a); cTronc(c, transfo(v3(0, 1.4f, -.2f), v3(-50, 0, 0), v3(.13f, .28f, .13f)), 1, 0, a, 0, 10); BT(0, .82f, .2f, .05f, .03f, .02f, d); }
        else { CY(0, 1.32f, -.02f, .22f, .1f, a); for (int s = 0; s < 6; s++) cTronc(c, transfo(v3(.2f * sinf(s * 1.047f), 1.43f, -.02f + .2f * cosf(s * 1.047f)), v3(0, 0, 0), v3(.05f, .15f, .05f)), 1, 0, a, .1f, 6); SP3(0, 1.32f, .2f, .04f, .04f, .03f, d); } }
    if (bi) cSphere(c, transfo(v3(0, .77f, .19f), v3(0, 0, 0), v3(.045f, .045f, .03f)), teinteV(bi, 1), .4f, 8, 6);
    HM.corps = envoyerVide(c);
    V3 a = teinteV(pi, 0); CY(0, -.12f, 0, .075f, .22f, c2); SP3(0, -.25f, .05f, .1f, .08f, .15f, pi ? a : peau); BT(0, -.31f, .05f, .09f, .02f, .14f, pi ? teinteV(pi, 1) : peau); HM.jambe = envoyerVide(c);
    cTronc(c, transfo(v3(0, -.11f, 0), v3(0, 0, 0), v3(.065f, .22f, .065f)), 1, 1.1f, c2, 0, 10); SP3(0, -.25f, 0, .075f, .075f, .075f, peau); HM.bras = envoyerVide(c);
    armeFormes(c, porteE(EM_ARME)); HM.arme = envoyerVide(c);
}
/* le héros : phase de marche, coup (0 à 1, −1 : aucun), roulade (0 à 1, −1) */
static void herosDessiner(V3 p, float ang, float marche, float vit, float coup, int combo, float roule, float ech, float r, float g, float b) {
    float saut = fabsf(sinf(marche)) * .05f * vit; M4 m = poser3(p.x, p.y + saut, p.z, ang, ech);
    if (roule >= 0) m = m4mul(m, m4mul(m4trans(v3(0, .55f, 0)), m4mul(m4rotX(roule * 2 * PI), m4trans(v3(0, -.55f, 0)))));
    float tor = coup >= 0 ? sinf(coup * PI) * (combo % 2 ? -.5f : .5f) : 0; M4 mc = m4mul(m, m4rotY(tor));
    dessiner(&HM.corps, mc, r, g, b, 1);
    for (int k = -1; k <= 1; k += 2) dessiner(&HM.jambe, m4mul(m, m4mul(m4trans(v3(.11f * k, .33f, 0)), m4rotX(sinf(marche) * k * .8f * vit))), r, g, b, 1);
    dessiner(&HM.bras, m4mul(mc, m4mul(m4trans(v3(-.27f, .75f, 0)), m4mul(m4rotZ(-.3f), m4rotX(-sinf(marche) * .7f * vit)))), r, g, b, 1);
    float bx = -.3f + sinf(marche) * .5f * vit, bz = .25f, by = 0; int lance = S.fam == FM_BROCHE;
    if (coup >= 0) { float u = coup < .35f ? coup / .35f : 1 - (coup - .35f) / .65f * .7f; if (lance || S.fam == FM_LOUCHE) { bx = -1.45f; by = 0; bz = .1f; mc = m4mul(mc, m4trans(v3(0, 0, .35f * u))); } else { bx = -2.2f + 1.3f * u; by = (combo % 2 ? 1 : -1) * (1.1f - 2.2f * u); } }
    M4 br = m4mul(mc, m4mul(m4trans(v3(.27f, .75f, 0)), m4mul(m4rotY(by), m4mul(m4rotX(bx), m4rotZ(bz))))); dessiner(&HM.bras, br, r, g, b, 1);
    dessiner(&HM.arme, m4mul(br, m4mul(m4trans(v3(0, -.25f, 0)), m4rotX(coup >= 0 ? (lance ? PI : PI * .8f) : .9f))), r, g, b, 1);
}
