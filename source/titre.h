/* titre.h — la page de titre : l'auberge au crépuscule et, dans la terre coupée dessous, le donjon ; le logo ; l'image de l'icône (AUBERGE_TEST=icone).
   La coupe est dans le plan z = TI_Z ; la surface est à y = 0. Trois passes, une par lumière : la surface et ses ombres, puis chaque salle. */
#pragma once
#define TI_Z 1.5f
#define TI_AUB poser3(3.95f, 0, -2, -.2f, .88f)
#define TI_FOND -.6f       /* le mur du fond des salles */
static const struct { float x0, x1, y0, y1; const char *mur, *ciel, *lampe; float lx, ly; } TIS[2] = {
    {-1.5f, 2.5f, -2.75f, -.75f, "#6f8a72", "#8fd8b0", "#7af0b8", 1.2f, -1.72f}, {3, 10, -3.25f, -1, "#8a5a4a", "#e0a080", "#ff9a3c", 4.55f, -2.05f}};
static Bloc BLT[16]; static int NBLT; static Mesh M_TSALLE[2]; static int TI_NEIGE;
static int titreCreux(float x, float y) { for (int i = 0; i < 2; i++) if (x > TIS[i].x0 && x < TIS[i].x1 && y > TIS[i].y0 && y < TIS[i].y1) return 1; return 0; }
/* une fenêtre vue du dehors, allumée */
static void tiFenetre(Constr *c, M4 M, float l, float h, int volets) {
    UNI; cBoite(c, FO(0, 0, .02f, 0, 0, 0, l, h, .02f), HX("#ffc867"), .95f); cBoite(c, FO(0, -h * .45f, .03f, 0, 0, 0, l, h * .5f, .02f), HX("#ffdf94"), 1);
    TX(TX_BOIS, 1.5f); for (int s = -1; s <= 1; s += 2) { MD(l * s, 0, .05f, .05f, h + .05f, .06f, .015f, BOIS_F); MD(0, h * s, .05f, l + .05f, .05f, .06f, .015f, BOIS_F); } MD(0, 0, .05f, .022f, h, .03f, .008f, BOIS_F); MD(0, h * .1f, .05f, l, .022f, .03f, .008f, BOIS_F);
    if (volets) { TX(TX_PLANCHES, 1.6f); for (int s = -1; s <= 1; s += 2) MDR((l * 1.5f + .07f) * s, 0, .07f, 0, -14 * s, 0, l * .5f, h + .02f, .03f, .012f, HX("#b8323f")); TX(TX_BOIS, 1.4f); MD(0, -h - .17f, .15f, l + .06f, .09f, .11f, .02f, BOIS_C); UNI; for (int i = 0; i < 7; i++) { float x = -l + i * l / 3; MS(x, -h - .05f, .16f, .075f, .06f, .075f, TI_NEIGE ? HX("#f4f8ff") : HX("#5f9a4c")); if (i & 1 || !TI_NEIGE) MS(x, -h + .01f, .2f, .042f, .042f, .042f, HX(TI_NEIGE ? "#d8303f" : i & 1 ? "#ff9ecb" : "#ffd447")); } }
    UNI;
}
/* un pan de toit : des rangs de tuiles du bas (0, y0, z0) au faîte (0, y1, z1) */
static void tiPan(Constr *c, M4 M, float l, float y0, float z0, float y1, float z1, int rangs) {
    float a = atan2f(y1 - y0, fabsf(z1 - z0)) * 180 / PI * (z1 < z0 ? 1 : -1), L = hypotf(y1 - y0, z1 - z0) / rangs; V3 t = HX("#b04a3a");
    for (int r = 0; r < rangs; r++) { float u = (r + .5f) / rangs, y = lerpf(y0, y1, u), z = lerpf(z0, z1, u); int n = (int)(l / .18f); for (int i = 0; i < n; i++) { float p = 2 * l / n, x = -l + p * (i + .5f) + (r & 1 ? p * .25f : -p * .25f); unsigned h = djHacher((unsigned)(r * 131 + i)); TX(TX_TERRE, 1.5f); MDR(x, y, z, a - 5 * (a > 0 ? 1 : -1), 0, 0, p * .48f, .035f, L * .62f, .02f, assombrir(t, .84f + (h % 7) * .05f)); } }
    if (TI_NEIGE) { TX(TX_GRAIN, .8f); for (int i = 0; i < 21; i++) { float x = -l + 2 * l * (i + .5f) / 21, u = .57f + .05f * sinf(i * 1.1f) + .035f * sinf(i * 2.3f + 1), sg = z1 < z0 ? .04f : -.04f, v = 2 * u - 1; if (z0 > 0 && x > -1.6f && x < -.3f) { u = .81f; v = .62f; }
            MDR(x, lerpf(y0, y1, u) + .05f, lerpf(z0, z1, u) + sg, a, 0, 0, l / 19, .05f, L * rangs * (1 - u + .01f), .045f, HX("#f4f8ff")); cSphere(c, FO(x, lerpf(y0, y1, v) + .05f, lerpf(z0, z1, v) + sg, a, 0, 0, l / 18, .075f, .12f), HX("#f4f8ff"), 0, 10, 7); } } UNI;
}
static void tiAuberge(Constr *c, M4 M) {
    float L = 2.5f, D = 1.35f; V3 enduit = HX("#f2e2c0"), p = HX("#a89c94");
    /* le rez-de-chaussée en pierre, l'étage en colombage qui dépasse */
    TX(TX_PIERRE, .75f); MD(0, .95f, 0, L, .95f, D, .05f, p); MD(0, .09f, 0, L + .08f, .09f, D + .08f, .03f, assombrir(p, .8f)); for (int s = -1; s <= 1; s += 2) for (int i = 0; i < 5; i++) MD(L * s, .22f + i * .38f, D, i & 1 ? .16f : .22f, .17f, .1f, .03f, assombrir(p, i & 1 ? 1.12f : 1.02f));
    TX(TX_CREPI, .6f); MB(0, 2.55f, .06f, L + .1f, .68f, D + .1f, enduit); TX(TX_BOIS, 1.1f); for (int i = 0; i < 9; i++) MD(-L + i * L / 4, 1.86f, D + .1f, .07f, .06f, .2f, .015f, BOIS_F);
    MD(0, 1.95f, .06f, L + .16f, .08f, D + .17f, .02f, BOIS_F); MD(0, 3.18f, .06f, L + .16f, .08f, D + .16f, .02f, BOIS_F); for (int i = 0; i < 6; i++) MD(-L - .04f + i * (2 * L + .08f) / 5, 2.55f, D + .17f, .07f, .62f, .04f, .015f, BOIS_F); for (int s = -1; s <= 1; s += 2) MDR(2.03f * s, 2.55f, D + .165f, 0, 0, 32 * s, .055f, .66f, .03f, .012f, BOIS_F);
    for (int i = 0; i < 3; i++) MD(-L - .1f, 2.55f, -D + .1f + i * 1.3f, .05f, .62f, .07f, .015f, BOIS_F);
    /* le toit, sa lucarne, la cheminée */
    TX(TX_CREPI, .6f); for (int s = -1; s <= 1; s += 2) { float x = (L + .1f) * s; V3 a = m4point(M, v3(x, 3.2f, D + .1f)), b = m4point(M, v3(x, 3.2f, -D)), d = m4point(M, v3(x, 4.75f, .05f)); float uv[6] = {0, 0, 1.6f, 0, .8f, -1}; if (s > 0) cTriUV(c, a, b, d, enduit, 0, uv); else cTriUV(c, b, a, d, enduit, 0, uv); TX(TX_BOIS, 1.1f); for (int k = -1; k <= 1; k += 2) MDR(x + .22f * s, 3.93f, .05f + .84f * k, -43 * -k, 0, 0, .05f, .09f, 1.16f, .015f, BOIS_F); TX(TX_CREPI, .6f); }
    tiPan(c, M, L + .35f, 3.05f, D + .42f, 4.85f, .05f, 7); tiPan(c, M, L + .35f, 3.05f, -D - .32f, 4.85f, .05f, 5); TX(TX_TERRE, 1.4f); cTronc(c, FO(0, 4.87f, .05f, 0, 0, 90, .11f, 2 * L + .75f, .11f), 1, 1, TI_NEIGE ? HX("#f4f8ff") : HX("#8a3a30"), 0, 10);
    { M4 G = M; M4 M = m4mul(G, m4trans(v3(-.95f, 3.5f, 1.0f))); TX(TX_CREPI, .8f); MB(0, .15f, -.3f, .42f, .4f, .45f, enduit); { V3 a = m4point(M, v3(-.42f, .55f, .15f)), b = m4point(M, v3(.42f, .55f, .15f)), d = m4point(M, v3(0, .95f, .15f)); float uv[6] = {0, 0, .8f, 0, .4f, -.4f}; cTriUV(c, a, b, d, enduit, 0, uv); }
      TX(TX_TERRE, 1.5f); for (int s = -1; s <= 1; s += 2) MDR(.29f * s, .8f, -.22f, 0, 0, -43 * s, .44f, .05f, .52f, .02f, TI_NEIGE ? HX("#f4f8ff") : HX("#a04436")); tiFenetre(c, m4mul(M, m4trans(v3(0, .2f, .15f))), .22f, .24f, 0); }
    TX(TX_BRIQUE, 1.1f); MD(1.5f, 4.45f, -.35f, .3f, .7f, .3f, .03f, HX("#a8604a")); MD(1.5f, 5.12f, -.35f, .38f, .08f, .38f, .025f, TI_NEIGE ? HX("#f4f8ff") : HX("#8a4a3a")); TX(TX_TERRE, 1.5f); cTronc(c, FO(1.5f, 5.3f, -.35f, 0, 0, 0, .15f, .24f, .15f), 1, .85f, HX("#c8744a"), 0, 12);
    /* la porte ronde, entrouverte sur la lumière, son perron et ses lanternes */
    { M4 G = M; M4 M = m4mul(G, m4trans(v3(-.2f, 0, D))); TX(TX_PIERRE, 1); MD(0, .06f, .35f, .85f, .07f, .4f, .025f, assombrir(p, 1.05f)); UNI; cBoite(c, FO(0, .8f, .01f, 0, 0, 0, .5f, .7f, .02f), HX("#ffc25a"), .95f); cTronc(c, FO(0, 1.3f, .01f, 90, 0, 0, .5f, .04f, .5f), 1, 1, HX("#ffc25a"), .95f, 24);
      TX(TX_PLANCHES, 1.4f); { M4 P = m4mul(M, m4mul(m4trans(v3(-.5f, 0, .04f)), m4rotY(-.95f))); M4 M = P; MD(.48f, .8f, .02f, .48f, .72f, .045f, .015f, HX("#8a4a2c")); cTronc(c, FO(.48f, 1.4f, .02f, 90, 0, 0, .48f, .09f, .36f), 1, 1, HX("#8a4a2c"), 0, 20); TX(TX_METAL, 2); for (int i = 0; i < 2; i++) MD(.42f, .42f + i * .8f, .07f, .4f, .04f, .02f, .008f, FER_C); MS(.86f, .85f, .1f, .055f, .055f, .055f, OR_C); }
      TX(TX_PIERRE, 1.2f); for (int s = -1; s <= 1; s += 2) for (int i = 0; i < 4; i++) MD(.6f * s, .28f + i * .32f, .05f, i & 1 ? .11f : .14f, .15f, .1f, .03f, assombrir(p, 1.2f)); for (int i = 0; i < 7; i++) { float a = (i - 3) * 26.f; MDR(.6f * sinf(a * PI / 180), 1.33f + .6f * cosf(a * PI / 180), .06f, 0, 0, -a, .125f, .13f, .11f, .03f, assombrir(p, i == 3 ? 1.35f : 1.2f)); }
      for (int s = -1; s <= 1; s += 2) mLanterne(c, m4mul(M, poser3(.95f * s, 1.35f, .02f, 0, 1.15f))); }
    tiFenetre(c, m4mul(M, m4trans(v3(1.6f, 1.05f, D))), .36f, .36f, 1); tiFenetre(c, m4mul(M, m4trans(v3(-1.78f, 1.05f, D))), .28f, .36f, 0); for (int i = 0; i < 3; i++) tiFenetre(c, m4mul(M, m4trans(v3(-1.05f + i * 1.05f, 2.58f, D + .16f))), .27f, .34f, 0);
    tiFenetre(c, m4mul(M, m4mul(m4trans(v3(-L - .1f, 2.58f, .4f)), m4rotY(-PI / 2))), .28f, .32f, 0); tiFenetre(c, m4mul(M, m4mul(m4trans(v3(-L, 1.05f, .2f)), m4rotY(-PI / 2))), .34f, .36f, 0);
    /* l'enseigne : une marmite d'or sur deux lames */
    { M4 G = M; M4 M = m4mul(G, m4trans(v3(-L - .02f, 2.1f, D + .35f))); TX(TX_METAL, 1.6f); cTronc(c, FO(-.42f, .32f, 0, 0, 0, 90, .028f, .95f, .028f), 1, 1, FER_C, 0, 8); for (int s = -1; s <= 1; s += 2) cTronc(c, FO(-.48f + .22f * s, .23f, 0, 0, 0, 0, .012f, .2f, .012f), 1, 1, FER_C, 0, 6); TX(TX_PLANCHES, 1.5f); cTronc(c, FO(-.48f, -.25f, 0, 90, 0, 0, .43f, .08f, .43f), 1, 1, HX("#7a3f28"), 0, 26); TX(TX_METAL, 2);
      for (int i = 0; i < 24; i++) { float a = i * PI / 12; MS(-.48f + .42f * sinf(a), -.25f + .42f * cosf(a), .03f, .045f, .045f, .045f, OR_C); } for (int s = -1; s <= 1; s += 2) MDR(-.48f, -.23f, .055f, 0, 0, 45 * s, .032f, .33f, .012f, .008f, HX("#cfd6de")); UNI; cSphere(c, FO(-.48f, -.29f, .06f, 0, 0, 0, .19f, .16f, .06f), HX("#ffcf52"), .35f, 14, 9); cBoite(c, FO(-.48f, -.17f, .07f, 0, 0, 0, .22f, .025f, .05f), HX("#ffe08a"), .35f); cSphere(c, FO(-.48f, -.11f, .06f, 0, 0, 0, .04f, .035f, .04f), HX("#ffe08a"), .35f, 8, 6); }
    UNI;
}
static void tiSapin(Constr *c, float x, float z, float e, unsigned g) { M4 M = poser3(x, 0, z, g, e); TX(TX_BOIS, 1.3f); cTronc(c, FO(0, .3f, 0, 0, 0, 0, .12f, .7f, .12f), 1, .8f, BOIS_F, 0, 9); TX(TX_MOUSSE, .9f); for (int i = 0; i < 4; i++) { V3 v = assombrir(HX("#3f7a5a"), .85f + i * .08f); cTronc(c, FO(0, .85f + i * .5f, 0, 0, i * 30, 0, .8f - i * .17f, .85f, .8f - i * .17f), 1, .12f, v, 0, 12); if (TI_NEIGE) { TX(TX_GRAIN, 1); cTronc(c, FO(0, 1.02f + i * .5f, 0, 0, i * 30, 0, .62f - i * .14f, .56f, .62f - i * .14f), 1, .1f, HX("#eef4ff"), 0, 12); TX(TX_MOUSSE, .9f); } } UNI; }
static void titreMaillage(void) {
    static int pret; int n = FETE >= 0 && FET[FETE].decor == FD_SAPIN; if (pret && n == TI_NEIGE) return; pret = 1; TI_NEIGE = n; for (int i = 0; i < NBLT; i++) liberer(&BLT[i].m); for (int i = 0; i < 2; i++) liberer(&M_TSALLE[i]);
    Constr k = {0}, *c = &k; M4 M = m4id(); V3 herbe = HX(n ? "#e6eefa" : "#6fae52"), terre = HX("#8a5a3c"), fond = HX("#4a3048"); FACETTES = .8f;
    /* le pré, son bord, un chemin de dalles */
    TX(n ? TX_GRAIN : TX_MOUSSE, .5f); for (int i = -8; i < 8; i++) for (int j = 0; j < 5; j++) cSolT(c, i * 2.f, TI_Z - 2 - j * 2.f, i * 2.f + 2, TI_Z - j * 2.f, 0, assombrir(herbe, .95f + .025f * ((i * 5 + j * 3 + 60) % 4)), 0);
    for (int i = 0; i < 90; i++) { unsigned h = djHacher((unsigned)i + 900); float x = -15.5f + i * .345f; MS(x, -.03f, TI_Z - .02f, .24f + (h % 5) * .02f, .09f + (h >> 4) % 4 * .025f, .12f, assombrir(herbe, .9f + (h >> 8) % 4 * .04f)); if (n && h % 3 == 0) MS(x, -.13f, TI_Z + .02f, .08f, .13f, .07f, herbe); }
    if (!n) for (int i = 0; i < 70; i++) { unsigned h = djHacher((unsigned)i + 300); float x = -9 + (h % 1000) * .018f, z = 1.35f - (h >> 10) % 100 * .028f; if (x > .5f && z < .6f) continue; if (h >> 20 & 1) { MS(x, .1f, z, .055f, .055f, .055f, HX(h >> 21 & 1 ? "#ffe07a" : "#ff9ecb")); cTronc(c, FO(x, .05f, z, 0, 0, 0, .012f, .1f, .012f), 1, 1, HX("#5a9a42"), 0, 5); } else for (int q = -1; q <= 1; q++) cTronc(c, FO(x + q * .04f, .08f, z, 0, 0, -q * 16.f, .02f, .18f, .02f), 1, 0, assombrir(herbe, 1.1f), 0, 4); }
    TX(TX_PIERRE, 1); for (int i = 0; i < 6; i++) MD(3.3f - i * .43f, .02f, -.1f + (i % 2) * .2f + i * .12f, .19f, .03f, .15f, .02f, HX("#a89c94"));
    tiAuberge(c, TI_AUB); mTonneau(c, poser3(5.35f, 0, .1f, 0, 1), .33f, .85f, BOIS_C); mTonneau(c, poser3(6.0f, 0, .3f, 1, 1), .27f, .65f, assombrir(BOIS_C, .9f)); mCaisse(c, poser3(6.6f, 0, -.1f, .3f, 1), .26f, HX("#c89a5e")); mSac(c, poser3(4.85f, 0, .55f, 0, 1), .8f, HX("#e0c89a")); tiSapin(c, 7.6f, -2.2f, 1.35f, 1); tiSapin(c, 8.8f, -.9f, 1.1f, 2); tiSapin(c, -.4f, -4.6f, 1.05f, 3); tiSapin(c, -6.9f, -2.6f, 1.2f, 4); tiSapin(c, -8.3f, -1.4f, 1.4f, 5); tiSapin(c, -5.4f, -4.4f, .9f, 6);
    /* la terre coupée : plus sombre en descendant, avec ses pierres, ses racines, ses os et ses carottes */
    TX(TX_TERRE, .55f); for (int i = -32; i < 32; i++) for (int j = 0; j < 20; j++) { float x = i * .5f, y = -j * .25f; if (titreCreux(x + .25f, y - .125f)) continue; float uv[8] = {x * .55f, -(y - .25f) * .55f, (x + .5f) * .55f, -(y - .25f) * .55f, (x + .5f) * .55f, -y * .55f, x * .55f, -y * .55f}; V3 a = assombrir(vlerp(terre, fond, clampf(j / 13.f, 0, 1)), .97f + (djHacher((unsigned)(i * 41 + j * 7 + 9000)) % 4) * .02f); cQuadUV(c, v3(x, y - .25f, TI_Z), v3(x + .5f, y - .25f, TI_Z), v3(x + .5f, y, TI_Z), v3(x, y, TI_Z), a, 0, uv); }
    TX(TX_ROCHE, 1); for (int i = 0; i < 120; i++) { unsigned h = djHacher((unsigned)i + 5000); float x = -11 + (h % 1000) * .021f, y = -.45f - (h >> 10) % 100 * .037f; if (titreCreux(x, y) || titreCreux(x - .2f, y - .2f) || titreCreux(x + .2f, y + .2f)) continue; float r = .06f + (h >> 18) % 5 * .025f; MS(x, y, TI_Z, r * 1.4f, r, .05f, assombrir(vlerp(HX("#9a8478"), HX("#5a4a68"), clampf(-y / 3.4f, 0, 1)), .95f)); }
    UNI; { static const float OS_[5][3] = {{-6.1f, -1.1f, 20}, {-2.05f, -2.95f, -25}, {-7.6f, -2.5f, -40}, {2.75f, -3.15f, 60}, {6.4f, -.55f, 12}}, CA[5] = {-7.1f, -6.3f, -.85f, 2.9f, 7.9f}, RA[5] = {-8, -5.6f, 1.2f, 4.7f, 7.2f};
      for (int i = 0; i < 5; i++) { M4 T = m4mul(m4trans(v3(OS_[i][0], OS_[i][1], TI_Z + .03f)), m4rotZ(OS_[i][2] * PI / 180)); { M4 M = T; MD(0, 0, 0, .17f, .03f, .025f, .012f, HX("#efe4cc")); for (int s = -1; s <= 1; s += 2) for (int q = -1; q <= 1; q += 2) MS(.18f * s, .035f * q, 0, .045f, .045f, .035f, HX("#efe4cc")); }
        cTronc(c, FO(CA[i], -.32f, TI_Z + .05f, 180, 0, 0, .1f, .42f, .07f), 1, .1f, HX("#f08a3a"), 0, 10); for (int q = -1; q <= 1; q++) cTronc(c, FO(CA[i] + q * .07f, .16f, TI_Z, 0, 0, -q * 22.f, .035f, .3f, .03f), 1, .2f, HX("#5fa04c"), 0, 6); for (int q = 0; q < 3; q++) cTronc(c, FO(RA[i] + (q - 1) * .13f, -.3f - (q == 1) * .1f, TI_Z + .01f, 0, 0, (q - 1) * 24.f, .03f, .5f, .02f), .15f, 1, HX("#c89a6a"), 0, 6); } }
    /* le tour des salles : de grosses pierres */
    TX(TX_PIERRE, 1); for (int s = 0; s < 2; s++) { float x0 = TIS[s].x0, x1 = TIS[s].x1, y0 = TIS[s].y0, y1 = TIS[s].y1; V3 p = HX(s ? "#8a7078" : "#7f8a88"); for (int e = -1; e <= 1; e += 2) { int nb = (int)((x1 - x0) / .42f); for (int i = 0; i < nb; i++) { float x = x0 + (i + .5f) * (x1 - x0) / nb; unsigned h = djHacher((unsigned)(i + s * 50 + e * 200 + 700)); MD(x, e > 0 ? y1 + .05f : y0 - .05f, TI_Z, (x1 - x0) / nb * .47f, .11f + (h % 3) * .015f, .1f + (h >> 3) % 3 * .02f, .03f, assombrir(p, .9f + (h >> 6) % 5 * .05f)); } nb = (int)((y1 - y0) / .36f); for (int i = 0; i < nb; i++) { unsigned h = djHacher((unsigned)(i + s * 50 + e * 100 + 1700)); MD(e > 0 ? x1 + .05f : x0 - .05f, y0 + (i + .5f) * (y1 - y0) / nb, TI_Z, .12f + (h % 3) * .02f, (y1 - y0) / nb * .47f, .1f + (h >> 3) % 3 * .02f, .03f, assombrir(p, .9f + (h >> 6) % 5 * .05f)); } } }
    UNI; lisser(c); NBLT = decouperEnBlocs(c, 40, BLT, 16, 1, 1); OM.refaire = 1;
    /* les deux salles : la champignonnière, l'antre du dragon et son or */
    for (int s = 0; s < 2; s++) { float x0 = TIS[s].x0, x1 = TIS[s].x1, y0 = TIS[s].y0, y1 = TIS[s].y1, xm = (x0 + x1) / 2, ym = (y0 + y1) / 2, zm = (TI_Z + TI_FOND) / 2, p = (TI_Z - TI_FOND) / 2 - .02f; V3 m = HX(TIS[s].mur);
        TX(s ? TX_BRIQUE : TX_PIERRE, .7f); MB(xm, ym, TI_FOND - .1f, (x1 - x0) / 2, (y1 - y0) / 2, .1f, m); for (int e = -1; e <= 1; e += 2) MB(e > 0 ? x1 + .1f : x0 - .1f, ym, zm, .1f, (y1 - y0) / 2, p, assombrir(m, .85f)); MB(xm, y1 + .1f, zm, (x1 - x0) / 2, .1f, p, assombrir(m, .6f)); TX(s ? TX_PAVE : TX_TERRE, .6f); MB(xm, y0 - .1f, zm, (x1 - x0) / 2, .1f, p, assombrir(m, 1.15f));
        TX(TX_PIERRE, 1); for (int i = 0; i < 3; i++) { float x = s ? 3.3f + i * 2.1f : x0 + .2f + i * 1.8f; MD(x, ym, TI_FOND + .08f, .14f, (y1 - y0) / 2, .1f, .03f, assombrir(m, 1.2f)); }
        if (!s) { champignon(c, poser3(-.95f, y0, .1f, 0, 1), .5f, .95f, HX("#9a5fc8")); champignon(c, poser3(-.5f, y0, .75f, 0, 1), .24f, .42f, HX("#e0604a")); champignon(c, poser3(2.05f, y0, .2f, 0, 1), .4f, .72f, HX("#4fc09a")); champignon(c, poser3(1.72f, y0, .8f, 0, 1), .2f, .34f, HX("#9a5fc8")); cristal(c, poser3(.55f, y0, -.35f, 0, 1), .5f, HX("#7ae8c0"), HX("#c8fff0"), 5); }
        else { TX(TX_METAL, 1.5f); V3 o = HX("#ffc83c"); for (int i = 0; i < 3; i++) cSphere(c, FO(7.1f + i * .75f, y0, .1f + (i & 1) * .3f, 0, 0, 0, .75f, .42f - i * .05f, .55f), o, .12f, 18, 9); UNI; for (int i = 0; i < 90; i++) { unsigned h = djHacher((unsigned)i + 40); float x = 6.3f + (h % 100) * .026f, z = -.2f + (h >> 7) % 100 * .012f, e = 0; for (int q = 0; q < 3; q++) { float dx = (x - 7.1f - q * .75f) / .75f, dz = (z - .1f - (q & 1) * .3f) / .55f, d = 1 - dx * dx - dz * dz; if (d > 0) e = fmaxf(e, (.42f - q * .05f) * sqrtf(d)); } cTronc(c, FO(x, y0 + e + .015f, z, (h >> 15) % 50 - 25.f, 0, (h >> 21) % 50 - 25.f, .065f, .018f, .065f), 1, 1, HX(h & 64 ? "#ffe07a" : "#ffb82e"), .3f, 9); } for (int i = 0; i < 4; i++) cSphere(c, FO(6.75f + i * .3f, y0 + .42f, .45f, 0, 0, 0, .06f, .07f, .06f), HX(i & 1 ? "#ff5a7a" : "#5ad8ff"), .6f, 6, 4);
          mCaisse(c, poser3(3.45f, y0, .1f, .2f, 1), .24f, HX("#a87a4a")); mTonneau(c, poser3(3.95f, y0, -.2f, 0, 1), .27f, .65f, BOIS_C); }
        { M4 T = m4trans(v3(TIS[s].lx, TIS[s].ly, TI_FOND + .22f)); TX(TX_METAL, 1.6f); cTronc(c, m4mul(T, transfo(v3(0, .02f, -.02f), v3(18, 0, 0), v3(.045f, .4f, .045f))), .6f, 1, BOIS_F, 0, 10); TOUR(T, FER_C, 12, {.16f, .05f}, {.2f, .1f}, {.27f, .11f}, {.26f, .07f}); }
        M_TSALLE[s] = envoyerVide(c); }
    FACETTES = 1;
}
/* le ciel : un dégradé, les étoiles, la lune et les collines, avant la 3D */
static void tiBande(float y0, float y1, Coul a, Coul b) { float u = (ATLAS - 2) / (float)ATLAS; lotPoint(0, y0, u, u, a); lotPoint(ECR_L, y0, u, u, a); lotPoint(ECR_L, y1, u, u, b); lotPoint(0, y0, u, u, a); lotPoint(ECR_L, y1, u, u, b); lotPoint(0, y1, u, u, b); }
static void tiHalo(float x, float y, float r, Coul c) { Coul z = c; z.a = 0; float u = (ATLAS - 2) / (float)ATLAS; for (int i = 0; i < 40; i++) { float a = i * PI / 20, b = (i + 1) * PI / 20; lotPoint(x, y, u, u, c); lotPoint(x + r * cosf(a), y + r * sinf(a), u, u, z); lotPoint(x + r * cosf(b), y + r * sinf(b), u, u, z); } }
static void tiRond(float x, float y, float r, Coul c) { for (int i = 0; i < 56; i++) { float a = i * PI / 28, b = (i + 1) * PI / 28; lotTri(x, y, x + r * cosf(a), y + r * sinf(a), x + r * cosf(b), y + r * sinf(b), c); } }
static void tiLune(float x, float y, float r, unsigned c, unsigned tache) { tiHalo(x, y, r * 3.2f, C4(0xffe2b0, .34f)); tiRond(x, y, r * 1.03f, C4(c, .5f)); tiRond(x, y, r, C4(c, 1)); static const float K[5][3] = {{-.35f, -.3f, .2f}, {.3f, .1f, .26f}, {-.2f, .42f, .15f}, {.42f, -.45f, .1f}, {-.62f, .12f, .1f}}; for (int i = 0; i < 5; i++) tiRond(x + K[i][0] * r, y + K[i][1] * r, K[i][2] * r, C4(tache, .75f)); }
static void titreCiel(float sol) {
    debut2D(); static const unsigned CI[5] = {0x1d1a45, 0x3b2a6b, 0x8a4a86, 0xe8806e, 0xffc27a}; static const float CY_[5] = {0, .34f, .64f, .88f, 1}; for (int i = 0; i < 4; i++) tiBande(sol * CY_[i], sol * CY_[i + 1] + 1, C4(CI[i], 1), C4(CI[i + 1], 1));
    for (int i = 0; i < 70; i++) { unsigned h = djHacher((unsigned)i + 11); float y = (h >> 10) % 1000 * .00062f; float s = (.8f + (h >> 20) % 4 * .35f) * ECH, a = (.95f - y * 1.4f) * (.7f + .3f * sinf(TEMPS * (1 + (h & 3) * .5f) + i)); if (a > 0) disque((h % 1000) * .001f * ECR_L, y * sol, s, C4(0xfff4dc, a)); }
    tiLune(ECR_L * .535f, ECR_H * .19f, X_(60), 0xfff0cc, 0xf2d9a6);
    for (int k = 0; k < 2; k++) for (int i = 0; i < 64; i++) { float x0 = ECR_L * i / 64.f, x1 = ECR_L * (i + 1) / 64.f; 
#define COLL(q) (sol - X_(k ? 34 : 74) - X_(k ? 20 : 30) * sinf((q) * (k ? 7.3f : 4.4f) + k * 2.1f) - X_(9) * sinf((q) * 17 + k))
        float a = COLL(i / 64.f), b = COLL((i + 1) / 64.f); Coul c = C4(k ? 0x4a3468 : 0x8a527e, 1);
#undef COLL
        lotTri(x0, a, x1, b, x1, sol + 4, c); lotTri(x0, a, x1, sol + 4, x0, sol + 4, c); }
    fin2D();
}
static void tiLampe(float x, float y, float z, float r, V3 c) { LAMPE = v3(x, y, z); LAMPE_R = r; LAMPE_C = c; LAMPE_NOIR = 0; }
static void titreScene(void) {
    titreMaillage(); glClearColor(.1f, .08f, .16f, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    float asp = ECR_L / (float)ECR_H, cx = .25f * sinf(TEMPS * .13f), haut = asp < 1.7f ? 1.7f / asp : 1; V3 cam = v3(cx, 2.5f, 15.5f), o = v3(0, .62f, 0); PROJ = m4persp(.55f * haut, asp, 1, 60); VUE = m4regard(cam, o, v3(0, 1, 0)); PV_MEM = m4mul(PROJ, VUE);
    float sx, sol = ECR_H * .55f; VERS(0, 0, TI_Z - 10, &sx, &sol); titreCiel(sol + X_(3));
    Ambiance a; memset(&a, 0, sizeof a); a.brume = HX("#6a4478"); a.cielHaut = a.brume; a.brumeProche = 40; a.brumeLoin = 90; a.nuit = .15f; a.ciel = HX("#b4a0d8"); a.sol = HX("#9a6a70"); a.soleilC = HX("#ffc49a"); a.soleil = vnorm(v3(-.62f, .72f, .68f));
    float vac = 1 + .05f * sinf(TEMPS * 9) + .04f * sinf(TEMPS * 13.7f);
    OMB_R = 9; ombresPreparer(v3(2, 0, 0), a.soleil, .42f, BLT, NBLT); tiLampe(2.6f, 1.3f, .2f, 5.2f, vmul(HX("#ff9a3c"), .75f * vac)); scene3D(VUE, PROJ, cam, &a); for (int i = 0; i < NBLT; i++) dessinerM(&BLT[i].m, m4id());
    { float hx = -.3f + clampf(1.2f * (1.7f - asp), 0, .5f); Etat e = ETAT0; e.tient = 1; e.style = herosStyle(); e.geste = fmodf(TEMPS, 11) > 7.5f ? GS_SALUER : 0; dessinerOmbre(v3(hx, 0, .55f), .5f); herosDessiner(0, v3(hx, 0, .55f), -.12f + .12f * sinf(TEMPS * .5f), &e, 1.2f, 1, 1, 1, NULL); }
    { static SoupleA ac; dessinerOmbre(v3(.95f, 0, .8f), .25f); soupleDessiner(&SOU_CHAT, &ac, 0, 0, 0, 0, .95f, 0, .8f, -.35f + sinf(TEMPS * .4f) * .3f, 1.05f, 1, 1, 1); }
    for (int i = 0; i < 7; i++) { float t = fmodf(TEMPS * .16f + i / 7.f, 1), r = .1f + .26f * t, g = .82f - .25f * t; V3 p = m4point(TI_AUB, v3(1.5f + .5f * t * t + .08f * sinf(TEMPS + i * 2), 5.5f + 1.7f * t, -.35f)); if (t > .85f) r *= (1 - t) / .15f; dessiner(&M_BOULE, m4mul(m4trans(p), m4echelle(v3(r, r * .85f, r))), g, g * .92f, g * 1.02f, 1); }
    if (TI_NEIGE) for (int i = 0; i < 60; i++) { unsigned h = djHacher((unsigned)i + 60); float t = fmodf(TEMPS * (.09f + (h & 7) * .008f) + (h >> 3) % 100 * .01f, 1), r = .022f + (h >> 12) % 3 * .008f; dessiner(&M_BOULE, m4mul(m4trans(v3(-9 + (h >> 14) % 1000 * .018f + .3f * sinf(TEMPS * .7f + i), 6.4f * (1 - t), -2 + (h >> 24) % 10 * .33f)), m4echelle(v3(r, r, r))), 1, 1, 1, 1); }
    else for (int i = 0; i < 12; i++) { float t = TEMPS * .35f + i * 2.4f, r = .03f * fmaxf(0, sinf(t * 2.3f + i)); if (r > .004f) dessiner(&M_BOULE, m4mul(m4trans(v3(-6 + i * .75f + .5f * sinf(t), .55f + .35f * sinf(t * 1.7f) + (i % 3) * .3f, .6f + .5f * cosf(t))), m4echelle(v3(r, r, r))), 1.2f, 1.15f, .5f, 1); }
    /* les salles : leur couleur et leur torche */
    for (int s = 0; s < 2; s++) { Ambiance b = a; b.ciel = vmul(HX(TIS[s].ciel), .62f); b.sol = vmul(HX(TIS[s].mur), .6f); b.soleilC = vmul(HX(TIS[s].ciel), .55f); b.soleil = vnorm(v3(-.2f, .5f, 1)); tiLampe(TIS[s].lx, TIS[s].ly + .35f, .5f, s ? 4.2f : 3.2f, vmul(HX(TIS[s].lampe), (s ? .85f : .7f) * vac)); scene3D(VUE, PROJ, cam, &b); dessinerM(&M_TSALLE[s], m4id());
        V3 fl = HX(s ? "#ff9a3c" : "#8cf0b8"); for (int q = 0; q < 2; q++) { float r = (q ? .055f : .095f) * vac; V3 f = q ? vlerp(fl, v3(1, 1, 1), .7f) : fl; dessiner(&M_BOULE, m4mul(m4trans(v3(TIS[s].lx, TIS[s].ly + .36f - q * .04f, TI_FOND + .22f + q * .06f)), m4echelle(v3(r, r * 1.8f, r))), f.x, f.y, f.z, 1); } }
    { static SoupleA b[4]; float y0 = TIS[0].y0, y1 = TIS[1].y0, t = TEMPS; tiLampe(TIS[0].lx, TIS[0].ly + .35f, 1, 4, vmul(HX(TIS[0].lampe), .5f)); Ambiance l = a; l.ciel = HX("#b0d8c0"); l.sol = HX("#6a7a70"); l.soleil = vnorm(v3(-.2f, .6f, 1)); scene3D(VUE, PROJ, cam, &l);
      soupleDessiner(monstreSouple(6), &b[0], fmodf(t, 6) > 5 && fmodf(t, 6) < 5.6f, fmodf(t, 6) > 5.6f && fmodf(t, 6) < 5.8f, 0, 0, .1f, y0, .75f, .25f + .2f * sinf(t * .6f), .85f, 1, 1, 1); soupleDessiner(monstreSouple(0), &b[1], 0, 0, 0, 0, 1.15f, y0, .85f, -.3f + .3f * sinf(t * .7f + 1), .8f, 1, 1, 1);
      tiLampe(TIS[1].lx, TIS[1].ly + .35f, 1, 5, vmul(HX(TIS[1].lampe), .5f)); l.ciel = HX("#f0c8a8"); l.sol = HX("#8a5a4a"); scene3D(VUE, PROJ, cam, &l); soupleDessiner(monstreSouple(33), &b[2], 0, 0, 0, 0, 5.5f, y1, .2f, -.3f + .2f * sinf(t * .4f), .9f, 1, 1, 1); soupleDessiner(monstreSouple(18), &b[3], 0, 0, 0, 0, 3.75f + .2f * sinf(t * .5f), y1, .8f, .5f * cosf(t * .5f), .75f, 1, 1, 1); }
}

/* ---- le logo ---- dessiné une fois, à partir des contours de la police : un or dégradé, un filet clair, un bord brun et une ombre */
#define LO_L 1024
#define LO_H 512
static GLuint TEX_LOGO;
/* la distance (au carré) de chaque point au plus proche point à zéro, une ligne à la fois (Felzenszwalb) */
static void logoDist1(float *f, int n, int pas) {
    static float g[LO_L], z[LO_L + 1]; static int v[LO_L]; int k = 0; for (int i = 0; i < n; i++) g[i] = f[(size_t)i * pas]; v[0] = 0; z[0] = -1e12f; z[1] = 1e12f;
    for (int q = 1; q < n; q++) { float s; for (;;) { int r = v[k]; s = ((g[q] + (float)q * q) - (g[r] + (float)r * r)) / (2.f * (q - r)); if (s > z[k] || !k) break; k--; } if (s <= z[k]) { v[0] = q; k = 0; z[0] = -1e12f; } else { v[++k] = q; z[k] = s; } z[k + 1] = 1e12f; }
    k = 0; for (int q = 0; q < n; q++) { while (z[k + 1] < q) k++; float d = (float)(q - v[k]); f[(size_t)q * pas] = d * d + g[v[k]]; }
}
static void logoPoser(unsigned char *p, V3 c, float a) { if (a <= 0) return; float A = p[3] / 255.f, R = a + A * (1 - a), m[3] = {c.x, c.y, c.z}; for (int j = 0; j < 3; j++) p[j] = (unsigned char)(255 * clampf((m[j] * a + p[j] / 255.f * A * (1 - a)) / R, 0, 1) + .5f); p[3] = (unsigned char)(R * 255 + .5f); }
static void logoLigne(unsigned char *d, stbtt_fontinfo *f, const char *t, float taille, int y, V3 haut, V3 bas, int ondule) {
    size_t N = (size_t)LO_L * LO_H; unsigned char *m = calloc(N, 1); float *de = malloc(N * sizeof(float)), *di = malloc(N * sizeof(float)), k = stbtt_ScaleForPixelHeight(f, taille), w = 0; int i = 0;
    for (const char *s = t; *s; s++) { int av, lsb; stbtt_GetCodepointHMetrics(f, *s, &av, &lsb); w += (av + stbtt_GetCodepointKernAdvance(f, *s, s[1])) * k; }
    float x = (LO_L - w) / 2; for (const char *s = t; *s; s++, i++) { int av, lsb, l, h, ox, oy; stbtt_GetCodepointHMetrics(f, *s, &av, &lsb); unsigned char *g = stbtt_GetCodepointBitmap(f, k, k, *s, &l, &h, &ox, &oy);
        for (int v = 0; g && v < h; v++) for (int u = 0; u < l; u++) { int X = (int)x + ox + u, Y = y + (i & 1 ? ondule : -ondule) + oy + v; if (X >= 0 && Y >= 0 && X < LO_L && Y < LO_H && g[v * l + u] > m[(size_t)Y * LO_L + X]) m[(size_t)Y * LO_L + X] = g[v * l + u]; }
        if (g) stbtt_FreeBitmap(g, NULL); x += (av + stbtt_GetCodepointKernAdvance(f, *s, s[1])) * k; }
    for (size_t q = 0; q < N; q++) { de[q] = m[q] > 127 ? 0 : 1e9f; di[q] = m[q] > 127 ? 1e9f : 0; } for (int q = 0; q < LO_H; q++) { logoDist1(de + (size_t)q * LO_L, LO_L, 1); logoDist1(di + (size_t)q * LO_L, LO_L, 1); } for (int q = 0; q < LO_L; q++) { logoDist1(de + q, LO_H, LO_L); logoDist1(di + q, LO_H, LO_L); }
#define BORD(X, Y, e) clampf((e) + 1 - sqrtf(de[(size_t)(Y) * LO_L + (X)]), 0, 1)
    for (int passe = 0; passe < 3; passe++) for (int Y = 0; Y < LO_H; Y++) for (int X = 0; X < LO_L; X++) { size_t q = (size_t)Y * LO_L + X; unsigned char *p = d + q * 4; float u = clampf((Y - (y - taille * .62f)) / (taille * .66f), 0, 1);
        if (passe == 0) { if (Y >= 10) logoPoser(p, HX("#1c0f1e"), BORD(X, Y - 10, 14)); } else if (passe == 1) logoPoser(p, vlerp(HX("#8a3a22"), HX("#4e1c18"), u), BORD(X, Y, 14));
        else if (m[q]) { float e = sqrtf(di[q]), b = 1 - doux(1.5f, 6.5f, e); V3 c = vlerp(haut, bas, doux(.1f, 1, u)), n = v3(0, 0, 0); if (Y > 1 && Y < LO_H - 2) n.y = sqrtf(di[q + LO_L]) - sqrtf(di[q - LO_L]); c = vlerp(c, n.y > 0 ? HX("#fffdf0") : HX("#b05a1c"), b * clampf(fabsf(n.y) * .55f, 0, 1) * (n.y > 0 ? .85f : .6f)); logoPoser(p, c, m[q] / 255.f); } }
#undef BORD
    free(m); free(de); free(di);
}
static void logoInit(void) {
    size_t n; unsigned char *ttf = (unsigned char *)lireContenu("police/Fredoka-Medium.ttf", &n); stbtt_fontinfo f; if (!ttf || !stbtt_InitFont(&f, ttf, stbtt_GetFontOffsetForIndex(ttf, 0))) { free(ttf); return; }
    unsigned char *d = (unsigned char *)calloc(LO_L * LO_H, 4); for (int i = 0; i < LO_L * LO_H; i++) { d[i * 4] = 0x5a; d[i * 4 + 1] = 0x24; d[i * 4 + 2] = 0x18; }
    logoLigne(d, &f, "L'Auberge", 262, 214, HX("#fff0a8"), HX("#f59a1c"), 5); logoLigne(d, &f, "du Donjon", 190, 404, HX("#ffffff"), HX("#f2c9a0"), 4); free(ttf);
    glGenTextures(1, &TEX_LOGO); glBindTexture(GL_TEXTURE_2D, TEX_LOGO); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, LO_L, LO_H, 0, GL_RGBA, GL_UNSIGNED_BYTE, d); glGenerateMipmap(GL_TEXTURE_2D); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); free(d);
}
/* le logo dans l'interface, haut de h (en unités de 720), centré sur cx */
static void logoDessiner(float cx, float y, float h) { if (!TEX_LOGO) logoInit(); if (TEX_LOGO) image2D(TEX_LOGO, cx - X_(h), y, X_(h * 2), X_(h), 1); }

/* un bouton de la page de titre : une planche bordée d'or quand elle est choisie, éclairée par le haut */
static int titreBouton(const char *t, float x, float y, float w, float h, int sel) {
    float r = X_(16), b = X_(3), ta = X_(24); rectR(x - b, y + X_(3), w + 2 * b, h + 2 * b, r + b, C4(0x1c0f1e, .5f)); rectR(x - b, y - b, w + 2 * b, h + 2 * b, r + b, sel ? C4(0xffcf5a, 1) : C4(0x4e2a1c, 1));
    rectR(x, y, w, h, r, sel ? C4(0xa81f30, 1) : C4(0x6e4426, 1)); rectR(x, y, w, h - X_(5), r, sel ? C4(0xd8323f, 1) : C4(0x8e5e36, 1)); rectR(x + r * .7f, y + X_(3), w - r * 1.4f, X_(3), X_(1.5f), C4(0xffffff, .22f));
    texteC(t, x + w / 2 + X_(1.5f), y + h / 2 - ta * .64f + X_(2), ta, C4(0x2a1018, .5f)); texteC(t, x + w / 2, y + h / 2 - ta * .64f, ta, C4(0xfff6e6, 1)); return zone(x, y, w, h);
}

/* ---- l'icône ---- le chef devant la lune, son couteau et sa louche croisés, un bolet qui dépasse. L'image est carrée et plus large que l'icône :
   Android en rogne les bords ; tools/icone.py garde les deux tiers du milieu pour la Switch */
static int ICONE;
static void iconeDessiner(void) {
    debut2D(); static const unsigned CI[4] = {0x2a1f5e, 0x7a3f8e, 0xec6a72, 0xffb85e}; for (int i = 0; i < 3; i++) tiBande(ECR_H * i / 3.f, ECR_H * (i + 1) / 3.f + 1, C4(CI[i], 1), C4(CI[i + 1], 1)); float lx = ECR_L * .5f, ly = ECR_H * .47f, lr = ECR_H * .27f;
    for (int i = 0; i < 30; i++) { unsigned h = djHacher((unsigned)i + 11); float x = (h % 1000) * .001f * ECR_L, y = (h >> 10) % 1000 * .0005f * ECR_H; if (hypotf(x - lx, y - ly) > lr * 1.5f) disque(x, y, ECR_H * (.0025f + (h >> 20) % 3 * .0018f), C4(0xfff4dc, .9f)); } tiLune(lx, ly, lr, 0xffcc66, 0xf5b04c); fin2D();
    static Mesh outils; if (!outils.vbo) { Constr k = {0}, *c = &k; M4 P = m4mul(m4trans(v3(0, 1.0f, -.45f)), m4rotZ(.76f)), Q = m4mul(m4trans(v3(0, 1.0f, -.55f)), m4rotZ(-.72f)); { M4 M = P; UNI; V3 l = HX("#9fb4d0"), f = HX("#f4f9ff"); MD(0, .42f, 0, .1f, .27f, .014f, .012f, l); MD(-.085f, .42f, .006f, .022f, .27f, .014f, .01f, f); { V3 a = m4point(M, v3(-.107f, .685f, .012f)), b = m4point(M, v3(.1f, .685f, .012f)), d = m4point(M, v3(.095f, .87f, .012f)); cTri(c, a, b, d, l, 0); }
          MD(0, .12f, 0, .125f, .03f, .035f, .012f, OR_C); }
        { M4 M = Q; cTronc(c, FO(0, .15f, 0, 0, 0, 0, .03f, 1.0f, .03f), 1, 1, HX("#e8a04a"), 0, 10); cSphere(c, FO(0, .68f, .02f, 0, 0, 0, .15f, .16f, .09f), HX("#e8a04a"), 0, 20, 14); cSphere(c, FO(0, .69f, .075f, 0, 0, 0, .115f, .12f, .05f), HX("#8a4a26"), 0, 18, 12); } outils = envoyerVide(c); }
    glClear(GL_DEPTH_BUFFER_BIT); Ambiance a; memset(&a, 0, sizeof a); a.brume = HX("#6a4478"); a.brumeProche = 40; a.brumeLoin = 90; a.ciel = HX("#f4ecff"); a.sol = HX("#d09a80"); a.soleilC = HX("#fff0d8"); a.soleil = vnorm(v3(-.4f, .55f, 1)); V3 cam = v3(0, 1.2f, 6), o = v3(0, 1.12f, 0);
    PROJ = m4persp(2 * atanf(.84f / 6), 1, .5f, 40); VUE = m4regard(cam, o, v3(0, 1, 0)); LAMPE_R = 0; LAMPE_NOIR = 0; scene3D(VUE, PROJ, cam, &a); dessinerM(&outils, m4id());
    Etat e = ETAT0; herosDessiner(0, v3(-.03f, 0, 0), .12f, &e, 1, 1, 1, 1, NULL); static SoupleA b; soupleDessiner(monstreSouple(6), &b, 0, 0, 0, 0, .335f, .6f, .55f, -.25f, .28f, 1, 1, 1);
}
