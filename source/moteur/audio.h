/* audio.h — les sons du jeu, tous en fichiers : contenu/musiques/<moment>.ogg et contenu/sons/<nom>.ogg (ou .wav), faits avec tools/sons/faire.py.
   Le NAS peut les remplacer : même nom, autre fichier. Une musique est décodée au fil de l'eau (stb_vorbis) et s'efface pendant que la suivante
   arrive (MF puis MFA) ; un bruitage est décodé en entier au premier son. Le mélange et la lecture des fichiers viennent d'Animone 3D, pas les sons. */
#pragma once
#include <SDL.h>
#include <math.h>
#include <stdint.h>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wstringop-overflow"
#pragma GCC diagnostic ignored "-Wtype-limits"
#define STB_VORBIS_NO_STDIO
#define STB_VORBIS_NO_PUSHDATA_API
#define error stbv_error
#include "stb_vorbis.c"
#undef error
#undef L
#undef C
#undef R
#pragma GCC diagnostic pop

#define SR 48000
static SDL_AudioDeviceID AUD = 0;
static float musVol = 0.5f, fxVol = 0.8f;
static int sonsPas = 1;              /* les bruits de pas */

/* la musique (.ogg) : le fichier reste en mémoire, il est décodé petit à petit */
typedef struct { stb_vorbis *v; unsigned char *data; int rate, ch; short buf[4096 * 2]; int n, i; double frac; float l0, r0, l1, r1; float fondu; } MusFichier;
static MusFichier MF, MFA;           /* celle qui joue, et l'ancienne qui s'efface */
static char mfNom[48] = "";
/* où on en était dans les dernières musiques : elles reprennent là (l'auberge après un service, les caves après un gardien) */
static struct { char nom[48]; int pos; } REPRISE[6]; static int repriseI = 0, musReprendre = 1;

/* les bruitages : le nom de l'énumération est celui du fichier */
enum { B_DEPLACER, B_OK, B_RETOUR, B_MENU, B_OR, B_OBJET, B_TROUVAILLE, B_RARE, B_NIVEAU, B_FORGE, B_SOIN, B_CLOCHE, B_FEU, B_PRET, B_CLIENT, B_FACHE, B_PORTE,
       B_COFFRE, B_CASSE, B_COUP, B_CRITIQUE, B_BLESSE, B_FRACAS, B_EPEE, B_LOURD, B_LOUCHE, B_LANCE, B_PARE, B_ROULADE, B_VAINCU, B_ALERTE, B_SIGNATURE, B_GARDIEN, B_DEFAITE,
       B_PAS_BOIS, B_PAS_PIERRE = B_PAS_BOIS + 2, B_PAS_DOUX = B_PAS_PIERRE + 2, B_PAS_EAU = B_PAS_DOUX + 2, NSONS = B_PAS_EAU + 2 };
static const char *BRUITS[NSONS] = {"deplacer", "ok", "retour", "menu", "or", "objet", "trouvaille", "rare", "niveau", "forge", "soin", "cloche", "feu", "pret", "client", "fache", "porte",
       "coffre", "casse", "coup", "critique", "blesse", "fracas", "epee", "lourd", "louche", "lance", "pare", "roulade", "vaincu", "alerte", "signature", "gardien-vaincu", "defaite",
       "pas-bois-1", "pas-bois-2", "pas-pierre-1", "pas-pierre-2", "pas-doux-1", "pas-doux-2", "pas-eau-1", "pas-eau-2"};
static const char *MUSIQUES[] = {"titre", "auberge", "service", "gardien"};      /* et une par biome, au nom de son identifiant */
static struct { float *d; int n; } SONS[NSONS];
#define NLECT 16
static struct { const float *d; int n, son; float pos, pas, vol; } LECT[NLECT];

/* la musique en fichier : interpolée de sa fréquence vers 48 kHz, en boucle */
static void musFichierUn(MusFichier *m, float *g, float *d) {
    m->frac += (double)m->rate / SR;
    while (m->frac >= 1) {
        m->frac -= 1; m->l0 = m->l1; m->r0 = m->r1;
        if (m->i >= m->n) {
            m->n = stb_vorbis_get_samples_short_interleaved(m->v, 2, m->buf, 4096 * 2); m->i = 0;
            if (m->n <= 0) { stb_vorbis_seek_start(m->v); m->n = stb_vorbis_get_samples_short_interleaved(m->v, 2, m->buf, 4096 * 2); if (m->n <= 0) { m->n = 0; break; } }
        }
        m->l1 = m->buf[m->i * 2] / 32768.f; m->r1 = m->buf[m->i * 2 + 1] / 32768.f; m->i++;
    }
    float t = (float)m->frac, k = musVol * 1.1f * m->fondu;
    *g += (m->l0 + (m->l1 - m->l0) * t) * k; *d += (m->r0 + (m->r1 - m->r0) * t) * k;
}
static void audioCB(void *ud, Uint8 *stream, int len) {
    (void)ud;
    Sint16 *out = (Sint16 *)stream; int frames = len / 4;
    for (int n = 0; n < frames; n++) {
        float og = 0, od = 0, fx = 0;
        if (MF.v) { if (MF.fondu < 1) MF.fondu += 1.f / (SR * 0.9f); musFichierUn(&MF, &og, &od); }
        if (MFA.v && MFA.fondu > 0) { MFA.fondu -= 1.f / (SR * 1.1f); if (MFA.fondu > 0) musFichierUn(&MFA, &og, &od); }
        for (int k = 0; k < NLECT; k++) if (LECT[k].d) {
            int i = (int)LECT[k].pos; if (i + 1 >= LECT[k].n) { LECT[k].d = NULL; continue; }
            float f = LECT[k].pos - i; fx += (LECT[k].d[i] * (1 - f) + LECT[k].d[i + 1] * f) * LECT[k].vol; LECT[k].pos += LECT[k].pas;
        }
        float c[2] = {og + fx * fxVol, od + fx * fxVol};
        for (int k = 0; k < 2; k++) {
            int vi = (int)(c[k] / (1.f + fabsf(c[k]) * 0.7f) * 30000); if (vi > 32767) vi = 32767; if (vi < -32768) vi = -32768;
            out[n * 2 + k] = (Sint16)vi;
        }
    }
}
/* change la musique en fichier (nom = « » pour l'arrêter). Appelé depuis le fil principal. */
static void musiqueFichier(const char *nom) {
    if (!AUD || !strcmp(nom, mfNom)) return;
    stb_vorbis *nv = NULL; unsigned char *nd = NULL; int rate = 0, ch = 0, i;
    if (nom[0]) {
        char rel[96]; snprintf(rel, sizeof rel, "musiques/%s.ogg", nom);
        size_t len; nd = (unsigned char *)lireContenu(rel, &len);
        if (nd) { int err = 0; nv = stb_vorbis_open_memory(nd, (int)len, &err, NULL);
            if (nv) { stb_vorbis_info in = stb_vorbis_get_info(nv); rate = (int)in.sample_rate; ch = in.channels; }
            else { free(nd); nd = NULL; } }
    }
    if (AUD) SDL_LockAudioDevice(AUD);
    if (MF.v && mfNom[0]) {
        for (i = 0; i < 6; i++) if (!strcmp(REPRISE[i].nom, mfNom)) break;
        if (i == 6) { i = repriseI; repriseI = (repriseI + 1) % 6; snprintf(REPRISE[i].nom, sizeof REPRISE[i].nom, "%s", mfNom); }
        REPRISE[i].pos = stb_vorbis_get_sample_offset(MF.v);
    }
    MusFichier vieux = MFA; MFA = MF; memset(&MF, 0, sizeof MF);
    if (AUD) SDL_UnlockAudioDevice(AUD);
    if (vieux.v) stb_vorbis_close(vieux.v);
    free(vieux.data);
    snprintf(mfNom, sizeof mfNom, "%s", nom);
    if (nv && musReprendre) for (i = 0; i < 6; i++) if (!strcmp(REPRISE[i].nom, nom) && REPRISE[i].pos > 0) { if (!stb_vorbis_seek(nv, (unsigned)REPRISE[i].pos)) stb_vorbis_seek_start(nv); break; }
    if (AUD) SDL_LockAudioDevice(AUD);
    MF.data = nd; MF.rate = rate > 0 ? rate : SR; MF.ch = ch; MF.v = nv;
    if (AUD) SDL_UnlockAudioDevice(AUD);
}
static void musique(const char *moment) { musiqueFichier(moment); }

/* ---- les bruitages ---- */
static const int sonMax = 6;         /* secondes gardées d'un son */
static float *sonDecoder(const char *base, int *n) {
    char rel[96]; size_t len; unsigned char *d;
    snprintf(rel, sizeof rel, "sons/%s.ogg", base);
    if ((d = (unsigned char *)lireContenu(rel, &len))) {
        int ch = 0, rate = 0; short *pcm = NULL;
        int fr = stb_vorbis_decode_memory(d, (int)len, &ch, &rate, &pcm); free(d);
        if (fr <= 0 || !pcm || ch < 1 || rate < 1000) { free(pcm); return NULL; }
        int m = (int)((double)fr * SR / rate); if (m > SR * sonMax) m = SR * sonMax;
        float *o = (float *)malloc(sizeof(float) * (size_t)(m > 0 ? m : 1));
        if (o) for (int i = 0; i < m; i++) { double p = (double)i * rate / SR; int k = (int)p; float f = (float)(p - k), a = 0; if (k >= fr) k = fr - 1; int k2 = k + 1 < fr ? k + 1 : k;
            for (int c = 0; c < ch; c++) a += pcm[k * ch + c] * (1 - f) + pcm[k2 * ch + c] * f; o[i] = a / ch / 32768.f; }
        free(pcm); *n = o ? m : 0; return o;
    }
    snprintf(rel, sizeof rel, "sons/%s.wav", base);
    if ((d = (unsigned char *)lireContenu(rel, &len))) {
        SDL_AudioSpec sp; Uint8 *buf; Uint32 bl; float *o = NULL;
        SDL_RWops *rw = SDL_RWFromConstMem(d, (int)len);
        if (rw && SDL_LoadWAV_RW(rw, 1, &sp, &buf, &bl)) {
            SDL_AudioCVT cvt;
            if (SDL_BuildAudioCVT(&cvt, sp.format, sp.channels, sp.freq, AUDIO_F32SYS, 1, SR) >= 0) {
                cvt.len = (int)bl; cvt.buf = (Uint8 *)malloc((size_t)bl * (cvt.len_mult > 0 ? cvt.len_mult : 1) + 16);
                if (cvt.buf) { memcpy(cvt.buf, buf, bl); if (!cvt.needed || SDL_ConvertAudio(&cvt) == 0) {
                    int m = (cvt.needed ? cvt.len_cvt : (int)bl) / 4; if (m > SR * sonMax) m = SR * sonMax;
                    o = (float *)cvt.buf; *n = m; } else free(cvt.buf); }
            }
            SDL_FreeWAV(buf);
        }
        free(d); return o;
    }
    return NULL;
}
static void audioInit(void) {
    SDL_AudioSpec want, have; SDL_zero(want);
    want.freq = SR; want.format = AUDIO_S16SYS; want.channels = 2; want.samples = 1024; want.callback = audioCB;
    AUD = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (AUD) SDL_PauseAudioDevice(AUD, 0);
}
static void sonsCharger(void) { static int fait; if (fait) return; fait = 1; for (int i = 0; i < NSONS; i++) SONS[i].d = sonDecoder(BRUITS[i], &SONS[i].n); }
/* varie : la hauteur change un peu à chaque fois (0,06 = 6 %), pour que les coups et les pas ne se répètent pas. Le même son deux fois dans la même image ne compte qu'une fois. */
static void bruit(int k, float vol, float varie) {
    if (!AUD) return; sonsCharger(); if (!SONS[k].d || SONS[k].n < 2) return;
    SDL_LockAudioDevice(AUD); int libre = -1, vieux = 0;
    for (int i = 0; i < NLECT; i++) {
        if (!LECT[i].d) { if (libre < 0) libre = i; continue; }
        if (LECT[i].son == k && LECT[i].pos < SR / 40) { SDL_UnlockAudioDevice(AUD); return; }
        if (!LECT[vieux].d || LECT[i].pos > LECT[vieux].pos) vieux = i;
    }
    if (libre < 0) libre = vieux;
    LECT[libre].d = SONS[k].d; LECT[libre].n = SONS[k].n; LECT[libre].son = k; LECT[libre].pos = 0; LECT[libre].vol = vol; LECT[libre].pas = 1 + varie * ((SDL_GetTicks() * 7919u % 201) / 100.f - 1);
    SDL_UnlockAudioDevice(AUD);
}
/* l'interface et les gains */
static void sfx_move(void) { bruit(B_DEPLACER, 1, .02f); }
static void sfx_ok(void) { bruit(B_OK, 1, 0); }
static void sfx_back(void) { bruit(B_RETOUR, 1, 0); }
static void sfx_menu(void) { bruit(B_MENU, 1, 0); }
static void sfx_achat(void) { bruit(B_OR, 1, .03f); }
static void sfx_item(void) { bruit(B_OBJET, 1, 0); }
static void sfx_quete(void) { bruit(B_TROUVAILLE, 1, 0); }
static void sfx_succes(void) { bruit(B_RARE, 1, 0); }
static void sfx_level(void) { bruit(B_NIVEAU, 1, 0); }
static void sfx_forge(void) { bruit(B_FORGE, 1, 0); }
static void sfx_heal(void) { bruit(B_SOIN, 1, 0); }
static void sfx_door(void) { bruit(B_PORTE, 1, 0); }
/* la salle */
static void sfx_cloche(void) { bruit(B_CLOCHE, 1, 0); }
static void sfx_feu(void) { bruit(B_FEU, 1, .05f); }
static void sfx_pret(void) { bruit(B_PRET, 1, 0); }
static void sfx_client(void) { bruit(B_CLIENT, 1, .04f); }
static void sfx_fache(void) { bruit(B_FACHE, 1, .06f); }
/* le donjon */
static void sfx_coffre(void) { bruit(B_COFFRE, 1, 0); }
static void sfx_casse(void) { bruit(B_CASSE, 1, .08f); }
static void sfx_hit(int crit) { bruit(crit ? B_CRITIQUE : B_COUP, 1, .07f); }
static void sfx_blesse(void) { bruit(B_BLESSE, 1, .04f); }
static void sfx_fracas(float vol) { bruit(B_FRACAS, vol, .06f); }
static void sfx_epee(int lourd) { bruit(lourd ? B_LOURD : B_EPEE, 1, .08f); }
static void sfx_louche(void) { bruit(B_LOUCHE, 1, .05f); }
static void sfx_lance(void) { bruit(B_LANCE, 1, .08f); }
static void sfx_pare(void) { bruit(B_PARE, 1, .05f); }
static void sfx_run(void) { bruit(B_ROULADE, 1, .05f); }
static void sfx_vaincu(void) { bruit(B_VAINCU, 1, .1f); }
static void sfx_alerte(void) { bruit(B_ALERTE, 1, 0); }
static void sfx_signature(void) { bruit(B_SIGNATURE, 1, 0); }
static void sfx_gardien(void) { bruit(B_GARDIEN, 1, 0); }
static void sfx_defaite(void) { bruit(B_DEFAITE, 1, 0); }
/* les pas du héros : un son à chaque fois que la marche (H.marche, en radians) passe un demi-tour ; sol : B_PAS_… */
static void sfx_marche(float marche, int sol) {
    static int pieds[2]; int p = (int)(marche / 3.14159265f); if (p == pieds[QUI]) return; pieds[QUI] = p; if (sonsPas && marche > 0) bruit(sol + (p & 1), 1, .08f);
}
