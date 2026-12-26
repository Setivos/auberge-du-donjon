// Les musiques de L'Auberge du Donjon. Un même motif (la, ré, fa, la, si) ouvre le thème de l'auberge et revient partout :
// lent au titre, en mineur dans les caves, au galop chez les gardiens. Fabriquées par tools/sons/faire.py → contenu/musiques/<moment>.ogg
// Écriture : « A4:2 » dure deux pas, « A4 » un pas, « .:2 » est un silence ; chaque mesure est vérifiée.

const mel = (pas, texte) => texte.split("|").map((mes, k) => {
  let n = 0; const r = mes.trim().split(/\s+/).map((t) => { const [a, d] = t.split(":"); const l = +(d || 1); n += l; return [a, ...Array(l - 1).fill(a === "." ? "." : "-")].join(" ") }).join(" ")
  if (n !== pas) throw new Error(`mesure ${k + 1} : ${n} pas au lieu de ${pas} : ${mes}`)
  return r
}).join(" | ")
const ac = (nom, oct) => chord(nom, oct).split("+")
// un accompagnement : une fonction donne le motif d'une mesure à partir des notes de l'accord
const acc = (accords, oct, f) => accords.split(" ").map((c) => f(ac(c, oct), ac(c, oct + 1))).join(" | ")
const joint = (...l) => l.join(" | ")
const fois = (n, t) => Array(n).fill(t).join(" | ")
const muet = (pas, n) => fois(n, Array(pas).fill(".").join(" "))

inst("luth", (f, d, a) => [
  tone({ wave: "saw", freq: f, dur: 0.05, env: [0.001, 0.32, 0, 0.12], filter: { type: "lp", from: Math.min(f * 9, 7000), to: f * 1.6, q: 0.8 }, vol: a ? 0.34 : 0.26 }),
  tone({ wave: "triangle", freq: f, dur: 0.35, env: [0.002, 0.5, 0.05, 0.2], vol: 0.2 }),
  noise({ dur: 0.008, env: [0, 0.008, 0, 0.01], filter: { type: "bp", cutoff: 2600, q: 1 }, vol: 0.08 })])
inst("harpe", (f, d) => [
  tone({ wave: "sine", freq: f, dur: 0.1, env: [0.002, 1.3, 0, 0.6], vol: 0.26 }),
  tone({ wave: "triangle", freq: f * 2, dur: 0.05, env: [0.001, 0.35, 0, 0.2], vol: 0.07 })])
inst("flute", (f, d, a) => [
  tone({ wave: "sine", freq: f, dur: d * 0.94, env: [0.035, 0.1, 0.85, 0.09], vibrato: { rate: 5.2, depth: 0.16, delay: 0.22 }, vol: a ? 0.27 : 0.23 }),
  tone({ wave: "triangle", freq: f * 2, dur: d * 0.9, env: [0.05, 0.1, 0.5, 0.07], vol: 0.035 }),
  noise({ color: "pink", dur: d * 0.9, env: [0.01, 0.06, 0.25, 0.05], filter: { type: "bp", cutoff: Math.min(f * 2, 6000), q: 1.5 }, vol: 0.05 })])
inst("accordeon", (f, d) => [
  tone({ wave: "square", duty: 0.3, freq: f * 1.003, dur: d * 0.93, env: [0.03, 0.05, 0.85, 0.06], filter: { type: "lp", cutoff: 2600 }, tremolo: { rate: 5.5, depth: 0.12 }, vol: 0.085, pan: -0.2 }),
  tone({ wave: "saw", freq: f * 0.997, dur: d * 0.93, env: [0.03, 0.05, 0.85, 0.06], filter: { type: "lp", cutoff: 2200 }, vol: 0.075, pan: 0.2 })])
inst("vielle", (f, d) => [
  tone({ wave: "saw", freq: f, dur: d * 0.97, env: [0.05, 0.1, 0.8, 0.1], vibrato: { rate: 5, depth: 0.12, delay: 0.2 }, filter: { type: "lp", cutoff: Math.min(f * 5, 3600), q: 0.8 }, vol: 0.12 })])
inst("nappe", (f, d) => [
  tone({ wave: "saw", freq: f * 1.004, dur: d, env: [0.5, 0.2, 0.8, 0.9], filter: { type: "lp", cutoff: 900 }, vol: 0.055, pan: -0.5 }),
  tone({ wave: "saw", freq: f * 0.996, dur: d, env: [0.5, 0.2, 0.8, 0.9], filter: { type: "lp", cutoff: 900 }, vol: 0.055, pan: 0.5 })])
inst("basse", (f, d) => [
  tone({ wave: "triangle", freq: f, dur: Math.min(d * 0.85, 0.7), env: [0.004, 0.25, 0.45, 0.1], vol: 0.42 }),
  tone({ wave: "saw", freq: f, dur: 0.05, env: [0.001, 0.16, 0, 0.06], filter: { type: "lp", cutoff: 700 }, vol: 0.18 })])
inst("tuba", (f, d) => tone({ wave: "saw", freq: f, dur: d * 0.7, env: [0.02, 0.12, 0.6, 0.08], filter: { type: "lp", cutoff: 420, q: 0.9 }, vol: 0.5 }))
inst("pince", (f) => [   // pizzicato
  tone({ wave: "triangle", freq: f, dur: 0.04, env: [0.002, 0.16, 0, 0.08], vol: 0.36 }),
  tone({ wave: "saw", freq: f, dur: 0.02, env: [0.001, 0.07, 0, 0.04], filter: { type: "lp", cutoff: 1800 }, vol: 0.14 })])
inst("clarinette", (f, d) => tone({ wave: "square", duty: 0.5, freq: f, dur: d * 0.9, env: [0.025, 0.06, 0.8, 0.07], vibrato: { rate: 4.6, depth: 0.1, delay: 0.25 }, filter: { type: "lp", cutoff: Math.min(f * 4, 2600) }, vol: 0.17 }))
inst("marimba", (f) => [
  tone({ wave: "sine", freq: f, dur: 0.04, env: [0.001, 0.38, 0, 0.12], vol: 0.36 }),
  tone({ wave: "sine", freq: f * 3.93, dur: 0.01, env: [0.001, 0.06, 0, 0.03], vol: 0.12 })])
inst("celesta", (f) => [
  tone({ wave: "fm", fm: { ratio: 3.5, index: 1.6, decay: 0.25 }, freq: f, dur: 0.08, env: [0.001, 1.1, 0, 0.7], vol: 0.2 }),
  tone({ wave: "sine", freq: f * 2, dur: 0.05, env: [0.001, 0.5, 0, 0.3], vol: 0.06 })])
inst("cuivre", (f, d, a) => tone({ wave: "fm", fm: { ratio: 1, index: a ? 3.4 : 2.6, decay: 0.5 }, freq: f, dur: d * 0.9, env: [0.03, 0.12, 0.75, 0.1], vol: 0.2 }))
inst("cordes", (f, d) => [
  tone({ wave: "saw", freq: f * 1.003, dur: d * 0.6, env: [0.008, 0.07, 0.5, 0.05], filter: { type: "lp", cutoff: 2400 }, vol: 0.1, pan: -0.35 }),
  tone({ wave: "saw", freq: f * 0.997, dur: d * 0.6, env: [0.008, 0.07, 0.5, 0.05], filter: { type: "lp", cutoff: 1900 }, vol: 0.1, pan: 0.35 })])
// percussions : un tambour sur cadre, un tambourin, une cuillère en bois, l'enclume de la forge
inst("tambour", (f, d, a) => [tone({ wave: "sine", freq: 118, to: 62, slide: 0.09, dur: 0.05, env: [0.002, 0.2, 0, 0.08], vol: a ? 0.6 : 0.42 }), noise({ color: "brown", dur: 0.03, env: [0.001, 0.06, 0, 0.03], filter: { type: "lp", cutoff: 900 }, vol: 0.3 })])
inst("tambourin", (f, d, a) => noise({ dur: 0.02, env: [0.001, a ? 0.09 : 0.05, 0, 0.03], filter: { type: "hp", cutoff: 6500 }, vol: a ? 0.13 : 0.08 }))
inst("cuillere", (f, d, a) => [tone({ wave: "sine", freq: a ? 1150 : 920, dur: 0.01, env: [0.001, 0.035, 0, 0.02], vol: 0.2 }), noise({ dur: 0.004, env: [0, 0.01, 0, 0.01], filter: { type: "bp", cutoff: 2200, q: 2 }, vol: 0.16 })])
inst("enclume", (f, d, a) => [tone({ wave: "fm", fm: { ratio: 2.76, index: 3, decay: 0.12 }, freq: 880, dur: 0.02, env: [0.001, a ? 0.5 : 0.28, 0, 0.2], vol: 0.12 }), noise({ dur: 0.006, env: [0, 0.02, 0, 0.01], filter: { type: "hp", cutoff: 3000 }, vol: 0.12 })])

/* ---- le thème : 6/8 en ré ---- */
const A_AUB = mel(6, `A4:2 D5 F#5:2 A5 | B5:3 A5:2 F#5 | A5:2 F#5 D5:2 F#5 | E5:5 . | A4:2 D5 F#5:2 A5 | B5:2 D6 B5:2 G5 | A5:2 G5 F#5:2 E5 | D5:5 .`)
const B_AUB = mel(6, `F#5:2 G5 F#5:2 D5 | B4:3 D5:2 B4 | A4:2 D5 F#5:3 | E5:2 F#5 E5:3 | D5:2 F#5 B5:2 A5 | G5:2 B5 D6:2 B5 | A5 B5 A5 G5 F#5 E5 | E5:3 A4:3`)
const CA = "D G D A D G A D", CB = "Bm G D A Bm G A A"
const JIG = (c) => `${c[0]} . ${c[1]} ${c[2]} . ${c[1]}`, BAS6 = (c) => `${c[0]} - - ${c[2]} - .`, TENU6 = (c) => c.join("+") + " - - - - -"
song("auberge", { bpm: 88, steps: 3, fx: [reverb({ size: 0.55, damp: 0.5, mix: 0.16 }), limiter({ ceiling: 0.9 })] },
  track("luth", joint(A_AUB, muet(6, 8), muet(6, 8), A_AUB), { vol: 0.95, pan: -0.1 }),
  track("flute", joint(muet(6, 8), A_AUB, B_AUB, A_AUB), { pan: 0.18 }),
  track("luth", acc([CA, CA, CB, CA].join(" "), 3, JIG), { vol: 0.5, pan: -0.35 }),
  track("nappe", joint(muet(6, 8), acc([CA, CB, CA].join(" "), 3, TENU6)), { vol: 0.75 }),
  track("basse", acc([CA, CA, CB, CA].join(" "), 2, BAS6), { vol: 0.6 }),
  track("tambour", joint(muet(6, 8), fois(24, "x . . x . .")), { vol: 0.42 }),
  track("tambourin", joint(muet(6, 8), fois(24, ". . x . . x")), { vol: 0.6, pan: 0.3 }),
  track("cuillere", joint(muet(6, 16), fois(16, "x . x X . .")), { vol: 0.35, pan: -0.45 }))
song("titre", { bpm: 60, steps: 3, fx: [reverb({ size: 0.85, damp: 0.4, mix: 0.3 }), limiter({ ceiling: 0.9 })] },
  track("harpe", joint(A_AUB, B_AUB, A_AUB), { vol: 0.8 }),
  track("flute", joint(muet(6, 8), B_AUB, A_AUB), { vol: 0.6, pan: 0.2 }),
  track("harpe", acc([CA, CB, CA].join(" "), 3, (c, h) => `${c[0]} ${c[1]} ${c[2]} ${h[0]} ${c[2]} ${c[1]}`), { vol: 0.45, pan: -0.3 }),
  track("nappe", acc([CA, CB, CA].join(" "), 3, TENU6), { vol: 1 }),
  track("basse", acc([CA, CB, CA].join(" "), 2, (c) => `${c[0]} - - - - -`), { vol: 0.4 }))

/* ---- le service : un reel en sol, pressé ---- */
const A_SER = mel(8, `G5 D5 B4 D5 G5 B5 A5 G5 | E5 C5 E5 G5 A5 G5 E5 C5 | D5 B4 D5 G5 B5:2 A5 G5 | A5 F#5 D5 F#5 A5:2 .:2 | G5 D5 B4 D5 G5 B5 A5 G5 | E5 G5 C6 B5 A5 G5 E5 G5 | F#5 A5 C6 A5 F#5 D5 E5 F#5 | G5:2 B5 . G5:2 .:2`)
const B_SER = mel(8, `B5:2 G5 E5 G5 B5 A5 G5 | F#5:2 D5 B4 D5 F#5 E5 D5 | E5:2 G5 C6:2 B5 A5:2 | A5 B5 A5 F#5 D5:2 .:2 | B5:2 G5 E5 G5 B5 D6 B5 | C6:2 A5 G5 E5 G5 A5 B5 | C6 B5 A5 G5 F#5 A5 D6 C6 | B5 A5 F#5 D5 E5 F#5 G5 A5`)
const SA = "G C G D G C D G", SB = "Em Bm C D Em C D D"
const POMPE = (c) => `. ${c[1]}+${c[2]} . ${c[1]}+${c[2]} . ${c[1]}+${c[2]} . ${c[1]}+${c[2]}`, BAS8 = (c) => `${c[0]} - . . ${c[2]} - . .`
song("service", { bpm: 138, steps: 2, fx: [reverb({ size: 0.4, damp: 0.6, mix: 0.1 }), limiter({ ceiling: 0.9 })] },
  track("accordeon", joint(A_SER, A_SER, B_SER, A_SER)),
  track("luth", joint(muet(8, 8), A_SER, muet(8, 8), A_SER), { vol: 0.55, pan: -0.25 }),
  track("flute", joint(muet(8, 16), B_SER, muet(8, 8)), { vol: 0.75, pan: 0.25 }),
  track("luth", acc([SA, SA, SB, SA].join(" "), 3, POMPE), { vol: 0.5, pan: 0.3 }),
  track("basse", acc([SA, SA, SB, SA].join(" "), 2, BAS8), { vol: 0.62 }),
  track("tambour", "x . . . x . . ."), track("cuillere", ". . X . . . X x", { vol: 0.6, pan: -0.3 }), track("tambourin", ". x . x . x . X", { vol: 0.75, pan: 0.35 }))

/* ---- les caves : le motif en mineur, sur la pointe des pieds ---- */
const A_CAV = mel(8, `A4:2 D5 . F5:2 A5 . | A#5:3 A5 F5:2 .:2 | A5 . F5 . D5 . F5 . | E5:4 C#5:2 .:2 | A4:2 D5 . F5:2 A5 . | A#5:2 D6 . A#5:2 G5 . | A5 G5 F5 E5 C#5 . E5 . | D5:4 .:4`)
const B_CAV = mel(8, `F5:3 E5 D5:2 .:2 | A#4 . D5 . G5:2 F5 . | E5:6 .:2 | C#5 . E5 . A5:2 G5 . | D5:2 F5 . A#5:2 A5 . | C5:2 F5 . A5:2 G5 . | G5 F5 D5 A#4 G4 . A#4 . | A4:2 C#5 . E5:2 .:2`)
const VA = "Dm A# Dm A Dm Gm A Dm", VB = "Dm Gm A A A# F Gm A"
song("caves", { bpm: 102, steps: 2, swing: 0.18, fx: [reverb({ size: 0.8, damp: 0.45, mix: 0.24 }), limiter({ ceiling: 0.9 })] },
  track("clarinette", joint(A_CAV, B_CAV, A_CAV, muet(8, 4))),
  track("marimba", joint(muet(8, 16), A_CAV, muet(8, 4)), { vol: 0.35, pan: 0.3 }),
  track("pince", acc([VA, VB, VA, "Dm A# Gm A"].join(" "), 2, (c, h) => `${c[0]} . ${h[1]} . ${c[2]} . ${h[1]} .`), { vol: 0.9, pan: -0.15 }),
  track("nappe", acc([VA, VB, VA, "Dm A# Gm A"].join(" "), 3, (c) => c.join("+") + " - - - - - - -"), { vol: 0.55 }),
  track("cuillere", ". . x . . . x . | . . x . . x x .", { vol: 0.4, pan: 0.4 }), track("tambour", "x . . . . . . . | x . . . . . x .", { vol: 0.45 }))

/* ---- la champignonnière : mi dorien, à trois temps, comme sous l'eau ---- */
const A_CHA = mel(6, `B4:2 E5 G5 B5:2 | C#6:3 B5 A5:2 | G5:2 F#5 E5 B4:2 | F#5:4 .:2 | B4:2 E5 G5 B5:2 | C#6:2 E6 C#6 A5:2 | G5:2 E5 C5 G5:2 | F#5:4 D#5:2`)
const B_CHA = mel(6, `E5:3 G5 C6:2 | B5:3 A5 G5:2 | C6:2 B5 A5 E5:2 | G5:4 .:2 | E5:3 G5 C6:2 | D6:3 C6 A5:2 | B5:6 | A5:2 F#5:2 D#5:2`)
const HA = "Em A Em D Em A C B", HB = "C G Am Em C D Em B"
song("champignonniere", { bpm: 84, steps: 2, fx: [chorus({ rate: 0.5, depth: 0.005, mix: 0.3 }), delay({ time: 0.536, feedback: 0.3, mix: 0.16, pingpong: true }), reverb({ size: 0.9, damp: 0.35, mix: 0.3 }), limiter({ ceiling: 0.9 })] },
  track("marimba", joint(A_CHA, B_CHA, A_CHA)),
  track("flute", joint(muet(6, 8), B_CHA, muet(6, 8)), { vol: 0.5, pan: 0.25 }),
  track("harpe", acc([HA, HB, HA].join(" "), 3, (c, h) => `${c[0]} ${c[2]} ${h[0]} ${h[1]} ${h[0]} ${c[2]}`), { vol: 0.42, pan: -0.3 }),
  track("nappe", acc([HA, HB, HA].join(" "), 3, TENU6), { vol: 1.1 }),
  track("basse", acc([HA, HB, HA].join(" "), 2, (c) => `${c[0]} - - - . .`), { vol: 0.5 }),
  track("tambour", "x . . . . . | . . . . x .", { vol: 0.3 }))

/* ---- les cuisines englouties : une valse de marins ---- */
const A_CUI = mel(6, `D5:2 G5:2 A#5:2 | A5:3 G5 D5:2 | D#5:2 G5:2 C6:2 | A5:4 F#5:2 | D5:2 G5:2 A#5:2 | D6:3 C6 A#5:2 | A5:2 C6:2 F#5:2 | G5:4 .:2`)
const B_CUI = mel(6, `F5:2 A#5:2 D6:2 | C6:3 A5 F5:2 | A#5:2 G5:2 D5:2 | F#5:4 .:2 | G5:2 A#5:2 D#6:2 | D6:2 C6:2 G5:2 | F#5 G5 A5 A#5 C6 A5 | F#5:4 D5:2`)
const UA = "Gm Gm Cm D Gm D# D Gm", UB = "A# F Gm D D# Cm D D"
song("cuisines", { bpm: 138, steps: 2, fx: [reverb({ size: 0.75, damp: 0.5, mix: 0.2 }), limiter({ ceiling: 0.9 })] },
  track("accordeon", joint(A_CUI, A_CUI, B_CUI, A_CUI)),
  track("vielle", joint(muet(6, 8), A_CUI, B_CUI, muet(6, 8)), { vol: 0.7, pan: 0.3 }),
  track("celesta", joint(muet(6, 24), A_CUI), { vol: 0.45, pan: -0.3 }),
  track("tuba", acc([UA, UA, UB, UA].join(" "), 2, (c) => `${c[0]} - . . . .`), { vol: 0.75 }),
  track("luth", acc([UA, UA, UB, UA].join(" "), 3, (c) => `. . ${c[1]}+${c[2]} . ${c[1]}+${c[2]} .`), { vol: 0.5, pan: -0.3 }),
  track("tambour", "x . . . . .", { vol: 0.6 }), track("tambourin", ". . x . x .", { vol: 0.8, pan: 0.3 }))

/* ---- la forge : enclumes et cuivres en mi phrygien ---- */
const A_FOR = mel(8, `E4:3 B4 E5:2 D5 B4 | C5:3 A4 F4:2 A4 C5 | B4:2 E5 G5:2 F5 E5 . | D#5:4 F#5:2 B4:2 | E4:3 B4 E5:2 F5 G5 | E5:3 G5 C6:2 B5 G5 | A5:2 G5 F5:2 E5 C5 F5 | E5:6 .:2`)
const B_FOR = mel(8, `A4:2 C5 E5:3 D5 C5 | B4:3 G4 E4:4 | A4:2 C5 F5:3 E5 D5 | E5:4 G5:2 E5:2 | A5:3 G5 E5:2 C5:2 | F5:3 E5 C5:2 A4:2 | B4 D#5 F#5 A5 B5:2 A5 F#5 | D#5:4 B4:4`)
const FA = "Em F Em B Em C F Em", FB = "Am Em F C Am F B B"
song("forge", { bpm: 112, steps: 2, fx: [drive({ amount: 1.25 }), reverb({ size: 0.7, damp: 0.5, mix: 0.16 }), limiter({ ceiling: 0.9 })] },
  track("cuivre", joint(A_FOR, B_FOR, A_FOR)),
  track("vielle", joint(muet(8, 8), B_FOR, A_FOR), { vol: 0.6, pan: 0.3 }),
  track("cordes", acc([FA, FB, FA].join(" "), 2, (c) => Array(4).fill(`${c[0]} ${c[2]}`).join(" ")), { vol: 0.85 }),
  track("tuba", acc([FA, FB, FA].join(" "), 1, (c) => `${c[0]} - - . ${c[0]} - ${c[2]} .`), { vol: 0.75 }),
  track("tambour", "X . . x X . . . | X . . x X . x x"), track("enclume", ". . X . . . X . | . . X . . x X .", { vol: 0.75, pan: 0.25 }))

/* ---- le garde-manger de givre : célesta et grand silence ---- */
const A_GIV = mel(8, `E5:2 A5:2 C6:2 E6:2 | D6 C6 A5:4 .:2 | G5:2 C6:2 E6:2 D6 C6 | B5:6 .:2 | E5:2 A5:2 C6:2 E6:2 | F6:3 E6 C6:2 A5:2 | B5:2 G#5:2 E5:2 G#5:2 | A5:6 .:2`)
const B_GIV = mel(8, `A5:2 C6:2 F6:4 | E6:3 D6 C6:2 G5:2 | D6:2 A5:2 F5:2 A5:2 | E5:6 .:2 | A5:2 C6:2 F6:4 | G6:3 F6 D6:2 B5:2 | E6:4 D6:2 B5:2 | G#5:6 .:2`)
const GA = "Am F C G Am F E Am", GB = "F C Dm Am F G E E"
song("givre", { bpm: 92, steps: 2, fx: [delay({ time: 0.489, feedback: 0.32, mix: 0.16, pingpong: true }), reverb({ size: 0.95, damp: 0.25, mix: 0.34 }), limiter({ ceiling: 0.9 })] },
  track("celesta", joint(A_GIV, B_GIV, A_GIV)),
  track("flute", joint(muet(8, 16), A_GIV), { vol: 0.35, pan: 0.3, transpose: -12 }),
  track("harpe", acc([GA, GB, GA].join(" "), 3, (c, h) => `${c[0]} . ${c[2]} . ${h[1]} . ${c[2]} .`), { vol: 0.5, pan: -0.3 }),
  track("nappe", acc([GA, GB, GA].join(" "), 3, (c) => c.join("+") + " - - - - - - -"), { vol: 1.15 }),
  track("basse", acc([GA, GB, GA].join(" "), 2, (c) => `${c[0]} - - - - . . .`), { vol: 0.42 }),
  track("tambourin", ". . . . x . . .", { vol: 0.35 }))

/* ---- le désert des épices : une caravane en mi, tierce majeure et seconde mineure ---- */
const A_EPI = mel(8, `E5:3 F5 G#5:2 A5:2 | B5:3 A5 G#5 F5 E5:2 | F5:2 A5:2 C6 B5 A5:2 | G#5:2 F5 G#5 E5:2 .:2 | E5:3 F5 G#5:2 B5:2 | C6:3 B5 A5:2 G#5:2 | F5 G#5 A5 G#5 F5:2 D5:2 | E5:6 .:2`)
const B_EPI = mel(8, `A5:2 C6:2 E6:3 D6 | C6 D6 C6 B5 A5:4 | F5:2 A5:2 D6:3 C6 | B5 C6 B5 A5 G#5:4 | A5:2 C6:2 E6:3 F6 | E6 D6 C6 B5 A5:2 C6:2 | B5:2 A5 G#5 F5:2 A5:2 | G#5:6 .:2`)
const EA = "E E F E E Am Dm E", EB = "Am Am Dm E Am Am F E"
song("epices", { bpm: 104, steps: 2, fx: [delay({ time: 0.433, feedback: 0.25, mix: 0.1, pingpong: true }), reverb({ size: 0.7, damp: 0.45, mix: 0.18 }), limiter({ ceiling: 0.9 })] },
  track("flute", joint(A_EPI, muet(8, 8), B_EPI, A_EPI), { vol: 0.85 }),
  track("vielle", joint(muet(8, 8), A_EPI, B_EPI, muet(8, 8)), { vol: 0.6, pan: 0.25, transpose: -12 }),
  track("harpe", acc([EA, EA, EB, EA].join(" "), 3, (c, h) => `${c[0]} . ${c[2]} ${h[0]} . ${c[2]} ${h[0]} .`), { vol: 0.7, pan: -0.3 }),
  track("basse", acc([EA, EA, EB, EA].join(" "), 2, (c) => `${c[0]} - . ${c[0]} . . ${c[2]} .`), { vol: 0.6 }),
  track("tambour", "X . . x X . x ."), track("cuillere", ". x . . . . . x", { vol: 0.7 }), track("tambourin", "x . x x . x x .", { vol: 0.7, pan: 0.3 }))

/* ---- les gardiens : le motif au galop ---- */
const A_GAR = mel(8, `A4 D5 F5 A5 A#5:2 A5 F5 | D5:2 F5 D5 A4:2 .:2 | A#4 D5 F5 A#5 C6:2 A#5 F5 | A5:2 G5 E5 C#5:2 .:2 | A4 D5 F5 A5 D6:2 C6 A5 | A#5:2 A5 G5 D5:2 G5:2 | A5 G5 F5 E5 C#5 E5 G5 A#5 | A5:2 F5 D5 D5:2 .:2`)
const B_GAR = mel(8, `C6:3 A5 F5:2 A5:2 | G5:3 E5 C5:2 E5:2 | A#5:3 G5 D5:2 G5:2 | A5:6 .:2 | D6:3 C6 A#5:2 F5:2 | A#5:3 A5 G5:2 D5:2 | C#5 E5 A5 C#6 E6:2 C#6 A5 | G5 F5 E5 C#5 A4:4`)
const RA = "Dm Dm A# A Dm Gm A Dm", RB = "F C Gm Dm A# Gm A A"
song("gardien", { bpm: 156, steps: 2, fx: [reverb({ size: 0.6, damp: 0.5, mix: 0.13 }), limiter({ ceiling: 0.9 })] },
  track("cuivre", joint(A_GAR, muet(8, 8), B_GAR, A_GAR), { vol: 0.95 }),
  track("vielle", joint(muet(8, 8), A_GAR, B_GAR, A_GAR), { vol: 0.85, pan: 0.25 }),
  track("cordes", acc([RA, RA, RB, RA].join(" "), 3, (c, h) => `${c[0]} ${c[0]} ${c[1]} ${c[0]} ${c[2]} ${c[0]} ${c[1]} ${c[0]}`), { vol: 0.8 }),
  track("tuba", acc([RA, RA, RB, RA].join(" "), 2, (c) => `${c[0]} - . ${c[0]} ${c[2]} - ${c[0]} .`), { vol: 0.7 }),
  track("tambour", "X . x . X . x x"), track("cuillere", ". . X . . . X .", { vol: 0.9 }), track("tambourin", "x x X x x x X x", { vol: 0.8, pan: 0.3 }))
