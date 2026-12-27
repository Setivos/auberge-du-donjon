/* joueurs.h — chaque personne qui joue sur la console a sa partie. joueurs.json garde les prénoms et qui joue ; les parties sont dans partie.json,
   partie-2.json… (fichierDe, jeu.h), et chacune peut être partagée par le NAS de son côté. Une partie d'avant les joueurs devient celle du premier.
   Les prénoms restent sur la console : ni la partie, ni le NAS, ni le classement ne les voient. */
#pragma once
#define NOM_MAX 12      /* lettres d'un prénom */
static struct { int on, sel; char nom[MAX_JOUEURS][32]; int la[MAX_JOUEURS], niv[MAX_JOUEURS], po[MAX_JOUEURS], etage[MAX_JOUEURS], part[MAX_JOUEURS], choix; } JOU;
static struct { int on, sel, qui, neuf, n; char l[NOM_MAX][4]; } NOMME;      /* le clavier du prénom : des numéros de lettres, en texte */
static const char *joueurNom(int j) { static char b[24]; if (JOU.nom[j][0]) return JOU.nom[j]; snprintf(b, sizeof b, "Joueur %d", j + 1); return b; }
static void joueursEcrire(void) {
    cJSON *j = cJSON_CreateObject(), *a; cJSON_AddNumberToObject(j, "actif", JOUEUR); a = cJSON_AddArrayToObject(j, "noms"); for (int i = 0; i < MAX_JOUEURS; i++) cJSON_AddItemToArray(a, cJSON_CreateString(JOU.nom[i])); char *t = cJSON_Print(j); if (t) ecrireDonnee("joueurs.json", t); free(t); cJSON_Delete(j);
}
/* relit ce qu'on montre de chaque partie */
static void joueursLire(void) {
    for (int i = 0; i < MAX_JOUEURS; i++) { cJSON *j = partieLire(i); JOU.la[i] = j != NULL; JOU.niv[i] = (int)jnum(j, "niveau", 1); JOU.po[i] = (int)jnum(j, "po", 0); JOU.etage[i] = (int)jnum(j, "record", 0); cJSON_Delete(j); char *t = lireDonnee(fichierDe(i, "partage")); JOU.part[i] = t != NULL; free(t); }
}
static int joueursN(void) { int n = 0; for (int i = 0; i < MAX_JOUEURS; i++) n += JOU.la[i]; return n; }
static int joueurLibre(void) { for (int i = 0; i < MAX_JOUEURS; i++) if (!JOU.la[i]) return i; return -1; }
/* au lancement, avant de lire la partie : qui jouait la dernière fois */
static void joueursLancer(void) {
    char *t = lireDonnee("joueurs.json"); cJSON *j = t ? cJSON_Parse(t) : NULL; free(t); int a = (int)jnum(j, "actif", 0); for (int i = 0; i < MAX_JOUEURS; i++) { const char *n = cJSON_GetStringValue(cJSON_GetArrayItem(cJSON_GetObjectItem(j, "noms"), i)); COPIE(JOU.nom[i], n ? n : ""); } cJSON_Delete(j);
    joueursLire(); JOUEUR = a >= 0 && a < MAX_JOUEURS ? a : 0; for (int i = 0; i < MAX_JOUEURS && !JOU.la[JOUEUR]; i++) if (JOU.la[i]) JOUEUR = i;
}
/* « Continuer » */
static void continuer(void) { ETAT = E_AUBERGE; if (jourVerifier()) { nouveauJourDire(); matinDire(); sauvegarder(); } aubergeEntrer(); }
/* finir ce que le joueur d'avant avait en cours avec le NAS, avant de changer de partie : sa réponse ne doit pas arriver chez le suivant */
static void joueurDetacher(void) {
    duoQuitter(); defiFinir(); if (PARTIE_LA) defiMaj(0); free(DEFI.reponse); DEFI.reponse = NULL; DEFI.pret = 0; DEFI.recu = DEFI.rate = DEFI.total = DEFI.rang = DEFI.n = DEFI.envoi = 0; DEFI.essai = 0; DEFI.hier[0] = 0; partageFinir(); partageOublier();
    NOUVELLE = 0; MATIN_N = MATIN_OR = 0; LISON_OBJ = -1; PLAT_JOUR = -1; DEPART = 0; ARM.veut = -1; memset(MSG, 0, sizeof MSG);
}
/* passer à la partie de ce joueur (déjà enregistrée ou non) */
static void joueurPrendre(int k) {
    joueurDetacher(); JOUEUR = k; joueursEcrire(); partageLancer(); PARTIE_LA = partieCharger(); if (!PARTIE_LA) partieNouvelle(); ventsDuJour(P.jour ? P.jour : jourDonjon()); herosRefaire(); aubergeEntrer(); if (ETAT == E_TITRE) musique("titre");
}
static void joueurChoisir(int k) { if (k != JOUEUR || !PARTIE_LA) joueurPrendre(k); JOU.on = 0; continuer(); message(0xffd447, "Bon retour, %s !", joueurNom(k)); }
static void joueurEffacer(int k) {
    static const char *F[] = {"partie", "partage", "partie-avant", "partie-abimee"}; int actif = k == JOUEUR; if (actif) joueurDetacher();
    for (int i = 0; i < 4; i++) { char p[700]; snprintf(p, sizeof p, "%s%s", DATA_DIR, fichierDe(k, F[i])); remove(p); snprintf(p, sizeof p, "%s%s.tmp", DATA_DIR, fichierDe(k, F[i])); remove(p); }
    JOU.nom[k][0] = 0; joueursLire(); if (actif) { PARTIE_LA = 0; for (int i = 0; i < MAX_JOUEURS; i++) if (JOU.la[i]) { k = i; break; } joueurPrendre(k); } else joueursEcrire(); JOU.sel = 0;
}
static void nomDemander(int k, int neuf) { memset(&NOMME, 0, sizeof NOMME); NOMME.on = 1; NOMME.qui = k; NOMME.neuf = neuf; IN.a = IN.b = IN.menu = IN.tap = 0; }      /* l'appui qui ouvre le clavier ne tape pas une lettre */
static void joueursOuvrir(void) { joueursLire(); JOU.on = 1; JOU.sel = 0; for (int i = 0; i < JOUEUR; i++) JOU.sel += JOU.la[i]; }
static void joueurRepondre(int q, int c) {
    int k = JOU.choix; if (q == QU_NOUVELLE) { joueursOuvrir(); int l = joueurLibre(); if (l >= 0) nomDemander(l, 1); }
    if (q == QU_JOUEUR && c == 0) nomDemander(k, 0); if (q == QU_JOUEUR && c == 1) { char t[120]; snprintf(t, sizeof t, JOU.part[k] ? "Effacer la partie de %s ici ? Celle du NAS y reste." : "Effacer la partie de %s ? Elle sera perdue.", joueurNom(k)); question(QU_EFFACER, t); option("Non, la garder"); option("Oui, l'effacer"); }
    if (q == QU_EFFACER && c == 1) { joueurEffacer(k); sfx_ok(); }
}
/* « Qui joue ? » : une carte par joueur, et une pour en ajouter un */
static void joueursDessiner(void) {
    if (!JOU.on) return; static const unsigned CO[MAX_JOUEURS] = {0xc8283c, 0x3a78c2, 0x3f8a3a, 0x9a6a1c, 0x5b4a8a, 0xc2568a}; int l[MAX_JOUEURS], n = 0, li = joueurLibre(); for (int i = 0; i < MAX_JOUEURS; i++) if (JOU.la[i]) l[n++] = i; if (li >= 0) l[n++] = li; if (JOU.sel >= n) JOU.sel = n - 1;
    int libre = !Q.on && !NOMME.on, a = libre && IN.a ? JOU.sel : -1, gere = -1, lg = n > 3 ? 2 : 1; float cw = X_(290), ch = X_(158), g = X_(14), w = 3 * cw + 2 * g + X_(48), h = X_(128) + lg * ch + (lg - 1) * g, x = (ECR_L - w) / 2, y = (ECR_H - h) / 2; char b[80];
    if (libre) { int s = JOU.sel; if (IN.gauche && s % 3) s--; if (IN.droite && s % 3 < 2 && s < n - 1) s++; if (IN.haut && s > 2) s -= 3; if (IN.bas && s < 3 && n > 3) s = s + 3 < n ? s + 3 : n - 1; if (s != JOU.sel) sfx_move(); JOU.sel = s; if (IN.y && JOU.la[l[s]]) gere = s; }
    rect(0, 0, ECR_L, ECR_H, C4(0x000000, .5f)); parchemin(x, y, w, h); texteC("Qui joue ?", ECR_L / 2.f, y + X_(14), X_(30), C4(ENCRE, 1)); if (bouton("X", x + w - X_(62), y + X_(14), X_(44), X_(40), 0x7a4f2c, 0) && libre) { JOU.on = 0; sfx_back(); IN.tap = 0; return; }
    for (int i = 0; i < n; i++) {
        int k = l[i]; float cx = x + X_(24) + i % 3 * (cw + g), cy = y + X_(66) + i / 3 * (ch + g); if (i == JOU.sel) rectR(cx - X_(4), cy - X_(4), cw + X_(8), ch + X_(8), X_(18), C4(0xffb52e, 1)); rectR(cx, cy, cw, ch, X_(14), C4(0xf6e6c6, 1));
        if (!JOU.la[k]) { texteC("+", cx + cw / 2, cy + X_(18), X_(60), C4(0x3f8a3a, 1)); texteC("Nouveau joueur", cx + cw / 2, cy + X_(100), X_(22), C4(ENCRE, 1)); if (zone(cx, cy, cw, ch) && libre) a = JOU.sel = i; continue; }
        rectR(cx, cy, cw, X_(46), X_(14), C4(CO[k], 1)); rect(cx, cy + X_(26), cw, X_(20), C4(CO[k], 1)); { float ta = X_(25); const char *nom = joueurNom(k); while (largeurTexte(nom, ta) > cw - X_(28)) ta *= .95f; texte(nom, cx + X_(14), cy + X_(23) - ta * .6f, ta, C4(0xffffff, 1)); }
        snprintf(b, sizeof b, "Niveau %d · %d or", JOU.niv[k], JOU.po[k]); texte(b, cx + X_(14), cy + X_(56), X_(19), C4(ENCRE, 1)); if (JOU.etage[k]) snprintf(b, sizeof b, "Étage %d atteint", JOU.etage[k]); else COPIE(b, "Pas encore descendu"); texte(b, cx + X_(14), cy + X_(82), X_(17), C4(0x7a6248, 1)); if (JOU.part[k]) texte("Partagée", cx + X_(14), cy + X_(120), X_(16), C4(0x5b4a8a, 1));
        if (bouton(TACTILE ? "Gérer" : "Gérer (Y)", cx + cw - X_(124), cy + ch - X_(50), X_(114), X_(42), 0xb98452, 0) && libre) { gere = JOU.sel = i; IN.tap = 0; } else if (zone(cx, cy, cw, ch) && libre) a = JOU.sel = i;
    }
    { const char *t = TACTILE ? "Touchez votre carte pour jouer." : "A : jouer · Y : renommer ou effacer · B : retour"; texteC(t, ECR_L / 2.f, y + h - X_(42), X_(17), C4(0x7a6248, 1)); }
    if (!libre) return; int fermer = IN.b; if (gere >= 0 || a >= 0 || fermer) IN.a = IN.b = IN.y = IN.tap = 0; if (gere >= 0) { char t[120]; JOU.choix = l[gere]; snprintf(t, sizeof t, "La partie de %s", joueurNom(JOU.choix)); question(QU_JOUEUR, t); option("Changer le prénom"); option("Effacer cette partie"); option("Retour"); sfx_ok(); }
    else if (a >= 0) { sfx_ok(); if (JOU.la[l[a]]) joueurChoisir(l[a]); else nomDemander(l[a], 1); } else if (fermer) { JOU.on = 0; sfx_back(); }
}
/* le clavier du prénom : 36 touches, puis Effacer, Annuler et Valider. Majuscule au début et après un trait d'union ou une apostrophe */
#define NOM_T 36
static const char *nomTouche(int i, int maj) {
    static const char *G[] = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", "É", "È", "Ê", "Ë", "Ï", "Î", "Ô", "Ç", "-", "'"}, *M[] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z", "é", "è", "ê", "ë", "ï", "î", "ô", "ç", "-", "'"}; return maj ? G[i] : M[i];
}
static void nomValider(void) {
    int k = NOMME.qui; char t[32] = ""; for (int i = 0; i < NOMME.n; i++) strcat(t, NOMME.l[i]); NOMME.on = 0; COPIE(JOU.nom[k], t); if (!NOMME.neuf) { joueursEcrire(); sfx_ok(); return; }
    if (PARTIE_LA || k != JOUEUR) joueurPrendre(k); else joueursEcrire(); JOU.on = 0; Q.quoi = QU_NOUVELLE; Q.n = 2; repondre(1); JOU.la[k] = 1; sfx_quete(); message(0xffd447, "Bienvenue, %s !", joueurNom(k));
}
static void nomDessiner(void) {
    static const char *B[3] = {"Effacer", "Annuler", "Valider"}; float tw = X_(74), th = X_(54), w = 9 * tw + X_(48), h = X_(444), x = (ECR_L - w) / 2, y = (ECR_H - h) / 2, bw = 3 * tw; int s = NOMME.sel, maj = !NOMME.n || strchr("-'", NOMME.l[NOMME.n - 1][0]) != NULL; char t[40] = "";
    rect(0, 0, ECR_L, ECR_H, C4(0x000000, .5f)); parchemin(x, y, w, h); texteC(NOMME.neuf ? "Votre prénom, ou un surnom" : "Le nouveau prénom", ECR_L / 2.f, y + X_(16), X_(22), C4(ENCRE, 1)); for (int i = 0; i < NOMME.n; i++) strcat(t, NOMME.l[i]); rectR(ECR_L / 2.f - X_(190), y + X_(52), X_(380), X_(52), X_(12), C4(0xf6e6c6, 1)); if (NOMME.n < NOM_MAX && fmodf(TEMPS, 1) < .6f) { float l = largeurTexte(t, X_(32)); rect(ECR_L / 2.f + l / 2 + X_(3), y + X_(61), X_(3), X_(34), C4(0xc8283c, 1)); } texteC(t, ECR_L / 2.f, y + X_(58), X_(32), C4(ENCRE, 1));
    if (IN.gauche) s = s < NOM_T ? s / 9 * 9 + (s + 8) % 9 : NOM_T + (s - NOM_T + 2) % 3; if (IN.droite) s = s < NOM_T ? s / 9 * 9 + (s % 9 + 1) % 9 : NOM_T + (s - NOM_T + 1) % 3; if (IN.bas) s = s >= NOM_T ? (s - NOM_T) * 3 + 1 : s >= 27 ? NOM_T + (s - 27) / 3 : s + 9; if (IN.haut) s = s >= NOM_T ? 27 + (s - NOM_T) * 3 + 1 : s < 9 ? NOM_T + s / 3 : s - 9; if (s != NOMME.sel) sfx_move(); NOMME.sel = s;
    int c = IN.a ? s : -1; for (int i = 0; i < NOM_T; i++) if (bouton(nomTouche(i, maj), x + X_(24) + i % 9 * tw + X_(3), y + X_(122) + i / 9 * (th + X_(6)), tw - X_(6), th, 0xb98452, i == s)) c = i; for (int i = 0; i < 3; i++) if (bouton(B[i], x + X_(24) + i * bw + X_(3), y + h - X_(72), bw - X_(6), X_(52), i == 2 ? 0x3f8a3a : i ? 0x7a4f2c : 0x9a6a1c, NOM_T + i == s)) c = NOM_T + i;
    if (IN.b) c = NOMME.n ? NOM_T : NOM_T + 1; if (IN.menu) c = NOM_T + 2; IN.a = IN.b = IN.menu = IN.tap = 0; if (c < 0) return;
    if (c == NOM_T) { if (NOMME.n) NOMME.n--; sfx_back(); } else if (c == NOM_T + 1) { NOMME.on = 0; sfx_back(); } else if (c == NOM_T + 2) nomValider(); else if (NOMME.n < NOM_MAX) { COPIE(NOMME.l[NOMME.n], nomTouche(c, maj)); NOMME.n++; sfx_ok(); }
}
