/* classement.h — le défi du jour : la première descente du jour, depuis l'étage 1, est la même pour tout le monde. Son résultat (étage atteint, puis monstres
   vaincus, puis temps) part au NAS (serveur.py, /api/classement), qui rend le classement du jour. NAS éteint : le résultat attend dans la partie.
   Personne ne tape de nom : on se présente par l'enseigne de son auberge, composée avec les mots d'auberge.json (« enseignes »). */
#pragma once
#define DEFI_LIGNES 10
static struct {
    SDL_mutex *verrou; SDL_Thread *fil; int occupe, pret, envoi; char *reponse, *corps;      /* sous le verrou, sauf fil */
    int recu, rate, jour, total, rang, n; struct { char nom[48]; int etage, tues, temps, moi; } l[DEFI_LIGNES]; char hier[48]; int hierEtage; Uint32 essai;
} DEFI;
static float DEFI_T; static int DEFI_ON;      /* la descente en cours compte pour le défi */
static void enseigneTirer(unsigned r) { if (!ENS.nd || !ENS.nf) return; char av[48]; COPIE(av, P.enseigne); for (int k = 0; k < 8; k++) { snprintf(P.enseigne, sizeof P.enseigne, "%s %s", ENS.d[djEntre(&r, 0, ENS.nd - 1)], ENS.f[djEntre(&r, 0, ENS.nf - 1)]); if (strcmp(av, P.enseigne)) break; } }
static void defiIdentite(void) {
    if (!P.enseigne[0]) enseigneTirer(djHacher(P.id + 91u)); if (P.defiCle[0]) return; unsigned r = djHacher((unsigned)time(NULL) ^ P.id * 2654435761u), s = djHacher((unsigned)SDL_GetPerformanceCounter() ^ (unsigned)rand() * 40503u); snprintf(P.defiCle, sizeof P.defiCle, "%08x%08x%08x", r, s, djHacher(r ^ s ^ (unsigned)rand()));
}
/* à chaque étage et à la fin : si le jeu est fermé en pleine descente, ce qui était fait compte quand même */
static void defiNoter(void) { if (!DEFI_ON) return; P.defiJour = P.jour; P.defiEtage = ETAGE; P.defiTues = TUES; P.defiTemps = (int)DEFI_T; P.defiEnvoye = 0; }
static void defiEtage(int premier) { if (premier) { DEFI_ON = DESCENTE == 1 && ETAGE == 1 && !A_DEUX;      /* (à deux, ce serait plus facile : ça ne compte pas) */
 DEFI_T = 0; if (DEFI_ON) defiIdentite(); } defiNoter(); }
static void defiFinDescente(void) { if (!DEFI_ON) return; defiNoter(); DEFI_ON = 0; DEFI.essai = 0; message(0x9fd4ff, "Défi du jour : étage %d, %d monstres vaincus.", P.defiEtage, P.defiTues); }
static int defiFil(void *x) {
    (void)x; SDL_LockMutex(DEFI.verrou); char *c = DEFI.corps, url[320]; DEFI.corps = NULL; SDL_UnlockMutex(DEFI.verrou); snprintf(url, sizeof url, "%s/api/classement", NAS.adresse); unsigned char *r = httpRequete(url, c, NULL, 6); free(c);
    SDL_LockMutex(DEFI.verrou); free(DEFI.reponse); DEFI.reponse = (char *)r; DEFI.pret = 1; DEFI.occupe = 0; SDL_UnlockMutex(DEFI.verrou); return 0;
}
/* demande le classement ; un résultat qui attend part avec */
static void defiDemander(void) {
    if (!NAS.adresse[0]) return; if (!DEFI.verrou) DEFI.verrou = SDL_CreateMutex(); SDL_LockMutex(DEFI.verrou); int o = DEFI.occupe || DEFI.pret; SDL_UnlockMutex(DEFI.verrou); if (o) return; if (DEFI.fil) { SDL_WaitThread(DEFI.fil, NULL); DEFI.fil = NULL; }
    defiIdentite(); int po = P.defiEtage > 0 && !P.defiEnvoye; cJSON *q = cJSON_CreateObject(); cJSON_AddStringToObject(q, "action", po ? "poser" : "lire"); cJSON_AddStringToObject(q, "cle", P.defiCle); cJSON_AddNumberToObject(q, "jour", po ? P.defiJour : P.jour); if (po) { cJSON_AddStringToObject(q, "nom", P.enseigne); cJSON_AddNumberToObject(q, "etage", P.defiEtage); cJSON_AddNumberToObject(q, "tues", P.defiTues); cJSON_AddNumberToObject(q, "temps", P.defiTemps); }
    DEFI.corps = cJSON_PrintUnformatted(q); cJSON_Delete(q); DEFI.envoi = po ? P.defiJour : 0; DEFI.essai = SDL_GetTicks() + 60000; DEFI.occupe = 1; DEFI.fil = SDL_CreateThread(defiFil, "classement", NULL); if (!DEFI.fil) { DEFI.occupe = 0; free(DEFI.corps); DEFI.corps = NULL; }
}
static void defiLire(const char *t) {
    cJSON *j = t ? cJSON_Parse(t) : NULL, *x; DEFI.rate = !j || !cJSON_GetObjectItem(j, "ok"); if (DEFI.rate) { const char *e = jstr(j, "erreur", ""); if (*e) SDL_Log("classement : %s", e); if (j && cJSON_IsTrue(cJSON_GetObjectItem(j, "refus")) && DEFI.envoi == P.defiJour) P.defiEnvoye = 1; cJSON_Delete(j); return; }
    DEFI.recu = 1; DEFI.jour = (int)jnum(j, "jour", 0); DEFI.total = (int)jnum(j, "total", 0); DEFI.rang = (int)jnum(j, "rang", 0); COPIE(DEFI.hier, jstr(cJSON_GetObjectItem(j, "hier"), "nom", "")); DEFI.hierEtage = (int)jnum(cJSON_GetObjectItem(j, "hier"), "etage", 0); DEFI.n = 0;
    cJSON_ArrayForEach(x, cJSON_GetObjectItem(j, "lignes")) if (DEFI.n < DEFI_LIGNES) { int i = DEFI.n++; COPIE(DEFI.l[i].nom, jstr(x, "nom", "?")); DEFI.l[i].etage = (int)jnum(x, "etage", 0); DEFI.l[i].tues = (int)jnum(x, "tues", 0); DEFI.l[i].temps = (int)jnum(x, "temps", 0); DEFI.l[i].moi = cJSON_IsTrue(cJSON_GetObjectItem(x, "moi")); }
    if (DEFI.envoi && DEFI.envoi == P.defiJour && !P.defiEnvoye) { P.defiEnvoye = 1; if (DEFI.rang) { char r[24]; if (DEFI.rang == 1) COPIE(r, "premier"); else snprintf(r, sizeof r, "%de", DEFI.rang); message(0xffd447, "Classement du jour : %s sur %d.", r, DEFI.total); } sauvegarder(); } cJSON_Delete(j);
}
/* à chaque image : lire la réponse arrivée ; à l'auberge, envoyer ce qui attend, une fois par minute au plus */
static void defiMaj(int auberge) {
    if (DEFI.verrou) { SDL_LockMutex(DEFI.verrou); int p = DEFI.pret; char *t = DEFI.reponse; if (p) { DEFI.reponse = NULL; DEFI.pret = 0; } SDL_UnlockMutex(DEFI.verrou); if (p) { defiLire(t); free(t); } }
    if (auberge && P.defiEtage > 0 && !P.defiEnvoye && (!DEFI.essai || SDL_TICKS_PASSED(SDL_GetTicks(), DEFI.essai))) defiDemander();
}
static void defiFinir(void) { if (DEFI.fil) SDL_WaitThread(DEFI.fil, NULL); DEFI.fil = NULL; }
static void enseigneChanger(void) { enseigneTirer(djHacher((unsigned)rand() + SDL_GetTicks())); if (P.defiEtage > 0 && P.defiJour == P.jour) { P.defiEnvoye = 0; DEFI.essai = 0; } sfx_ok(); sauvegarder(); }
static const char *defiTemps(int s) { static char b[24]; if (s >= 3600) snprintf(b, sizeof b, "%d h %02d", s / 3600, s / 60 % 60); else snprintf(b, sizeof b, "%d min %02d", s / 60, s % 60); return b; }
