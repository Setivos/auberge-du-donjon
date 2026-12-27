/* donnees.h — lit les .json de contenu/ dans des tableaux (une seule fois), et tire le butin (butinTirer). Tout se modifie dans la page d'admin du serveur. */
#pragma once
#include "cJSON.h"

#define MAX_OBJ 260
#define MAX_MON 80
#define MAX_PIECE 160
#define MAX_AFF 48
#define MAX_TEINTE 48
#define MAX_REC 90
#define MAX_TABLE 140
#define MAX_LIGNE 10
#define MAX_VENT 32
enum { RA_COMMUN, RA_PEU, RA_RARE, RA_EPIQUE, RA_LEGENDE, RA_N };
enum { EM_ARME, EM_TETE, EM_CORPS, EM_PIEDS, EM_BIJOU, EM_N };
enum { FM_COUTEAU, FM_HACHOIR, FM_ROULEAU, FM_BROCHE, FM_POELE, FM_LOUCHE, FM_N };
enum { CO_NEUTRE, CO_TRANCHANT, CO_CONTONDANT, CO_PERFORANT, CO_FEU, CO_GLACE, CO_FOUDRE, CO_EAU, CO_OMBRE, CO_NATURE, CO_N };
static const char *CO_ID[CO_N] = {"neutre", "tranchant", "contondant", "perforant", "feu", "glace", "foudre", "eau", "ombre", "nature"};
static const char *CO_NOM[CO_N] = {"Neutre", "Tranchant", "Contondant", "Perforant", "Feu", "Glace", "Foudre", "Eau", "Ombre", "Nature"};
static const char *EM_ID[EM_N] = {"arme", "tete", "corps", "pieds", "bijou"}, *EM_NOM[EM_N] = {"Arme", "Tête", "Tenue", "Pieds", "Bijou"};
static const char *FM_ID[FM_N] = {"couteau", "hachoir", "rouleau", "broche", "poele", "louche"};
enum { CP_FONCEUR, CP_SAUTEUR, CP_TIREUR, CP_EMBUSQUE, CP_ESSAIM, CP_GARDIEN, CP_VOLEUR, CP_SOIGNEUR, CP_POSEUR, CP_KAMIKAZE, CP_DUELLISTE, CP_INVOCATEUR, CP_BOSS, CP_N };
static const char *CP_ID[CP_N] = {"fonceur", "sauteur", "tireur", "embusque", "essaim", "gardien", "voleur", "soigneur", "poseur", "kamikaze", "duelliste", "invocateur", "gardien-etage"};

typedef struct { char id[40], nom[48], genre[16], source[40]; int rarete, prix; } Objet;
typedef struct { char id[40], nom[48], desc[200], butin[56], biome[24]; int e0, e1, boss, cp, pv, atq, def, xp, element, faible; float vit, taille; V3 c1, c2; cJSON *formes; char squelette[24], tx[2][16]; } MonstreT;
typedef struct { char id[40], nom[48], trait[120], pouvoir[20]; int em, fam, niv, atq, def, val, coup; int teinte[3]; char zone[3][16]; } Piece;
typedef struct { char id[24], nom[32], effet[24]; int sur, min, max; } Affixe;
typedef struct { char id[24], nom[32], obt[40]; V3 c; } Teinte;
typedef struct { char id[40], nom[48], effet[24]; int ing[5], qte[5], n, etoiles, prix, val, gouts, geste, secrete; char fete[24]; } Recette;      /* gouts : un bit par GOUT_ID ; geste : CU_…, −1 aucun ; secrete : seul un client fidèle l'apprend */
typedef struct { int objet, equip, min, max, coup, niveau, rarMin, rare; float chance; } LigneB;     /* coup : −1 toujours ; equip : tirer une pièce */
typedef struct { char id[56], nom[48]; int or0, or1, n; LigneB l[MAX_LIGNE]; } TableB;
typedef struct { char id[24], nom[40], effet[90]; } Vent;
typedef struct { char id[24], nom[40], danger[60]; int e0, e1; V3 c[3]; } Biome;
typedef struct { char id[24], nom[32]; V3 c; float poids, puis; int affixes; } Rarete;
typedef struct { char id[24], nom[32]; int p[3], v2, v3; char k2[20], k3[20], t2[60], t3[60]; } Panoplie;
typedef struct { char id[24], nom[40], effet[60]; int prix; } Travaux;
typedef struct { char id[24], nom[40], effet[90], travaux[24], motif[16]; int prix, renom, nuit, royal; V3 c[2]; } Chambre;      /* prix 0 : ouverte avec ses travaux ; nuit : ce que paie un client */
#define MAX_CHA 8
static Chambre CHA[MAX_CHA]; static int NCHA; static struct { int clients, soin, trouvaille; } CHR; static struct { int secondes, lever, coucher, repas, gardes; } RJ;      /* RJ : la journée ; secondes réelles pour une heure, heures du lever et du coucher ; repas : ce que paie un repas hors service, en % du prix ; gardes : les plats qu'on garde pour le service à venir */
/* ce que les clients aiment, et le service (cuisine) */
#define NGOUT 7
static const char *GOUT_ID[NGOUT] = {"simple", "sucre", "viande", "mer", "epice", "ombre", "raffine"}, *GOUT_NOM[NGOUT] = {"simple", "sucré", "viande", "mer", "épicé", "ombre", "raffiné"};
enum { CU_SAISIR, CU_REMUER, CU_ASSAISONNER, CU_N }; static const char *CU_ID[CU_N] = {"saisir", "remuer", "assaisonner"};
enum { HU_DECU, HU_CONTENT, HU_AIME, HU_N }; static const char *HU_ID[HU_N] = {"decu", "content", "aime"};
enum { CA_RIEN, CA_OR, CA_RENOM, CA_OBJET, CA_EQUIP, CA_N }; static const char *CA_ID[CA_N] = {"", "or", "renom", "objet", "equipement"};
typedef struct { char id[24], nom[40], idee[160], moment[16], dit[HU_N][3][72]; int gouts, exigeant, coeurs, cadeau, cadObj, cadN, cadRar, ndit[HU_N], qMon, qCible, qN, qRec; char qDit[120]; } Client;      /* exigeant : ne vient que si la carte a ce qu'il aime ; moment : ne vient qu'à ce service ; coeurs : pour devenir fidèle ; q… : ce qu'il demande ensuite (qMon : des monstres à vaincre, sinon des objets), et la recette secrète qu'il donne */
typedef struct { char id[16], nom[32]; int debut, gouts, affluence, patience, pourboire; } Moment;
#define MAX_MOM 4
static Moment MOM[MAX_MOM]; static int NMOM;
static struct { int envie, envieMoment, jour, jourPrix, aime, geste, brule, retour, patience; } RS;
/* le décor de la salle (auberge.json : « decor ») : une sorte, une forme, trois couleurs, un effet, une ambiance (« ambiances » : un bonus à trois modèles posés, un autre à six) */
enum { DE_TABLE, DE_SIEGE, DE_TAPIS, DE_MUR, DE_LUMIERE, DE_PLANTE, DE_N }; static const char *DE_ID[DE_N] = {"table", "siege", "tapis", "mur", "lumiere", "plante"}, *DE_NOM[DE_N] = {"Tables", "Sièges", "Tapis", "Murs", "Lumières", "Plantes"};
enum { TF_RONDE, TF_NAPPE, TF_TONNEAU, TF_CHAMPIGNON, TF_MARBRE, TF_BARRE, TF_LUNE, TF_N, SF_TABOURET = 0, SF_CHAISE, SF_TONNELET, SF_CHAMPIGNON, SF_POUF, SF_FAUTEUIL, SF_N, AF_COMPTOIR = 0, AF_ALLEE, AF_ROND, AF_PEAU, AF_MOUSSE, AF_N, MF_CREPI = 0, MF_PAPIER, MF_N,
       LF_BOUGIE = 0, LF_LAMPION, LF_LAMPE, LF_BOCAL, LF_CRISTAL, LF_CHANDELIER, LF_N, VF_POT = 0, VF_TOURNESOL, VF_ARBUSTE, VF_CHAMPIGNON, VF_CORAIL, VF_LUNE, VF_N };
static const int FORME_N[DE_N] = {TF_N, SF_N, AF_N, MF_N, LF_N, VF_N};
static const char *FORME_ID[DE_N][TF_N] = {{"ronde", "nappe", "tonneau", "champignon", "marbre", "barre", "lune"}, {"tabouret", "chaise", "tonnelet", "champignon", "pouf", "fauteuil"}, {"comptoir", "allee", "rond", "peau", "mousse"}, {"crepi", "papier"}, {"bougie", "lampion", "lampe", "bocal", "cristal", "chandelier"}, {"pot", "tournesol", "arbuste", "champignon", "corail", "lune"}};
/* les cinq premiers servent dans la salle, les suivants au donjon : DF_STAT, leur nom pour st() */
enum { DF_RIEN, DF_PATIENCE, DF_POURBOIRE, DF_AFFLUENCE, DF_NUIT, DF_REPAS, DF_VIE, DF_ATTAQUE, DF_DEFENSE, DF_CRITIQUE, DF_BUTIN, DF_OR, DF_N }; static const char *DF_ID[DF_N] = {"", "patience", "pourboire", "affluence", "nuit", "repas", "vie", "attaque", "defense", "critique", "butin", "or"}, *DF_STAT[DF_N] = {NULL, NULL, "pourboire%", NULL, NULL, NULL, "pv%", "atq%", "def%", "critique%", "chance-butin%", "or%"};
#define MAX_DEC 64
#define MAX_AMB 12
typedef struct { char id[24], nom[40], motif[16]; int sorte, forme, prix, renom, effet, val, amb; V3 c[3]; } Decor;      /* amb : son ambiance (−1 : aucune) */
typedef struct { char id[24], nom[40]; int effet[2], val[2]; V3 c; } Ambi;      /* à trois modèles, puis à six */
static const int AMB_SEUIL[2] = {3, 6}; static Ambi AMB[MAX_AMB]; static int NAMB;
static Decor DEC[MAX_DEC]; static int NDEC;
/* le potager : ce qui s'y plante ; quand : 0 toujours, 1 le jour, 2 la nuit */
#define MAX_POT 8
#define MAX_CUL 24
enum { PF_RACINE, PF_FEUILLES, PF_BULBE, PF_CHAMPIGNON, PF_FRUITS, PF_GRIMPANTE, PF_N }; static const char *PF_ID[PF_N] = {"racine", "feuilles", "bulbe", "champignon", "fruits", "grimpante"}, *QUAND_ID[3] = {"toujours", "jour", "nuit"};
typedef struct { int objet, min, max, heures, prix, quand, forme; V3 c; } Culture;
static Culture CUL[MAX_CUL]; static int NCUL; /* les fêtes : du 15 décembre (1215) au 5 janvier (0105) ; l'invité a trois phrases : ravi, servi, déçu */
enum { FD_SAPIN, FD_CITROUILLE, FD_LAMPIONS, FD_N }; static const char *FD_ID[FD_N] = {"sapin", "citrouille", "lampions"};
typedef struct { char id[24], nom[32], annonce[100], invite[40], dit[3][72]; int d0, d1, decor, affluence, invites, prime; V3 c[3]; } Fete;
static Fete FET[8]; static int NFET;
static struct { char d[24][24], f[32][24]; int nd, nf; } ENS;      /* les mots des enseignes (classement.h) */
static struct { int repas, force, cadence; } RA;      /* les monstres alliés : repas pour s'en faire un ami, force (% de l'attaque du héros), centièmes de seconde entre deux coups */
static struct { int parcelles, eau, jour0, jour1; } POT;
typedef struct { char id[24], nom[32], metier[24], idee[120], effet[90], travaux[24]; int prix, renom, etage, val, talVal; float parNiv; char talNom[32], talTexte[90]; } Employe;      /* renom, etage (record), travaux : ce qu'il demande pour venir ; parNiv : ce que gagne val à chaque niveau ; tal… : son talent */
/* ce qui surprend et ce qui progresse (nouveautes.h) : auberge.json, reglages_evenements et reglages_equipe */
static struct { int banqTous, banqDelai, banqRenom, banqGain, marchand, marchandRec, marchandDec, critique, critGain, surprise, niv[4], talent; } RE;

static Objet OBJ[MAX_OBJ]; static int NOBJ;       static MonstreT MON[MAX_MON]; static int NMON;
static Piece PIE[MAX_PIECE]; static int NPIE;     static Affixe AFF[MAX_AFF]; static int NAFF;
static Teinte TEI[MAX_TEINTE]; static int NTEI;   static Recette REC[MAX_REC]; static int NREC;
static TableB TAB[MAX_TABLE]; static int NTAB;    static Vent VEN[MAX_VENT]; static int NVEN;
static Biome BIO[8]; static int NBIO;             static Rarete RAR[RA_N];
static Panoplie PAN[12]; static int NPAN;         static Travaux TRA[20]; static int NTRA; static Client CLI[16]; static int NCLI; static Employe EMP[12]; static int NEMP;
static struct { float cadence, portee, degats; } FAM[FM_N];
static struct { float mVente, mXp, mOr, mPv, mAtq, mPvE, mAtqE, defMoitie, faible, crit, critBase, invul; int pvBase, pvNiv, portees, sac, pitie, sacPerdu, heure, etages, sMin, sMax, ventsN, sp[5]; float duoPv, duoRelever, duoVie; } RG;

static cJSON *lireJSON(const char *nom) { char *t = lireContenu(nom, NULL); cJSON *j = t ? cJSON_Parse(t) : NULL; if (!j) SDL_Log("contenu illisible : %s", nom); free(t); return j; }
static const char *jstr(const cJSON *o, const char *k, const char *def) { const char *s = cJSON_GetStringValue(cJSON_GetObjectItem((cJSON *)o, k)); return s ? s : def; }
/* en double : un jour (20261227) ne tient pas dans un float, qui n'a que les nombres pairs à cette taille */
static double jnum(const cJSON *o, const char *k, double def) { cJSON *v = cJSON_GetObjectItem((cJSON *)o, k); return cJSON_IsNumber(v) ? v->valuedouble : def; }
static int dansListe(const char *s, const char **l, int n, int def) { for (int i = 0; s && i < n; i++) if (!strcmp(s, l[i])) return i; return def; }
#define COPIE(d, s) snprintf(d, sizeof(d), "%s", s)
static int objetDe(const char *id) { for (int i = 0; id && i < NOBJ; i++) if (!strcmp(OBJ[i].id, id)) return i; return -1; }
static int pieceDe(const char *id) { for (int i = 0; id && i < NPIE; i++) if (!strcmp(PIE[i].id, id)) return i; return -1; }
static int teinteDe(const char *id) { for (int i = 0; id && i < NTEI; i++) if (!strcmp(TEI[i].id, id)) return i; return -1; }
static int monstreDe(const char *id) { for (int i = 0; id && i < NMON; i++) if (!strcmp(MON[i].id, id)) return i; return -1; }
static int tableDe(const char *id) { for (int i = 0; id && i < NTAB; i++) if (!strcmp(TAB[i].id, id)) return i; return -1; }
static int recetteDe(const char *id) { for (int i = 0; id && i < NREC; i++) if (!strcmp(REC[i].id, id)) return i; return -1; }
static int affixeDe(const char *id) { for (int i = 0; id && i < NAFF; i++) if (!strcmp(AFF[i].id, id)) return i; return -1; }
static int rareteDe(const char *id) { static const char *R[RA_N] = {"commun", "peu-commun", "rare", "epique", "legendaire"}; return dansListe(id, R, RA_N, 0); }
/* un contenu du NAS d'avant les goûts : ce qui lui manque se prend dans celui du jeu, article par article, sans rien remplacer */
static void completer(cJSON *j, const char *fichier, const char *liste) {
    if (!CONTENU_NAS) return; CONTENU_NAS = 0; cJSON *k = lireJSON(fichier), *a, *b, *x; CONTENU_NAS = 1; static const char *HAUT_[] = {"moments", "reglages_service", "reglages_equipe", "reglages_evenements", "decor", "ambiances", "potager", "reglages_allies", "fetes", "enseignes"};
    for (int i = 0; i < (int)(sizeof HAUT_ / sizeof *HAUT_) && strcmp(liste, "recettes"); i++) if ((x = cJSON_GetObjectItem(k, HAUT_[i])) && !cJSON_GetObjectItem(j, HAUT_[i])) cJSON_AddItemToObject(j, HAUT_[i], cJSON_Duplicate(x, 1));
    cJSON_ArrayForEach(a, cJSON_GetObjectItem(k, liste)) cJSON_ArrayForEach(b, cJSON_GetObjectItem(j, liste)) if (!strcmp(jstr(a, "id", "?"), jstr(b, "id", "")) && (strcmp(liste, "employes") || cJSON_GetObjectItem(b, "effet"))) cJSON_ArrayForEach(x, a) if (!cJSON_GetObjectItem(b, x->string)) cJSON_AddItemToObject(b, x->string, cJSON_Duplicate(x, 1));
    if (!strcmp(liste, "recettes")) { int n = 0; cJSON_ArrayForEach(b, cJSON_GetObjectItem(j, liste)) n += cJSON_IsTrue(cJSON_GetObjectItem(b, "secrete")); if (!n) cJSON_ArrayForEach(a, cJSON_GetObjectItem(k, liste)) if (cJSON_IsTrue(cJSON_GetObjectItem(a, "secrete"))) cJSON_AddItemToArray(cJSON_GetObjectItem(j, liste), cJSON_Duplicate(a, 1)); }      /* un NAS d'avant les recettes secrètes */
    cJSON_Delete(k);
}
/* un contenu du NAS d'avant un ajout du jeu : ce qui est marqué « depuis » une version plus récente que la sienne s'ajoute. Rend le nombre d'étages ajoutés. */
static int ajouter(cJSON *j, const char *fichier, const char *liste) {
    if (!CONTENU_NAS || !j) return 0; CONTENU_NAS = 0; cJSON *k = lireJSON(fichier), *a, *b; CONTENU_NAS = 1; double v = jnum(j, "version", 0); cJSON *l = cJSON_GetObjectItem(j, liste); int n = 0;
    cJSON_ArrayForEach(a, cJSON_GetObjectItem(k, liste)) { if (jnum(a, "depuis", 0) <= v) continue; int la = 0; if (cJSON_IsObject(l)) { if (!cJSON_GetObjectItem(l, a->string)) cJSON_AddItemToObject(l, a->string, cJSON_Duplicate(a, 1)); continue; }
        cJSON_ArrayForEach(b, l) la |= !strcmp(jstr(a, "id", "?"), jstr(b, "id", "")); if (la) continue; cJSON_AddItemToArray(l, cJSON_Duplicate(a, 1)); cJSON *e = cJSON_GetObjectItem(a, "etages"); if (cJSON_GetArraySize(e) == 2) n += cJSON_GetArrayItem(e, 1)->valueint - cJSON_GetArrayItem(e, 0)->valueint + 1; }
    cJSON_Delete(k); return n;
}
static int goutsLire(const cJSON *o) { int m = 0; cJSON *g; cJSON_ArrayForEach(g, cJSON_GetObjectItem((cJSON *)o, "gouts")) { int i = dansListe(cJSON_GetStringValue(g), GOUT_ID, NGOUT, -1); if (i >= 0) m |= 1 << i; } return m; }
#define LISTE(j, cle) cJSON *x; cJSON_ArrayForEach(x, cJSON_GetObjectItem(j, cle))

static int donneesCharger(void) {
    NOBJ = NMON = NPIE = NAFF = NTEI = NREC = NTAB = NVEN = NBIO = NPAN = NTRA = NCLI = NEMP = NCHA = NMOM = NDEC = NAMB = NCUL = NFET = 0;
    cJSON *j = lireJSON("regles.json"); if (!j) return 0;
    RG.defMoitie = jnum(j, "def_moitie", 60); RG.faible = jnum(j, "faiblesse", 1.5f); RG.crit = jnum(j, "critique", 1.75f); RG.critBase = jnum(j, "critique_base", 5); RG.invul = jnum(j, "roulade_invulnerable", .28f);
    RG.mOr = jnum(j, "or", 1); RG.mVente = jnum(j, "revente", 1); RG.mXp = jnum(j, "experience", 1); RG.mPv = jnum(j, "monstres_pv", 1); RG.mAtq = jnum(j, "monstres_atq", 1); RG.mPvE = jnum(j, "monstres_pv_par_etage", 0); RG.mAtqE = jnum(j, "monstres_atq_par_etage", 0); RG.pvBase = (int)jnum(j, "pv_base", 100); RG.pvNiv = (int)jnum(j, "pv_par_niveau", 12); RG.sac = (int)jnum(j, "sac_depart", 16); RG.duoPv = fmaxf(.1f, jnum(j, "duo_monstres_pv", 1.6f)); RG.duoRelever = jnum(j, "duo_relever_secondes", 2.5f); RG.duoVie = jnum(j, "duo_relever_vie", 30); cJSON_Delete(j);
    j = lireJSON("objets.json"); ajouter(j, "objets.json", "objets"); { LISTE(j, "objets") if (NOBJ < MAX_OBJ) { Objet *o = &OBJ[NOBJ++]; COPIE(o->id, jstr(x, "id", "?")); COPIE(o->nom, jstr(x, "nom", "?")); COPIE(o->genre, jstr(x, "genre", "")); COPIE(o->source, jstr(x, "source", "")); o->prix = (int)jnum(x, "prix", 1); o->rarete = rareteDe(jstr(x, "rarete", "")); } } cJSON_Delete(j);
    j = lireJSON("biomes.json"); int plus = ajouter(j, "biomes.json", "biomes"); { LISTE(j, "biomes") if (NBIO < 8) { Biome *b = &BIO[NBIO++]; COPIE(b->id, jstr(x, "id", "")); COPIE(b->nom, jstr(x, "nom", "")); COPIE(b->danger, jstr(x, "danger", "")); cJSON *e = cJSON_GetObjectItem(x, "etages"), *c = cJSON_GetObjectItem(x, "couleurs");
        b->e0 = cJSON_GetArrayItem(e, 0)->valueint; b->e1 = cJSON_GetArrayItem(e, 1)->valueint; for (int k = 0; k < 3; k++) b->c[k] = couleurHex(cJSON_GetStringValue(cJSON_GetArrayItem(c, k))); } } cJSON_Delete(j);
    j = lireJSON("equipement.json"); ajouter(j, "equipement.json", "teintes");
    { LISTE(j, "teintes") if (NTEI < MAX_TEINTE) { Teinte *t = &TEI[NTEI++]; COPIE(t->id, jstr(x, "id", "")); COPIE(t->nom, jstr(x, "nom", "")); COPIE(t->obt, jstr(x, "obtention", "")); t->c = couleurHex(jstr(x, "couleur", "#888888")); } }
    { LISTE(j, "affixes") if (NAFF < MAX_AFF) { Affixe *a = &AFF[NAFF++]; COPIE(a->id, jstr(x, "id", "")); COPIE(a->nom, jstr(x, "nom", "")); COPIE(a->effet, jstr(x, "effet", "")); a->min = (int)jnum(x, "min", 1); a->max = (int)jnum(x, "max", 1); a->sur = 0; cJSON *s; cJSON_ArrayForEach(s, cJSON_GetObjectItem(x, "sur")) a->sur |= 1 << dansListe(s->valuestring, EM_ID, EM_N, 0); } }
    { LISTE(j, "pieces") if (NPIE < MAX_PIECE) { Piece *p = &PIE[NPIE++]; COPIE(p->id, jstr(x, "id", "")); COPIE(p->nom, jstr(x, "nom", "")); COPIE(p->trait, jstr(x, "trait", "")); COPIE(p->pouvoir, jstr(x, "pouvoir", "")); p->val = (int)jnum(x, "valeur", 0); p->em = dansListe(jstr(x, "emplacement", ""), EM_ID, EM_N, 0); p->fam = dansListe(jstr(x, "famille", ""), FM_ID, FM_N, -1);
        p->niv = (int)jnum(x, "niveau", 1); p->atq = (int)jnum(x, "atq", 0); p->def = (int)jnum(x, "def", 0); p->coup = dansListe(jstr(x, "coup", ""), CO_ID, CO_N, 0);
        for (int k = 0; k < 3; k++) { p->teinte[k] = teinteDe(cJSON_GetStringValue(cJSON_GetArrayItem(cJSON_GetObjectItem(x, "teintes"), k))); if (p->teinte[k] < 0) p->teinte[k] = 0; const char *z = cJSON_GetStringValue(cJSON_GetArrayItem(cJSON_GetObjectItem(x, "zones"), k)); COPIE(p->zone[k], z ? z : ""); } } }
    { LISTE(j, "panoplies") if (NPAN < 12) { Panoplie *p = &PAN[NPAN++]; COPIE(p->id, jstr(x, "id", "")); COPIE(p->nom, jstr(x, "nom", "")); for (int k = 0; k < 3; k++) p->p[k] = pieceDe(cJSON_GetStringValue(cJSON_GetArrayItem(cJSON_GetObjectItem(x, "pieces"), k)));
        cJSON *a = cJSON_GetObjectItem(x, "bonus2"), *b = cJSON_GetObjectItem(x, "bonus3"); COPIE(p->k2, jstr(a, "pouvoir", "")); p->v2 = (int)jnum(a, "valeur", 0); COPIE(p->t2, jstr(a, "texte", "")); COPIE(p->k3, jstr(b, "pouvoir", "")); p->v3 = (int)jnum(b, "valeur", 0); COPIE(p->t3, jstr(b, "texte", "")); } }
    for (int k = 0; k < FM_N; k++) { cJSON *f = cJSON_GetObjectItem(cJSON_GetObjectItem(j, "familles"), FM_ID[k]); FAM[k].cadence = jnum(f, "cadence", 1.5f); FAM[k].portee = jnum(f, "portee", 1.4f); FAM[k].degats = jnum(f, "degats", .8f); }
    cJSON_Delete(j);
    static cJSON *JM; JM = lireJSON("monstres.json"); ajouter(JM, "monstres.json", "monstres");      /* gardé : les formes des modèles */
    { LISTE(JM, "monstres") if (NMON < MAX_MON) { MonstreT *m = &MON[NMON++]; COPIE(m->id, jstr(x, "id", "")); COPIE(m->nom, jstr(x, "nom", "")); COPIE(m->squelette, jstr(x, "squelette", "")); { cJSON *tx = cJSON_GetObjectItem(x, "textures"); for (int k = 0; k < 2; k++) { cJSON *q = cJSON_GetArrayItem(tx, k); COPIE(m->tx[k], cJSON_IsString(q) ? q->valuestring : ""); } } COPIE(m->desc, jstr(x, "description", "")); COPIE(m->butin, jstr(x, "butin", "")); COPIE(m->biome, jstr(x, "biome", ""));
        cJSON *e = cJSON_GetObjectItem(x, "etages"), *c = cJSON_GetObjectItem(x, "couleurs"); m->e0 = cJSON_GetArrayItem(e, 0)->valueint; m->e1 = cJSON_GetArrayItem(e, 1)->valueint; m->boss = cJSON_IsTrue(cJSON_GetObjectItem(x, "gardien"));
        m->cp = dansListe(jstr(x, "comportement", ""), CP_ID, CP_N, 0); m->pv = (int)jnum(x, "pv", 20); m->atq = (int)jnum(x, "atq", 5); m->def = (int)jnum(x, "def", 0); m->vit = jnum(x, "vitesse", 2); m->taille = jnum(x, "taille", 1); m->xp = (int)jnum(x, "xp", 5);
        m->element = dansListe(jstr(x, "element", ""), CO_ID, CO_N, 0); m->faible = dansListe(jstr(x, "faiblesse", ""), CO_ID, CO_N, 0); m->c1 = couleurHex(cJSON_GetStringValue(cJSON_GetArrayItem(c, 0))); m->c2 = couleurHex(cJSON_GetStringValue(cJSON_GetArrayItem(c, 1))); m->formes = cJSON_GetObjectItem(x, "formes"); } }
    j = lireJSON("recettes.json"); ajouter(j, "recettes.json", "recettes"); completer(j, "recettes.json", "recettes"); { LISTE(j, "recettes") if (NREC < MAX_REC) { Recette *r = &REC[NREC++]; COPIE(r->id, jstr(x, "id", "")); COPIE(r->nom, jstr(x, "nom", "")); r->prix = (int)jnum(x, "prix", 5); r->etoiles = (int)jnum(x, "etoiles", 1); r->gouts = goutsLire(x); r->geste = dansListe(jstr(x, "geste", ""), CU_ID, CU_N, -1); r->secrete = cJSON_IsTrue(cJSON_GetObjectItem(x, "secrete")); COPIE(r->fete, jstr(x, "fete", "")); cJSON *b = cJSON_GetObjectItem(x, "bonus"); COPIE(r->effet, jstr(b, "effet", "")); r->val = (int)jnum(b, "valeur", 0);
        cJSON *q; cJSON_ArrayForEach(q, cJSON_GetObjectItem(x, "ingredients")) { int o = objetDe(q->string); if (o >= 0 && r->n < 5) { r->ing[r->n] = o; r->qte[r->n++] = q->valueint; } } } } cJSON_Delete(j);
    j = lireJSON("butin.json"); ajouter(j, "butin.json", "tables"); RG.pitie = (int)jnum(j, "pitie", 18);
    { int k = 0; LISTE(j, "raretes") if (k < RA_N) { Rarete *r = &RAR[k++]; COPIE(r->id, jstr(x, "id", "")); COPIE(r->nom, jstr(x, "nom", "")); r->c = couleurHex(jstr(x, "couleur", "#ffffff")); r->poids = jnum(x, "poids", 1); r->puis = jnum(x, "puissance", 1); r->affixes = (int)jnum(x, "affixes", 0); } }
    { LISTE(j, "tables") if (NTAB < MAX_TABLE) { TableB *t = &TAB[NTAB++]; COPIE(t->id, x->string); COPIE(t->nom, jstr(x, "nom", "")); cJSON *o = cJSON_GetObjectItem(x, "or"), *q; t->or0 = o ? cJSON_GetArrayItem(o, 0)->valueint : 0; t->or1 = o ? cJSON_GetArrayItem(o, 1)->valueint : 0;
        cJSON_ArrayForEach(q, cJSON_GetObjectItem(x, "lignes")) if (t->n < MAX_LIGNE) { LigneB *l = &t->l[t->n]; l->equip = !strcmp(jstr(q, "tirage", ""), "equipement"); l->objet = objetDe(jstr(q, "objet", "")); if (!l->equip && l->objet < 0) { SDL_Log("butin %s : objet inconnu %s", t->id, jstr(q, "objet", "?")); continue; }
            l->chance = jnum(q, "chance", 0); l->min = (int)jnum(q, "min", 1); l->max = (int)jnum(q, "max", 1); l->niveau = (int)jnum(q, "niveau", 0); l->rarMin = rareteDe(jstr(q, "rarete_min", "commun")); l->rare = cJSON_IsTrue(cJSON_GetObjectItem(q, "rare")); const char *c = jstr(cJSON_GetObjectItem(q, "si"), "coup", NULL); l->coup = c ? dansListe(c, CO_ID, CO_N, -1) : -1; t->n++; } } } cJSON_Delete(j);
    j = lireJSON("donjon.json"); RG.heure = (int)jnum(j, "heure_nouveau", 5); RG.etages = (int)jnum(j, "etages", 25); if (plus && RG.etages == BIO[NBIO - 1].e0 - 1) RG.etages = BIO[NBIO - 1].e1; RG.ventsN = (int)jnum(j, "vents_par_jour", 2); RG.sacPerdu = (int)jnum(j, "sac_perdu", 50); { cJSON *s = cJSON_GetObjectItem(j, "salles"); RG.sMin = s ? cJSON_GetArrayItem(s, 0)->valueint : 7; RG.sMax = s ? cJSON_GetArrayItem(s, 1)->valueint : 12; }
    { int k = 0; LISTE(j, "salles_speciales") if (k < 5) RG.sp[k++] = (int)jnum(x, "chance", 0); } { LISTE(j, "vents") if (NVEN < MAX_VENT) { Vent *v = &VEN[NVEN++]; COPIE(v->id, jstr(x, "id", "")); COPIE(v->nom, jstr(x, "nom", "")); COPIE(v->effet, jstr(x, "effet", "")); } } cJSON_Delete(j);
    j = lireJSON("auberge.json"); completer(j, "auberge.json", "clients"); completer(j, "auberge.json", "employes"); completer(j, "auberge.json", "decor"); ajouter(j, "auberge.json", "decor"); { LISTE(j, "ameliorations") if (NTRA < 20) { Travaux *t = &TRA[NTRA++]; COPIE(t->id, jstr(x, "id", "")); COPIE(t->nom, jstr(x, "nom", "")); COPIE(t->effet, jstr(x, "effet", "")); t->prix = (int)jnum(x, "prix", 0); } }
    { LISTE(j, "clients") if (NCLI < 16) { Client *c = &CLI[NCLI++]; COPIE(c->id, jstr(x, "id", "")); COPIE(c->nom, jstr(x, "nom", "")); COPIE(c->idee, jstr(x, "idee", "")); COPIE(c->moment, jstr(x, "moment", "")); c->gouts = goutsLire(x); c->exigeant = cJSON_IsTrue(cJSON_GetObjectItem(x, "exigeant")); c->coeurs = (int)jnum(x, "coeurs", 0);
        cJSON *q = cJSON_GetObjectItem(x, "cadeau"), *p = cJSON_GetObjectItem(x, "phrases"); c->cadeau = dansListe(jstr(q, "sorte", ""), CA_ID, CA_N, 0); c->cadObj = objetDe(jstr(q, "objet", "")); c->cadN = (int)jnum(q, "nombre", 1); c->cadRar = rareteDe(jstr(q, "rarete", "")); if (c->cadeau == CA_OBJET && c->cadObj < 0) c->cadeau = CA_RIEN;
        q = cJSON_GetObjectItem(x, "quete"); c->qMon = !strcmp(jstr(q, "sorte", ""), "monstre"); c->qCible = c->qMon ? monstreDe(jstr(q, "cible", "")) : objetDe(jstr(q, "cible", "")); c->qRec = recetteDe(jstr(q, "recette", "")); c->qN = c->qCible < 0 ? 0 : (int)jnum(q, "nombre", 0); COPIE(c->qDit, jstr(q, "phrase", ""));
        for (int h = 0; h < HU_N; h++) { cJSON *t; c->ndit[h] = 0; cJSON_ArrayForEach(t, cJSON_GetObjectItem(p, HU_ID[h])) if (c->ndit[h] < 3 && cJSON_IsString(t)) COPIE(c->dit[h][c->ndit[h]++], t->valuestring); } } }
    { LISTE(j, "moments") if (NMOM < MAX_MOM) { Moment *m = &MOM[NMOM++]; COPIE(m->id, jstr(x, "id", "")); COPIE(m->nom, jstr(x, "nom", "")); m->debut = (int)jnum(x, "debut", 0); m->gouts = goutsLire(x); m->affluence = (int)clampf(jnum(x, "affluence", 0), -80, 200); m->patience = (int)clampf(jnum(x, "patience", 0), -80, 200); m->pourboire = (int)jnum(x, "pourboire", 0); } }
    { cJSON *r = cJSON_GetObjectItem(j, "reglages_service"); RS.envie = (int)jnum(r, "envie_gout", 0); RS.envieMoment = (int)jnum(r, "envie_moment", 0); RS.jour = (int)jnum(r, "plat_du_jour_demande", 0); RS.jourPrix = (int)jnum(r, "plat_du_jour_prix", 0); RS.aime = (int)jnum(r, "pourboire_aime", 0); RS.geste = (int)jnum(r, "pourboire_geste", 0); RS.brule = (int)jnum(r, "brule_apres", 0); RS.retour = (int)jnum(r, "fidele_retour", 0); RS.patience = (int)jnum(r, "fidele_patience", 0); }
    { LISTE(j, "chambres") if (NCHA < MAX_CHA) { Chambre *c = &CHA[NCHA++]; COPIE(c->id, jstr(x, "id", "")); COPIE(c->nom, jstr(x, "nom", "")); COPIE(c->effet, jstr(x, "effet", "")); COPIE(c->travaux, jstr(x, "travaux", "")); c->prix = (int)jnum(x, "prix", 0); c->renom = (int)jnum(x, "renom", 0); c->nuit = (int)jnum(x, "nuit", 0); COPIE(c->motif, jstr(x, "motif", "fleurs")); c->royal = NCHA == MAX_CHA; for (int k = 0; k < 2; k++) { const char *h = cJSON_GetStringValue(cJSON_GetArrayItem(cJSON_GetObjectItem(x, "couleurs"), k)); c->c[k] = couleurHex(h ? h : k ? "#fff4dc" : "#c8283c"); } } }
    { cJSON *r = cJSON_GetObjectItem(j, "reglages_chambres"); CHR.clients = (int)jnum(r, "clients", 50); CHR.soin = (int)jnum(r, "soin", 0); CHR.trouvaille = (int)jnum(r, "trouvaille", 0); }
    { cJSON *r = cJSON_GetObjectItem(j, "reglages_journee"); RJ.secondes = (int)clampf(jnum(r, "secondes_par_heure", 30), 5, 600); RJ.lever = (int)clampf(jnum(r, "lever", 7), 5, 11); RJ.coucher = (int)clampf(jnum(r, "coucher", 22), 18, 23); RJ.repas = (int)clampf(jnum(r, "repas_prix", 100), 0, 300); RJ.gardes = (int)clampf(jnum(r, "plats_gardes", 20), 0, 99); }
    { LISTE(j, "fetes") if (NFET < 8) { Fete *f = &FET[NFET++]; memset(f, 0, sizeof *f); COPIE(f->id, jstr(x, "id", "")); COPIE(f->nom, jstr(x, "nom", "")); COPIE(f->annonce, jstr(x, "annonce", "")); COPIE(f->invite, jstr(x, "invite", "")); int m = 0, d = 0; if (sscanf(jstr(x, "du", ""), "%d-%d", &m, &d) == 2) f->d0 = m * 100 + d; if (sscanf(jstr(x, "au", ""), "%d-%d", &m, &d) == 2) f->d1 = m * 100 + d;
        f->decor = dansListe(jstr(x, "decor", ""), FD_ID, FD_N, 0); f->affluence = (int)clampf(jnum(x, "affluence", 0), 0, 200); f->invites = (int)clampf(jnum(x, "invites", 0), 0, 100); f->prime = (int)clampf(jnum(x, "prime", 0), 0, 500); for (int k = 0; k < 3; k++) { const char *q = cJSON_GetStringValue(cJSON_GetArrayItem(cJSON_GetObjectItem(x, "phrases"), k)), *h = cJSON_GetStringValue(cJSON_GetArrayItem(cJSON_GetObjectItem(x, "couleurs"), k)); if (q) COPIE(f->dit[k], q); f->c[k] = couleurHex(h ? h : "#ffd447"); } } }
    { cJSON *r = cJSON_GetObjectItem(j, "enseignes"), *w; ENS.nd = ENS.nf = 0; cJSON_ArrayForEach(w, cJSON_GetObjectItem(r, "debuts")) if (cJSON_IsString(w) && ENS.nd < 24) COPIE(ENS.d[ENS.nd++], w->valuestring); cJSON_ArrayForEach(w, cJSON_GetObjectItem(r, "fins")) if (cJSON_IsString(w) && ENS.nf < 32) COPIE(ENS.f[ENS.nf++], w->valuestring); }
    { cJSON *r = cJSON_GetObjectItem(j, "reglages_allies"); RA.repas = (int)clampf(jnum(r, "repas", 0), 0, 50); RA.force = (int)clampf(jnum(r, "force", 50), 1, 500); RA.cadence = (int)clampf(jnum(r, "cadence", 130), 20, 1000); }
    { cJSON *r = cJSON_GetObjectItem(j, "potager"); POT.parcelles = (int)clampf(jnum(r, "parcelles", 0), 0, MAX_POT); POT.eau = (int)clampf(jnum(r, "arrosage", 50), 0, 300); POT.jour0 = (int)clampf(jnum(r, "jour_debut", 6), 0, 12); POT.jour1 = (int)clampf(jnum(r, "jour_fin", 20), 13, 24);
      LISTE(r, "cultures") if (NCUL < MAX_CUL && objetDe(jstr(x, "objet", "")) >= 0) { Culture *k = &CUL[NCUL++]; k->objet = objetDe(jstr(x, "objet", "")); k->min = (int)clampf(jnum(x, "min", 1), 1, 50); k->max = (int)clampf(jnum(x, "max", 1), k->min, 50); k->heures = (int)clampf(jnum(x, "heures", 12), 1, 200); k->prix = (int)jnum(x, "prix", 0); k->quand = dansListe(jstr(x, "pousse", ""), QUAND_ID, 3, 0); k->forme = dansListe(jstr(x, "forme", ""), PF_ID, PF_N, 0); k->c = couleurHex(jstr(x, "couleur", "#f08a3a")); } }
    { LISTE(j, "ambiances") if (NAMB < MAX_AMB) { Ambi *a = &AMB[NAMB++]; COPIE(a->id, jstr(x, "id", "?")); COPIE(a->nom, jstr(x, "nom", "")); a->c = couleurHex(jstr(x, "couleur", "#8a4a1c")); for (int k = 0; k < 2; k++) { a->effet[k] = dansListe(jstr(x, k ? "effet6" : "effet3", ""), DF_ID, DF_N, 0); a->val[k] = (int)clampf(jnum(x, k ? "valeur6" : "valeur3", 0), 0, 100); } } }
    { LISTE(j, "decor") if (NDEC < MAX_DEC && dansListe(jstr(x, "sorte", ""), DE_ID, DE_N, -1) >= 0) { Decor *d = &DEC[NDEC++]; memset(d, 0, sizeof *d); COPIE(d->id, jstr(x, "id", "")); COPIE(d->nom, jstr(x, "nom", "")); COPIE(d->motif, jstr(x, "motif", "")); d->sorte = dansListe(jstr(x, "sorte", ""), DE_ID, DE_N, 0); d->forme = dansListe(jstr(x, "forme", ""), FORME_ID[d->sorte], FORME_N[d->sorte], 0); d->amb = -1; for (int k = 0; k < NAMB; k++) if (!strcmp(AMB[k].id, jstr(x, "ambiance", ""))) d->amb = k; d->prix = (int)jnum(x, "prix", 0); d->renom = (int)jnum(x, "renom", 0); d->effet = dansListe(jstr(x, "effet", ""), DF_ID, DF_N, 0); d->val = (int)clampf(jnum(x, "valeur", 0), 0, 100); for (int k = 0; k < 3; k++) { const char *h = cJSON_GetStringValue(cJSON_GetArrayItem(cJSON_GetObjectItem(x, "couleurs"), k)); d->c[k] = couleurHex(h ? h : "#e8d8b8"); } } }
    { LISTE(j, "employes") if (NEMP < 12 && *jstr(x, "effet", "")) { Employe *e = &EMP[NEMP++]; COPIE(e->id, jstr(x, "id", "")); COPIE(e->nom, jstr(x, "nom", "")); COPIE(e->metier, jstr(x, "metier", "")); COPIE(e->idee, jstr(x, "idee", "")); COPIE(e->effet, jstr(x, "effet", "")); COPIE(e->travaux, jstr(x, "travaux", ""));      /* sans « effet » : un contenu d'avant les employés */
        e->prix = (int)jnum(x, "prix", 0); e->renom = (int)jnum(x, "renom", 0); e->etage = (int)jnum(x, "etage", 0); e->val = (int)jnum(x, "valeur", 1); if (e->val < 1) e->val = 1; e->parNiv = clampf(jnum(x, "par_niveau", 0), 0, 100); cJSON *q = cJSON_GetObjectItem(x, "talent"); COPIE(e->talNom, jstr(q, "nom", "")); COPIE(e->talTexte, jstr(q, "texte", "")); e->talVal = (int)jnum(q, "valeur", 0); } }
    { cJSON *r = cJSON_GetObjectItem(j, "reglages_equipe"); for (int k = 0; k < 4; k++) { char b[12]; snprintf(b, sizeof b, "niveau_%d", k + 2); RE.niv[k] = (int)jnum(r, b, 0); } RE.talent = (int)jnum(r, "talent", 0); r = cJSON_GetObjectItem(j, "reglages_evenements");
      RE.banqTous = (int)jnum(r, "banquet_tous_les", 0); RE.banqDelai = (int)clampf(jnum(r, "banquet_delai", 3), 1, 20); RE.banqRenom = (int)jnum(r, "banquet_renom", 0); RE.banqGain = (int)jnum(r, "banquet_gain", 0); RE.marchand = (int)jnum(r, "marchand_chance", 0); RE.marchandRec = (int)jnum(r, "marchand_recette", 1); RE.marchandDec = (int)clampf(jnum(r, "marchand_meuble", 70), 1, 200); RE.critique = (int)jnum(r, "critique_chance", 0); RE.critGain = (int)jnum(r, "critique_gain", 0); RE.surprise = (int)jnum(r, "surprise_chance", 0); } cJSON_Delete(j);
    return NOBJ && NMON && NPIE && NTAB && NREC && NBIO;
}

/* ---- le butin ---- */
typedef struct { int piece, rarete, aff[4], val[4], teinte[3]; } Equip;       /* une pièce trouvée ; piece < 0 : rien */
typedef struct { int po, nobj, obj[MAX_LIGNE], qte[MAX_LIGNE], neq; Equip eq[4]; } Butin;
/* une pièce au hasard autour de ce niveau ; chance : +x % sur les raretés au-dessus de commun ; pitie : le compteur du joueur (peut être NULL) */
static Equip equipTirer(unsigned *r, int niveau, int rarMin, float chance, int *pitie) {
    Equip e; memset(&e, 0, sizeof e); e.piece = -1; for (int k = 0; k < 4; k++) e.aff[k] = -1;
    int l[MAX_PIECE], n = 0; for (int marge = 4; !n && marge < 60; marge += 4) for (int i = 0; i < NPIE; i++) if (PIE[i].niv <= niveau + 1 && PIE[i].niv >= niveau - marge) l[n++] = i;
    if (!n) return e;
    if (pitie && *pitie >= RG.pitie && rarMin < RA_RARE) rarMin = RA_RARE;
    float som = 0, p[RA_N]; for (int k = 0; k < RA_N; k++) { p[k] = k < rarMin ? 0 : RAR[k].poids * (k ? 1 + chance / 100 : 1); som += p[k]; }
    float t = djUn(r) * som; int ra = rarMin; for (int k = rarMin; k < RA_N; k++) { ra = k; if ((t -= p[k]) <= 0) break; }
    if (pitie) { if (ra >= RA_RARE) *pitie = 0; else (*pitie)++; }
    e.piece = l[djEntre(r, 0, n - 1)]; e.rarete = ra; const Piece *q = &PIE[e.piece];
    for (int k = 0; k < RAR[ra].affixes && k < 4; k++) for (int essai = 0; essai < 400; essai++) { int a = djEntre(r, 0, NAFF - 1), deja = !(AFF[a].sur & (1 << q->em)); for (int m = 0; m < k; m++) deja |= e.aff[m] == a; if (deja) continue; e.aff[k] = a; e.val[k] = djEntre(r, AFF[a].min, AFF[a].max); break; }
    for (int k = 0; k < 3; k++) e.teinte[k] = djEntre(r, 0, 99) < 35 + ra * 12 ? djEntre(r, 0, NTEI - 1) : q->teinte[k];     /* une variante de couleur, plus souvent quand c'est rare */
    return e;
}
static Butin butinTirer(int table, unsigned *r, int coup, int etage, float mult, float bonusIng, float bonusRare, int *pitie) {
    Butin b; memset(&b, 0, sizeof b); if (table < 0) return b;
    const TableB *t = &TAB[table]; b.po = (int)(djEntre(r, t->or0, t->or1) * mult * RG.mOr + .5f);
    for (int i = 0; i < t->n; i++) { const LigneB *l = &t->l[i]; if (l->coup >= 0 && l->coup != coup) continue;
        float c = l->chance * mult; if (l->rare || l->equip) c += l->chance > 0 && l->chance < 100 ? bonusRare * (l->equip ? .5f : 1) : 0; else c *= 1 + bonusIng / 100;
        if (djUn(r) * 100 >= c) continue;
        if (l->equip) { if (b.neq < 4) { Equip e = equipTirer(r, l->niveau ? l->niveau : etage, l->rarMin, bonusRare, pitie); if (e.piece >= 0) b.eq[b.neq++] = e; } }
        else { b.obj[b.nobj] = l->objet; b.qte[b.nobj++] = djEntre(r, l->min, l->max); } }
    return b;
}
