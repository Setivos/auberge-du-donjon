/* donjon.h — fabrique un étage à partir d'une graine. Que du calcul : ni dessin, ni contenu, ni état du jeu (testé par tools/test_donjon.c).
   Le donjon du jour : graineEtage(jour, 0, 1, étage) — le même pour tout le monde, il change chaque jour à 5 h.
   Les descentes suivantes du même jour (« échos ») : graineEtage(jour, joueur, n, étage) — une instance à soi, jamais la même. */
#pragma once
#include <stdlib.h>
#include <string.h>

#define DJ_N 44                      /* un étage : 44 x 44 cases de 2 m */
#define DJ_SALLES 14
#define DJ_MONSTRES 90
#define DJ_OBJETS 60
enum { DC_VIDE, DC_SOL, DC_COULOIR, DC_DECOR, DC_DANGER, DC_FISSURE };                         /* une case */
enum { DS_DEPART, DS_MONSTRES, DS_SORTIE, DS_TRESOR, DS_MARCHAND, DS_PIEGE, DS_CUISINE, DS_SECRET, DS_GARDIEN };
enum { DO_COFFRE_BOIS, DO_COFFRE_CUIVRE, DO_COFFRE_OR, DO_COFFRE_SECRET, DO_MARCHAND, DO_MARMITE, DO_TONNEAU };
typedef struct { int x, y, l, h, genre; } DjSalle;
typedef struct { int sorte, x, y, variante; } DjMonstre;       /* sorte : l'indice reçu dans « choix » ; variante 0 à 3 */
typedef struct { int genre, x, y; } DjObjet;
typedef struct { int sorte, groupe; float poids; } DjChoix;    /* groupe : combien arrivent ensemble */
typedef struct { int sallesMin, sallesMax, tresor, marchand, piege, cuisine, secret; float monstres, costauds, dores; } DjReglages;
typedef struct {
    unsigned graine; int etage, gardien;
    unsigned char c[DJ_N][DJ_N], salle[DJ_N][DJ_N];            /* salle : n° + 1, 0 dans un couloir */
    DjSalle s[DJ_SALLES]; int ns;
    DjMonstre m[DJ_MONSTRES]; int nm;
    DjObjet o[DJ_OBJETS]; int no;
    int dx, dy, sx, sy;                                        /* le départ, l'escalier */
} Donjon;

static unsigned djHacher(unsigned h) { h ^= h >> 16; h *= 0x7feb352du; h ^= h >> 15; h *= 0x846ca68bu; h ^= h >> 16; return h; }
static unsigned djRand(unsigned *r) { *r += 0x9e3779b9u; return djHacher(*r); }
static int djEntre(unsigned *r, int a, int b) { return b <= a ? a : a + (int)(djRand(r) % (unsigned)(b - a + 1)); }
static float djUn(unsigned *r) { return (float)(djRand(r) >> 8) / 16777216.f; }
static unsigned graineEtage(int jour, unsigned joueur, int descente, int etage) {
    unsigned h = djHacher((unsigned)jour * 2654435761u + 77u);
    if (descente > 1) h = djHacher(h ^ djHacher(joueur + 0x51ed27u) ^ (unsigned)descente * 40503u);
    return djHacher(h + (unsigned)etage * 7919u);
}
static int djLibre(const Donjon *d, int x, int y) { return x >= 0 && y >= 0 && x < DJ_N && y < DJ_N && (d->c[y][x] == DC_SOL || d->c[y][x] == DC_COULOIR || d->c[y][x] == DC_DANGER); }
/* les distances à pied depuis (x, y) ; −1 : pas atteint. Renvoie le nombre de cases atteintes */
static int djDistances(const Donjon *d, int x, int y, short *dist) {
    static const int D4[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    static short f[DJ_N * DJ_N]; int a = 0, b = 0;
    for (int i = 0; i < DJ_N * DJ_N; i++) dist[i] = -1;
    if (!djLibre(d, x, y)) return 0;
    dist[y * DJ_N + x] = 0; f[b++] = (short)(y * DJ_N + x);
    while (a < b) { int j = f[a++], jx = j % DJ_N, jy = j / DJ_N;
        for (int k = 0; k < 4; k++) { int nx = jx + D4[k][0], ny = jy + D4[k][1];
            if (djLibre(d, nx, ny) && dist[ny * DJ_N + nx] < 0) { dist[ny * DJ_N + nx] = (short)(dist[j] + 1); f[b++] = (short)(ny * DJ_N + nx); } } }
    return b;
}
static void djCouloir(Donjon *d, unsigned *r, int x0, int y0, int x1, int y1) {
    int horiz = djEntre(r, 0, 1), x = x0, y = y0;
    for (int tour = 0; tour < 2; tour++) {
        if (horiz) { while (x != x1) { x += x1 > x ? 1 : -1; for (int k = 0; k < 2; k++) if (d->c[y + k][x] == DC_VIDE) d->c[y + k][x] = DC_COULOIR; } }
        else while (y != y1) { y += y1 > y ? 1 : -1; for (int k = 0; k < 2; k++) if (d->c[y][x + k] == DC_VIDE) d->c[y][x + k] = DC_COULOIR; }
        horiz = !horiz;
    }
    for (int j = 0; j < 2; j++) for (int i = 0; i < 2; i++) if (d->c[y0 + j][x0 + i] == DC_VIDE) d->c[y0 + j][x0 + i] = DC_COULOIR;
}
static int djSallePoser(Donjon *d, int x, int y, int l, int h, int genre) {
    if (d->ns >= DJ_SALLES || x < 2 || y < 2 || x + l > DJ_N - 2 || y + h > DJ_N - 2) return -1;
    for (int j = y - 2; j < y + h + 2; j++) for (int i = x - 2; i < x + l + 2; i++) if (d->c[j][i]) return -1;
    DjSalle s = {x, y, l, h, genre}; d->s[d->ns] = s;
    for (int j = y; j < y + h; j++) for (int i = x; i < x + l; i++) { d->c[j][i] = DC_SOL; d->salle[j][i] = (unsigned char)(d->ns + 1); }
    return d->ns++;
}
static int djOccupe(const Donjon *d, int x, int y) {
    for (int i = 0; i < d->no; i++) if (d->o[i].x == x && d->o[i].y == y) return 1;
    for (int i = 0; i < d->nm; i++) if (d->m[i].x == x && d->m[i].y == y) return 1;
    return (abs(x - d->sx) < 2 && abs(y - d->sy) < 2) || (abs(x - d->dx) < 2 && abs(y - d->dy) < 2);
}
static int djPlace(const Donjon *d, unsigned *r, const DjSalle *s, int bord, int *x, int *y) {
    for (int k = 0; k < 60; k++) {
        *x = djEntre(r, s->x + bord, s->x + s->l - 1 - bord); *y = djEntre(r, s->y + bord, s->y + s->h - 1 - bord);
        if (d->c[*y][*x] == DC_SOL && !djOccupe(d, *x, *y)) return 1;
    }
    return 0;
}
static void djObjet(Donjon *d, unsigned *r, const DjSalle *s, int genre) {
    int x, y; if (d->no < DJ_OBJETS && djPlace(d, r, s, 1, &x, &y)) { DjObjet o = {genre, x, y}; d->o[d->no++] = o; }
}
static int djEssayer(Donjon *d, unsigned graine, int etage, const DjReglages *g, const DjChoix *choix, int nc, int gardien) {
    static short dist[DJ_N * DJ_N];
    memset(d, 0, sizeof *d); d->graine = graine; d->etage = etage; d->gardien = gardien >= 0;
    unsigned r = graine; d->dx = d->dy = d->sx = d->sy = -9;
    int veut = djEntre(&r, g->sallesMin, g->sallesMax); if (gardien >= 0) veut = 4;
    if (gardien >= 0) while (djSallePoser(d, djEntre(&r, 3, DJ_N - 18), djEntre(&r, 3, DJ_N - 17), 13, 12, DS_GARDIEN) < 0) {}
    for (int k = 0; k < 400 && d->ns < veut; k++) { int l = djEntre(&r, 5, 10), h = djEntre(&r, 5, 9); djSallePoser(d, djEntre(&r, 2, DJ_N - l - 2), djEntre(&r, 2, DJ_N - h - 2), l, h, DS_MONSTRES); }
    if (d->ns < 4) return 0;
    /* relier : chaque salle à la plus proche déjà reliée, puis une ou deux boucles pour ne pas revenir sur ses pas */
    int cx[DJ_SALLES], cy[DJ_SALLES], relie[DJ_SALLES] = {1}, n = d->ns;
    for (int i = 0; i < n; i++) { cx[i] = d->s[i].x + d->s[i].l / 2; cy[i] = d->s[i].y + d->s[i].h / 2; }
    for (int k = 1; k < n; k++) { int ba = -1, bb = -1, bd = 1 << 30;
        for (int a = 0; a < n; a++) if (relie[a]) for (int b = 0; b < n; b++) if (!relie[b]) {
            int q = abs(cx[a] - cx[b]) + abs(cy[a] - cy[b]); if (gardien >= 0 && a == 0 && k > 1) q += 1000; if (q < bd) { bd = q; ba = a; bb = b; } }
        djCouloir(d, &r, cx[ba], cy[ba], cx[bb], cy[bb]); relie[bb] = 1; }
    if (gardien < 0) for (int k = 0; k < 2; k++) { int a = djEntre(&r, 0, n - 1), b = djEntre(&r, 0, n - 1); if (a != b) djCouloir(d, &r, cx[a], cy[a], cx[b], cy[b]); }
    /* le départ, et la sortie dans la salle la plus loin à pied */
    int dep = gardien >= 0 ? 1 : djEntre(&r, 0, n - 1);
    if (gardien >= 0) { djDistances(d, cx[0], cy[0], dist); for (int i = 1; i < n; i++) if (dist[cy[i] * DJ_N + cx[i]] > dist[cy[dep] * DJ_N + cx[dep]]) dep = i; }
    d->dx = cx[dep]; d->dy = cy[dep]; d->s[dep].genre = DS_DEPART;
    djDistances(d, d->dx, d->dy, dist);
    int sor = -1; for (int i = 0; i < n; i++) if (i != dep && (sor < 0 || dist[cy[i] * DJ_N + cx[i]] > dist[cy[sor] * DJ_N + cx[sor]])) sor = i;
    if (gardien >= 0) sor = 0; else d->s[sor].genre = DS_SORTIE;
    d->sx = cx[sor]; d->sy = d->s[sor].y + 1;
    /* les salles spéciales : au plus une de chaque */
    int sp[5][2] = {{DS_TRESOR, g->tresor}, {DS_MARCHAND, g->marchand}, {DS_PIEGE, g->piege}, {DS_CUISINE, g->cuisine}, {DS_SECRET, g->secret}};
    for (int k = 0; k < 5; k++) { if (djEntre(&r, 0, 99) >= sp[k][1]) continue;
        if (sp[k][0] == DS_SECRET) {         /* une petite salle murée : un mur fissuré à frapper */
            for (int e = 0; e < 200; e++) { DjSalle *s = &d->s[djEntre(&r, 0, n - 1)]; int cote = djEntre(&r, 0, 1), x = cote ? s->x + s->l + 1 : s->x - 5, y = djEntre(&r, s->y, s->y + s->h - 3), ok = x >= 2 && x + 4 < DJ_N - 1 && y >= 2 && y + 3 < DJ_N - 1;
                for (int j = y - 1; ok && j < y + 4; j++) for (int i = x - 1; i <= x + 4; i++) if (d->c[j][i]) { ok = 0; break; }
                if (!ok || d->ns >= DJ_SALLES) continue;
                DjSalle z = {x, y, 4, 3, DS_SECRET}; d->s[d->ns] = z;
                for (int j = y; j < y + 3; j++) for (int i = x; i < x + 4; i++) { d->c[j][i] = DC_SOL; d->salle[j][i] = (unsigned char)(d->ns + 1); }
                d->c[y + 1][cote ? x - 1 : x + 4] = DC_FISSURE; djObjet(d, &r, &d->s[d->ns], DO_COFFRE_SECRET); d->ns++; break; }
            continue; }
        int lib[DJ_SALLES], nl = 0; for (int i = 0; i < n; i++) if (d->s[i].genre == DS_MONSTRES) lib[nl++] = i;
        if (nl > 2) d->s[lib[djEntre(&r, 0, nl - 1)]].genre = sp[k][0]; }
    /* le décor : contre les murs, jamais s'il coupe un chemin */
    int total = djDistances(d, d->dx, d->dy, dist);
    for (int i = 0; i < n; i++) { DjSalle *s = &d->s[i]; int q = s->l * s->h / (s->genre == DS_GARDIEN ? 26 : 9);
        for (int k = 0; k < q; k++) { int x, y; if (!djPlace(d, &r, s, 0, &x, &y)) continue;
            if (x > s->x && x < s->x + s->l - 1 && y > s->y && y < s->y + s->h - 1 && djEntre(&r, 0, 3)) continue;
            if (d->c[y][x - 1] == DC_FISSURE || d->c[y][x + 1] == DC_FISSURE) continue;
            d->c[y][x] = DC_DECOR; if (djDistances(d, d->dx, d->dy, dist) != total - 1) d->c[y][x] = DC_SOL; else total--; }
        if (s->genre == DS_PIEGE) for (int y = s->y + 1; y < s->y + s->h - 1; y++) for (int x = s->x + 1; x < s->x + s->l - 1; x++) if (d->c[y][x] == DC_SOL && (x + y) % 3 != 0) d->c[y][x] = DC_DANGER; }
    /* les objets */
    for (int i = 0; i < n; i++) { DjSalle *s = &d->s[i];
        if (s->genre == DS_TRESOR) { djObjet(d, &r, s, DO_COFFRE_CUIVRE); if (djEntre(&r, 0, 3) == 0) djObjet(d, &r, s, DO_COFFRE_OR); else djObjet(d, &r, s, DO_COFFRE_BOIS); }
        if (s->genre == DS_MARCHAND) djObjet(d, &r, s, DO_MARCHAND);
        if (s->genre == DS_CUISINE) djObjet(d, &r, s, DO_MARMITE);
        if (s->genre == DS_PIEGE) djObjet(d, &r, s, DO_COFFRE_CUIVRE);
        if (s->genre == DS_GARDIEN) djObjet(d, &r, s, DO_COFFRE_OR);
        if (s->genre == DS_MONSTRES && djEntre(&r, 0, 2) == 0) djObjet(d, &r, s, DO_COFFRE_BOIS);
        for (int k = djEntre(&r, 0, 2); k > 0 && s->genre != DS_GARDIEN; k--) djObjet(d, &r, s, DO_TONNEAU); }
    /* les monstres */
    float somme = 0; for (int i = 0; i < nc; i++) somme += choix[i].poids;
    for (int i = 0; i < n; i++) { DjSalle *s = &d->s[i]; int combien = 0;
        if (s->genre == DS_MONSTRES || s->genre == DS_SORTIE) combien = (int)((s->l * s->h / 20.f + 1 + djUn(&r)) * g->monstres);
        if (s->genre == DS_TRESOR || s->genre == DS_PIEGE) combien = (int)(1 + g->monstres);
        while (combien > 0 && somme > 0) { float t = djUn(&r) * somme; int q = 0; while (q < nc - 1 && (t -= choix[q].poids) > 0) q++;
            int grp = choix[q].groupe > 1 ? choix[q].groupe : 1; combien -= grp > 1 ? 2 : 1;
            for (int k = 0; k < grp; k++) { int x, y; if (d->nm >= DJ_MONSTRES || !djPlace(d, &r, s, 0, &x, &y)) break;
                float v = djUn(&r) * 100; int va = v < 1 * g->dores ? 1 : v < 1 * g->dores + 3 * g->costauds ? 2 : v < 1 * g->dores + 3 * g->costauds + 2 ? 3 : 0;
                DjMonstre m = {choix[q].sorte, x, y, va}; d->m[d->nm++] = m; } } }
    if (gardien >= 0) { DjMonstre m = {gardien, cx[0], cy[0], 0}; if (d->c[cy[0]][cx[0]] == DC_DECOR) d->c[cy[0]][cx[0]] = DC_SOL; d->m[d->nm++] = m; }
    return djDistances(d, d->dx, d->dy, dist) > 60 && dist[d->sy * DJ_N + d->sx] > 0;
}
static void donjonGenerer(Donjon *d, unsigned graine, int etage, const DjReglages *g, const DjChoix *choix, int nc, int gardien) {
    for (int e = 0; e < 50; e++) if (djEssayer(d, graine + (unsigned)e * 0x1000193u, etage, g, choix, nc, gardien)) return;
}
