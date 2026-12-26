/* ombres.h — les vraies ombres : deux cartes dans une seule image, lues par ombre() (rendu.h). À gauche le décor, redessiné seulement
   quand la caméra a bougé de 4 m ou que l'étage change ; à droite ce qui bouge, à chaque image, d'après les dessins retenus par
   ombreNoter à l'image d'avant. Si l'appareil ne sait pas les dessiner, il reste les ombres rondes. */
#pragma once
static const char *VSO = "attribute vec3 aP; attribute vec4 aJ; attribute vec4 aW; uniform mat4 uVP; uniform mat4 uM; uniform vec4 uOs[96]; uniform float uPeau; varying float vZ;\n"
    "mat4 os(float j){ int i = int(j + 0.5) * 3; vec4 a = uOs[i]; vec4 b = uOs[i+1]; vec4 c = uOs[i+2]; return mat4(a.x,b.x,c.x,0.0, a.y,b.y,c.y,0.0, a.z,b.z,c.z,0.0, a.w,b.w,c.w,1.0); }\n"
    "void main(){ vec4 q = vec4(aP, 1.0); if (uPeau > 0.5) { float t = aW.x + aW.y + aW.z + aW.w; if (t > 0.01) q = (aW.x*os(aJ.x) + aW.y*os(aJ.y) + aW.z*os(aJ.z) + aW.w*os(aJ.w)) * q / t; }\n"
    "  gl_Position = uVP * uM * q; vZ = gl_Position.z * 0.5 + 0.5; }\n";
static const char *FSO = "#ifdef GL_FRAGMENT_PRECISION_HIGH\nprecision highp float;\n#else\nprecision mediump float;\n#endif\nvarying float vZ;\n"
    "void main(){ vec4 e = fract(clamp(vZ, 0.0, 0.9999) * vec4(1.0, 255.0, 65025.0, 16581375.0)); gl_FragColor = e - e.yzww * vec4(1.0/255.0, 1.0/255.0, 1.0/255.0, 0.0); }\n";
#define OMB_N 1024
#define OMB_P 512
#define OMB_DEMI 18.f      /* la carte du décor : 36 m de côté */
#define OMB_LOIN 120.f     /* la profondeur couverte, de part et d'autre du sol */
static struct { GLuint po, fb, tex, prof; GLint vp, m, os, peau; int pret, refaire; float gx, gz, vx, vy; V3 dir; M4 vue; } OM = {.refaire = 1};
static void ombresInit(void) {
    GLint avant = 0; glGetIntegerv(GL_FRAMEBUFFER_BINDING, &avant); OM.po = programme(VSO, FSO, 0); OM.vp = glGetUniformLocation(OM.po, "uVP"); OM.m = glGetUniformLocation(OM.po, "uM"); OM.os = glGetUniformLocation(OM.po, "uOs"); OM.peau = glGetUniformLocation(OM.po, "uPeau");
    glGenTextures(1, &OM.tex); glBindTexture(GL_TEXTURE_2D, OM.tex); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, OMB_N + OMB_P, OMB_N, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glGenFramebuffers(1, &OM.fb); glBindFramebuffer(GL_FRAMEBUFFER, OM.fb); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, OM.tex, 0); glGenRenderbuffers(1, &OM.prof); glBindRenderbuffer(GL_RENDERBUFFER, OM.prof); glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, OMB_N + OMB_P, OMB_N); glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, OM.prof);
    OM.pret = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE; if (!OM.pret) SDL_Log("ombres : cet appareil ne sait pas les dessiner, ombres rondes"); glBindFramebuffer(GL_FRAMEBUFFER, (GLuint)avant); glBindTexture(GL_TEXTURE_2D, 0);
}
static void ombreMesh(GLuint vbo, GLuint ibo, int n, const M4 *m, const float *os, int nos) {
    int pas = os ? VFOS : VF; glUniformMatrix4fv(OM.m, 1, GL_FALSE, m->m); glUniform1f(OM.peau, os ? 1 : 0); if (os) glUniform4fv(OM.os, nos * 3, os);
    glBindBuffer(GL_ARRAY_BUFFER, vbo); glEnableVertexAttribArray(0); glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, pas * 4, (void *)0); if (os) { glEnableVertexAttribArray(3); glEnableVertexAttribArray(4); glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, VFOS * 4, (void *)52); glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, VFOS * 4, (void *)68); }
    dessinerTriangles(ibo, n); STATS.ombreA++; STATS.ombreT += n / 3; if (os) { glDisableVertexAttribArray(3); glDisableVertexAttribArray(4); }
}
static M4 ombreVue(V3 dir, float cx, float cy, float d) {
    V3 x = vnorm(vcross(v3(0, 1, 0), dir)), y = vcross(dir, x), l[3] = {vmul(x, 1 / d), vmul(y, 1 / d), vmul(dir, -1 / OMB_LOIN)}; M4 m = m4id();
    for (int i = 0; i < 3; i++) { m.m[i] = l[i].x; m.m[4 + i] = l[i].y; m.m[8 + i] = l[i].z; } m.m[12] = -cx / d; m.m[13] = -cy / d; return m;
}
/* juste avant scene3D : ou = le centre de ce qu'on voit ; bl = les blocs du décor */
static void ombresPreparer(V3 ou, V3 dir, float force, const Bloc *bl, int nbl) {
    int n = NOMBN; NOMBN = NOMBOS = 0; if (!OM.pret) return; GLint avant = 0; glGetIntegerv(GL_FRAMEBUFFER_BINDING, &avant); V3 x = vnorm(vcross(v3(0, 1, 0), dir)), y = vcross(dir, x);
    glBindFramebuffer(GL_FRAMEBUFFER, OM.fb); glUseProgram(OM.po); glDisable(GL_BLEND); glEnable(GL_DEPTH_TEST); glDepthMask(GL_TRUE); glDepthFunc(GL_LESS); glDisable(GL_CULL_FACE); for (int i = 0; i < 6; i++) glDisableVertexAttribArray(i); glClearColor(1, 1, 1, 1); glEnable(GL_SCISSOR_TEST);
    float gx = roundf(ou.x / 4) * 4, gz = roundf(ou.z / 4) * 4;
    if (OM.refaire || gx != OM.gx || gz != OM.gz || vlen(vsub(dir, OM.dir)) > .001f) { V3 g = v3(gx, 0, gz); M4 id = m4id(); OM.refaire = 0; OM.gx = gx; OM.gz = gz; OM.dir = dir; OM.vx = vdot(g, x); OM.vy = vdot(g, y); OM.vue = ombreVue(dir, OM.vx, OM.vy, OMB_DEMI); glViewport(0, 0, OMB_N, OMB_N); glScissor(0, 0, OMB_N, OMB_N); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); glUniformMatrix4fv(OM.vp, 1, GL_FALSE, OM.vue.m);
        for (int i = 0; i < nbl; i++) { V3 q = m4point(OM.vue, vmul(vadd(bl[i].mn, bl[i].mx), .5f)); float r = vlen(vsub(bl[i].mx, bl[i].mn)) / 2 / OMB_DEMI; if (fabsf(q.x) < 1 + r && fabsf(q.y) < 1 + r) ombreMesh(bl[i].m.vbo, 0, bl[i].m.n, &id, NULL, 0); } }
    float pas = 2 * OMB_R / OMB_P, px = roundf(vdot(ou, x) / pas) * pas, py = roundf(vdot(ou, y) / pas) * pas; glScissor(OMB_N, 0, OMB_P, OMB_P); glViewport(OMB_N, 0, OMB_P, OMB_P); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); M4 v = ombreVue(dir, px, py, OMB_R); glUniformMatrix4fv(OM.vp, 1, GL_FALSE, v.m);
    for (int i = 0; i < n; i++) if (OMBN[i].n) ombreMesh(OMBN[i].vbo, OMBN[i].ibo, OMBN[i].n, &OMBN[i].m, OMBN[i].nos ? OMBOS + OMBN[i].os : NULL, OMBN[i].nos);
    glDisable(GL_SCISSOR_TEST); glEnable(GL_CULL_FACE); glBindFramebuffer(GL_FRAMEBUFFER, (GLuint)avant); glViewport(0, 0, ECR_L, ECR_H);
    M4 s = OM.vue; for (int c = 0; c < 4; c++) s.m[c * 4 + 2] *= .5f; s.m[14] += .5f - .0003f; ECL.m = s; ECL.decor = ECL.persos = 1; ECL.force = force; ECL.dk = OMB_DEMI / OMB_R; ECL.dx = (OM.vx - px) / OMB_R; ECL.dy = (OM.vy - py) / OMB_R; ECL.texO = OM.tex; OMB_C = ou;
}
