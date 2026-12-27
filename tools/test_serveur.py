"""Le serveur et le jeu ensemble, sur une copie du contenu : mot de passe, refus des erreurs, enregistrement du butin, puis la console qui le prend."""
import json, os, re, shutil, subprocess, sys, tempfile, time, urllib.error, urllib.request
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
T = tempfile.mkdtemp(prefix='auberge-'); PORT = 8931; U = f'http://127.0.0.1:{PORT}'; ERR = 0; COOKIE = ''
shutil.copytree(R + '/contenu', T + '/contenu')
S = subprocess.Popen([sys.executable, R + '/serveur/serveur.py', T + '/contenu', str(PORT), T + '/donnees'], stdout=subprocess.DEVNULL)
def ok(v, t):
    global ERR
    print('[test]', 'ok :' if v else 'ERREUR :', t); ERR += not v
def req(p, d=None, **h):
    global COOKIE
    q = urllib.request.Request(U + p, None if d is None else json.dumps(d).encode(), {'Content-Type': 'application/json', 'Cookie': COOKIE, **h})
    try:
        r = urllib.request.urlopen(q, timeout=10); c = r.headers.get('Set-Cookie')
        if c: COOKIE = c.split(';')[0]
        return r.status, r.read()
    except urllib.error.HTTPError as e:
        return e.code, e.read()
def jouer(test='nas', console='console', **plus):
    env = {**os.environ, 'AUBERGE_NAS': U, 'AUBERGE_DATA': T + '/' + console, 'AUBERGE_CAPTURES': os.environ.get('AUBERGE_CAPTURES', T), 'AUBERGE_TEST': test, **plus, 'SDL_AUDIODRIVER': 'dummy', 'AUBERGE_LISSAGE': '0'}
    c = ['./build-pc/auberge'] if os.environ.get('DISPLAY') else ['xvfb-run', '-a', './build-pc/auberge']
    return subprocess.run(c, cwd=R, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=60, encoding='utf-8').stdout
try:
    for _ in range(50):
        try: req('/api/etat'); break
        except OSError: time.sleep(.1)
    b = json.loads(req('/butin.json')[1])
    ok(req('/api/contenu/butin.json', b)[0] == 401, "sans connexion, rien ne s'enregistre")
    ok(req('/api/connexion', {'mdp': 'motdepasse', 'code': 'faux'})[0] == 403, "un mauvais code d'installation est refusé")
    code = open(T + '/donnees/code-installation.txt').read().strip()
    ok(req('/api/connexion', {'mdp': 'motdepasse', 'code': code})[0] == 200, 'le mot de passe se choisit avec le code')
    ok('motdepasse' not in open(T + '/donnees/admin.json').read(), "le mot de passe n'est gardé qu'en empreinte")
    g = COOKIE; COOKIE = ''; ok(req('/api/connexion', {'mdp': 'autrechose'})[0] == 403, 'un mauvais mot de passe est refusé'); COOKIE = g
    for p in ('/../serveur.py', '/%2e%2e/donnees/admin.json', '/..%2fdonnees/admin.json'): ok(req(p)[0] == 404, 'on ne sort pas du contenu : ' + p)
    l = b['tables']['monstre:croutard']['lignes'][0]; bon = l['chance']
    for k, v in (('chance', 140), ('objet', 'nexiste-pas'), ('max', 0)):
        s = l[k]; l[k] = v; ok(req('/api/contenu/butin.json', b)[0] == 422, f'une table fausse est refusée ({k} = {v})'); l[k] = s
    t = b['tables'].pop('coffre:or'); ok(req('/api/contenu/butin.json', b)[0] == 422, 'une table qui manque est refusée'); b['tables']['coffre:or'] = t
    a = json.loads(req('/auberge.json')[1]); g = a['employes'][0]
    for k, v in (('valeur', 0), ('prix', -5), ('travaux', 'nexiste-pas'), ('effet', '')):
        s = g[k]; g[k] = v; ok(req('/api/contenu/auberge.json', a)[0] == 422, f'un employé faux est refusé ({k} = {v})'); g[k] = s
    g = a['chambres'][0]
    for k, v in (('nuit', -1), ('travaux', 'nexiste-pas'), ('couleurs', ['bleu'])):
        s = g[k]; g[k] = v; ok(req('/api/contenu/auberge.json', a)[0] == 422, f'une chambre fausse est refusée ({k} = {v})'); g[k] = s
    g = a['reglages_journee']
    for k, v in (('secondes_par_heure', 0), ('lever', 14), ('coucher', 22.5), ('repas_prix', -1), ('plats_gardes', 200)):
        s = g[k]; g[k] = v; ok(req('/api/contenu/auberge.json', a)[0] == 422, f'une journée fausse est refusée ({k} = {v})'); g[k] = s
    for g, k, v in ((a['clients'][0], 'gouts', ['caillou']), (a['clients'][0], 'cadeau', {'sorte': 'objet', 'objet': 'nexiste-pas', 'nombre': 1}), (a['clients'][0], 'phrases', {'aime': []}), (a['moments'][1], 'debut', 3), (a['reglages_service'], 'brule_apres', -1),
                    (a['clients'][0]['quete'], 'cible', 'nexiste-pas'), (a['clients'][0]['quete'], 'recette', 'nexiste-pas'), (a['employes'][0], 'par_niveau', -1), (a['employes'][0]['talent'], 'nom', ''), (a['reglages_equipe'], 'niveau_3', 1), (a['reglages_evenements'], 'surprise_chance', 120)):
        s = g[k]; g[k] = v; ok(req('/api/contenu/auberge.json', a)[0] == 422, f'un service faux est refusé ({k} = {v})'); g[k] = s
    for g, k, v in ((a['decor'][1], 'ambiance', 'nexiste-pas'), (a['decor'][1], 'sorte', 'plafond'), (a['ambiances'][0], 'effet6', 'magie'), (a['ambiances'][0], 'valeur3', 120), (a['ambiances'][0], 'couleur', 'vert')):
        s = g[k]; g[k] = v; ok(req('/api/contenu/auberge.json', a)[0] == 422, f'un décor faux est refusé ({k} = {v})'); g[k] = s
    ok(req('/api/contenu/auberge.json', a)[0] == 200, 'le décor et ses ambiances, tels quels, sont acceptés')
    r = json.loads(req('/recettes.json')[1]); r['recettes'][0]['geste'] = 'jongler'; ok(req('/api/contenu/recettes.json', r)[0] == 422, 'un geste inconnu est refusé')
    ok('butin mie-dure 70' in jouer(), 'la console joue avec le contenu du NAS')
    noms = ('auberge.json', 'recettes.json'); gardes = {n: open(T + '/contenu/' + n, encoding='utf-8').read() for n in noms}      # un NAS d'avant les goûts
    vieux = json.loads(gardes['auberge.json']); [vieux.pop(k) for k in ('moments', 'reglages_service', 'reglages_equipe', 'reglages_evenements')]; [(x.pop('talent'), x.pop('par_niveau')) for x in vieux['employes']]; vieux['clients'] = [{k: c[k] for k in ('id', 'nom', 'idee')} for c in vieux['clients']]; vr = json.loads(gardes['recettes.json']); vr['recettes'] = [x for x in vr['recettes'] if not x.get('secrete')]; [(x.pop('gouts'), x.pop('geste')) for x in vr['recettes']]; vr['recettes'][0]['prix'] = 77
    for n, d in zip(noms, (vieux, vr)): json.dump(d, open(T + '/contenu/' + n, 'w', encoding='utf-8'), ensure_ascii=False)
    ok('service 3 moments, 12 clients, 49 plats, prix 77, 10 demandes, 10 talents, banquet 4' in jouer(), "un NAS d'avant les goûts : le jeu complète avec les siens, et garde les prix du NAS")
    for n in noms: open(T + '/contenu/' + n, 'w', encoding='utf-8').write(gardes[n])
    noms = [n + '.json' for n in ('auberge', 'biomes', 'monstres', 'objets', 'recettes', 'butin', 'equipement', 'donjon')]; gardes = {n: open(T + '/contenu/' + n, encoding='utf-8').read() for n in noms}      # un NAS d'avant le désert, la décoration et le potager
    for n in noms:
        d = json.loads(gardes[n]); d.pop('version', 0); [d.pop(k, 0) for k in ('decor', 'ambiances', 'potager', 'reglages_allies', 'fetes', 'enseignes')]
        for k, v in d.items():
            if isinstance(v, list): d[k] = [x for x in v if not (isinstance(x, dict) and x.get('depuis'))]
            elif k == 'tables': d[k] = {a: b for a, b in v.items() if not b.get('depuis')}
        if n == 'donjon.json': d['etages'] = 25
        json.dump(d, open(T + '/contenu/' + n, 'w', encoding='utf-8'), ensure_ascii=False)
    ok('monde 30 étages, 43 monstres, 140 objets, 42 décors, 6 ambiances, 36 rangés, prix 350, 10 cultures, 3 fêtes, table 1' in jouer(), "un NAS d'avant le désert : le jeu y ajoute le sien")
    for n in noms: open(T + '/contenu/' + n, 'w', encoding='utf-8').write(gardes[n])
    d = json.loads(gardes['auberge.json']); [d.pop(k) for k in ('version', 'ambiances')]; d['decor'] = [x for x in d['decor'] if not x.get('depuis')]; [x.pop('ambiance') for x in d['decor']]; d['decor'][1]['prix'] = 351; json.dump(d, open(T + '/contenu/auberge.json', 'w', encoding='utf-8'), ensure_ascii=False)
    ok('42 décors, 6 ambiances, 36 rangés, prix 351,' in jouer(), "un NAS d'avant les ambiances : ses quinze décors gardent leurs prix, les autres s'ajoutent")
    open(T + '/contenu/auberge.json', 'w', encoding='utf-8').write(gardes['auberge.json'])
    jouer()      # (elle reprend le contenu complet)
    l['chance'] = 33; ok(req('/api/contenu/butin.json', b)[0] == 200, 'la table de butin modifiée est enregistrée')
    ok(req('/api/contenu/butin.json', b, **{'X-Version': 'vieux'})[0] == 409, "deux onglets ne s'écrasent pas")
    ok(len(os.listdir(T + '/donnees/sauvegardes')) == 2, "l'ancienne version de chaque fichier est gardée")
    j = jouer(); ok('butin mie-dure 33' in j, 'au lancement suivant, la console a la nouvelle chance de butin'); ok('1 fichier(s) téléchargé(s)' in j, "elle n'a téléchargé que ce fichier")
    # la partie partagée : deux consoles, puis un conflit
    j = jouer('partage', 'salon', AUBERGE_GESTE='creer'); m = re.search(r'code (\d{6})', j); ok(m, 'le salon partage sa partie et reçoit un code'); code = m[1] if m else '000000'
    ok('jeton 0' in jouer('partage', 'chambre', AUBERGE_GESTE='rejoindre', AUBERGE_CODE='999999' if code != '999999' else '111111'), 'un mauvais code ne donne rien')
    ok('po 777, jeton 1' in jouer('partage', 'chambre', AUBERGE_GESTE='rejoindre', AUBERGE_CODE=code), 'la chambre rejoint la partie avec le code')
    ok('jeton 0' in jouer('partage', 'grenier', AUBERGE_GESTE='rejoindre', AUBERGE_CODE=code), 'un code ne sert qu\'une fois')
    ok('po 800, version 2, modifie 0' in jouer('partage', 'chambre', AUBERGE_GESTE='or800'), 'la chambre joue et envoie')
    ok('po 800, version 2' in jouer('partage', 'salon', AUBERGE_GESTE='voir'), 'le salon retrouve la partie de la chambre')
    f = [x for x in os.listdir(T + '/donnees/parties') if x.endswith('.json')][0]; g = json.load(open(T + '/donnees/parties/' + f, encoding='utf-8')); g['partie']['futur'] = 5; g['version'] += 1; json.dump(g, open(T + '/donnees/parties/' + f, 'w', encoding='utf-8'))
    ok('futur 5' in jouer('partage', 'salon', AUBERGE_GESTE='or810') and json.load(open(T + '/donnees/parties/' + f, encoding='utf-8'))['partie'].get('futur') == 5, "ce qu'une version plus récente a ajouté n'est pas perdu")
    jouer('partage', 'chambre', AUBERGE_GESTE='voir')
    ok('modifie 1' in jouer('partage', 'chambre', AUBERGE_GESTE='or900', AUBERGE_NAS='http://127.0.0.1:9'), 'NAS éteint : la chambre joue quand même')
    jouer('partage', 'salon', AUBERGE_GESTE='or850'); ok('po 850' in jouer('partage', 'chambre', AUBERGE_GESTE='voir'), "un conflit : la chambre prend l'autre partie")
    ok(json.load(open(T + '/chambre/partie-avant.json', encoding='utf-8'))['po'] == 900, 'la partie écartée est gardée dans partie-avant.json')
    jouer('partage', 'chambre', AUBERGE_GESTE='or910', AUBERGE_NAS='http://127.0.0.1:9'); jouer('partage', 'salon', AUBERGE_GESTE='or860'); ok('po 910' in jouer('partage', 'chambre', AUBERGE_GESTE='garder'), 'un conflit : la chambre garde la sienne')
    ok('po 910' in jouer('partage', 'salon', AUBERGE_GESTE='voir'), 'et le salon la reçoit')
    # les chambres passent d'une console à l'autre, et une console au contenu plus ancien ne les efface pas
    etat = lambda x: (re.search(r'chambres[ ,].*', x) or [''])[0]; e = etat(jouer('partage', 'salon', AUBERGE_GESTE='chambres'))
    ok('sous-bois:1:1:6' in e and 'miel:0:2' in e and 'menage 2 0, colette 3' in e, 'le salon a des chambres achetées, occupées et à refaire : ' + e)
    ok(etat(jouer('partage', 'chambre', AUBERGE_GESTE='voir')) == e, "la chambre retrouve l'étage à l'identique")
    neuf = json.loads(req('/auberge.json')[1]); vieux = {k: v for k, v in neuf.items() if 'chambres' not in k}; vieux['employes'] = [x for x in neuf['employes'] if x['id'] not in ('colette', 'balthazar')]
    ecrire = lambda d: json.dump(d, open(T + '/contenu/auberge.json', 'w', encoding='utf-8'), ensure_ascii=False)
    ecrire(vieux); ok('colette 0' in etat(jouer('partage', 'salon', AUBERGE_GESTE='voir')), "le salon a pris un contenu d'avant les chambres"); ok('po 905' in jouer('partage', 'salon', AUBERGE_GESTE='or905'), 'le salon joue sans les chambres')
    p = json.load(open(T + '/donnees/parties/' + f, encoding='utf-8'))['partie']; ok(p['po'] == 905 and len(p['chambres']) == 3 and 'colette' in p['equipe'], "les chambres et Colette restent dans la partie")
    ecrire(neuf); ok(etat(jouer('partage', 'salon', AUBERGE_GESTE='voir')) == e, "elles reviennent avec le nouveau contenu")
    jouer('partage', 'salon', AUBERGE_GESTE='or910'); l = json.loads(req('/api/parties', {})[1]); ok(len(l) == 1 and l[0]['po'] == 910 and l[0]['consoles'] == 2 and 'jetons' not in l[0], "l'admin voit la partie, sans ses jetons")
    ok(re.fullmatch(r'\d{6}', json.loads(req('/api/parties/code', {'id': l[0]['id']})[1])['code']), "l'admin peut donner un code"); g = COOKIE; COOKIE = ''; ok(req('/api/parties', {})[0] == 401 and req('/api/parties/code', {'id': l[0]['id']})[0] == 401, "sans connexion, l'admin des parties est fermé"); COOKIE = g
    # le classement du jour : deux consoles, un seul résultat chacune
    auj = int(time.strftime('%Y%m%d', time.localtime(time.time() - 5 * 3600))); C = lambda **d: json.loads(req('/api/classement', {'jour': auj, **d})[1]); D = lambda c, g, **e: jouer('classement', c, AUBERGE_GESTE=g, AUBERGE_JOUR=str(auj), **e)
    ok('rang 1 sur 1, envoyé 1' in D('salon', '7,30,400'), 'le salon envoie son résultat'); ok('rang 2 sur 2, envoyé 1' in D('grenier', '7,29,300'), 'le grenier vient ensuite'); ok('envoyé 0' in D('cave', '9,1,50', AUBERGE_NAS='http://127.0.0.1:9'), 'NAS éteint : le résultat attend'); ok('rang 1 sur 3, envoyé 1' in D('cave', 'voir'), 'et part au lancement suivant')
    ok('rang 2 sur 3' in D('salon', '20,99,9'), 'un seul résultat par jour : le premier compte'); r = C(action='lire', cle='x' * 24); ok([x['etage'] for x in r['lignes']] == [9, 7, 7] and r['rang'] == 0 and all(set(x) == {'nom', 'etage', 'tues', 'temps', 'moi'} for x in r['lignes']), 'le classement est dans l\'ordre, sans les clés')
    ok(all('erreur' in C(action='poser', cle='y' * 24, **x) for x in (dict(nom='A', etage=500, tues=1, temps=1), dict(nom='A', etage=2, tues='x', temps=1), dict(nom='', etage=2, tues=1, temps=1), dict(nom='A', etage=2, tues=1, temps=1, jour=20200101), dict(nom='A', etage=2, tues=1, temps=1, jour='../x'))) and 'erreur' in C(action='poser', cle='court', nom='A', etage=2, tues=1, temps=1), 'un résultat impossible est refusé')
    ok(len(json.loads(req('/api/classements', {})[1])[0]['lignes']) == 3, "l'admin voit le classement"); g = COOKIE; COOKIE = ''; ok(req('/api/classements', {})[0] == 401, "sans connexion, il ne le voit pas"); COOKIE = g
    ok('inconnu' in json.loads(req('/api/partie', {'action': 'prendre', 'jeton': '../admin.x', 'version': 0})[1]), 'un faux jeton ne lit rien')
    for _ in range(12): req('/api/partie', {'action': 'rejoindre', 'code': 'faux'})
    ok('essais' in json.loads(req('/api/partie', {'action': 'rejoindre', 'code': 'faux'})[1])['erreur'], 'les codes ne se devinent pas à la chaîne')
    S.terminate(); S.wait(); ok('butin mie-dure 33' in jouer(), 'NAS éteint : elle joue avec sa copie')
finally:
    S.kill(); shutil.rmtree(T, ignore_errors=True)
sys.exit(1 if ERR else 0)
