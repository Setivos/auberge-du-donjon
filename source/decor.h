/* decor.h — les tables, les tapis et les murs que le joueur choisit (auberge.json : « decor »). Chacun a son petit effet, additionné par
   decorEffet (jeu.h) ; le texte de l'effet s'écrit d'après sa valeur, il ne peut donc pas mentir. */
#pragma once
/* le modèle posé, ou celui d'origine (le premier de sa sorte) */
static const Decor *decorDe(int sorte) { int i = P.decorMis[sorte]; if (i < 0) i = decorOrigine(sorte); return i < 0 ? NULL : &DEC[i]; }
static void decorTexte(const Decor *d, char *b, size_t n) {
    static const char *T[DF_N] = {"", "Les clients patientent %d %% de plus", "Les pourboires montent de %d %%", "Il vient %d %% de clients en plus", "Les nuits se paient %d %% de plus", "Les repas hors du service se paient %d %% de plus"};
    if (d->effet == DF_RIEN || !d->val) snprintf(b, n, "Le décor des débuts, sans effet"); else snprintf(b, n, T[d->effet], d->val);
}
static int decorAcquis(int i) { return P.decor[i] || DEC[i].prix <= 0; }
static void aubergeMaillage(void);      /* auberge.h */
static void decorPoserIci(int i) { P.decorMis[DEC[i].sorte] = i; statsCalculer(); aubergeMaillage(); }
/* acheter s'il le faut, puis poser ; 0 : pas possible */
static int decorChoisir(int i) {
    Decor *d = &DEC[i]; if (!decorAcquis(i)) { if (P.renom < d->renom) { message(0xffa0a0, "Pas encore assez connus : renom %d demandé.", d->renom); sfx_back(); return 0; } if (P.po < d->prix) { message(0xffa0a0, "Il manque %d or.", d->prix - P.po); sfx_back(); return 0; } P.po -= d->prix; P.decor[i] = 1; sfx_achat(); }
    else sfx_ok(); decorPoserIci(i); return 1;
}

/* ---- les formes ---- */
static int decorTexture(const Decor *d, int defaut) { int m = d ? texNom(d->motif) : -1; return m < 0 ? defaut : m; }
/* tout ce qu'on pose dessus reste à la même hauteur (.745) quelle que soit la table */
static void tableDecor(Constr *c, M4 M, int v) {
    const Decor *d = decorDe(DE_TABLE); if (!d || d->forme == TF_RONDE) { mTable(c, M, v); return; } V3 a = d->c[v & 1 ? 1 : 0], b = d->c[v & 1 ? 0 : 1], p = d->c[2];
    if (d->forme == TF_NAPPE) {      /* une nappe qui tombe presque au sol, en plis */
        TX(TX_BOIS, 1.4f); TOUR(M, BOIS_F, 14, {0, .1f}, {0, .3f}, {.05f, .28f}, {.08f, .1f}, {.3f, .08f}); TX(decorTexture(d, TX_VICHY), 1.3f); TOUR(M, a, 28, {.2f, .6f}, {.21f, .625f}, {.45f, .59f}, {.7f, .575f}, {.738f, .56f}, {.747f, .53f}, {.748f, 0}); for (int i = 0; i < 9; i++) { float t = i * 2 * PI / 9; cTronc(c, FO(.585f * sinf(t), .45f, .585f * cosf(t), 6 * cosf(t), 0, -6 * sinf(t), .055f, .46f, .055f), 1.35f, .5f, assombrir(a, .94f), 0, 9); } UNI; TOUR(M, p, 28, {.2f, .605f}, {.2f, .632f}, {.235f, .627f}, {.235f, .6f});
    } else if (d->forme == TF_TONNEAU) {
        mTonneau(c, m4mul(M, m4trans(v3(0, 0, 0))), .4f, .69f, a); TX(TX_PLANCHES, 1.15f); TOUR(M, p, 28, {.67f, 0}, {.675f, .5f}, {.69f, .535f}, {.72f, .54f}, {.742f, .52f}, {.748f, .5f}, {.748f, 0}); TX(TX_METAL, 2); TOUR(M, FER_C, 28, {.685f, .53f}, {.685f, .548f}, {.725f, .548f}, {.725f, .53f});
    } else if (d->forme == TF_CHAMPIGNON) {
        TX(TX_GRAIN, 1.2f); TOUR(M, p, 18, {0, .1f}, {0, .25f}, {.08f, .2f}, {.3f, .14f}, {.5f, .16f}, {.6f, .24f}); TX(TX_LAINE, 1.4f); TOUR(M, assombrir(p, .92f), 24, {.6f, .2f}, {.585f, .52f}, {.62f, .56f}); TX(TX_GRAIN, 1); TOUR(M, a, 28, {.62f, .56f}, {.67f, .575f}, {.72f, .54f}, {.745f, .44f}, {.748f, 0}); UNI; for (int i = 0; i < 9; i++) { float t = i * 2.4f, r = .2f + .28f * ((i * 5) % 9) / 9.f; cTronc(c, FO(r * sinf(t), .748f, r * cosf(t), 0, 0, 0, .035f + .02f * (i % 3), .006f, .035f + .02f * (i % 3)), 1, 1, b, 0, 12); } for (int i = 0; i < 3; i++) { float t = i * 2.1f + v; cSphere(c, FO(.3f * sinf(t), .07f, .3f * cosf(t), 0, 0, 0, .07f, .05f, .07f), a, 0, 10, 6); cTronc(c, FO(.3f * sinf(t), .03f, .3f * cosf(t), 0, 0, 0, .025f, .07f, .025f), 1, .9f, p, 0, 8); }
    } else {      /* un guéridon de marbre au pied doré */
        TX(TX_METAL, 1.8f); TOUR(M, p, 18, {0, .001f}, {0, .3f}, {.03f, .31f}, {.06f, .22f}, {.1f, .08f}, {.2f, .055f}, {.34f, .1f}, {.42f, .06f}, {.6f, .06f}, {.665f, .22f}, {.67f, 0}); for (int i = 0; i < 3; i++) { float t = i * 2.094f; cSphere(c, FO(.28f * sinf(t), .03f, .28f * cosf(t), 0, 0, 0, .055f, .035f, .055f), p, 0, 10, 6); } TX(decorTexture(d, TX_GLACE), 1); TOUR(M, a, 30, {.67f, 0}, {.67f, .53f}, {.69f, .56f}, {.72f, .56f}, {.744f, .535f}, {.748f, 0}); TX(TX_METAL, 2); TOUR(M, p, 30, {.695f, .555f}, {.695f, .57f}, {.715f, .57f}, {.715f, .555f});
    }
    mBougie(c, m4mul(M, m4trans(v3(.2f, .748f, -.24f)))); if (d->forme == TF_MARBRE || d->forme == TF_NAPPE) { TX(TX_CARRELAGE, .5f); UNI; M4 q = m4mul(M, m4trans(v3(-.02f, .748f, -.34f))); TOUR(q, HX("#fff8ea"), 12, {0, 0}, {0, .04f}, {.06f, .05f}, {.12f, .025f}, {.14f, .035f}); cTronc(c, m4mul(q, transfo(v3(.01f, .18f, 0), v3(0, 0, -8), v3(.006f, .12f, .006f))), 1, 1, HX("#5a9a48"), 0, 5); cSphere(c, m4mul(q, transfo(v3(.02f, .26f, 0), v3(0, 0, 0), v3(.045f, .04f, .045f))), b, 0, 10, 7); } UNI;
}
static V3 coussinDecor(int i) { const Decor *d = decorDe(DE_TABLE); return !d || d->forme == TF_RONDE ? i & 1 ? HX("#d8a83a") : HX("#c8283c") : d->c[i & 1]; }
static void tapisDecor(Constr *c) {
    const Decor *d = decorDe(DE_TAPIS); if (!d) { mTapis(c, poser3(0, 0, -2.55f, 0, 1), 1.5f, .42f, HX("#c8485a"), HX("#e8c078")); return; } mTapis(c, poser3(0, 0, -2.55f, 0, 1), 1.5f, .42f, d->c[0], d->c[1]);
    if (d->forme == AF_ALLEE) { mTapis(c, poser3(0, 0, .55f, PI / 2, 1), 2.35f, .46f, d->c[0], d->c[1]); M4 M = poser3(0, .023f, .55f, 0, 1); UNI; for (int i = 0; i < 6; i++) { float z = -1.95f + i * .78f; cBoite(c, FO(0, 0, z, 0, 45, 0, .16f, .002f, .16f), d->c[2], 0); cBoite(c, FO(0, .002f, z, 0, 45, 0, .09f, .002f, .09f), d->c[1], 0); } }
    if (d->forme == AF_ROND) { M4 M = poser3(0, 0, 1.35f, 0, 1); TX(TX_LAINE, 1.2f); TOUR(M, d->c[1], 34, {.001f, .84f}, {.014f, .84f}, {.016f, .8f}, {.016f, 0}); TX(TX_TAPIS, .9f); TOUR(M, d->c[0], 34, {.017f, .74f}, {.02f, .73f}, {.02f, 0}); UNI; for (int i = 0; i < 10; i++) { float t = i * PI / 5; cTronc(c, FO(.55f * sinf(t), .021f, .55f * cosf(t), 0, 0, 0, .06f, .004f, .06f), 1, 1, d->c[2], 0, 10); } cTronc(c, FO(0, .021f, 0, 0, 0, 0, .24f, .004f, .24f), 1, 1, d->c[2], 0, 18); cTronc(c, FO(0, .024f, 0, 0, 0, 0, .14f, .004f, .14f), 1, 1, d->c[1], 0, 16); }
}
/* le mur d'origine est crépi au-dessus d'un soubassement de pierre ; les autres ont un papier peint et un lambris */
static void murDecor(Constr *c, M4 M, float l, float h, int n) {
    const Decor *d = decorDe(DE_MUR); if (!d || d->forme == MF_CREPI) { mColombage(c, M, l, h, d ? d->c[0] : HX("#f2e2c0"), n); return; }
    TX(decorTexture(d, TX_FLEURS), .75f); MB(0, h / 2, -.1f, l, h / 2, .1f, d->c[0]); TX(TX_PLANCHES, 1.1f); MD(0, .4f, .02f, l, .4f, .035f, .012f, d->c[1]); TX(TX_BOIS, 1.1f); MD(0, .84f, .05f, l, .045f, .06f, .018f, assombrir(d->c[1], .72f)); MD(0, .06f, .05f, l, .06f, .05f, .015f, assombrir(d->c[1], .72f)); MD(0, h - .1f, .04f, l, .11f, .08f, .02f, assombrir(d->c[1], .72f)); for (int i = 0; i <= n; i++) MD(-l + 2 * l * i / n, h / 2 + .3f, .02f, .06f, h / 2 - .28f, .04f, .015f, assombrir(d->c[1], .8f)); UNI; for (int i = 0; i < n; i++) cBoite(c, FO(-l + 2 * l * (i + .5f) / n, h - .28f, .012f, 0, 0, 0, l / n - .1f, .02f, .006f), d->c[2], 0);
}
