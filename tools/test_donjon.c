/* test_donjon.c — le générateur et le butin, sans fenêtre : deux ans de donjons, tous les étages. Lancé par tools/test_pc.sh donnees */
#include "../source/moteur/plat.h"
#include "../source/moteur/maths.h"
typedef struct { GLuint vbo; int n; GLuint ibo; } Mesh;
#include "../source/donjon.h"
#include "../source/donnees.h"
#include "../include/cJSON.c"
static int err; 
#define VERIF(c, ...) do { if (!(c)) { err++; printf("ÉCHEC : " __VA_ARGS__); printf("\n"); } } while (0)
static void montrer(const Donjon *d) { for (int y = 0; y < DJ_N; y++) { for (int x = 0; x < DJ_N; x++) { char c = " .,#^X"[d->c[y][x]]; for (int i = 0; i < d->nm; i++) if (d->m[i].x == x && d->m[i].y == y) c = 'm'; for (int i = 0; i < d->no; i++) if (d->o[i].x == x && d->o[i].y == y) c = "bcoSMKt"[d->o[i].genre]; if (x == d->dx && y == d->dy) c = '@'; if (x == d->sx && y == d->sy) c = '>'; putchar(c); } putchar('\n'); } }
int main(int argc, char **argv) {
    snprintf(DATA_DIR, sizeof DATA_DIR, "/tmp/rien/"); VERIF(donneesCharger(), "le contenu se lit"); if (err) return 1;
    static Donjon d, d2; static short dist[DJ_N * DJ_N]; long nm = 0, no = 0, secrets = 0, etages = 0; int vus[MAX_MON] = {0};
    DjReglages g = {RG.sMin, RG.sMax, RG.sp[0], RG.sp[1], RG.sp[2], RG.sp[3], RG.sp[4], 1, 1, 1};
    for (int jour = 0; jour < 730; jour++) for (int e = 1; e <= RG.etages; e++) {
        DjChoix ch[MAX_MON]; int nc = 0, boss = -1;
        for (int i = 0; i < NMON; i++) if (e >= MON[i].e0 && e <= MON[i].e1) { if (MON[i].boss) boss = i; else { DjChoix c = {i, MON[i].cp == CP_ESSAIM ? 3 : 1, 1}; ch[nc++] = c; } }
        VERIF(nc >= 3, "étage %d : %d monstres possibles", e, nc); VERIF((e % 5 == 0) == (boss >= 0), "gardien de l'étage %d", e);
        unsigned gr = graineEtage(20260000 + jour, 0, 1, e); donjonGenerer(&d, gr, e, &g, ch, nc, boss); etages++;
        djDistances(&d, d.dx, d.dy, dist);
        VERIF(dist[d.sy * DJ_N + d.sx] > 5, "jour %d étage %d : l'escalier n'est pas atteignable", jour, e);
        for (int i = 0; i < d.nm; i++) { VERIF(dist[d.m[i].y * DJ_N + d.m[i].x] >= 0, "jour %d étage %d : monstre enfermé", jour, e); vus[d.m[i].sorte]++; }
        for (int i = 0; i < d.no; i++) { int k = dist[d.o[i].y * DJ_N + d.o[i].x]; if (d.o[i].genre == DO_COFFRE_SECRET) { secrets++; VERIF(k < 0, "jour %d étage %d : le coffre secret n'est pas caché", jour, e);
                static Donjon t; t = d; for (int y = 0; y < DJ_N; y++) for (int x = 0; x < DJ_N; x++) if (t.c[y][x] == DC_FISSURE) t.c[y][x] = DC_SOL; static short dt[DJ_N * DJ_N]; djDistances(&t, t.dx, t.dy, dt); VERIF(dt[d.o[i].y * DJ_N + d.o[i].x] >= 0, "jour %d étage %d : la fissure ne mène pas au secret", jour, e); }
            else VERIF(k >= 0, "jour %d étage %d : objet enfermé", jour, e); }
        nm += d.nm; no += d.no;
        if (jour % 50 == 0) { donjonGenerer(&d2, gr, e, &g, ch, nc, boss); VERIF(!memcmp(&d, &d2, sizeof d), "même graine, même étage"); donjonGenerer(&d2, graineEtage(20260001 + jour, 0, 1, e), e, &g, ch, nc, boss); VERIF(memcmp(d.c, d2.c, sizeof d.c), "le lendemain, un autre étage");
            donjonGenerer(&d2, graineEtage(20260000 + jour, 12, 2, e), e, &g, ch, nc, boss); VERIF(memcmp(d.c, d2.c, sizeof d.c), "la 2e descente, une autre instance"); }
        if (argc > 1 && jour == 3 && (e == 2 || e == 5)) montrer(&d);
    }
    printf("%ld étages : %.1f monstres et %.1f objets en moyenne, %ld salles secrètes\n", etages, (double)nm / etages, (double)no / etages, secrets);
    for (int i = 0; i < NMON; i++) VERIF(vus[i], "%s n'apparaît jamais", MON[i].nom);
    /* le butin : 200 000 tirages suivent bien les pourcentages ; tous les affixes et pièces sortent */
    unsigned r = 5; int t = tableDe("monstre:croutard"), a = 0, b = 0, c = 0, N = 200000; for (int i = 0; i < N; i++) { Butin q = butinTirer(t, &r, i % 2 ? CO_TRANCHANT : CO_FEU, 3, 1, 0, 0, NULL); for (int k = 0; k < q.nobj; k++) { if (q.obj[k] == TAB[t].l[0].objet) a++; if (q.obj[k] == TAB[t].l[1].objet) { b++; if (!(i % 2)) c++; } } }
    VERIF(abs(a * 100 / N - (int)TAB[t].l[0].chance) <= 1, "chance de la 1re ligne"); VERIF(c == 0, "la qualité « tranchée » ne sort qu'au bon coup"); VERIF(abs(b * 200 / N - (int)TAB[t].l[1].chance) <= 1, "chance de la qualité");
    int pit = 0, pire = 0, sans = 0, sortie[MAX_PIECE] = {0}, ra[RA_N] = {0}; for (int i = 0; i < 200000; i++) { Equip e = equipTirer(&r, 1 + i % 25, 0, 0, &pit); VERIF(e.piece >= 0 && PIE[e.piece].niv <= 2 + i % 25, "pièce trop forte"); sortie[e.piece]++; ra[e.rarete]++; if (e.rarete >= RA_RARE) sans = 0; else if (++sans > pire) pire = sans; for (int k = 0; k < RAR[e.rarete].affixes; k++) VERIF(e.aff[k] >= 0, "affixe manquant"); }
    VERIF(pire <= RG.pitie, "la pitié : %d pièces sans rare", pire); for (int i = 0; i < NPIE; i++) VERIF(sortie[i], "%s ne sort jamais", PIE[i].nom);
    printf("raretés : "); for (int k = 0; k < RA_N; k++) printf("%s %.1f %%  ", RAR[k].nom, ra[k] / 2000.); printf("\n%d monstres, %d pièces, %d affixes, %d teintes, %d recettes, %d objets, %d tables\n", NMON, NPIE, NAFF, NTEI, NREC, NOBJ, NTAB);
    printf(err ? "%d erreur(s)\n" : "tout est bon\n", err); return err != 0;
}
