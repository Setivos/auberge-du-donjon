/* allies.h — les monstres alliés : le « monstre timide » qu'on sert est à chaque fois d'une espèce déjà vaincue ; servie assez souvent, elle devient
   amie pour toujours. On invite un ami depuis le bestiaire : il se bat à côté du héros pendant le premier étage de chaque descente. */
#pragma once
static struct { int t, frappe, sol; float x, z, ang, cool, tape; SoupleA an; } ALLIE = {-1, 0, 0, 0, 0, 0, 0, 0, {0}};
static int amiFait(int m) { return m >= 0 && m < NMON && RA.repas > 0 && P.ami[m] >= RA.repas; }
/* quelle espèce est venue : de préférence une qu'on a déjà commencé à apprivoiser */
static int amiVenu(void) {
    int l[MAX_MON], n = 0, c[MAX_MON], nc = 0; for (int i = 0; i < NMON; i++) if (P.bete[i] && !MON[i].boss && !amiFait(i)) { l[n++] = i; if (P.ami[i]) c[nc++] = i; } if (!n) return -1; unsigned r = djHacher(P.id * 13u + (unsigned)P.amiN * 733u); if (nc && (nc >= 3 || djEntre(&r, 0, 99) < 70)) return c[djEntre(&r, 0, nc - 1)]; return l[djEntre(&r, 0, n - 1)];
}
static void amiServir(void) {      /* un monstre timide a bien mangé */
    int m = RA.repas > 0 ? amiVenu() : -1; if (m < 0) return; P.amiN++; P.ami[m]++; if (!amiFait(m)) { message(0xb7e08a, "%s a aimé son repas (%d sur %d).", MON[m].nom, P.ami[m], RA.repas); return; } if (P.amiInvite < 0) P.amiInvite = m; message(0xffd447, "%s devient votre ami ! Invitez-le depuis le bestiaire.", MON[m].nom); sfx_quete();
}
/* l'invité arrive à côté du héros, ou à la place de celui qu'il remplace */
static void allieArriver(int m, float x, float z) { memset(&ALLIE, 0, sizeof ALLIE); ALLIE.t = m; ALLIE.x = x; ALLIE.z = z; ALLIE.cool = 1; }
/* à l'entrée d'un étage : le premier de la descente, il est là ; au suivant, il rentre */
static void allieEtage(int premier) {
    if (premier) ALLIE.t = -1;      /* celui de la descente d'avant */
    if (premier && amiFait(P.amiInvite)) { allieArriver(P.amiInvite, H.x + .9f, H.z + .3f); message(0xb7e08a, "%s vous accompagne pour cet étage.", MON[ALLIE.t].nom); } else if (ALLIE.t >= 0) { message(0xb7e08a, "%s rentre à l'auberge.", MON[ALLIE.t].nom); ALLIE.t = -1; }
}
/* le bestiaire s'ouvre aussi au donjon : au premier étage, l'échange se voit tout de suite ; plus bas, il vaut pour la prochaine descente */
static void amiInviter(int m, int donjon) {
    int vient = P.amiInvite != m, ici = donjon && ETAGE == ETAGE_1; P.amiInvite = vient ? m : -1; sfx_ok();
    if (!vient) { if (ici) ALLIE.t = -1; message(0xb7e08a, "%s reste à l'auberge.", MON[m].nom); return; }
    if (ici) { int la = ALLIE.t >= 0; allieArriver(m, la ? ALLIE.x : H.x, la ? ALLIE.z : H.z); etincelles(ALLIE.x, .5f, ALLIE.z, v3(1, 1, 1), 8, 2); message(0xb7e08a, "%s vous accompagne pour cet étage.", MON[m].nom); }
    else message(0xb7e08a, "%s viendra à la prochaine descente.", MON[m].nom);
}
static float allieTaille(void) { return clampf(MON[ALLIE.t].taille * .8f, .55f, 1.15f); }
static void allieMaj(float dt) {
    if (ALLIE.t < 0 || H.mort > 0) return; ALLIE.cool -= dt; if (ALLIE.tape > 0) ALLIE.tape -= dt; int c = -1; float bd = 6.5f, e = allieTaille(); for (int i = 0; i < NBET; i++) { if (BET[i].et == BE_CALME) continue; float d = hypotf(BET[i].x - ALLIE.x, BET[i].z - ALLIE.z); if (d < bd && hypotf(BET[i].x - H.x, BET[i].z - H.z) < 8) { bd = d; c = i; } }
    float gx = c >= 0 ? BET[c].x : H.x, gz = c >= 0 ? BET[c].z : H.z, dx = gx - ALLIE.x, dz = gz - ALLIE.z, l = hypotf(dx, dz), pres = c >= 0 ? BET[c].r + .55f * e + .25f : 1.5f; if (hypotf(H.x - ALLIE.x, H.z - ALLIE.z) > 11) { ALLIE.x = H.x; ALLIE.z = H.z; etincelles(H.x, .5f, H.z, v3(1, 1, 1), 8, 2); return; }
    if (l > .05f) ALLIE.ang = angleVers(ALLIE.ang, atan2f(dx, dz), 1 - expf(-dt * 10)); if (l > pres) { float v = fminf(l - pres, (c >= 0 ? 4.6f : 5.6f) * dt); if (bouger(&ALLIE.x, &ALLIE.z, dx / l * v, dz / l * v, .3f) && c < 0 && l > 5) { ALLIE.x = H.x; ALLIE.z = H.z; } }
    else if (c >= 0 && ALLIE.cool <= 0) { ALLIE.cool = RA.cadence / 100.f; ALLIE.tape = .22f; etincelles(BET[c].x, .8f, BET[c].z, HX("#d8ffb0"), 5, 2); toucherBete(c, RA.force / 100.f, MON[ALLIE.t].element, 2, 0); }
}
static void allieDessiner(void) {
    if (ALLIE.t < 0) return; float e = allieTaille(); dessinerOmbre(v3(ALLIE.x, 0, ALLIE.z), .5f * e); marque(ALLIE.x, ALLIE.z, .5f * e, .5f * e, 0, 1, HX("#9cf08a"), .4f); soupleDessiner(monstreSouple(ALLIE.t), &ALLIE.an, 0, ALLIE.tape > 0, 0, 0, ALLIE.x, 0, ALLIE.z, ALLIE.ang, e, 1.08f, 1.12f, 1.05f);
}
