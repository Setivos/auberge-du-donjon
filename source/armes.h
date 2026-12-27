/* armes.h — changer d'arme dans le donjon : la ceinture (une arme par sorte), le changement entre deux coups, la liste à l'écran */
#pragma once
#define ARM_COL 6            /* lignes par colonne dans la liste */
static struct Arm { int veut, doigt; float t; } ARM = {-1, 0, 0}, ARM2 = {-1, 0, 0};      /* veut : l'arme demandée, prise dès que le coup en cours est fini (−1 : aucune) ; t : temps d'affichage de la liste */
static float armeForce(const InvE *v) { return PIE[v->e.piece].atq * puissance(v); }
/* la ceinture : pour chaque sorte (famille et façon de frapper), la dernière portée, sinon la plus forte ; renvoie leur nombre */
static int ceinture(int *l) {
    int n = 0; for (int i = 0; i < P.ninv; i++) { InvE *v = &P.inv[i]; if (PIE[v->e.piece].em != EM_ARME) continue; int k = 0; while (k < n && !armeMemeSorte(&P.inv[l[k]], v)) k++;
        if (k == n) l[n++] = i; else { InvE *u = &P.inv[l[k]]; if (v->prise > u->prise || (v->prise == u->prise && armeForce(v) > armeForce(u))) l[k] = i; } }
#define RANG(i) (PIE[P.inv[i].e.piece].fam * CO_N + PIE[P.inv[i].e.piece].coup)
    for (int i = 1; i < n; i++) for (int k = i; k > 0 && RANG(l[k]) < RANG(l[k - 1]); k--) { int q = l[k]; l[k] = l[k - 1]; l[k - 1] = q; }
#undef RANG
    return n;
}
static int armeVoulue(void) { return ARM.veut >= 0 ? ARM.veut : P.porte[EM_ARME]; }
static void armeDemander(int i) { ARM.t = 2.5f; if (i == armeVoulue()) return; ARM.veut = i == P.porte[EM_ARME] ? -1 : i; sfx_move(); }
static void armeTourner(int d) { int l[MAX_INV], n = ceinture(l), k = 0; if (n < 2) { message(0xffd7a0, "Une seule sorte d'arme dans vos affaires."); return; } while (k < n - 1 && l[k] != armeVoulue()) k++; armeDemander(l[(k + d + n) % n]); }
/* à chaque image du donjon ; libre : ni menu, ni question */
static void armesMaj(float dt, int libre) {
    if (!libre || H.mort > 0) { ARM.veut = -1; if (H.mort > 0) ARM.t = 0; return; }
    if (ARM.t > 0) ARM.t -= dt; if (IN.lb) armeTourner(-1); if (IN.rb || ARM.doigt) armeTourner(1); IN.lb = IN.rb = ARM.doigt = 0;
    if (ARM.veut < 0 || H.coup >= 0) return; int i = ARM.veut; ARM.veut = -1; if (i >= P.ninv || PIE[P.inv[i].e.piece].em != EM_ARME) return;
    float avant = S.atq; P.porte[EM_ARME] = i; P.inv[i].neuf = 0; statsCalculer(); armeRefaire(); H.combo = 0; H.comboT = 0; sfx_ok(); etincelles(H.x, .9f, H.z, RAR[P.inv[i].e.rarete].c, 8, 2);
    for (int k = 0; k < NTIR; k++) if (TIR[k].ami && (!A_DEUX || TIR[k].qui == QUI)) TIR[k].deg *= avant / S.atq;      /* un tir déjà parti garde la force de l'arme qui l'a lancé */
}
static void armeLigne(int i, float x, float y, float w, float h, int choisie) {
    InvE *v = &P.inv[i]; Piece *p = &PIE[v->e.piece]; char b[80]; rectR(x, y, w, h, X_(9), choisie ? C4(0xc8283c, .92f) : C4(0x1c1420, .72f)); rectR(x + X_(8), y + X_(7), X_(7), h - X_(14), X_(3), C4(hexDe(RAR[v->e.rarete].c), 1));
    snprintf(b, sizeof b, "%s %.0f", CO_NOM[p->coup], armeForce(v)); float wd = largeurTexte(b, X_(15)), t = X_(17); texte(b, x + w - wd - X_(10), y + h / 2 - X_(9), X_(15), C4(0xffe8c0, 1));
    if (v->plus) snprintf(b, sizeof b, "%s +%d", p->nom, v->plus); else COPIE(b, p->nom); while (largeurTexte(b, t) > w - wd - X_(42) && t > X_(11)) t *= .95f; texte(b, x + X_(23), y + h / 2 - t * .62f, t, C4(0xffffff, 1));
}
/* sous la vie : l'arme en main ; la toucher, ou changer d'arme, ouvre la liste. Au doigt, un bouton de plus à côté de « Rouler » */
static void armesHud(void) {
    static int tenu; int l[MAX_INV], n = ceinture(l), a = armeVoulue(); if (MN.on || Q.on || BILAN.on || H.mort > 0 || a < 0) { tenu = 0; return; }
    float w = X_(300), x = QUI ? ECR_L - w - X_(18) : X_(18), y = QUI ? duoHaut() + X_(44) : X_(vent("service-express") ? 156 : 128), h = X_(TACTILE ? 38 : 30), pas = h + X_(4); armeLigne(a, x, y, w, h, 0);
    if (n > 1 && !TACTILE) { const char *t = MANETTE ? "L / R" : "R"; float wt = largeurTexte(t, X_(16)) + X_(16); float lx = QUI ? x - wt - X_(6) : x + w + X_(6); rectR(lx, y, wt, h, X_(9), C4(0x3f8a3a, .9f)); texteC(t, lx + wt / 2, y + h / 2 - X_(10), X_(16), C4(0xffffff, 1)); }
    if (n > 1 && zone(x, y, w, h)) { ARM.t = ARM.t > 0 ? 0 : 5; IN.tap = 0; sfx_menu(); }
    if (n > 1 && ARM.t > 0) for (int k = 0; k < n; k++) { float lx = x + (QUI ? -1 : 1) * (k / ARM_COL) * (w + X_(6)), ly = y + pas * (1 + k % ARM_COL) + X_(4); armeLigne(l[k], lx, ly, w, h, l[k] == a); if (zone(lx, ly, w, h)) { armeDemander(l[k]); a = l[k]; IN.tap = 0; } }
    if (n > 1 && TACTILE && !QUI) { int on = rondDoigt(ECR_L - X_(105 + 116), ECR_H - X_(105 + 96), X_(38), "Arme", 0x7a4f2c); if (on && !tenu) ARM.doigt = 1; tenu = on; }
}
