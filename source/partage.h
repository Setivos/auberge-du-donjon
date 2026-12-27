/* partage.h — la même partie sur plusieurs consoles, gardée par le NAS (serveur.py, /api/partie). Une console partage sa partie et reçoit un jeton
   (partage.json) ; une autre la rejoint avec un code à six chiffres, valable dix minutes. Chaque sauvegarde part dans un fil à part : le jeu n'attend jamais.
   Le NAS compte les versions : si la partie a avancé ailleurs entre-temps, on demande laquelle garder. NAS éteint : on joue, l'envoi se refera. */
#pragma once
static struct {
    char jeton[96]; int version, modifie;          /* gardés dans partage.json ; modifie : cette console a avancé depuis le dernier envoi */
    SDL_mutex *verrou; SDL_Thread *fil; char *envoi; int occupe, conflit; char *autre; int autreV; Uint32 essai;
} PAR;
static struct { int on, sel, n; char ch[8]; } SAISIE;      /* le pavé de chiffres du code */
static void partageEcrire(void) {      /* (verrou pris) */
    cJSON *j = cJSON_CreateObject(); cJSON_AddStringToObject(j, "jeton", PAR.jeton); cJSON_AddNumberToObject(j, "version", PAR.version); cJSON_AddNumberToObject(j, "modifie", PAR.modifie); char *t = cJSON_PrintUnformatted(j); if (t) ecrireDonnee(fichier("partage"), t); free(t); cJSON_Delete(j);
}
/* une demande au NAS ; la partie est donnée en texte. NULL : injoignable */
static cJSON *partageDemander(const char *action, const char *jeton, const char *code, int version, int force, const char *partie) {
    if (!NAS.adresse[0]) return NULL; cJSON *q = cJSON_CreateObject(); cJSON_AddStringToObject(q, "action", action); if (jeton) cJSON_AddStringToObject(q, "jeton", jeton); if (code) cJSON_AddStringToObject(q, "code", code); cJSON_AddNumberToObject(q, "version", version); if (force) cJSON_AddTrueToObject(q, "force"); if (partie) cJSON_AddRawToObject(q, "partie", partie);
    char *t = cJSON_PrintUnformatted(q), url[320]; cJSON_Delete(q); if (!t) return NULL; snprintf(url, sizeof url, "%s/api/partie", NAS.adresse); unsigned char *r = httpRequete(url, t, NULL, 6); free(t); cJSON *j = r ? cJSON_Parse((char *)r) : NULL; free(r); return j;
}
static void conflitNoter(cJSON *r) { cJSON *p = cJSON_GetObjectItem(r, "partie"); free(PAR.autre); PAR.autre = p ? cJSON_PrintUnformatted(p) : NULL; PAR.autreV = (int)jnum(r, "version", 0); PAR.conflit = PAR.autre != NULL; }      /* (verrou pris) */
static int partageFil(void *x) {
    (void)x; SDL_LockMutex(PAR.verrou);
    while (PAR.envoi && !PAR.conflit && PAR.jeton[0]) {
        char *t = PAR.envoi, jeton[96]; PAR.envoi = NULL; COPIE(jeton, PAR.jeton); int v = PAR.version; SDL_UnlockMutex(PAR.verrou); cJSON *r = partageDemander("poser", jeton, NULL, v, 0, t); SDL_LockMutex(PAR.verrou);
        if (strcmp(jeton, PAR.jeton)) { free(t); cJSON_Delete(r); continue; }
        if (r && cJSON_GetObjectItem(r, "ok")) { PAR.version = (int)jnum(r, "version", v + 1); PAR.modifie = PAR.envoi != NULL; partageEcrire(); free(t); }
        else if (r && cJSON_GetObjectItem(r, "conflit")) { conflitNoter(r); free(t); }
        else { if (r) SDL_Log("partage : %s", jstr(r, "erreur", "refusé")); if (!PAR.envoi) PAR.envoi = t; else free(t); PAR.essai = SDL_GetTicks() + 60000; cJSON_Delete(r); break; }
        cJSON_Delete(r);
    }
    PAR.occupe = 0; SDL_UnlockMutex(PAR.verrou); return 0;
}
static void partageEnvoyer(void) {      /* (verrou pris) */
    if (PAR.occupe || !PAR.envoi || PAR.conflit) return; if (PAR.fil) { SDL_Thread *f = PAR.fil; PAR.fil = NULL; SDL_UnlockMutex(PAR.verrou); SDL_WaitThread(f, NULL); SDL_LockMutex(PAR.verrou); } PAR.occupe = 1; PAR.fil = SDL_CreateThread(partageFil, "partage", NULL); if (!PAR.fil) PAR.occupe = 0;
}
/* sauvegarder() passe ici, avec la partie qu'elle vient d'écrire */
static void partageNoter(const char *t) {
    if (!PAR.jeton[0] || !PAR.verrou) return; SDL_LockMutex(PAR.verrou); free(PAR.envoi); PAR.envoi = SDL_strdup(t); if (!PAR.modifie) { PAR.modifie = 1; partageEcrire(); } partageEnvoyer(); SDL_UnlockMutex(PAR.verrou);
}
/* en quittant : le dernier envoi a quelques secondes pour partir */
static void partageFinir(void) { if (!PAR.verrou) return; for (int i = 0; i < 70; i++) { SDL_LockMutex(PAR.verrou); int o = PAR.occupe; SDL_UnlockMutex(PAR.verrou); if (!o) break; SDL_Delay(100); } }
/* oublier le partage en mémoire, sans toucher aux fichiers : un autre joueur prend la place */
static void partageOublier(void) { SDL_LockMutex(PAR.verrou); PAR.jeton[0] = 0; PAR.version = PAR.modifie = PAR.conflit = 0; PAR.essai = 0; free(PAR.envoi); PAR.envoi = NULL; free(PAR.autre); PAR.autre = NULL; SDL_UnlockMutex(PAR.verrou); }
static void partageQuitter(int dire) {
    if (!PAR.jeton[0]) return; partageFinir(); if (dire) cJSON_Delete(partageDemander("quitter", PAR.jeton, NULL, 0, 0, NULL)); char p[700]; snprintf(p, sizeof p, "%s%s", DATA_DIR, fichier("partage")); remove(p); partageOublier();
}
/* au lancement, avant de lire la partie : prendre celle du NAS si elle a avancé ailleurs */
static void partageLancer(void) {
    if (!PAR.verrou) PAR.verrou = SDL_CreateMutex(); char *t = lireDonnee(fichier("partage")); cJSON *j = t ? cJSON_Parse(t) : NULL, *r; free(t); if (!j) return; COPIE(PAR.jeton, jstr(j, "jeton", "")); PAR.version = (int)jnum(j, "version", 0); PAR.modifie = (int)jnum(j, "modifie", 0); cJSON_Delete(j);
    if (!PAR.jeton[0] || !NAS.adresse[0]) return; char *ici = lireDonnee(fichier("partie")); r = NAS.etat == NAS_HORS_LIGNE ? NULL : partageDemander("prendre", PAR.jeton, NULL, ici ? PAR.version : 0, 0, NULL);
    SDL_LockMutex(PAR.verrou); cJSON *p = cJSON_GetObjectItem(r, "partie");
    if (p && ici && PAR.modifie) conflitNoter(r); else if (p) { char *n = cJSON_Print(p); if (n && ecrireDonnee(fichier("partie"), n)) { PAR.version = (int)jnum(r, "version", 0); PAR.modifie = 0; partageEcrire(); SDL_Log("partage : la partie du NAS est prise (version %d)", PAR.version); } free(n); }
    else if (PAR.modifie && ici) { PAR.envoi = SDL_strdup(ici); if (r) partageEnvoyer(); }
    if (r && cJSON_GetObjectItem(r, "inconnu")) SDL_Log("partage : le NAS ne connaît plus cette partie"); SDL_UnlockMutex(PAR.verrou); free(ici); cJSON_Delete(r);
}
/* remet le jeu sur la partie qui vient d'arriver dans partie.json */
static void partageRelire(void) { ARME2 = -1; MN.on = Q.on = BILAN.on = SV.on = SV.fini = 0; PARTIE_LA = partieCharger(); if (PARTIE_LA && jourVerifier()) { nouveauJourDire(); matinDire(); } ventsDuJour(P.jour); herosRefaire(); aubergeEntrer(); if (ETAT == E_DESCENTE) ETAT = E_AUBERGE; }
static int partageCreer(void) {
    sauvegarder(); char *t = lireDonnee(fichier("partie")); cJSON *r = t ? partageDemander("creer", NULL, NULL, 0, 0, t) : NULL; free(t); const char *j = jstr(r, "jeton", ""); int ok = *j != 0; if (ok) { SDL_LockMutex(PAR.verrou); COPIE(PAR.jeton, j); PAR.version = (int)jnum(r, "version", 1); PAR.modifie = 0; partageEcrire(); SDL_UnlockMutex(PAR.verrou); } else message(0xffa0a0, "%s", r ? jstr(r, "erreur", "Le NAS a refusé.") : "Le NAS ne répond pas."); cJSON_Delete(r); return ok;
}
static int partageCode(char *code, size_t n) { cJSON *r = partageDemander("code", PAR.jeton, NULL, 0, 0, NULL); const char *c = jstr(r, "code", ""); snprintf(code, n, "%s", c); int ok = *c != 0; if (!ok) message(0xffa0a0, "%s", r ? jstr(r, "erreur", "Le NAS a refusé.") : "Le NAS ne répond pas."); cJSON_Delete(r); return ok; }
static int partageRejoindre(const char *code) {
    cJSON *r = partageDemander("rejoindre", NULL, code, 0, 0, NULL), *p = cJSON_GetObjectItem(r, "partie"); const char *j = jstr(r, "jeton", ""); if (!p || !*j) { message(0xffa0a0, "%s", r ? jstr(r, "erreur", "Ce code n'est pas le bon.") : "Le NAS ne répond pas."); sfx_back(); cJSON_Delete(r); return 0; }
    char *av = lireDonnee(fichier("partie")), *n = cJSON_Print(p); if (av) ecrireDonnee(fichier("partie-avant"), av); free(av); int ok = n && ecrireDonnee(fichier("partie"), n); free(n);      /* l'ancienne partie d'ici reste dans partie-avant.json */
    if (ok) { SDL_LockMutex(PAR.verrou); COPIE(PAR.jeton, j); PAR.version = (int)jnum(r, "version", 1); PAR.modifie = 0; partageEcrire(); SDL_UnlockMutex(PAR.verrou); partageRelire(); sfx_quete(); message(0xffd447, "Partie rejointe : elle suivra d'une console à l'autre."); } cJSON_Delete(r); return ok;
}
static void conflitRegler(int nas) {
    SDL_LockMutex(PAR.verrou); char *a = PAR.autre; PAR.autre = NULL; PAR.version = PAR.autreV; PAR.conflit = 0; char *ici = lireDonnee(fichier("partie")); if (nas && a) { free(PAR.envoi); PAR.envoi = NULL; if (ici) ecrireDonnee(fichier("partie-avant"), ici); ecrireDonnee(fichier("partie"), a); PAR.modifie = 0; } else { free(PAR.envoi); PAR.envoi = ici ? SDL_strdup(ici) : NULL; PAR.modifie = 1; } partageEcrire(); partageEnvoyer(); SDL_UnlockMutex(PAR.verrou); free(ici); free(a); if (nas) partageRelire();
}
static void partageQuestion(void) {
    if (PAR.jeton[0]) { question(QU_PARTAGE, "Cette partie est partagée par le NAS"); option("Donner un code à une autre console"); option("Ne plus la partager sur cette console"); option("Retour"); }
    else if (PARTIE_LA) { question(QU_PARTAGE, "La même partie sur toutes les consoles"); option("Partager la partie d'ici"); option("Rejoindre avec un code (remplace la partie d'ici)"); option("Retour"); }
    else { question(QU_PARTAGE, "La même partie sur toutes les consoles"); option("Rejoindre une partie avec un code"); option("Retour"); }
}
static void codeMontrer(void) { char c[16], t[80]; if (!partageCode(c, sizeof c)) return; snprintf(t, sizeof t, "Code : %.3s %s", c, c + 3); question(QU_CODE, t); option("À taper sur l'autre console : Partie partagée"); option("C'est noté (valable dix minutes)"); Q.sel = 1; }
static void partageRepondre(int q, int c) {
    if (q == QU_PARTAGE) { int joint = PAR.jeton[0] != 0; if (joint && c == 0) codeMontrer(); if (joint && c == 1) { partageQuitter(1); message(0xffd447, "Cette console garde sa copie, à part."); } if (!joint && PARTIE_LA && c == 0 && partageCreer()) codeMontrer(); if (!joint && c == (PARTIE_LA ? 1 : 0)) { memset(&SAISIE, 0, sizeof SAISIE); SAISIE.on = 1; } }
    if (q == QU_CONFLIT) conflitRegler(c == 0);
}
/* à chaque image : reposer la question d'un conflit quand on est tranquille à l'auberge, refaire un envoi raté */
static void partageMaj(void) {
    if (!PAR.jeton[0] || !PAR.verrou) return; SDL_LockMutex(PAR.verrou); int conf = PAR.conflit; if (!conf && PAR.envoi && !PAR.occupe && SDL_TICKS_PASSED(SDL_GetTicks(), PAR.essai)) partageEnvoyer(); int niv = 0, po = 0; if (conf && PAR.autre) { cJSON *j = cJSON_Parse(PAR.autre); niv = (int)jnum(j, "niveau", 1); po = (int)jnum(j, "po", 0); cJSON_Delete(j); } SDL_UnlockMutex(PAR.verrou);
    if (conf && ETAT == E_AUBERGE && !Q.on && !MN.on && !BILAN.on && !SV.on && !SV.fini) { question(QU_CONFLIT, "La partie a aussi avancé sur une autre console"); option("Prendre l'autre : niveau %d, %d or", niv, po); option("Garder celle d'ici : niveau %d, %d or", P.niveau, P.po); }
}
static void saisieDessiner(void) {
    static const char *T[12] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "Effacer", "0", "Annuler"}; float w = X_(420), h = X_(430), x = (ECR_L - w) / 2, y = (ECR_H - h) / 2; rect(0, 0, ECR_L, ECR_H, C4(0x000000, .45f)); parchemin(x, y, w, h); texteC("Le code donné par l'autre console", ECR_L / 2.f, y + X_(20), X_(20), C4(ENCRE, 1));
    for (int i = 0; i < 6; i++) { float cx = x + X_(48) + i * X_(54) + (i > 2 ? X_(12) : 0); rectR(cx, y + X_(58), X_(44), X_(54), X_(10), C4(i == SAISIE.n ? 0xf3cf87 : 0xf6e6c6, 1)); if (i < SAISIE.n) { char c[2] = {SAISIE.ch[i], 0}; texteC(c, cx + X_(22), y + X_(66), X_(32), C4(ENCRE, 1)); } }
    if (IN.haut) SAISIE.sel = (SAISIE.sel + 9) % 12, sfx_move(); if (IN.bas) SAISIE.sel = (SAISIE.sel + 3) % 12, sfx_move(); if (IN.gauche) SAISIE.sel = SAISIE.sel / 3 * 3 + (SAISIE.sel + 2) % 3, sfx_move(); if (IN.droite) SAISIE.sel = SAISIE.sel / 3 * 3 + (SAISIE.sel + 1) % 3, sfx_move();
    int c = IN.a ? SAISIE.sel : -1; for (int i = 0; i < 12; i++) if (bouton(T[i], x + X_(30) + (i % 3) * X_(124), y + X_(132) + (i / 3) * X_(70), X_(112), X_(56), i == 11 ? 0x7a4f2c : i == 9 ? 0x9a6a1c : 0xb98452, i == SAISIE.sel)) c = i; if (IN.b) c = SAISIE.n ? 9 : 11; IN.a = IN.b = IN.tap = 0;
    if (c < 0) return; if (c == 11) { SAISIE.on = 0; sfx_back(); return; } if (c == 9) { if (SAISIE.n) SAISIE.n--; sfx_back(); return; } SAISIE.ch[SAISIE.n++] = T[c][0]; sfx_ok(); if (SAISIE.n == 6) { SAISIE.ch[6] = 0; if (partageRejoindre(SAISIE.ch)) SAISIE.on = 0; else SAISIE.n = 0; }
}
