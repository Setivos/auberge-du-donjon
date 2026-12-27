"""Le serveur de L'Auberge du Donjon, pour le NAS (Python seul, rien à installer) : il donne le contenu aux consoles et ouvre la page d'admin.

    python3 serveur.py [contenu] [port] [donnees]        (par défaut : contenu 8897 donnees)

Le jeu demande /manifest.json (l'empreinte de chaque fichier) et ne prend que ce qui a changé. La page /admin modifie les .json de contenu/ :
chaque enregistrement est vérifié, l'ancienne version est gardée dans donnees/sauvegardes/. Le mot de passe se choisit à la première visite avec
le code d'installation (affiché au démarrage et écrit dans donnees/code-installation.txt) ; seule son empreinte est gardée, jamais dans le dépôt.
"""
import hashlib, hmac, json, os, re, secrets, sys, threading, time
from http.cookies import SimpleCookie
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import unquote, urlparse

ICI = os.path.dirname(os.path.abspath(__file__))
CONTENU = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(ICI, 'contenu'))
PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 8897
DONNEES = os.path.abspath(sys.argv[3] if len(sys.argv) > 3 else os.path.join(ICI, 'donnees'))
ADMIN, CODE = os.path.join(DONNEES, 'admin.json'), os.path.join(DONNEES, 'code-installation.txt')
VERROU, SESSIONS, ESSAIS = threading.Lock(), {}, []
EMPREINTES = {}
CODES, ESSAIS_CODE = {}, []      # les codes pour rejoindre une partie : code -> (partie, fin)
PARTIES_MAX, PARTIE_MAX = 60, 400_000
CLASSEMENT_MAX = 100      # résultats gardés par jour
TYPES = {'.json': 'application/json; charset=utf-8', '.html': 'text/html; charset=utf-8', '.ttf': 'font/ttf', '.png': 'image/png', '.ogg': 'audio/ogg'}
COUPS = {'tranchant', 'contondant', 'perforant', 'feu', 'glace', 'foudre', 'eau', 'ombre', 'nature', 'neutre'}


def lire(p, defaut=None):
    try:
        with open(p, encoding='utf-8') as f:
            return json.load(f)
    except (OSError, ValueError):
        return defaut


def ecrire(p, texte):
    """Écrit à côté puis remplace : une coupure de courant ne laisse jamais un fichier à moitié écrit."""
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p + '.tmp', 'w', encoding='utf-8') as f:
        f.write(texte)
    os.replace(p + '.tmp', p)


def manifeste():
    f = {}
    for d, _, noms in os.walk(CONTENU):
        for n in noms:
            p = os.path.join(d, n)
            rel = os.path.relpath(p, CONTENU).replace(os.sep, '/')
            if n.startswith('.') or n.endswith('.tmp') or '/@' in '/' + rel:      # (les dossiers @eaDir du Synology)
                continue
            st = os.stat(p)
            cle = (st.st_mtime_ns, st.st_size)
            if EMPREINTES.get(p, (None,))[0] != cle:
                with open(p, 'rb') as h:
                    EMPREINTES[p] = (cle, hashlib.sha256(h.read()).hexdigest()[:20])
            f[rel] = EMPREINTES[p][1]
    return {'fichiers': f, 'tout': hashlib.sha256(json.dumps(f, sort_keys=True).encode()).hexdigest()[:20]}


def nombre(v, a, b):
    return isinstance(v, (int, float)) and not isinstance(v, bool) and a <= v <= b


GOUTS = {'simple', 'sucre', 'viande', 'mer', 'epice', 'ombre', 'raffine'}


def gouts_faux(x):
    g = x.get('gouts')
    return g is not None and (not isinstance(g, list) or not g or any(k not in GOUTS for k in g))


def verifier_service(d, ids):
    """Les clients, les moments et les réglages du service (absents d'un contenu d'avant les goûts)."""
    e, entier = [], lambda v, a, b: nombre(v, a, b) and v == int(v)
    raretes = {r.get('id') for r in lire(os.path.join(CONTENU, 'butin.json'), {}).get('raretes', [])}
    moments = d.get('moments', [])
    if not isinstance(moments, list) or len(moments) > 4 or not all(isinstance(m, dict) for m in moments):
        return ['Quatre moments au plus.']
    for m in moments:
        if gouts_faux(m):
            e.append(f"{m.get('nom')} : envies à revoir.")
        for k, a, b in (('debut', 0, 23), ('affluence', -80, 200), ('patience', -80, 200), ('pourboire', 0, 100)):
            if not entier(m.get(k), a, b):
                e.append(f"{m.get('nom')} : « {k} » doit être un entier de {a} à {b}.")
    if [m.get('debut') for m in moments] != sorted({m.get('debut') for m in moments if nombre(m.get('debut'), 0, 23)}):
        e.append("Les moments vont du plus tôt au plus tard, sans deux fois la même heure.")
    for c in d.get('clients', []):
        n = c.get('nom', '?')
        if gouts_faux(c):
            e.append(f'{n} : au moins un goût, parmi ceux qui existent.')
        if 'coeurs' in c and not entier(c['coeurs'], 1, 99):
            e.append(f'{n} : de 1 à 99 cœurs.')
        if c.get('moment') and c['moment'] not in {m.get('id') for m in moments}:
            e.append(f"{n} : moment inconnu « {c['moment']} ».")
        g = c.get('cadeau')
        if g is not None and (not isinstance(g, dict) or g.get('sorte') not in ('or', 'renom', 'objet', 'equipement') or not entier(g.get('nombre'), 1, 5 if g.get('sorte') == 'equipement' else 1e5)
                              or (g['sorte'] == 'objet' and g.get('objet') not in ids('objets.json', 'objets')) or (g['sorte'] == 'equipement' and g.get('rarete') not in raretes)):
            e.append(f'{n} : cadeau à revoir.')
        p = c.get('phrases')
        if p is not None and (not isinstance(p, dict) or any(not isinstance(p.get(k), list) or not 1 <= len(p[k]) <= 3 or any(not isinstance(t, str) or not t.strip() or len(t.encode()) > 71 for t in p[k]) for k in ('aime', 'content', 'decu'))):
            e.append(f'{n} : de une à trois phrases courtes (60 lettres) pour chaque humeur.')
    recettes = ids('recettes.json', 'recettes')
    for c in d.get('clients', []):      # (sans « quete » : un contenu d'avant les demandes)
        q = c.get('quete')
        if q is None:
            continue
        cible = {'objet': ('objets.json', 'objets'), 'monstre': ('monstres.json', 'monstres')}.get(q.get('sorte')) if isinstance(q, dict) else None
        if not cible or q.get('cible') not in ids(*cible) or not entier(q.get('nombre'), 1, 99) or q.get('recette') not in recettes:
            e.append(f"{c.get('nom', '?')} : demande à revoir (un objet ou un monstre, de 1 à 99, et une recette).")
        elif not str(q.get('phrase') or '').strip() or len(q['phrase'].encode()) > 119:
            e.append(f"{c.get('nom', '?')} : sa demande tient en une phrase (100 lettres).")
    for m in d.get('employes', []):
        if 'par_niveau' in m and not nombre(m['par_niveau'], 0, 100):
            e.append(f"{m.get('nom', '?')} : gain par niveau de 0 à 100.")
        t = m.get('talent')
        if t is not None and (not isinstance(t, dict) or not str(t.get('nom') or '').strip() or len(str(t['nom']).encode()) > 31 or len(str(t.get('texte') or '').encode()) > 89 or not entier(t.get('valeur'), 0, 100)):
            e.append(f"{m.get('nom', '?')} : talent à revoir (un nom, un texte court, une valeur de 0 à 100).")
    r = d.get('reglages_equipe')
    if r is not None:
        n = [r.get(f'niveau_{k}') for k in range(2, 6)] if isinstance(r, dict) else []
        if len(n) != 4 or not all(entier(x, 1, 999) for x in n) or n != sorted(set(n)):
            e.append('Équipe : les services demandés pour les niveaux 2 à 5 vont en montant, de 1 à 999.')
        elif not entier(r.get('talent'), 1, 5):
            e.append('Équipe : le talent vient du niveau 1 à 5.')
    r = d.get('reglages_evenements')
    if r is not None:
        for k, a, b in (('banquet_tous_les', 0, 99), ('banquet_delai', 1, 20), ('banquet_renom', 0, 1e5), ('banquet_gain', 0, 1000), ('marchand_chance', 0, 100), ('marchand_recette', 1, 100), *((('marchand_meuble', 1, 200),) if 'marchand_meuble' in r else ()), ('critique_chance', 0, 100), ('critique_gain', 0, 100), ('surprise_chance', 0, 100)):
            if not isinstance(r, dict) or not entier(r.get(k), a, b):
                e.append(f'Événements : « {k} » doit être un entier de {a} à {b:g}.')
    r = d.get('reglages_service')
    if r is not None:
        for k, b in (('envie_gout', 1000), ('envie_moment', 1000), ('plat_du_jour_demande', 100), ('plat_du_jour_prix', 100), ('pourboire_aime', 100), ('pourboire_geste', 100), ('brule_apres', 120), ('fidele_retour', 100), ('fidele_patience', 200)):
            if not isinstance(r, dict) or not entier(r.get(k), 0, b):
                e.append(f'Service : « {k} » doit être un entier de 0 à {b}.')
    return e


DECOR_FORMES = {'table': ('ronde', 'nappe', 'tonneau', 'champignon', 'marbre', 'barre', 'lune'), 'siege': ('tabouret', 'chaise', 'tonnelet', 'champignon', 'pouf', 'fauteuil'),
                'tapis': ('comptoir', 'allee', 'rond', 'peau', 'mousse'), 'mur': ('crepi', 'papier'), 'lumiere': ('bougie', 'lampion', 'lampe', 'bocal', 'cristal', 'chandelier'),
                'plante': ('pot', 'tournesol', 'arbuste', 'champignon', 'corail', 'lune')}
DECOR_EFFETS = ('', 'patience', 'pourboire', 'affluence', 'nuit', 'repas', 'vie', 'attaque', 'defense', 'critique', 'butin', 'or')


def verifier_decor(d):
    """Ce qui se choisit pour la salle, et les ambiances (absents d'un contenu d'avant la décoration)."""
    e, l = [], d.get('decor')
    if l is None:
        return e
    if not isinstance(l, list) or not 3 <= len(l) <= 64 or not all(isinstance(x, dict) for x in l):
        return ['Décor : de 3 à 64 modèles.']
    amb = d.get('ambiances')
    if amb is not None and (not isinstance(amb, list) or len(amb) > 12 or not all(isinstance(x, dict) for x in amb)):
        return ['Ambiances : douze au plus.']
    for x in amb or []:
        n = x.get('nom') or '?'
        if not x.get('id') or not str(x.get('nom') or '').strip() or len(str(x['nom']).encode()) > 39:
            e.append(f'{n} : une ambiance a un nom court (39 caractères).')
        if not re.fullmatch(r'#[0-9a-fA-F]{6}', str(x.get('couleur'))):
            e.append(f'{n} : une couleur, comme #5a8fd8.')
        for k in ('3', '6'):
            if x.get('effet' + k) not in DECOR_EFFETS or not nombre(x.get('valeur' + k), 0, 100) or x['valeur' + k] != int(x['valeur' + k]):
                e.append(f'{n} : le bonus à {k} modèles est un effet connu, de 0 à 100 %.')
    for x in l:
        n = x.get('nom', '?')
        if amb is not None and x.get('ambiance', '') not in ('', *(a.get('id') for a in amb)):
            e.append(f'{n} : ambiance inconnue.')
        if x.get('forme') not in DECOR_FORMES.get(x.get('sorte'), ()):
            e.append(f'{n} : sorte ou forme inconnue.')
        for k, b in (('prix', 1e6), ('renom', 1e5), ('valeur', 100)):
            if not nombre(x.get(k), 0, b) or x[k] != int(x[k]):
                e.append(f'{n} : « {k} » doit être un entier de 0 à {b:g}.')
        if x.get('effet') not in DECOR_EFFETS:
            e.append(f'{n} : effet inconnu.')
        if not (isinstance(x.get('couleurs'), list) and len(x['couleurs']) == 3 and all(re.fullmatch(r'#[0-9a-fA-F]{6}', str(c)) for c in x['couleurs'])):
            e.append(f'{n} : trois couleurs, comme #5a8fd8.')
    for s in DECOR_FORMES:
        if (s in ('table', 'tapis', 'mur') or any(x.get('sorte') == s for x in l)) and not any(x.get('sorte') == s and x.get('prix') == 0 for x in l):
            e.append(f'Décor : il faut au moins un modèle gratuit pour « {s} ».')
    return e


def verifier_fetes(d):
    """Les fêtes de saison (absentes d'un contenu d'avant elles)."""
    e, l = [], d.get('fetes')
    if l is None:
        return e
    if not isinstance(l, list) or len(l) > 8 or not all(isinstance(x, dict) for x in l):
        return ['Fêtes : huit au plus.']
    for x in l:
        n = x.get('nom', '?')
        for k in ('du', 'au'):
            m = re.fullmatch(r'(\d\d)-(\d\d)', str(x.get(k)))
            if not m or not 1 <= int(m[1]) <= 12 or not 1 <= int(m[2]) <= 31:
                e.append(f'{n} : la date « {k} » s\'écrit mois-jour, comme 12-25.')
        if x.get('decor') not in ('sapin', 'citrouille', 'lampions'):
            e.append(f'{n} : décor inconnu.')
        for k, b in (('affluence', 200), ('invites', 100), ('prime', 500)):
            if not nombre(x.get(k), 0, b):
                e.append(f'{n} : « {k} » va de 0 à {b} %.')
        if not (isinstance(x.get('phrases'), list) and len(x['phrases']) == 3 and all(isinstance(p, str) and 0 < len(p.encode()) < 72 for p in x['phrases'])):
            e.append(f'{n} : trois phrases courtes (ravi, servi, déçu).')
        if not (isinstance(x.get('couleurs'), list) and len(x['couleurs']) == 3 and all(re.fullmatch(r'#[0-9a-fA-F]{6}', str(c)) for c in x['couleurs'])):
            e.append(f'{n} : trois couleurs, comme #5a8fd8.')
    return e


def verifier_potager(d, ids):
    """Le jardin derrière l'auberge (absent d'un contenu d'avant lui)."""
    e, p = [], d.get('potager')
    n = d.get('enseignes')
    if n is not None and not (isinstance(n, dict) and all(isinstance(n.get(k), list) and 0 < len(n[k]) <= m and all(isinstance(x, str) and 0 < len(x.encode()) < 24 for x in n[k]) for k, m in (('debuts', 24), ('fins', 32)))):
        e.append('Enseignes : 1 à 24 débuts et 1 à 32 fins, de 23 caractères au plus.')
    a = d.get('reglages_allies')
    if a is not None and not (isinstance(a, dict) and nombre(a.get('repas'), 0, 50) and nombre(a.get('force'), 1, 500) and nombre(a.get('cadence'), 20, 1000)):
        e.append('Monstres alliés : repas de 0 à 50, force de 1 à 500 %, cadence de 20 à 1000 centièmes.')
    if p is None:
        return e
    if not isinstance(p, dict) or not isinstance(p.get('cultures'), list) or not 1 <= len(p['cultures']) <= 24:
        return ['Potager : de une à vingt-quatre cultures.']
    for k, a, b in (('parcelles', 1, 8), ('arrosage', 0, 300), ('jour_debut', 0, 12), ('jour_fin', 13, 24)):
        if not nombre(p.get(k), a, b):
            e.append(f'Potager : « {k} » va de {a} à {b}.')
    objets = ids('objets.json', 'objets')
    for c in p['cultures']:
        n = c.get('objet', '?')
        if objets and n not in objets:
            e.append(f'Potager : l\'ingrédient « {n} » n\'existe pas.')
        if c.get('forme') not in ('racine', 'feuilles', 'bulbe', 'champignon', 'fruits', 'grimpante') or c.get('pousse') not in ('toujours', 'jour', 'nuit'):
            e.append(f'Potager, {n} : forme ou moment inconnu.')
        for k, a, b in (('min', 1, 50), ('max', 1, 50), ('heures', 1, 200), ('prix', 0, 1e6)):
            if not nombre(c.get(k), a, b) or c[k] != int(c[k]):
                e.append(f'Potager, {n} : « {k} » doit être un entier de {a} à {b:g}.')
        if nombre(c.get('min'), 1, 50) and nombre(c.get('max'), 1, 50) and c['min'] > c['max']:
            e.append(f'Potager, {n} : le minimum dépasse le maximum.')
        if not re.fullmatch(r'#[0-9a-fA-F]{6}', str(c.get('couleur'))):
            e.append(f'Potager, {n} : une couleur, comme #5a8fd8.')
    return e


def verifier(nom, d):
    """Les erreurs d'un fichier avant de l'enregistrer : une liste de phrases, vide si tout va bien."""
    e, avant = [], lire(os.path.join(CONTENU, nom), {})
    if not isinstance(d, dict):
        return ['Le fichier doit être un objet { … }.']
    for k, v in avant.items():
        if k not in d:
            e.append(f'« {k} » a disparu.')
        elif type(v) in (list, dict) and type(d[k]) is not type(v):
            e.append(f'« {k} » a changé de sorte.')
    for k, v in d.items():
        if isinstance(v, list) and v and all(isinstance(x, dict) and 'id' in x for x in v):
            ids = [x['id'] for x in v]
            e += [f'{k} : « {i} » est là deux fois.' for i in sorted({i for i in ids if ids.count(i) > 1})]
            e += [f'{k} : identifiant invalide « {i} ».' for i in ids if not re.fullmatch(r'[a-z0-9-]{1,38}', str(i))]
    ids = lambda f, k: {x['id'] for x in lire(os.path.join(CONTENU, f), {}).get(k, [])}
    if nom == 'butin.json' and isinstance(d.get('tables'), dict):
        objets, raretes = ids('objets.json', 'objets'), {r.get('id') for r in d.get('raretes', []) if isinstance(r, dict)}
        if not nombre(d.get('pitie'), 1, 999):
            e.append('« pitie » doit être un nombre de 1 à 999.')
        if len(d.get('raretes', [])) != 5 or not all(nombre(r.get('poids'), 0, 1e6) for r in d['raretes']) or not sum(r['poids'] for r in d['raretes']):
            e.append('Il faut cinq raretés, avec des poids positifs.')
        for m in lire(os.path.join(CONTENU, 'monstres.json'), {}).get('monstres', []):
            if m.get('butin') not in d['tables']:
                e.append(f"{m['nom']} n'a plus de table de butin ({m.get('butin')}).")
        for c in ('bois', 'cuivre', 'or', 'secret'):
            if 'coffre:' + c not in d['tables']:
                e.append(f'La table coffre:{c} manque.')
        for t, v in d['tables'].items():
            n, o, lignes = v.get('nom', t), v.get('or'), v.get('lignes')
            if not (isinstance(o, list) and len(o) == 2 and all(nombre(x, 0, 1e6) and x == int(x) for x in o) and o[0] <= o[1]):
                e.append(f"{n} : l'or doit être [min, max], entiers, min ≤ max.")
            if not isinstance(lignes, list) or len(lignes) > 10:
                e.append(f'{n} : dix lignes au plus.')
                continue
            for i, l in enumerate(lignes, 1):
                if not nombre(l.get('chance'), 0, 100):
                    e.append(f'{n}, ligne {i} : la chance va de 0 à 100.')
                if l.get('tirage') == 'equipement':
                    if not nombre(l.get('niveau', 0), 0, 99):
                        e.append(f'{n}, ligne {i} : niveau de 0 à 99.')
                    if l.get('rarete_min', 'commun') not in raretes:
                        e.append(f'{n}, ligne {i} : rareté inconnue.')
                else:
                    if l.get('objet') not in objets:
                        e.append(f"{n}, ligne {i} : objet inconnu « {l.get('objet')} ».")
                    if not (nombre(l.get('min', 1), 1, 99) and nombre(l.get('max', 1), 1, 99) and l.get('min', 1) <= l.get('max', 1)):
                        e.append(f'{n}, ligne {i} : quantités de 1 à 99, min ≤ max.')
                c = (l.get('si') or {}).get('coup')
                if c and c not in COUPS:
                    e.append(f'{n}, ligne {i} : sorte de coup inconnue « {c} ».')
    if nom == 'monstres.json':
        tables = lire(os.path.join(CONTENU, 'butin.json'), {}).get('tables', {})
        for m in d.get('monstres', []):
            n = m.get('nom', '?')
            if m.get('butin') not in tables:
                e.append(f'{n} : table de butin inconnue.')
            if not (isinstance(m.get('etages'), list) and len(m['etages']) == 2 and all(nombre(x, 1, 99) for x in m['etages']) and m['etages'][0] <= m['etages'][1]):
                e.append(f'{n} : étages [min, max] à revoir.')
            for k, a, b in (('pv', 1, 1e6), ('atq', 0, 1e5), ('def', 0, 1e5), ('vitesse', 0, 12), ('taille', .2, 5), ('xp', 0, 1e6)):
                if not nombre(m.get(k), a, b):
                    e.append(f'{n} : « {k} » doit aller de {a:g} à {b:g}.')
    if nom == 'regles.json':
        e += [f'« {k} » doit être un nombre positif.' for k in {**avant, **d} if k != '_aide' and not nombre(d.get(k), 0, 1e4)]
        if nombre(d.get('duo_monstres_pv'), -1e9, .0999):
            e.append('« duo_monstres_pv » doit valoir au moins 0,1.')
    if nom == 'auberge.json':
        travaux = {t.get('id') for t in d.get('ameliorations', []) if isinstance(t, dict)}
        for t in d.get('ameliorations', []):
            if not nombre(t.get('prix'), 0, 1e6):
                e.append(f"{t.get('nom')} : prix à revoir.")
        for m in d.get('employes', []):
            if 'prix' not in m and 'effet' not in m:      # (un contenu d'avant les employés)
                continue
            n = m.get('nom', '?')
            for k, a, b in (('prix', 0, 1e6), ('renom', 0, 1e5), ('etage', 0, 99), ('valeur', 1, 100)):
                if not nombre(m.get(k), a, b) or m[k] != int(m[k]):
                    e.append(f'{n} : « {k} » doit être un entier de {a:g} à {b:g}.')
            if m.get('travaux') and m['travaux'] not in travaux:
                e.append(f"{n} : travaux inconnus « {m['travaux']} ».")
            if not str(m.get('effet') or '').strip():
                e.append(f"{n} : sans texte d'effet, il n'apparaît pas dans le jeu.")
        chambres = d.get('chambres', [])      # (absentes d'un contenu d'avant l'étage)
        if not isinstance(chambres, list) or len(chambres) > 8 or not all(isinstance(c, dict) for c in chambres):
            e.append('Huit chambres au plus.')
            chambres = []
        for c in chambres:
            n = c.get('nom', '?')
            for k, a, b in (('prix', 0, 1e6), ('renom', 0, 1e5), ('nuit', 0, 1e5)):
                if not nombre(c.get(k), a, b) or c[k] != int(c[k]):
                    e.append(f'{n} : « {k} » doit être un entier de {a:g} à {b:g}.')
            if c.get('travaux') not in travaux:
                e.append(f"{n} : travaux inconnus « {c.get('travaux')} ».")
            if not (isinstance(c.get('couleurs'), list) and len(c['couleurs']) == 2 and all(re.fullmatch(r'#[0-9a-fA-F]{6}', str(x)) for x in c['couleurs'])):
                e.append(f'{n} : deux couleurs, comme #5a8fd8.')
        if chambres:
            r = d.get('reglages_chambres')
            for k, b in (('clients', 100), ('soin', 500), ('trouvaille', 100)):
                if not isinstance(r, dict) or not nombre(r.get(k), 0, b):
                    e.append(f'Chambres : « {k} » doit aller de 0 à {b}.')
        r = d.get('reglages_journee')      # (absents d'un contenu d'avant le jour et la nuit)
        if r is not None:
            for k, a, b in (('secondes_par_heure', 5, 600), ('lever', 5, 11), ('coucher', 18, 23)):
                if not isinstance(r, dict) or not nombre(r.get(k), a, b) or r[k] != int(r[k]):
                    e.append(f'Journée : « {k} » doit être un entier de {a} à {b}.')
            for k, b in (('repas_prix', 300), ('plats_gardes', 99)):      # (absents d'un contenu d'avant les repas payés)
                if isinstance(r, dict) and k in r and (not nombre(r[k], 0, b) or r[k] != int(r[k])):
                    e.append(f'Journée : « {k} » doit être un entier de 0 à {b}.')
        e += verifier_service(d, ids)
        e += verifier_decor(d)
        e += verifier_fetes(d)
        e += verifier_potager(d, ids)
    if nom == 'recettes.json':
        objets = ids('objets.json', 'objets')
        promises = {(c.get('quete') or {}).get('recette'): c.get('nom') for c in lire(os.path.join(CONTENU, 'auberge.json'), {}).get('clients', [])}
        e += [f'« {i} » est encore promise par : {promises[i]}.' for i in promises if i and i not in {r.get('id') for r in d.get('recettes', [])}]
        for r in d.get('recettes', []):
            g = r.get('ingredients')
            if not isinstance(g, dict) or not 1 <= len(g) <= 5 or any(k not in objets or not nombre(v, 1, 99) for k, v in g.items()):
                e.append(f"{r.get('nom')} : de 1 à 5 ingrédients qui existent, de 1 à 99.")
            if not nombre(r.get('prix'), 0, 1e6):
                e.append(f"{r.get('nom')} : prix à revoir.")
            if gouts_faux(r):
                e.append(f"{r.get('nom')} : au moins un goût, parmi ceux qui existent.")
            if not isinstance(r.get('secrete', False), bool):
                e.append(f"{r.get('nom')} : « secrete » vaut true ou false.")
            if r.get('geste', 'saisir') not in ('saisir', 'remuer', 'assaisonner'):
                e.append(f"{r.get('nom')} : geste inconnu.")
    if nom == 'objets.json':
        utilises = {l['objet'] for t in lire(os.path.join(CONTENU, 'butin.json'), {}).get('tables', {}).values() for l in t['lignes'] if 'objet' in l}
        utilises |= {k for r in lire(os.path.join(CONTENU, 'recettes.json'), {}).get('recettes', []) for k in r['ingredients']}
        utilises |= {c['quete'].get('cible') for c in lire(os.path.join(CONTENU, 'auberge.json'), {}).get('clients', []) if (c.get('quete') or {}).get('sorte') == 'objet'}
        e += [f'« {i} » sert encore dans un butin, une recette ou une demande.' for i in sorted(utilises - {x.get('id') for x in d.get('objets', [])})]
    return e[:12]


def partie_fichier(i):
    return os.path.join(DONNEES, 'parties', i + '.json')


def empreinte(t):
    return hashlib.sha256(t.encode()).hexdigest()


def partie_ecrire(i, d, avant=None):
    """Enregistre une partie ; la première version remplacée de chaque jour est gardée (7 jours), et toute version écartée par un joueur aussi."""
    if avant:
        dos = os.path.join(DONNEES, 'parties', 'avant')
        c = os.path.join(dos, f"{i}-{time.strftime('%Y%m%d')}.json")
        if not os.path.exists(c):
            ecrire(c, json.dumps(avant, ensure_ascii=False))
            for x in sorted(x for x in os.listdir(dos) if re.fullmatch(i + r'-\d{8}\.json', x))[:-7]:
                os.remove(os.path.join(dos, x))
    d['quand'] = int(time.time())
    ecrire(partie_fichier(i), json.dumps(d, ensure_ascii=False))


def code_nouveau(i):
    for c in [c for c, (p, fin) in CODES.items() if fin < time.time() or p == i]:
        del CODES[c]
    while True:
        c = f'{secrets.randbelow(10**6):06d}'
        if c not in CODES:
            CODES[c] = (i, time.time() + 600)
            return c


def partie_api(d):
    """La partie partagée. Répond toujours 200 : le jeu ne lit que les réponses réussies ; « erreur » est une phrase pour le joueur."""
    a, jeton, neuve = d.get('action'), str(d.get('jeton', '')), d.get('partie')
    if a in ('creer', 'poser') and (not isinstance(neuve, dict) or not isinstance(neuve.get('reserve'), dict) or len(json.dumps(neuve)) > PARTIE_MAX):
        return {'erreur': 'Cette partie est illisible.'}
    if a == 'creer':
        os.makedirs(os.path.join(DONNEES, 'parties'), exist_ok=True)
        if sum(x.endswith('.json') for x in os.listdir(os.path.join(DONNEES, 'parties'))) >= PARTIES_MAX:
            return {'erreur': 'Le NAS garde déjà trop de parties.'}
        i, s = secrets.token_hex(8), secrets.token_urlsafe(24)
        partie_ecrire(i, {'version': 1, 'jetons': [empreinte(s)], 'partie': neuve})
        return {'ok': True, 'jeton': f'{i}.{s}', 'version': 1}
    if a == 'rejoindre':
        ESSAIS_CODE[:] = [t for t in ESSAIS_CODE if t > time.time() - 300]
        if len(ESSAIS_CODE) >= 12:
            return {'erreur': "Trop d'essais : attendez cinq minutes."}
        i, fin = CODES.pop(str(d.get('code', '')), ('', 0))
        g = lire(partie_fichier(i)) if i and fin > time.time() else None
        if not g:
            ESSAIS_CODE.append(time.time())
            return {'erreur': "Ce code n'est pas le bon, ou il a expiré."}
        s = secrets.token_urlsafe(24)
        g['jetons'] = (g['jetons'] + [empreinte(s)])[-12:]
        ecrire(partie_fichier(i), json.dumps(g, ensure_ascii=False))
        return {'ok': True, 'jeton': f'{i}.{s}', 'version': g['version'], 'partie': g['partie']}
    i, _, s = jeton.partition('.')
    g = lire(partie_fichier(i)) if re.fullmatch(r'[0-9a-f]{16}', i) else None
    if not g or not any(hmac.compare_digest(empreinte(s), x) for x in g['jetons']):
        return {'erreur': 'Le NAS ne connaît plus cette partie.', 'inconnu': True}
    if a == 'code':
        return {'ok': True, 'code': code_nouveau(i)}
    if a == 'quitter':
        g['jetons'].remove(empreinte(s))
        ecrire(partie_fichier(i), json.dumps(g, ensure_ascii=False))
        return {'ok': True}
    if a == 'prendre':
        return {'ok': True, 'version': g['version']} if d.get('version') == g['version'] else {'ok': True, 'version': g['version'], 'partie': g['partie']}
    if a == 'poser':
        if d.get('version') != g['version']:
            return {'conflit': True, 'version': g['version'], 'partie': g['partie']}
        partie_ecrire(i, {**g, 'version': g['version'] + 1, 'partie': neuve}, g)
        return {'ok': True, 'version': g['version'] + 1}
    return {'erreur': 'Demande inconnue.'}


def classement_fichier(jour):
    return os.path.join(DONNEES, 'classements', f'{jour}.json')


def classement_trie(jour):
    """[(clé, résultat)], le meilleur d'abord : étage, puis monstres, puis temps ; à égalité, le premier arrivé."""
    return sorted((lire(classement_fichier(jour)) or {}).items(), key=lambda x: (-x[1]['etage'], -x[1]['tues'], x[1]['temps'], x[1]['quand']))


def classement_api(d):
    """Le défi du jour. Toujours 200, comme partie_api ; « refus » : inutile de renvoyer ce résultat."""
    jour, cle = d.get('jour'), d.get('cle')
    if type(jour) is not int or not isinstance(cle, str) or not re.fullmatch(r'[0-9a-zA-Z]{16,40}', cle):
        return {'erreur': 'Demande illisible.', 'refus': True}
    try:
        t = time.mktime(time.strptime(str(jour), '%Y%m%d'))
    except (ValueError, OverflowError):
        return {'erreur': 'Ce jour n\'existe pas.', 'refus': True}
    if abs(time.time() - t) > 4 * 86400:
        return {'erreur': 'Ce défi est terminé : vérifiez la date de la console.', 'refus': True}
    moi = empreinte(cle)
    if d.get('action') == 'poser':
        nom = ' '.join(''.join(c for c in str(d.get('nom', '')) if c.isprintable()).split())
        if not 0 < len(nom.encode()) < 48 or any(type(d.get(k)) is not int or not a <= d[k] <= b for k, a, b in (('etage', 1, 99), ('tues', 0, 5000), ('temps', 0, 86400))):
            return {'erreur': 'Ce résultat est illisible.', 'refus': True}
        c = lire(classement_fichier(jour)) or {}
        if moi not in c and len(c) >= CLASSEMENT_MAX:
            return {'erreur': 'Le classement du jour est complet.', 'refus': True}
        c[moi] = {**c[moi], 'nom': nom} if moi in c else {'nom': nom, 'etage': d['etage'], 'tues': d['tues'], 'temps': d['temps'], 'quand': int(time.time())}
        dos = os.path.join(DONNEES, 'classements')
        os.makedirs(dos, exist_ok=True)
        ecrire(classement_fichier(jour), json.dumps(c, ensure_ascii=False))
        for x in sorted(x for x in os.listdir(dos) if re.fullmatch(r'\d{8}\.json', x))[:-30]:
            os.remove(os.path.join(dos, x))
    elif d.get('action') != 'lire':
        return {'erreur': 'Demande inconnue.', 'refus': True}
    l = classement_trie(jour)
    hier = classement_trie(time.strftime('%Y%m%d', time.localtime(t - 43200)))
    return {'ok': True, 'jour': jour, 'total': len(l), 'rang': next((i + 1 for i, x in enumerate(l) if x[0] == moi), 0),
            'lignes': [{**{k: r[k] for k in ('nom', 'etage', 'tues', 'temps')}, 'moi': c == moi} for c, r in l[:10]],
            **({'hier': {'nom': hier[0][1]['nom'], 'etage': hier[0][1]['etage']}} if hier else {})}


def classements_liste():
    dos = os.path.join(DONNEES, 'classements')
    j = sorted((x[:-5] for x in (os.listdir(dos) if os.path.isdir(dos) else []) if re.fullmatch(r'\d{8}\.json', x)), reverse=True)[:7]
    return [{'jour': x, 'lignes': [{k: r[k] for k in ('nom', 'etage', 'tues', 'temps')} for _, r in classement_trie(x)]} for x in j]


def parties_liste():
    dos, l = os.path.join(DONNEES, 'parties'), []
    for x in os.listdir(dos) if os.path.isdir(dos) else []:
        g = lire(os.path.join(dos, x)) if x.endswith('.json') else None
        if g:
            l.append({'id': x[:-5], 'quand': g.get('quand', 0), 'consoles': len(g['jetons']), **{k: g['partie'].get(k, 0) for k in ('niveau', 'po', 'renom', 'record')}})
    return sorted(l, key=lambda p: -p['quand'])


class Page(BaseHTTPRequestHandler):
    protocol_version = 'HTTP/1.1'

    def log_message(self, *a):
        if os.environ.get('AUBERGE_JOURNAL'):
            super().log_message(*a)

    def rendre(self, code, corps, genre='application/json; charset=utf-8', **entetes):
        if not isinstance(corps, bytes):
            corps = json.dumps(corps, ensure_ascii=False).encode()
        self.send_response(code)
        self.send_header('Content-Type', genre)
        self.send_header('Content-Length', str(len(corps)))
        self.send_header('Cache-Control', 'no-store')
        self.send_header('X-Content-Type-Options', 'nosniff')
        self.send_header('X-Frame-Options', 'DENY')
        for k, v in entetes.items():
            self.send_header(k.replace('_', '-'), v)
        self.end_headers()
        if self.command != 'HEAD':
            self.wfile.write(corps)

    def connecte(self):
        c = SimpleCookie(self.headers.get('Cookie', ''))
        j = c['auberge'].value if 'auberge' in c else ''
        return SESSIONS.get(j, 0) > time.time()

    def do_GET(self):
        try:
            u = urlparse(self.path)
            p = unquote(u.path)
            if p in ('/', '/admin', '/admin/'):
                with open(os.path.join(ICI, 'admin.html'), 'rb') as f:
                    return self.rendre(200, f.read(), TYPES['.html'])
            if p == '/manifest.json':
                m = manifeste()
                return self.rendre(200, {'inchange': True} if f"connu={m['tout']}" in u.query.split('&') else m)
            if p == '/api/etat':
                return self.rendre(200, {'connecte': self.connecte(), 'installe': os.path.exists(ADMIN)})
            f = os.path.realpath(os.path.join(CONTENU, p.lstrip('/')))
            if f.startswith(os.path.realpath(CONTENU) + os.sep) and os.path.isfile(f):
                with open(f, 'rb') as h:
                    return self.rendre(200, h.read(), TYPES.get(os.path.splitext(f)[1], 'application/octet-stream'))
            self.rendre(404, {'erreur': 'Introuvable'})
        except (BrokenPipeError, ConnectionResetError):
            pass

    do_HEAD = do_GET

    def do_POST(self):
        n = int(self.headers.get('Content-Length') or 0)
        if n > 8_000_000:
            self.close_connection = True
            return self.rendre(413, {'erreur': 'Trop gros'})
        corps = self.rfile.read(n)
        if not self.headers.get('Content-Type', '').startswith('application/json'):      # (un formulaire d'un autre site ne peut pas envoyer du json)
            return self.rendre(415, {'erreur': 'json attendu'})
        try:
            d = json.loads(corps)
        except ValueError as x:
            return self.rendre(400, {'erreur': f'JSON invalide : {x}'})
        p = unquote(urlparse(self.path).path)
        if p == '/api/connexion':
            return self.connexion(d if isinstance(d, dict) else {})
        if p == '/api/partie':
            with VERROU:
                return self.rendre(200, partie_api(d if isinstance(d, dict) else {}))
        if p == '/api/classement':
            with VERROU:
                return self.rendre(200, classement_api(d if isinstance(d, dict) else {}))
        if not self.connecte():
            return self.rendre(401, {'erreur': 'Il faut se connecter.'})
        if p == '/api/classements':
            return self.rendre(200, classements_liste())
        if p == '/api/parties':
            return self.rendre(200, parties_liste())
        if p == '/api/parties/code':
            i = str(d.get('id', '')) if isinstance(d, dict) else ''
            with VERROU:
                if not re.fullmatch(r'[0-9a-f]{16}', i) or not os.path.exists(partie_fichier(i)):
                    return self.rendre(404, {'erreur': "Cette partie n'existe plus."})
                return self.rendre(200, {'code': code_nouveau(i)})
        m = re.fullmatch(r'/api/contenu/([a-z-]+\.json)', p)
        if m and os.path.isfile(os.path.join(CONTENU, m[1])):
            with VERROU:
                f = os.path.join(CONTENU, m[1])
                with open(f, encoding='utf-8') as h:
                    ancien = h.read()
                vu = self.headers.get('X-Version')
                if vu and vu != hashlib.sha256(ancien.encode()).hexdigest()[:20]:
                    return self.rendre(409, {'erreur': "Ce fichier a changé entre-temps (un autre onglet ?). Rechargez la page avant d'enregistrer."})
                e = verifier(m[1], d)
                if e:
                    return self.rendre(422, {'erreur': '\n'.join(e)})
                ecrire(os.path.join(DONNEES, 'sauvegardes', time.strftime('%Y%m%d-%H%M%S-') + m[1]), ancien)
                gardes = sorted(x for x in os.listdir(os.path.join(DONNEES, 'sauvegardes')) if x.endswith('-' + m[1]))
                for x in gardes[:-40]:
                    os.remove(os.path.join(DONNEES, 'sauvegardes', x))
                t = json.dumps(d, ensure_ascii=False, indent=1)
                ecrire(f, t)
            return self.rendre(200, {'ok': True, 'version': hashlib.sha256(t.encode()).hexdigest()[:20]})
        self.rendre(404, {'erreur': 'Introuvable'})

    def connexion(self, d):
        mdp = str(d.get('mdp', ''))
        with VERROU:
            ESSAIS[:] = [t for t in ESSAIS if t > time.time() - 300]
            if len(ESSAIS) >= 12:
                return self.rendre(429, {'erreur': "Trop d'essais : attendez cinq minutes."})
            a = lire(ADMIN)
            if a is None:
                with open(CODE, encoding='utf-8') as f:
                    code = f.read().strip()
                if not hmac.compare_digest(str(d.get('code', '')).strip().encode(), code.encode()):
                    ESSAIS.append(time.time())
                    return self.rendre(403, {'erreur': "Le code d'installation n'est pas le bon (donnees/code-installation.txt)."})
                if len(mdp) < 8:
                    return self.rendre(422, {'erreur': 'Huit caractères au moins.'})
                sel = secrets.token_hex(16)
                ecrire(ADMIN, json.dumps({'sel': sel, 'mdp': hashlib.pbkdf2_hmac('sha256', mdp.encode(), sel.encode(), 200000).hex()}))
                os.chmod(ADMIN, 0o600)
                os.remove(CODE)
            elif not hmac.compare_digest(hashlib.pbkdf2_hmac('sha256', mdp.encode(), a['sel'].encode(), 200000).hex(), a['mdp']):
                ESSAIS.append(time.time())
                return self.rendre(403, {'erreur': "Ce n'est pas le bon mot de passe."})
            j = secrets.token_urlsafe(32)
            SESSIONS[j] = time.time() + 30 * 86400
        self.rendre(200, {'ok': True}, Set_Cookie=f'auberge={j}; HttpOnly; SameSite=Strict; Path=/; Max-Age=2592000')


if __name__ == '__main__':
    os.makedirs(DONNEES, exist_ok=True)
    if not os.path.exists(ADMIN) and not os.path.exists(CODE):
        ecrire(CODE, secrets.token_hex(4) + '\n')
        os.chmod(CODE, 0o600)
    if not os.path.exists(ADMIN):
        print("Première visite : le code d'installation est dans", CODE, flush=True)
    print(f"L'Auberge du Donjon : http://0.0.0.0:{PORT}/admin   contenu : {CONTENU}", flush=True)
    ThreadingHTTPServer(('0.0.0.0', PORT), Page).serve_forever()
