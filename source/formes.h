/* formes.h — les raccourcis pour poser des formes : boîte, boule, cylindre, et l'envoi d'un modèle (ses arrondis lissés) */
#pragma once
static V3 assombrir(V3 c, float k) { return v3(clampf(c.x * k, 0, 1), clampf(c.y * k, 0, 1), clampf(c.z * k, 0, 1)); }
static M4 poser3(float x, float y, float z, float a, float e) { return m4mul(m4trans(v3(x, y, z)), m4mul(m4rotY(a), m4echelle(v3(e, e, e)))); }
static V3 jv3(cJSON *a, float d) { return a ? v3((float)cJSON_GetArrayItem(a, 0)->valuedouble, (float)cJSON_GetArrayItem(a, 1)->valuedouble, (float)cJSON_GetArrayItem(a, 2)->valuedouble) : v3(d, d, d); }
static Mesh envoyerVide(Constr *c) { lisser(c); UNI; Mesh m = envoyer(c); free(c->v); c->v = NULL; c->n = c->cap = 0; return m; }

#define HX(h) couleurHex(h)
#define BT(px,py,pz,tx,ty,tz,col) cBoite(c, transfo(v3(px,py,pz), v3(0,0,0), v3(tx,ty,tz)), col, 0)
#define SP3(px,py,pz,tx,ty,tz,col) cSphere(c, transfo(v3(px,py,pz), v3(0,0,0), v3(tx,ty,tz)), col, 0, 12, 8)
#define CY(px,py,pz,r,h,col) cTronc(c, transfo(v3(px,py,pz), v3(0,0,0), v3(r,h,r)), 1, 1, col, 0, 12)
/* une forme posée dans le repère M */
#define FO(px,py,pz,rx,ry,rz,tx,ty,tz) m4mul(M, transfo(v3(px,py,pz), v3(rx,ry,rz), v3(tx,ty,tz)))
