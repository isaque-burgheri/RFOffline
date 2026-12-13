"""Export item tables, never accounts or characters. SQLite is read-only."""
import collections
import json
import pathlib
import re
import sqlite3
import unicodedata

folder = pathlib.Path(__file__).resolve().parent
database = folder.parents[1] / 'rf2232-v0.8.2/db/gamedata_rf2232.db'
labels = dict(amuletitem='Amuletos', ringitem='Anéis', weaponitem='Armas', helmetitem='Capacetes',
              upperitem='Peitorais', loweritem='Calças', gauntletitem='Luvas', shoeitem='Botas',
              cloakitem='Capas', shielditem='Escudos', boxitem='Caixas e pacotes', resourceitem='Recursos',
              potionitem='Poções', siegekititem='Siege kits', bulletitem='Munições', oreitem='Minérios',
              maketoolitem='Ferramentas', bootyitem='Materiais e loot', animusitem='Animus',
              bagitem='Mochilas', batteryitem='Baterias', battledungeonitem='Chaves de dungeon',
              couponitem='Cupons', eventitem='Eventos', faceitem='Rostos', forceitem='Forças',
              guardtoweritem='Torres', mapitem='Mapas', npclinkitem='Serviços NPC', radaritem='Radares',
              recoveryitem='Recuperação', ticketitem='Ingressos', timeritem='Itens temporários',
              townitem='Cidades', trapitem='Armadilhas', unitkeyitem='Chaves de unidades')
clean = lambda x: re.sub(r'[\t\r\n\x00]+', ' ', str(x if x is not None else '')).strip()
fold = lambda x: unicodedata.normalize('NFKD', x).encode('ascii', 'ignore').decode().lower()
items = {}
ambiguous = set()
with sqlite3.connect(database.resolve().as_uri() + '?mode=ro', uri=True) as con:
    con.row_factory = sqlite3.Row
    con.execute('PRAGMA query_only=ON')
    tables = [r[0] for r in con.execute("SELECT name FROM sqlite_master WHERE type='table' AND name LIKE '%item' ORDER BY name")]
    box_outputs = {}
    for row in con.execute('SELECT * FROM boxitemout'):
        gems = sorted({clean(row[k]) for k in row.keys() if k.startswith('m_itmPdOutput') and str(row[k]).startswith('irge')})
        if gems:
            box_outputs[row['m_strCode']] = gems
    counts = collections.Counter()
    for table in tables:
        columns = {r[1] for r in con.execute(f'PRAGMA table_info("{table}")')}
        if 'm_strCode' not in columns:
            continue
        strings = {}
        if con.execute('SELECT 1 FROM sqlite_master WHERE name=?', (table+'_str',)).fetchone():
            strings = {r['m_strCode']: dict(r) for r in con.execute(f'SELECT * FROM "{table}_str"')}
        for row in con.execute(f'SELECT * FROM "{table}" ORDER BY m_dwIndex'):
            code = clean(row['m_strCode'])
            if not re.fullmatch(r'[A-Za-z0-9]{1,32}', code):
                continue
            if code in items:
                ambiguous.add(code)
                items[code][5] = 0
                items[code][9] = 'Código duplicado na base: criação bloqueada por ambiguidade.'
                continue
            string = strings.get(code, {})
            en = clean(string.get('m_NameTag_4'))
            pt = clean(string.get('m_NameTag_2')) or en or code
            civil = str(row['m_strCivil']) if 'm_strCivil' in columns else '11111'
            race = (1 if civil.endswith('1') else 0) | (2 if '1' in civil[:2] else 0) | (4 if '1' in civil[2:4] else 0)
            upgrade = 1 if re.fullmatch(r'irtal\d{2}', code) else 2 if re.fullmatch(r'irge[af tw]\d{2}'.replace(' ', ''), code) else 3 if code in box_outputs else 4 if code == 'immmm04' else 0
            category = labels.get(table, table.removesuffix('item'))
            if upgrade == 1:
                en += ' / Ignorant' if code == 'irtal01' else ''
            note = ('Pode sortear gemas: ' + ', '.join(box_outputs[code])) if upgrade == 3 else ''
            if 'm_bExist' not in columns:
                note = 'Ativação não declarada nesta tabela; código disponível para consulta.'
            level = row['m_nLevelLim'] if 'm_nLevelLim' in columns else 0
            fields = [code, pt, en, category, race, int(row['m_bExist'] == 1) if 'm_bExist' in columns else 0, level, upgrade,
                      fold(' '.join([code, pt, en, category, note])), note]
            items[code] = fields
            counts[table] += 1
assert len(items) > 10000, 'Unexpectedly small catalog'
assert all(f'irtal{n:02}' in items for n in range(1, 15))
assert all(items[f'irtal{n:02}'][7] == 1 for n in range(1, 15))
assert sum(x[7] == 2 for x in items.values()) == 16
header = '# RFOffline item catalog v1: code\tpt\ten\tcategory\trace_mask\tactive\tlevel\tupgrade_group\tsearch\tnote\n'
(folder / 'catalogo_completo.tsv').write_text(header + ''.join('\t'.join(map(clean, x))+'\n' for x in items.values()), encoding='utf-8')
summary = dict(total=len(items), active=sum(x[5] for x in items.values()), tables=dict(counts),
               activation_unknown=sum(x[9].startswith('Ativação não declarada') for x in items.values()),
               ambiguous_codes=sorted(ambiguous),
               upgrades=dict(collections.Counter(str(x[7]) for x in items.values() if x[7])),
               source='gamedata_rf2232.db; content only; read-only')
(folder / 'base_completa_resumo.json').write_text(json.dumps(summary, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
print(json.dumps({k:v for k,v in summary.items() if k!='tables'}))
