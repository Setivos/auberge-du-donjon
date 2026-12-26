// Les bruitages de L'Auberge du Donjon : du bois, du cuivre, de la vaisselle et une cloche de comptoir. Rien d'électronique.
// Fabriqués par tools/sons/faire.py → contenu/sons/<nom>.ogg ; les noms sont ceux de BRUITS (source/moteur/audio.h).

const bois = (f, v = 0.5, d = 0.05) => [tone({ wave: "sine", freq: f, to: f * 0.8, dur: 0.01, env: [0.001, d, 0, 0.03], vol: v }), tone({ wave: "sine", freq: f * 2.7, dur: 0.005, env: [0.001, d * 0.4, 0, 0.02], vol: v * 0.35 }),
  noise({ dur: 0.004, env: [0, 0.012, 0, 0.01], filter: { type: "bp", cutoff: f * 3, q: 1.2 }, vol: v * 0.6 })]
const metal = (f, v = 0.3, d = 0.4) => [tone({ wave: "fm", fm: { ratio: 2.76, index: 2.2, decay: 0.1 }, freq: f, dur: 0.01, env: [0.001, d, 0, 0.1], vol: v }), tone({ wave: "sine", freq: f * 5.4, dur: 0.005, env: [0.001, d * 0.3, 0, 0.05], vol: v * 0.2 })]
const cloche = (n, v = 0.3, d = 0.8) => [tone({ wave: "fm", fm: { ratio: 3.5, index: 1.8, decay: 0.3 }, freq: n, dur: 0.03, env: [0.001, d, 0, 0.4], vol: v }), tone({ wave: "sine", freq: n, dur: 0.03, env: [0.001, d * 1.2, 0, 0.4], vol: v * 0.6 })]
const luth = (n, v = 0.4, d = 0.3) => [tone({ wave: "saw", freq: n, dur: 0.03, env: [0.001, d, 0, 0.1], filter: { type: "lp", from: 5000, to: 700 }, vol: v * 0.7 }), tone({ wave: "triangle", freq: n, dur: 0.05, env: [0.002, d * 1.3, 0, 0.15], vol: v })]
const souffle = (de, a, d, v) => noise({ color: "pink", dur: d, env: [d * 0.35, d * 0.4, 0.2, d * 0.4], filter: { type: "bp", from: de, to: a, q: 1.1 }, vol: v })
const boum = (f, v, d) => tone({ wave: "sine", freq: f, to: f * 0.42, slide: d * 0.7, dur: d * 0.4, env: [0.002, d, 0, 0.08], vol: v })
const suite = (pas, l, f) => l.map((n, i) => at(i * pas, f(n, i)))
const petite = [reverb({ size: 0.35, damp: 0.6, mix: 0.12 })], grande = [reverb({ size: 0.7, damp: 0.4, mix: 0.22 })]

/* l'interface */
sfx("deplacer", { vol: 0.5 }, bois(620, 0.42, 0.03))
sfx("ok", { vol: 0.6 }, bois(520, 0.5, 0.05), at(0.055, bois(780, 0.5, 0.07)))
sfx("retour", { vol: 0.6 }, bois(560, 0.45, 0.05), at(0.06, bois(370, 0.45, 0.07)))
sfx("menu", { vol: 0.6 }, souffle(1500, 4200, 0.12, 0.5), at(0.1, bois(300, 0.4, 0.06)), at(0.13, noise({ color: "pink", dur: 0.04, env: [0.005, 0.06, 0, 0.03], filter: { type: "hp", cutoff: 2500 }, vol: 0.25 })))
sfx("or", { vol: 0.5, fx: petite }, metal(2100, 0.3, 0.12), at(0.06, metal(2650, 0.32, 0.16)), at(0.13, metal(2350, 0.24, 0.25)))
sfx("objet", { vol: 0.55, fx: petite }, bois(440, 0.4, 0.04), at(0.04, luth("D5", 0.4, 0.14)), at(0.11, luth("A5", 0.45, 0.24)))
sfx("trouvaille", { vol: 0.55, fx: grande }, suite(0.1, ["D5", "F#5", "A5", "D6"], (n, i) => luth(n, 0.42, i === 3 ? 0.6 : 0.22)), at(0.3, cloche("D6", 0.16, 0.7)))
sfx("rare", { vol: 0.55, fx: grande }, suite(0.075, ["A4", "D5", "F#5", "A5", "B5", "D6"], (n, i) => [luth(n, 0.32, 0.3), cloche(n, 0.13, i === 5 ? 1.1 : 0.4)]), at(0.42, noise({ dur: 0.3, env: [0.05, 0.4, 0, 0.3], filter: { type: "hp", cutoff: 7500 }, vol: 0.08 })))
sfx("niveau", { vol: 0.6, fx: grande }, suite(0.11, ["D4", "A4", "D5", "F#5"], (n) => tone({ wave: "fm", fm: { ratio: 1, index: 2.6, decay: 0.4 }, freq: n, dur: 0.1, env: [0.015, 0.1, 0.6, 0.1], vol: 0.3 })),
  at(0.44, ["A4", "D5", "F#5", "A5"].map((n) => tone({ wave: "fm", fm: { ratio: 1, index: 2.4, decay: 0.6 }, freq: n, dur: 0.5, env: [0.02, 0.2, 0.6, 0.35], vol: 0.17 }))), at(0.44, cloche("D6", 0.15, 0.9)))
sfx("forge", { vol: 0.5, fx: petite }, [0, 0.16, 0.36].map((t, i) => at(t, metal(i === 2 ? 1180 : 940, 0.42, i === 2 ? 0.6 : 0.2), bois(210, 0.4, 0.04))))
sfx("soin", { vol: 0.55, fx: grande }, [0, 0.09, 0.17].map((t, i) => at(t, tone({ wave: "sine", freq: 330 + i * 90, to: 520 + i * 130, slide: 0.06, dur: 0.05, env: [0.005, 0.05, 0.3, 0.04], vol: 0.35 }))), at(0.28, suite(0.06, ["F#5", "A5", "D6"], (n) => cloche(n, 0.17, 0.6))))

/* l'auberge */
sfx("cloche", { vol: 0.55, fx: grande }, cloche("A5", 0.4, 0.8), at(0.17, cloche("A5", 0.42, 1.4)))
sfx("feu", { vol: 0.55 }, noise({ color: "pink", dur: 0.35, env: [0.03, 0.2, 0.4, 0.3], filter: { type: "bp", from: 900, to: 380, q: 0.8 }, vol: 0.5 }), [0.05, 0.12, 0.16, 0.27, 0.38].map((t, i) => at(t, noise({ dur: 0.003, env: [0, 0.012, 0, 0.008], filter: { type: "bp", cutoff: 1900 + i * 430, q: 2.5 }, vol: 0.55, seed: 40 + i }))), at(0.02, metal(420, 0.16, 0.15)))
sfx("pret", { vol: 0.55, fx: petite }, metal(1560, 0.28, 0.16), at(0.09, cloche("F#6", 0.26, 0.4)))
sfx("client", { vol: 0.5, fx: petite }, [0, 0.07, 0.15].map((t, i) => at(t, cloche(["E6", "G6", "E6"][i], 0.13, 0.25))))
sfx("fache", { vol: 0.55 }, tone({ wave: "saw", freq: 210, to: 130, slide: 0.22, dur: 0.2, env: [0.02, 0.06, 0.7, 0.06], vibrato: { rate: 17, depth: 1.2 }, filter: { type: "bp", cutoff: 650, q: 1.2 }, vol: 0.6 }), at(0.24, bois(170, 0.6, 0.09)))
sfx("porte", { vol: 0.65, fx: grande }, tone({ wave: "saw", freq: 92, to: 138, slide: 0.32, dur: 0.32, env: [0.05, 0.05, 0.6, 0.06], vibrato: { rate: 23, depth: 1.6 }, filter: { type: "bp", cutoff: 900, q: 2.2 }, vol: 0.3 }), at(0.4, boum(120, 0.6, 0.2), bois(160, 0.5, 0.1)))

/* le donjon */
sfx("coffre", { vol: 0.6, fx: grande }, metal(700, 0.22, 0.06), at(0.07, tone({ wave: "saw", freq: 130, to: 210, slide: 0.18, dur: 0.18, env: [0.03, 0.03, 0.6, 0.04], vibrato: { rate: 26, depth: 1.5 }, filter: { type: "bp", cutoff: 1100, q: 2 }, vol: 0.26 })), at(0.28, suite(0.07, ["D5", "A5", "D6"], (n) => [luth(n, 0.32, 0.3), cloche(n, 0.12, 0.6)])))
sfx("casse", { vol: 0.6 }, noise({ dur: 0.03, env: [0.001, 0.12, 0, 0.05], filter: { type: "bp", from: 2600, to: 900, q: 0.8 }, vol: 0.6 }), bois(240, 0.5, 0.07), [0.05, 0.09, 0.15].map((t, i) => at(t, bois(520 + i * 210, 0.24, 0.03))))
sfx("coup", { vol: 0.62 }, boum(190, 0.6, 0.11), noise({ dur: 0.012, env: [0.001, 0.05, 0, 0.03], filter: { type: "lp", from: 3400, to: 700 }, vol: 0.6 }))
sfx("critique", { vol: 0.66, fx: petite }, boum(230, 0.7, 0.16), noise({ dur: 0.02, env: [0.001, 0.09, 0, 0.04], filter: { type: "lp", from: 6500, to: 900 }, vol: 0.65 }), at(0.012, metal(1320, 0.3, 0.28)))
sfx("blesse", { vol: 0.66 }, boum(150, 0.6, 0.14), noise({ dur: 0.015, env: [0.001, 0.07, 0, 0.04], filter: { type: "lp", cutoff: 1500 }, vol: 0.5 }), at(0.015, tone({ wave: "triangle", freq: 420, to: 230, slide: 0.13, dur: 0.1, env: [0.005, 0.06, 0.5, 0.06], vol: 0.35 })))
sfx("fracas", { vol: 0.75, fx: grande }, boum(105, 0.8, 0.34), noise({ color: "brown", dur: 0.12, env: [0.002, 0.28, 0, 0.14], filter: { type: "lp", from: 2400, to: 180 }, vol: 0.85 }), [0.09, 0.15, 0.23].map((t, i) => at(t, bois(260 - i * 40, 0.2, 0.05))))
sfx("epee", { vol: 0.5 }, souffle(1400, 4600, 0.13, 0.75), at(0.03, tone({ wave: "sine", freq: 2900, to: 3500, dur: 0.02, env: [0.01, 0.05, 0, 0.03], vol: 0.05 })))
sfx("lourd", { vol: 0.55 }, souffle(420, 1500, 0.2, 0.95))
sfx("louche", { vol: 0.5, fx: petite }, souffle(900, 2600, 0.12, 0.4), tone({ wave: "sine", freq: 520, to: 980, slide: 0.11, dur: 0.1, env: [0.008, 0.05, 0.5, 0.08], vol: 0.35 }), at(0.05, cloche("D6", 0.08, 0.3)))
sfx("lance", { vol: 0.5 }, tone({ wave: "triangle", freq: 340, to: 620, slide: 0.13, dur: 0.12, env: [0.01, 0.05, 0.5, 0.06], vol: 0.35 }), souffle(700, 1900, 0.16, 0.5))
sfx("pare", { vol: 0.52, fx: petite }, metal(1040, 0.4, 0.3), noise({ dur: 0.004, env: [0, 0.015, 0, 0.01], filter: { type: "hp", cutoff: 3000 }, vol: 0.35 }))
sfx("roulade", { vol: 0.52 }, [0, 0.09, 0.18].map((t, i) => at(t, noise({ color: "pink", dur: 0.05, env: [0.02, 0.05, 0, 0.03], filter: { type: "bp", cutoff: 700 + i * 170, q: 1 }, vol: 0.75, seed: 70 + i }), boum(110 - i * 8, 0.2, 0.05))))
sfx("vaincu", { vol: 0.58 }, tone({ wave: "triangle", freq: 460, to: 150, slide: 0.17, dur: 0.15, env: [0.004, 0.08, 0.4, 0.05], vol: 0.45 }), at(0.12, noise({ color: "pink", dur: 0.05, env: [0.006, 0.12, 0, 0.07], filter: { type: "lp", from: 3600, to: 600 }, vol: 0.6 })), at(0.13, bois(330, 0.35, 0.05)))
sfx("alerte", { vol: 0.58, fx: petite }, suite(0.07, ["D5", "G#5"], (n) => tone({ wave: "fm", fm: { ratio: 1, index: 3, decay: 0.2 }, freq: n, dur: 0.07, env: [0.004, 0.06, 0.6, 0.07], vol: 0.36 })))
sfx("signature", { vol: 0.66, fx: grande }, tone({ wave: "fm", fm: { ratio: 0.5, index: 3.4 }, freq: 74, to: 98, slide: 0.5, dur: 0.5, env: [0.08, 0.1, 0.8, 0.2], vol: 0.45 }), souffle(260, 1300, 0.55, 0.6), at(0.1, tone({ wave: "saw", freq: "D3", to: "G#3", slide: 0.4, dur: 0.4, env: [0.1, 0.05, 0.7, 0.12], filter: { type: "lp", cutoff: 1100 }, vol: 0.18 })))
sfx("gardien-vaincu", { vol: 0.6, fx: grande }, boum(100, 0.7, 0.4), suite(0.15, ["A4", "D5", "F#5", "A5"], (n) => at(0.1, tone({ wave: "fm", fm: { ratio: 1, index: 2.8, decay: 0.4 }, freq: n, dur: 0.13, env: [0.015, 0.08, 0.7, 0.08], vol: 0.3 }))),
  at(0.72, ["D4", "A4", "D5", "F#5", "B5"].map((n) => tone({ wave: "fm", fm: { ratio: 1, index: 2.4, decay: 0.9 }, freq: n, dur: 0.35, env: [0.02, 0.1, 0.7, 0.1], vol: 0.13 }))),
  at(1.14, ["D4", "A4", "D5", "F#5", "A5"].map((n) => tone({ wave: "fm", fm: { ratio: 1, index: 2.4, decay: 0.9 }, freq: n, dur: 0.8, env: [0.02, 0.2, 0.7, 0.5], vol: 0.14 })), cloche("D6", 0.16, 1.2)))
sfx("defaite", { vol: 0.6, fx: grande }, boum(130, 0.5, 0.3), suite(0.22, ["A4", "F4", "D4", "A3"], (n, i) => at(0.1, tone({ wave: "saw", freq: n, dur: i === 3 ? 0.6 : 0.18, env: [0.03, 0.1, 0.7, i === 3 ? 0.5 : 0.08], vibrato: { rate: 5, depth: 0.25, delay: 0.1 }, filter: { type: "lp", cutoff: 1300 }, vol: 0.3 }))))

/* les pas : quatre sols, deux pieds */
const pas = (nom, ...l) => l.forEach((x, i) => sfx(`pas-${nom}-${i + 1}`, { vol: 0.4 }, x))
pas("bois", bois(170, 0.5, 0.05), bois(150, 0.5, 0.055))
pas("pierre", ...[2500, 2150].map((f, i) => [noise({ dur: 0.008, env: [0.001, 0.03, 0, 0.015], filter: { type: "bp", cutoff: f, q: 1.4 }, vol: 0.5, seed: 90 + i }), boum(140, 0.3, 0.04)]))
pas("doux", ...[750, 640].map((f, i) => noise({ color: "pink", dur: 0.03, env: [0.008, 0.05, 0, 0.03], filter: { type: "bp", cutoff: f, q: 0.9 }, vol: 0.8, seed: 95 + i })))
pas("eau", ...[600, 520].map((f, i) => [noise({ dur: 0.05, env: [0.006, 0.09, 0, 0.05], filter: { type: "bp", from: 1700, to: f, q: 1.3 }, vol: 0.55, seed: 99 + i }), at(0.03, tone({ wave: "sine", freq: f, to: f * 1.7, slide: 0.05, dur: 0.04, env: [0.005, 0.04, 0, 0.02], vol: 0.22 }))]))
