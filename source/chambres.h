/* chambres.h — l'étage : les chambres à ouvrir, les clients qui y dorment, et le ménage.
   Un service se finit : des clients servis montent dormir dans les chambres propres (chambresNuit). Quand le jour se lève, au retour du donjon ou un nouveau jour :
   ils paient et laissent la chambre en désordre (chambresMatin, jeu.h). Une chambre en désordre ne se loue pas : on la refait soi-même (le
   lit, le sol, le linge ; elle rapporte alors « soin » % de plus et cache parfois une trouvaille), ou Colette et Balthazar s'en chargent. */
#pragma once
#define ET_Z0 -1.2f       /* le couloir, entre les deux rangées de chambres */
#define ET_Z1 1.f
#define ET_L 3.9f
static struct { int on, geste, ch; float t; } HAUT;
static struct { int on, geste, lit, dern, page; float t; } JAR = {0, 0, 0, -1, 0, 0};      /* le jardin derrière l'auberge (potager.h) */
static void hautFermer(void) { HAUT.on = HAUT.geste = JAR.on = JAR.geste = 0; }
static int dehors(void) { return HAUT.on || JAR.on; }      /* le joueur n'est pas dans la salle */
static struct { float x, z, ang, t; int ch, tache; Anim an; } MEN[2] = {{-3, .1f, 0, 0, -1, 0}, {3, -.3f, 0, 0, -1, 0}};
static Bloc BLH[40]; static int NBLH; static Mesh M_DRAP[MAX_CHA][3], M_SALE[2], M_PLANCHE; static int DRAPS_PRETS;
static const char *TACHE[3] = {"Refaire le lit", "Balayer", "Ramasser le linge"};
/* la suite royale (la huitième) prend le grand coin du fond, à droite */
static void chambrePos(int i, float *x, float *z, int *fond) { static const int P0[MAX_CHA] = {0, 1, 2, 4, 5, 6, 7, 3}; int p = P0[i]; *x = -5.85f + ET_L * (p % 4); *fond = p < 4; *z = p < 4 ? -3.2f : 3.f; }
static float porteX(int i) { float x, z; int f; chambrePos(i, &x, &z, &f); return x + (f ? .7f : 1.1f); }
static void tachePos(int i, int t, float *x, float *z) { float X, Z; int f; chambrePos(i, &X, &Z, &f); static const float F[3][2] = {{.12f, -.75f}, {.75f, .55f}, {-1.25f, 1.3f}}, D[3][2] = {{-.55f, .0f}, {.9f, .1f}, {1.35f, 1.1f}}; *x = X + (f ? F[t][0] : D[t][0]); *z = Z + (f ? F[t][1] : D[t][1]); }
static M4 litPos(int i) { float x, z; int f; chambrePos(i, &x, &z, &f); return f ? poser3(x - .85f, 0, z - .88f, 0, 1) : poser3(x - .8f, 0, z + 1.05f, PI / 2, 1); }
static float litLarge(int i) { return CHA[i].royal ? .72f : .5f; }
static int chambreA(float x, float z) { if (z > ET_Z0 && z < ET_Z1) return -1; for (int i = 0; i < NCHA; i++) { float X, Z; int f; chambrePos(i, &X, &Z, &f); if (fabsf(x - X) < ET_L / 2 && f == (z < 0)) return i; } return -2; }
static int solideHaut(float x, float z) {
    if (x < -7.5f || x > 7.5f || z < -4.75f || z > 4.7f) return 1; if (x > 6.2f && z > ET_Z0 && z < ET_Z1) return 1; if (x < -7 && z > ET_Z0 && z < ET_Z1) return 1;
    for (int i = 0; i < NCHA; i++) { float X, Z; int f; chambrePos(i, &X, &Z, &f); if (fabsf(x - X) > ET_L / 2 + .01f) continue; float m = f ? ET_Z0 : ET_Z1, d = f ? m - z : z - m; if (d < -.3f) continue; int ouv = chambreOuverte(i), porte = fabsf(x - porteX(i)) < .36f; if (d < .32f) { if (!ouv || !porte) return 1; continue; } if (!ouv) return 1;
        if (fabsf(x - X) > ET_L / 2 - .32f) return 1; float l = litLarge(i) + .25f; if (f) { if (fabsf(x - (X - .85f)) < l && z < Z + .4f) return 1; if (x > X + .85f && z < Z - .85f) return 1; } else { if (fabsf(z - (Z + 1.05f)) < l && x < X + .5f) return 1; if (x < X - .9f && z < Z - .85f) return 1; } }
    return 0;
}
static void papierMur(Constr *c, int i, M4 M, float l, float h) { int m = texNom(CHA[i].motif); TX(m < 0 ? TX_FLEURS : m, .8f); MB(0, h / 2, -.03f, l, h / 2, .03f, CHA[i].c[1]); TX(TX_BOIS, 1.3f); MD(0, .42f, .005f, l, .025f, .02f, .01f, BOIS_C); TX(TX_PLANCHES, 1.2f); MB(0, .2f, .0f, l, .2f, .012f, assombrir(BOIS_C, 1.1f)); }
static void drapsMaillages(void) {
    if (DRAPS_PRETS) return; DRAPS_PRETS = 1; Constr k = {0}, *c = &k; for (int i = 0; i < NCHA; i++) { float l = litLarge(i); M4 M = m4id(); V3 a = CHA[i].c[0], b = vlerp(CHA[i].c[1], a, .35f); mDraps(c, M, l, a, b, 1); M_DRAP[i][0] = envoyerVide(c); mDraps(c, M, l, a, b, 0); M_DRAP[i][1] = envoyerVide(c);
        TX(TX_TISSU, 1.3f); cSphere(c, FO(0, .53f, -.74f, 6, 0, 0, .36f, .1f, .2f), HX("#fffaf0"), 0, 16, 10); TX(TX_LAINE, 1.1f); cSphere(c, FO(0, .5f, .26f, 0, 0, 0, l * .72f, .27f, .82f), a, 0, 20, 12); MD(0, .47f, .3f, l + .03f, .08f, .72f, .06f, a); TX(TX_TISSU, 1.3f); cTronc(c, FO(0, .58f, -.36f, 0, 0, 90, .1f, l * 1.7f, .07f), 1, 1, HX("#fffaf0"), 0, 12); M_DRAP[i][2] = envoyerVide(c); }
    { M4 M = m4id(); V3 g = HX("#a89a8c"); TX(TX_TERRE, 1.4f); cTronc(c, FO(0, .012f, 0, 0, 20, 0, .42f, .012f, .3f), 1, 1, HX("#8a7460"), 0, 18); TX(TX_FOURRURE, 2); for (int i = 0; i < 6; i++) cSphere(c, FO(.3f * sinf(i * 2.2f), .05f, .22f * cosf(i * 1.7f), 0, i * 40, 0, .075f, .05f, .06f), i & 1 ? g : assombrir(g, 1.15f), 0, 9, 6); UNI; for (int i = 0; i < 5; i++) cBoite(c, FO(.25f * cosf(i * 2.f), .03f, .2f * sinf(i * 2.9f), 0, i * 70, 8, .06f, .004f, .045f), HX(i & 1 ? "#fff4dc" : "#e8c48e"), 0); M_SALE[0] = envoyerVide(c);
      static const char *L[5] = {"#f6efe0", "#d8606a", "#7aa0d0", "#f6efe0", "#e8c060"}; TX(TX_TISSU, 1.6f); for (int i = 0; i < 5; i++) cSphere(c, FO(.13f * sinf(i * 1.9f), .08f + i * .045f, .11f * cosf(i * 1.9f), 14 * sinf(i * 2.f), i * 50, 16, .22f - i * .02f, .07f, .16f), HX(L[i]), 0, 12, 7); cTronc(c, FO(.3f, .06f, .12f, 88, 30, 0, .05f, .24f, .05f), 1, 1, HX("#7aa0d0"), 0, 9); M_SALE[1] = envoyerVide(c); }
    { M4 M = m4id(); TX(TX_PLANCHES, 1.2f); MD(0, .62f, 0, .4f, .62f, .04f, .015f, assombrir(BOIS_C, .85f)); TX(TX_BOIS, 1.3f); MDR(0, .45f, .06f, 0, 0, 22, .5f, .06f, .025f, .012f, HX("#c89a5e")); MDR(0, .85f, .06f, 0, 0, -20, .5f, .06f, .025f, .012f, HX("#b8864e")); TX(TX_METAL, 2); MS(.28f, .62f, .1f, .04f, .04f, .04f, OR_C); M_PLANCHE = envoyerVide(c); }
}
static void etageHautMaillage(void) { FACETTES = .7f;
    drapsMaillages(); VIT_OU = 1; NVIT[1] = 0; for (int i = 0; i < NBLH; i++) liberer(&BLH[i].m); Constr k = {0}, *c = &k; V3 enduit = HX("#f2e2c0");
    mParquet(c, -7.8f, ET_Z0, 7.8f, ET_Z1, HX("#c08a58")); for (int i = 0; i < 4; i++) mTapis(c, poser3(-5.4f + i * 3.4f, 0, -.1f, 0, 1), 1.6f, .55f, HX("#b83a4c"), HX("#e8c078")); mColombage(c, poser3(0, 0, -5.25f, 0, 1), 7.9f, 2.7f, enduit, 4);
    TX(TX_CREPI, .6f); BT(-7.9f, .7f, -.2f, .1f, .7f, 5.1f, enduit); BT(7.9f, .7f, -.2f, .1f, .7f, 5.1f, enduit); TX(TX_BOIS, 1.2f); for (int s = -1; s <= 1; s += 2) { M4 M = poser3(7.9f * s, 0, -.2f, 0, 1); MD(0, 1.44f, 0, .15f, .05f, 5.15f, .02f, BOIS_F); } { M4 M = poser3(0, 0, 5.0f, 0, 1); MD(0, .14f, 0, 8.05f, .14f, .1f, .03f, BOIS_F); }
    for (int i = 0; i < NCHA; i++) { float X, Z; int f, o = chambreOuverte(i); chambrePos(i, &X, &Z, &f); Chambre *h = &CHA[i]; float z0 = f ? -5.2f : ET_Z1, z1 = f ? ET_Z0 : 4.95f, pm = f ? ET_Z0 : ET_Z1, dx = porteX(i), g = X - ET_L / 2, d = X + ET_L / 2, hm = f ? .62f : .95f;
        if (o) { mParquet(c, g, z0, d, z1, vlerp(HX("#d8a870"), h->c[1], .25f)); if (f) papierMur(c, i, poser3(X, 0, -5.13f, 0, 1), ET_L / 2, 2.55f); papierMur(c, i, poser3(g + .1f, 0, (z0 + z1) / 2, PI / 2, 1), 1.98f, 1.3f); papierMur(c, i, poser3(d - .1f, 0, (z0 + z1) / 2, -PI / 2, 1), 1.98f, 1.3f); if (!f) { papierMur(c, i, poser3((g + dx - .42f) / 2, 0, ET_Z1 + .12f, 0, 1), (dx - .42f - g) / 2, hm); papierMur(c, i, poser3((d + dx + .42f) / 2, 0, ET_Z1 + .12f, 0, 1), (d - dx - .42f) / 2, hm); } }
        else { TX(TX_PLANCHES, .5f); cSolT(c, g, z0, d, z1, 0, HX("#5a4a44"), 0); TX(TX_CREPI, .6f); if (f) { M4 M = poser3(X, 0, -5.13f, 0, 1); MB(0, 1.3f, 0, ET_L / 2, 1.3f, .03f, HX("#7a6e66")); } mCaisse(c, poser3(X - .6f, 0, Z, .3f, 1), .42f, HX("#8a7458")); mCaisse(c, poser3(X + .35f, 0, Z + .35f, -.2f, 1), .32f, HX("#7a664e")); mTonneau(c, poser3(X + 1.1f, 0, Z - .5f, 0, 1), .32f, .8f, HX("#7a5f48")); TX(TX_TISSU, .8f); SP3(X - .9f, .3f, Z + 1.05f, .55f, .35f, .4f, HX("#b0a89c")); }
        /* les cloisons : basses, pour voir dedans */
        TX(TX_CREPI, .6f); BT(g, .65f, (z0 + z1) / 2, .07f, .65f, (z1 - z0) / 2, enduit); { M4 M = poser3(g, 0, (z0 + z1) / 2, 0, 1); TX(TX_BOIS, 1.2f); MD(0, 1.33f, 0, .11f, .045f, (z1 - z0) / 2, .02f, BOIS_F); }
        for (int s = 0; s < 2; s++) { float a = s ? dx + .42f : g, b = s ? d : dx - .42f; if (b - a < .05f) continue; M4 M = poser3((a + b) / 2, 0, pm, 0, 1); TX(TX_CREPI, .6f); MB(0, hm / 2, 0, (b - a) / 2, hm / 2, .08f, enduit); TX(TX_BOIS, 1.2f); MD(0, hm + .03f, 0, (b - a) / 2, .045f, .12f, .02f, BOIS_F); } { M4 M = poser3(dx, 0, pm, 0, 1); for (int s = -1; s <= 1; s += 2) MD(.45f * s, .68f, 0, .055f, .68f, .11f, .02f, BOIS_F); TX(TX_METAL, 2); cTronc(c, FO(-.45f, 1.46f, 0, 0, 0, 0, .09f, .1f, .09f), 1, .6f, h->c[0], .15f, 12); cTronc(c, FO(.45f, 1.46f, 0, 0, 0, 0, .09f, .1f, .09f), 1, .6f, h->c[0], .15f, 12); }
        if (!o) continue;
        mLit(c, litPos(i), litLarge(i), h->c[0], h->c[1], h->royal); V3 clair = vlerp(h->c[0], v3(1, 1, 1), .25f);
        if (f) { mTapis(c, poser3(X + .5f, 0, Z + .35f, 0, 1), .75f, .5f, h->c[0], clair); mFenetre(c, poser3(X + .75f, 1.72f, -5.08f, 0, 1), .45f, .42f, h->c[0]); mChevet(c, poser3(X + .1f + (h->royal ? .15f : 0), 0, Z - 1.65f, 0, 1)); if (h->royal) mCoiffeuse(c, poser3(X + 1.35f, 0, Z - 1.5f, 0, 1), h->c[0]); else if (i % 3 == 1) mBiblio(c, poser3(X + 1.35f, 0, Z - 1.72f, 0, 1), .42f, .62f); else mCoffre(c, poser3(X + 1.35f, 0, Z - 1.55f, 0, 1), vlerp(BOIS_C, h->c[0], .3f)); mCadre(c, poser3(X - .85f, 1.95f, -5.09f, 0, 1), .3f, .22f, vlerp(h->c[1], h->c[0], .3f), h->c[0]); mPot(c, poser3(X + 1.6f, 0, Z + 1.55f, 0, 1), i % 3 + 1); }
        else { mTapis(c, poser3(X + .8f, 0, Z + .15f, 0, 1), .7f, .55f, h->c[0], clair); mChevet(c, poser3(X - 1.6f, 0, Z + .2f, PI / 2, 1)); if (i & 1) mCoiffeuse(c, poser3(X - 1.25f, 0, Z - 1.5f, 0, 1), h->c[0]); else mCoffre(c, poser3(X - 1.3f, 0, Z - 1.5f, 0, 1), vlerp(BOIS_C, h->c[0], .3f)); mPot(c, poser3(X + 1.6f, 0, Z + 1.6f, 0, 1), i % 3 + 1); }
        if (h->royal) mBaignoire(c, poser3(X + 1.1f, 0, Z + .35f, .2f, 1)); }
    /* l'escalier qui redescend, au bout du couloir */
    { M4 M = poser3(6.95f, 0, -.1f, 0, 1); UNI; MB(0, .008f, 0, .7f, .004f, .62f, HX("#1a1218")); TX(TX_PLANCHES, 1.2f); for (int i = 0; i < 4; i++) MD(-.5f + i * .34f, .05f - i * .012f, 0, .16f, .02f, .58f, .01f, assombrir(BOIS_C, 1.05f - i * .22f)); TX(TX_BOIS, 1.4f); for (int s = -1; s <= 1; s += 2) { for (int q = 0; q < 2; q++) MD(q ? .72f : -.72f, .42f, .66f * s, .05f, .42f, .05f, .015f, BOIS_F); MD(0, .78f, .66f * s, .75f, .04f, .04f, .015f, BOIS_F); for (int q = 0; q < 4; q++) cTronc(c, FO(-.45f + q * .3f, .38f, .66f * s, 0, 0, 0, .022f, .76f, .022f), 1, 1, BOIS_C, 0, 8); } }
    mPot(c, poser3(-7.4f, 0, -.8f, 0, 1.2f), 2); mPot(c, poser3(-7.4f, 0, .55f, 0, 1.2f), 1);
    UNI; lisser(c); OM.refaire = 1; NBLH = decouperEnBlocs(c, 6, BLH, 40, 5, 4); FACETTES = 1;
}
static void etageMonter(void) { HAUT.on = 1; HAUT.geste = 0; H.x = 5.7f; H.z = -.1f; H.ang = -PI / 2; H.vit = 0; CAMR.x = 4; CAMR.z = 0; NPART = NNOM = 0; etageHautMaillage(); sfx_door(); }
static void etageDescendre(void) { HAUT.on = 0; HAUT.geste = 0; H.x = ESC_X - .6f; H.z = ESC_Z; H.ang = -PI / 2; CAMR.x = H.x * .35f; CAMR.z = H.z * .3f; NPART = NNOM = 0; OM.refaire = 1; sfx_door(); }
/* une tâche faite ; parVous : par le joueur. La dernière rend la chambre louable */
static void chambreTache(int i, int t, int parVous) {
    P.chFait[i] |= 1 << t; if (parVous) P.chSoin[i]++; if (P.chFait[i] != 7) return; P.chEtat[i] = CH_PROPRE; float x, z; int f; chambrePos(i, &x, &z, &f); if (HAUT.on) { etincelles(x, 1, z, HX("#fff4a8"), 16, 2.2f); if (parVous) sfx_quete(); } if (!parVous) return;
    if (P.chSoin[i] >= 3) { nombre(x, 1.6f, z, 0x9cf08a, 24, "Impeccable !"); if (rand() % 100 < CHR.trouvaille) { int l[MAX_OBJ], n = 0; for (int o = 0; o < NOBJ; o++) { int m = strcmp(OBJ[o].genre, "ingredient") ? -1 : monstreDe(OBJ[o].source); if (m >= 0 && P.bete[m] && !MON[m].boss) l[n++] = o; } int o = n ? l[rand() % n] : objetDe("herbes"); if (o >= 0) { P.reserve[o]++; message(0x9cf08a, "Oublié sous l'oreiller : %s", OBJ[o].nom); } } } sauvegarder();
}
/* ce qu'il reste à faire à l'équipe se finit d'un coup : la salle ouvre, ou l'on descend */
static void menageFinir(void) { for (int k = 0; k < 2; k++) { for (int i = 0; i < NCHA && P.menage[k] > 0; i++) if (P.chEtat[i] == CH_SALE) { P.chFait[i] = 7; P.chEtat[i] = CH_PROPRE; P.menage[k]--; } MEN[k].ch = -1; } }
static void menageMaj(float dt) {
    static const char *QUI[2] = {"colette", "balthazar"}; for (int k = 0; k < 2; k++) { if (!employe(QUI[k])) continue; float gx = k ? 3.4f : -3.2f, gz = k ? -.35f : .2f; int r1 = -1;
        if (MEN[k].ch >= 0 && P.chEtat[MEN[k].ch] != CH_SALE) { MEN[k].ch = -1; if (P.menage[k] > 0) P.menage[k]--; } if (MEN[k].ch < 0 && P.menage[k] > 0) for (int i = 0; i < NCHA && MEN[k].ch < 0; i++) { int j = k ? NCHA - 1 - i : i; if (P.chEtat[j] == CH_SALE && MEN[1 - k].ch != j) MEN[k].ch = j, MEN[k].t = 0; }
        if (MEN[k].ch >= 0) { r1 = MEN[k].ch; for (MEN[k].tache = 0; MEN[k].tache < 2 && P.chFait[r1] >> MEN[k].tache & 1; MEN[k].tache++) {} tachePos(r1, MEN[k].tache, &gx, &gz); } int r0 = chambreA(MEN[k].x, MEN[k].z), ici = r0 == r1; float px, pz = -.1f;
        if (!ici) { if (r0 >= 0) { px = porteX(r0); if (fabsf(MEN[k].x - px) > .12f) { gx = px; gz = MEN[k].z; } else { gx = px; gz = -.1f; } } else { px = porteX(r1); if (fabsf(MEN[k].x - px) > .12f) { gx = px; gz = pz; } else { gx = px; gz = gz < 0 ? ET_Z0 - .6f : ET_Z1 + .6f; } } }
        float dx = gx - MEN[k].x, dz = gz - MEN[k].z, l = hypotf(dx, dz), v = fminf(l, 2.1f * dt); if (l > .06f) { MEN[k].x += dx / l * v; MEN[k].z += dz / l * v; MEN[k].ang = angleVers(MEN[k].ang, atan2f(dx, dz), 1 - expf(-dt * 10)); MEN[k].t = 0; } else if (ici && r1 >= 0) { MEN[k].t += dt; if (MEN[k].t > 2.4f) { MEN[k].t = 0; chambreTache(r1, MEN[k].tache, 0); } } else MEN[k].ang = angleVers(MEN[k].ang, k ? .5f : -.4f, dt * 5); }
}
/* le service est fini : qui prend une chambre ? (ils y montent le soir : journee.h) */
static void chambresNuit(void) {
    int t[80], n = 0, mis = 0; for (int k = 0; k < CL_N; k++) if (k != CL_CHAT) for (int i = 0; i < SV.servisT[k] && n < 80; i++) t[n++] = k; int veut = (n * CHR.clients + 99) / 100; for (int i = n - 1; i > 0; i--) { int j = rand() % (i + 1), q = t[i]; t[i] = t[j]; t[j] = q; } for (int i = 0; i < n; i++) if (t[i] == 11) { t[i] = t[0]; t[0] = 11; }
    while (mis < veut) { int b = -1; for (int i = 0; i < NCHA; i++) if (chambreOuverte(i) && P.chEtat[i] == CH_PROPRE && (b < 0 || CHA[i].nuit > CHA[b].nuit)) b = i; if (b < 0) break; P.chEtat[b] = CH_OCCUPEE; P.chQui[b] = t[mis++]; } if (mis) message(0xd0e0ff, mis > 1 ? "%d clients prennent une chambre pour la nuit." : "%d client prend une chambre pour la nuit.", mis); SV.dorment = mis; vieRecaler();
}
/* les gestes possibles à l'étage : 50 + i ouvrir la chambre i, 58 redescendre, 66 + 4 i + t faire la tâche t de la chambre i */
static int CH_CHOIX = -1; static int vieAuLit(int ch);
static void chambresAgir(int q) {
    if (q == 8) { etageDescendre(); return; } if (q < 8) { Chambre *c = &CHA[q]; if (*c->travaux && !travaux(c->travaux)) { for (int i = 0; i < NTRA; i++) if (!strcmp(TRA[i].id, c->travaux)) message(0xffd447, "Il faut d'abord : %s (le tableau, %d or).", TRA[i].nom, TRA[i].prix); return; } if (P.renom < c->renom) { message(0xffa0a0, "Pas encore assez connus : renom %d demandé.", c->renom); return; } CH_CHOIX = q; return; }
    HAUT.ch = (q - 16) / 4; HAUT.geste = (q - 16) % 4 + 1; HAUT.t = 0; sfx_item();
}
static void chambresMaj(float dt, int libre) {
    float mx = libre ? IN.mx : 0, mz = libre ? IN.my : 0, l = hypotf(mx, mz), v = S.marche * dt; if (HAUT.geste) { HAUT.t += dt; float gx, gz; tachePos(HAUT.ch, HAUT.geste - 1, &gx, &gz); H.ang = angleVers(H.ang, atan2f(gx - H.x, gz - H.z), dt * 9); mx = mz = l = 0; if (HAUT.t > 1.1f) { chambreTache(HAUT.ch, HAUT.geste - 1, 1); sfx_achat(); HAUT.geste = 0; } }
    if (!solideHaut(H.x + mx * v, H.z)) H.x += mx * v; if (!solideHaut(H.x, H.z + mz * v)) H.z += mz * v; H.vit = l; H.marche += l * dt * 11; sfx_marche(H.marche, B_PAS_BOIS); if (l > .15f) H.ang = angleVers(H.ang, atan2f(mx, mz), 1 - expf(-dt * 14));
    LIEU_ICI = -1; int ici = chambreA(H.x, H.z); float bd = 1.35f; if (!HAUT.geste) { if (ici >= 0 && P.chEtat[ici] == CH_SALE) for (int t = 0; t < 3; t++) if (!(P.chFait[ici] >> t & 1)) { float x, z; tachePos(ici, t, &x, &z); float d = hypotf(x - H.x, z - H.z); if (d < bd) { bd = d; LIEU_ICI = 66 + ici * 4 + t; } } if (ici == -1) { if (hypotf(6.4f - H.x, -.1f - H.z) < .9f) LIEU_ICI = 58; else for (int i = 0; i < NCHA; i++) if (!chambreOuverte(i)) { float x, z; int f; chambrePos(i, &x, &z, &f); float d = hypotf(porteX(i) - H.x, (f ? ET_Z0 : ET_Z1) - H.z); if (d < bd) { bd = d; LIEU_ICI = 50 + i; } } } }
    menageMaj(dt); particulesMaj(dt); CAMR.x += (H.x * .72f - CAMR.x) * fminf(1, dt * 4); CAMR.z += (H.z * .62f - .1f - CAMR.z) * fminf(1, dt * 4);
}
static void chambresDessiner(void) {
    if (SANS_DESSIN) { cameraPoser(.4f); PV_MEM = m4mul(PROJ, VUE); return; }
    Ambiance a = ambianceAuberge(); V3 cam = cameraPoser(.4f); LAMPE = v3(H.x, 2.6f, 0); LAMPE_R = 11; LAMPE_C = vmul(lumiere(4), .9f); LAMPE_NOIR = 0; ombresPreparer(v3(CAMR.x, 0, CAMR.z), a.soleil, ombreForce() - .05f, BLH, NBLH); LAMPE_R = 11; scene3D(VUE, PROJ, cam, &a); for (int i = 0; i < NBLH; i++) dessinerM(&BLH[i].m, m4id()); vitresDessiner(1); vieDessiner(1);
    static Anim AD[MAX_CHA]; for (int i = 0; i < NCHA; i++) { float x, z; int f, e = P.chEtat[i], lit = vieAuLit(i); chambrePos(i, &x, &z, &f); if (!chambreOuverte(i)) { dessinerM(&M_PLANCHE, poser3(porteX(i), 0, f ? ET_Z0 + .03f : ET_Z1, 0, 1)); continue; } M4 M = litPos(i); int fait = e != CH_SALE || (P.chFait[i] & 1); dessinerM(&M_DRAP[i][lit ? 2 : fait ? 0 : 1], M);
        if (lit) { V3 p = m4point(M, v3(0, .4f + .03f * sinf(TEMPS * 1.6f + i) * .3f, .62f)); Etat q = ETAT0; q.mort = 1.5f; q.dort = 1; persoDessiner(&GENS_C[P.chQui[i] % CL_N], &AD[i], &q, p.x, p.y, p.z, f ? 0 : PI / 2, .92f, 1, 1, 1, NULL); }
        if (e == CH_SALE) for (int t = 1; t < 3; t++) if (!(P.chFait[i] >> t & 1)) { float tx, tz; tachePos(i, t, &tx, &tz); dessinerM(&M_SALE[t - 1], poser3(tx, .012f, tz, i * 1.3f, 1)); } }
    static const char *QUI[2] = {"colette", "balthazar"}; for (int k = 0; k < 2; k++) if (employe(QUI[k])) { Etat e = faire(MEN[k].ch >= 0 && MEN[k].t > 0 ? (MEN[k].tache == 0 ? GS_SECOUER : k ? GS_BALAYER : GS_EPOUSSETER) : MEN[k].ch < 0 && fmodf(TEMPS + k * 3, 9) < 5 ? (k ? GS_BALAYER : GS_EPOUSSETER) : 0); dessinerOmbre(v3(MEN[k].x, 0, MEN[k].z), .33f); persoDessiner(&GENS_E[EP_COLETTE + k], &MEN[k].an, &e, MEN[k].x, 0, MEN[k].z, MEN[k].ang, 1, 1, 1, 1, NULL); }
    dessinerOmbre(v3(H.x, 0, H.z), .42f); Etat e = ETAT0; if (HAUT.geste) e.geste = HAUT.geste == 1 ? GS_SECOUER : HAUT.geste == 2 ? GS_BALAYER : GS_LAVER; herosDessiner(0, v3(H.x, 0, H.z), H.ang, &e, 1, 1, 1, 1, NULL); particulesDessiner(); PV_MEM = m4mul(PROJ, VUE);
}
