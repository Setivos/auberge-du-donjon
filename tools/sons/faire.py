"""Fabrique les sons du jeu : musiques.cx.js et bruits.cx.js → contenu/musiques/*.ogg et contenu/sons/*.ogg.

    python tools/sons/faire.py <dossier de chirp> [noms…]      (sans noms : tout)

chirp (https://github.com/uilianks/chirp, Node 22.18 au moins) synthétise des .wav ; ce script règle les niveaux et les écrit en .ogg (pip install soundfile numpy).
Les .ogg sont dans le dépôt : ce script ne sert que pour changer un son.
"""
import os, subprocess, sys, tempfile
import numpy as np, soundfile as sf
ICI = os.path.dirname(os.path.abspath(__file__)); CONTENU = os.path.join(ICI, '..', '..', 'contenu')
chirp, noms, T = os.path.join(sys.argv[1], 'bin', 'chirp.js'), sys.argv[2:], tempfile.mkdtemp(prefix='sons-')
SORTIE = os.environ.get('SONS_APERCUS', T)
# la crête de chaque bruitage, en dB : ce qui revient sans cesse est discret, ce qui compte s'entend
CRETES = {'deplacer': -19, 'ok': -13, 'retour': -14, 'menu': -16, 'or': -13, 'objet': -12, 'feu': -15, 'client': -15, 'pret': -11, 'epee': -15, 'lourd': -14, 'louche': -14, 'lance': -15,
          'roulade': -16, 'coup': -10, 'critique': -7, 'blesse': -7, 'fracas': -6, 'pare': -10, 'vaincu': -10, 'alerte': -10, 'signature': -8, 'niveau': -8, 'gardien-vaincu': -7}
L = [('musiques', 'music'), ('bruits', 'sfx')]
P = [subprocess.Popen(['node', chirp, 'build', os.path.join(ICI, s + '.cx.js'), '--out', os.path.join(SORTIE, s)] + (['--only', ','.join(noms)] if noms else []), stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding='utf-8') for s, _ in L]
for p, (s, d) in zip(P, L):
    t = p.communicate()[0]
    print(t)
    dos, vers = os.path.join(SORTIE, s, d), os.path.join(CONTENU, 'musiques' if s == 'musiques' else 'sons')
    os.makedirs(vers, exist_ok=True)
    for f in sorted(os.listdir(dos)) if os.path.isdir(dos) else []:
        if not f.endswith('.wav') or noms and f[:-4] not in noms:
            continue
        x, r = sf.read(os.path.join(dos, f), always_2d=True)
        if s == 'musiques':      # toutes au même volume moyen, sans dépasser
            x *= min(10 ** (-19 / 20) / np.sqrt((x ** 2).mean()), .84 / np.abs(x).max())
        else:                    # un bruitage est mono
            x = x.mean(axis=1, keepdims=True)
            x *= 10 ** ((-23 if f.startswith('pas-') else CRETES.get(f[:-4], -10)) / 20) / np.abs(x).max()
        o = os.path.join(vers, f[:-4] + '.ogg')
        with sf.SoundFile(o, 'w', r, x.shape[1], format='OGG', subtype='VORBIS', compression_level=.72) as h:
            for i in range(0, len(x), 8192):
                h.write(x[i:i + 8192])
        n = sf.info(o).frames
        print(f'{f[:-4]:16} {len(x) / r:6.2f} s  moyenne {20 * np.log10(np.sqrt((x ** 2).mean()) + 1e-9):6.1f} dB  crête {20 * np.log10(np.abs(x).max()):6.1f} dB  {os.path.getsize(o) // 1024:4} Ko' + ('' if n == len(x) else f'  LONGUEUR {n} au lieu de {len(x)}'))
