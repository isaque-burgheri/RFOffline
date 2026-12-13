"""Generate verified Striker test equipment, using content DB read-only."""
import json
import pathlib
import sqlite3

folder = pathlib.Path(__file__).resolve().parent
db = folder.parents[1] / 'rf2232-v0.8.2/db/gamedata_rf2232.db'
sets = [
    ('Ancient Launcher — Didalos Tactical, nível 50', 'afc50'),
    ('Archon Launcher — Empire Executor, nível 50', 'acf50'),
    ('Intense Launcher — tipo B, nível 55', 'afb55'),
    ('Strength Intense Launcher — tipo C, nível 55', 'afu55'),
]
pieces = [('helmetitem','h','Capacete'), ('upperitem','u','Peitoral'),
          ('loweritem','l','Calça'), ('gauntletitem','g','Luvas'), ('shoeitem','s','Botas')]
specs = []
for index, (_, suffix) in enumerate(sets):
    for table, letter, part in pieces:
        specs.append((table, 'i'+letter+suffix, 0, index, 1, part,
                      'Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.'))
specs += [
    ('weaponitem','iwlud04',1,-1,1,'Cerberus — High', 'Relic ativo de nível 45, conforme a base; não é iwlub55. Munição do tipo I.'),
    ('weaponitem','iwlud05',1,-1,1,'Cerberus — Selado', 'Variante selada de nível 50. Não se promete o mesmo desempenho da versão High.'),
    ('weaponitem','iwlxf55',1,-1,1,'Leon — Launcher tipo C (3)', 'Launcher de nível 55. Munição do tipo K; compatível com foguetes IK.'),
    ('weaponitem','iwlub55',1,-1,1,'Intense Dark Flame — lança-chamas', 'Lança-chamas de nível 55, não Cerberus. Usa combustível J; não foguetes IK.'),
    ('siegekititem','sklu003',2,-1,1,'Siege Launcher — ataque', 'Launcher, nível 50.'),
    ('siegekititem','sklu004',2,-1,1,'Siege Launcher — defesa', 'Launcher, nível 50.'),
    ('siegekititem','sklu005',2,-1,1,'Siege Launcher — Sniper Lecas', 'Launcher, nível 55. Na base, sklu006 é nível 60.'),
    ('siegekititem','sklu013',2,-1,1,'Siege Flame — ataque', 'Variante Thrower, nível 50. Confira o encaixe com a arma.'),
    ('siegekititem','sklu014',2,-1,1,'Siege Flame — defesa', 'Variante Thrower, nível 50. Confira o encaixe com a arma.'),
    ('siegekititem','sklu015',2,-1,1,'Siege Flame — Fire Lecas', 'FlameUse, nível 55.'),
    ('bulletitem','ibfir40',3,-1,99,'Foguete Tera Nuclear', 'Tipo IK: para Cerberus I e Leon C K.'),
    ('bulletitem','ibfir41',3,-1,99,'Foguete Tera Elétrico', 'Tipo IK: para Cerberus I e Leon C K.'),
    ('bulletitem','ibfir47',3,-1,99,'Combustível Tera', 'Tipo J: para Intense Dark Flame Launcher; não para Leon C.'),
    ('bulletitem','ibfir71',3,-1,99,'Combustível Tera de Gelo', 'Tipo J: para Intense Dark Flame Launcher; não para Leon C.'),
    ('cloakitem','ikaa006',4,-1,1,'Jetpack Accretia — nível 50', 'Panzer Jets de Accretia. O código ikbb006 da lista é de Bellato.'),
    ('cloakitem','ikxxx01',4,-1,1,'Capa de GM — CEO Mantle', 'Opção de GM, não equipamento normal. Efeitos finais dependem do servidor.'),
]
catalog = {r.split('\t')[0]: r.split('\t') for r in (folder/'catalogo_completo.tsv').read_text(encoding='utf-8').splitlines()[1:]}
items = []
with sqlite3.connect(db.resolve().as_uri()+'?mode=ro',uri=True) as con:
    con.row_factory=sqlite3.Row
    con.execute('PRAGMA query_only=ON')
    for table, code, group, armor_set, quantity, label, note in specs:
        rows = con.execute(f'SELECT i.*, s.m_NameTag_4 english, s.m_NameTag_2 portuguese FROM {table} i '
                           f'JOIN {table}_str s ON s.m_strCode=i.m_strCode WHERE i.m_strCode=?',(code,)).fetchall()
        if len(rows)!=1:
            raise ValueError(f'Ambiguous equipment: {code}')
        row=rows[0]
        assert row['m_bExist']==1 and catalog[code][5]=='1',code
        assert row['m_strCivil'][-1]=='1', f'Not for Accretia: {code}'
        if group==0:
            assert 'Launcher' in row['english'] or '<L-type>' in row['english'],code
            assert row['m_nLevelLim']==(50 if armor_set<2 else 55),code
        if group==1:
            assert row['m_nType']==7, code
        bullet=row['m_strBulletType'] if 'm_strBulletType' in row.keys() else ''
        items.append(dict(code=code, table=table, group=group, armor_set=armor_set,
                          quantity=quantity, label=label, name=row['portuguese'] or row['english'],
                          english=row['english'], level=row['m_nLevelLim'], note=note,
                          bullet=bullet, race=row['m_strCivil'], active=True))
assert len(items)==36
assert all(sum(x['group']==0 and x['armor_set']==n for x in items)==5 for n in range(len(sets)))
by_code={x['code']:x for x in items}
assert by_code['iwlud04']['bullet'] in by_code['ibfir40']['bullet']
assert by_code['iwlxf55']['bullet'] in by_code['ibfir40']['bullet']
assert by_code['iwlub55']['bullet'] in by_code['ibfir47']['bullet']
quote=lambda s:json.dumps(s,ensure_ascii=False)
lines=['// Generated read-only by gerar_equipamentos_striker.py.', '#pragma once',
       'namespace rf_striker {',
       'struct Gear { const char *code, *label, *name, *english, *note; int group, armorSet, level, quantity; };',
       'inline constexpr const char* kArmorSets[] = {']
lines += ['    '+quote(title)+',' for title,_ in sets]
lines += ['};','inline constexpr Gear kGear[] = {']
for i in items:
    lines.append('    {'+', '.join([quote(i[k]) for k in ('code','label','name','english','note')]+[str(i[k]) for k in ('group','armor_set','level','quantity')])+'},')
lines += ['};','inline constexpr int kGearCount=sizeof(kGear)/sizeof(kGear[0]);',
          'inline constexpr int kArmorSetCount=sizeof(kArmorSets)/sizeof(kArmorSets[0]);','}', '']
(folder/'equipamentos_striker.h').write_text('\n'.join(lines),encoding='utf-8')
(folder/'equipamentos_striker_verificados.json').write_text(json.dumps(dict(items=items,armor_sets=[x[0] for x in sets],
    class_name='Striker',race='Accretia',automatic_equip=False,set_bonuses_verified=False),ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
print(f'Validated {len(items)} Striker equipment entries, 4 complete armor sets, and ammunition matching. Player data untouched.')
