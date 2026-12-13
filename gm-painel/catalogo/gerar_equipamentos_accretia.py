"""Accretia class equipment: validate content only, never player databases."""
import json
import pathlib
import sqlite3

folder=pathlib.Path(__file__).resolve().parent
database=folder.parents[1]/'rf2232-v0.8.2/db/gamedata_rf2232.db'
original=json.loads((folder/'equipamentos_striker_verificados.json').read_text(encoding='utf-8'))
classes=['Striker','Dementer','Phantom Shadow','Punisher','Assaulter','Mercenary','Scientist','Battle Leader']
catalog={x.split('\t')[0]:x.split('\t') for x in (folder/'catalogo_completo.tsv').read_text(encoding='utf-8').splitlines()[1:]}
armor_sets=[dict(name=n,mask=1) for n in original['armor_sets']]
specs=[]
for i in original['items']:
    specs.append((i['table'],i['code'],i['group'],i['armor_set'],i['quantity'],
                  255 if i['group']==4 else 1,i['label'],i['note']))
pieces=[('helmetitem','h','Capacete'),('upperitem','u','Peitoral'),('loweritem','l','Calça'),
        ('gauntletitem','g','Luvas'),('shoeitem','s','Botas')]
for family,mask,suffixes in [('Ranger',6,['arc50','acr50','arb55','aru55']),
                             ('Warrior',248,['awc50','acw50','awb50','awu55'])]:
    titles=[f'Ancient {family} — Didalos Tactical, nível 50',f'Archon {family} — Empire Executor, nível 50',
            f'Intense {family} — tipo B, nível 55',f'Strength Intense {family} — tipo C, nível 55']
    if family=='Warrior':
        titles[2]='Intense Warrior — tipo B, nível 50 (set completo ativo)'
    for title,suffix in zip(titles,suffixes):
        index=len(armor_sets);armor_sets.append(dict(name=title,mask=mask))
        for table,part,label in pieces:
            specs.append((table,'i'+part+suffix,0,index,1,mask,label,
                          f'Linha {family}. Respeite PT, nível e requisitos de classe; bônus de conjunto não calculados.'))
def add(table,code,group,mask,label,note,quantity=1):
    specs.append((table,code,group,-1,quantity,mask,label,note))
# Class masks follow the same order used by the class selector.
for code,label,note in [
    ('iwfib55','Gatling Intense 55','Tipo B, não Relic. Munição G.'),
    ('iwfid06','M-72 Dark Bullet — Relic High','Relic ativo de nível 45. Munição E.'),
    ('iwfxf55','Leon Gatling C (3) — 55','Leon tipo C, munição G.')]:
    add('weaponitem',code,1,6,label,note)
for code,mask,label,note in [
    ('iwknb55',228,'Sabre Intense — uma mão','Uma mão (FixPart 8). Alternativa para escudo; não é faca de arremesso.'),
    ('iwknd02',224,'Izen Ritter — Relic High','Nível 45, uma mão. Requisitos da arma continuam valendo.'),
    ('iwkxf55',224,'Leon Sabre C (3) — 55','Uma mão. Pode ser comparado com o sabre Intense.'),
    ('iwswb55',8,'Espada Intense — 55','Duas mãos (FixPart 100); não combina com escudo.'),
    ('iwaxb55',8,'Machado Intense — 55','Duas mãos; não é Relic.'),
    ('iwswd01',8,'Man Eater — Relic High','Relic ativo de nível 45, duas mãos.'),
    ('iwaxd02',8,'Armor Killer — Relic High','Relic ativo de nível 45, duas mãos.'),
    ('iwspb55',16,'Lança Intense — 55','Duas mãos, tipo B.'),
    ('iwmab55',16,'Martelo Intense — 55','Duas mãos; não apresentar como maça de uma mão para suporte.'),
    ('iwspd02',16,'Vengeance — Relic High','Relic ativo de nível 45, duas mãos.'),
    ('iwsxf55',16,'Leon Lança C (3) — 55','Leon tipo C, duas mãos.'),
    ('iwgeb55',192,'Lançador de granadas Intense — 55','Duas mãos: não pode ser usado simultaneamente com escudo. Munição O.')]:
    add('weaponitem',code,1,mask,label,note)
for code,label in [('idaab55','Escudo Intense Accretia — 55'),('idata56','Escudo Superior C Accretia — 55')]:
    add('shielditem',code,5,224,label,'Use com arma de uma mão. O sufixo 56 do código não altera o requisito local de nível 55.')
for code,mask,label,note in [
    ('ibfir37',6,'Carregador Tera Vulcan','Tipo FG; atende armas G como Gatling Intense e Leon.'),
    ('ibfir39',6,'Carregador Tera Explosivo','Tipo E, para M-72 Dark Bullet.'),
    ('ibfir51',192,'Granada Ácida','Compatível com o lançador O; efeito final depende do servidor.'),
    ('ibfir52',192,'Granada Piklin','Compatível com o lançador O.'),
    ('ibfir53',192,'Granada Smog','Compatível com o lançador O.'),
    ('ibfir56',192,'Granada Stun','Compatível com o lançador O.'),
    ('ibfir81',192,'Granada Cure','Opção de suporte compatível com o lançador O.'),
    ('ibfir82',192,'Granada Healing','Opção de suporte compatível com o lançador O.')]:
    add('bulletitem',code,3,mask,label,note,99)
for code,label in [('gtaa005','Torre Intense Epochal — 50'),('gtaa007','Advanced Linear Canon — 55')]:
    add('guardtoweritem',code,6,192,label,'Somente consulta: tabela sem ativação declarada. Não se garante criação ou montagem da torre.')

items=[]
with sqlite3.connect(database.resolve().as_uri()+'?mode=ro',uri=True) as con:
    con.row_factory=sqlite3.Row;con.execute('PRAGMA query_only=ON')
    for table,code,group,armor_set,quantity,mask,label,note in specs:
        found=con.execute(f'SELECT i.*,s.m_NameTag_4 english,s.m_NameTag_2 portuguese FROM {table} i '
                          f'JOIN {table}_str s ON s.m_strCode=i.m_strCode WHERE i.m_strCode=?',(code,)).fetchall()
        assert len(found)==1,code
        r=found[0];active='m_bExist' in r.keys() and r['m_bExist']==1 and catalog[code][5]=='1'
        assert r['m_strCivil'][-1]=='1',code
        assert active or group==6,code
        if group==0:
            family=0 if armor_set<4 else 1 if armor_set<8 else 2
            assert r['m_nExpertID1']==[2,1,0][family],code
            assert r['m_nLevelLim']==(50 if armor_set%4<2 or armor_set==10 else 55),code
        items.append(dict(code=code,table=table,group=group,armor_set=armor_set,quantity=quantity,
            mask=mask,label=label,note=note,name=r['portuguese'] or r['english'],english=r['english'],
            level=r['m_nLevelLim'],active=bool(active),bullet=r['m_strBulletType'] if 'm_strBulletType' in r.keys() else '',
            fix_part=r['m_nFixPart'] if 'm_nFixPart' in r.keys() else None))
assert len({x['code'] for x in items})==len(items)
assert all(sum(i['group']==0 and i['armor_set']==n for i in items)==5 for n in range(12))
by_code={x['code']:x for x in items}
for weapon,ammo in [('iwfib55','ibfir37'),('iwfxf55','ibfir37'),('iwfid06','ibfir39'),
                    ('iwgeb55','ibfir51'),('iwgeb55','ibfir56'),('iwgeb55','ibfir82')]:
    assert by_code[weapon]['bullet'] in by_code[ammo]['bullet'],(weapon,ammo)
for code in ['iwknb55','iwknd02','iwkxf55']:
    assert by_code[code]['fix_part']==8,code
for n in range(8):
    assert any(i['mask']&(1<<n) and i['group']==1 for i in items),classes[n]
q=lambda s:json.dumps(s,ensure_ascii=False)
lines=['// Generated read-only by gerar_equipamentos_accretia.py.','#pragma once','namespace rf_accretia {',
 'struct ArmorSet { const char* name; int classMask; };',
 'struct Gear { const char *code,*label,*name,*english,*note; int group,armorSet,level,quantity,classMask; bool active; };',
 'inline constexpr ArmorSet kArmorSets[] = {']
lines += ['    {'+q(x['name'])+', '+str(x['mask'])+'},' for x in armor_sets]
lines += ['};','inline constexpr Gear kGear[] = {']
for i in items:
    lines.append('    {'+', '.join([q(i[k]) for k in ['code','label','name','english','note']]+
                 [str(i[k]) for k in ['group','armor_set','level','quantity','mask']]+[str(i['active']).lower()])+'},')
lines += ['};','inline constexpr int kGearCount=sizeof(kGear)/sizeof(kGear[0]);',
          'inline constexpr int kArmorSetCount=sizeof(kArmorSets)/sizeof(kArmorSets[0]);','}', '']
(folder/'equipamentos_accretia.h').write_text('\n'.join(lines),encoding='utf-8')
(folder/'equipamentos_accretia_verificados.json').write_text(json.dumps(dict(items=items,classes=classes,
    armor_sets=armor_sets,automatic_equip=False,set_bonuses_verified=False),ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
print(f'Validated {len(items)} unique equipment entries, 12 armor sets and all 8 Accretia classes. Towers remain read-only.')
