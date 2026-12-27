/* allure.h — le corps du joueur 2, à deux : taille, carrure, peau, coiffure, cheveux, yeux, barbe. Chaque choix a un identifiant (la partie le garde) et
   son nom à l'écran ; v : une couleur, une mesure en centièmes, ou une forme de personnages.h (CO_… et barbe, dans le même ordre). */
#pragma once
enum { AL_TAILLE, AL_CARRURE, AL_PEAU, AL_COIFFURE, AL_CHEVEUX, AL_YEUX, AL_BARBE, AL_N };
static const char *AL_ID[AL_N] = {"taille", "carrure", "peau", "coiffure", "cheveux", "yeux", "barbe"}, *AL_NOM[AL_N] = {"Taille", "Carrure", "Peau", "Coiffure", "Cheveux", "Yeux", "Barbe"};
#define AL_COULEUR(k) ((k) == AL_PEAU || (k) == AL_CHEVEUX || (k) == AL_YEUX)
#define AL_MAX 10
static const struct { const char *id, *nom; int v; } AL[AL_N][AL_MAX] = {
    {{"petite", "Petite", 86}, {"moyenne", "Moyenne", 100}, {"grande", "Grande", 110}},
    {{"fine", "Fine", 88}, {"normale", "Normale", 100}, {"solide", "Solide", 116}, {"ronde", "Ronde", 134}},
    {{"porcelaine", "Porcelaine", 0xfbe0cc}, {"peche", "Pêche", 0xf4c8a4}, {"doree", "Dorée", 0xe6b083}, {"halee", "Hâlée", 0xd9a077}, {"noisette", "Noisette", 0xb47a50}, {"brune", "Brune", 0x8a5636}, {"ebene", "Ébène", 0x5c3826}, {"lutin", "Lutin", 0x9cc27a}},
    {{"chauve", "Chauve", 0}, {"courts", "Courts", 1}, {"epis", "En épis", 2}, {"longs", "Longs", 3}, {"tresses", "Tresses", 4}, {"chignon", "Chignon", 5}, {"queue", "Queue de cheval", 6}, {"boucles", "Bouclés", 7}},
    {{"noir", "Noir", 0x2e2530}, {"brun", "Brun", 0x5a3420}, {"chatain", "Châtain", 0x8a4a2a}, {"roux", "Roux", 0xc8562a}, {"blond", "Blond", 0xe0b050}, {"platine", "Platine", 0xf0e2c0}, {"gris", "Gris", 0x9a9aa2}, {"bleu", "Bleu", 0x3f74c0}, {"rose", "Rose", 0xe07aa8}, {"vert", "Vert", 0x4f9a5a}},
    {{"bleus", "Bleus", 0x3a5a8a}, {"verts", "Verts", 0x4a7a3a}, {"marron", "Marron", 0x6a4020}, {"noirs", "Noirs", 0x2a2226}, {"gris", "Gris", 0x7a8490}, {"violets", "Violets", 0x7a4a9a}, {"dores", "Dorés", 0xb88420}},
    {{"sans", "Sans barbe", 0}, {"moustache", "Moustache", 1}, {"barbe", "Barbe", 2}, {"longue", "Longue barbe", 3}},
};
static const char *AL_ORIGINE[AL_N] = {"moyenne", "normale", "halee", "queue", "noir", "bleus", "sans"};      /* celui qui n'a rien choisi */
static int ALLURE2[AL_N];
static int allureN(int k) { int n = 0; while (n < AL_MAX && AL[k][n].id) n++; return n; }
static int allureV(int k) { return AL[k][ALLURE2[k]].v; }
static int allureDe(int k, const char *id) { for (int i = 0; i < allureN(k); i++) if (!strcmp(AL[k][i].id, id)) return i; return -1; }
static void allureOrigine(void) { for (int k = 0; k < AL_N; k++) ALLURE2[k] = allureDe(k, AL_ORIGINE[k]); }
static int allureChoisie(void) { for (int k = 0; k < AL_N; k++) if (strcmp(AL[k][ALLURE2[k]].id, AL_ORIGINE[k])) return 1; return 0; }
