"""Generate Bellato/Cora class guides from verified local content, read-only."""
import json
import pathlib
import sqlite3

folder=pathlib.Path(__file__).resolve().parent
database=folder.parents[1]/'rf2232-v0.8.2/db/gamedata_rf2232.db'
catalog={x.split('\t')[0]:x.split('\t') for x in (folder/'catalogo_completo.tsv').read_text(encoding='utf-8').splitlines()[1:]}
# Roles: melee, spear, tank, ranged, rogue, mage, healer, pilot, smith, summoner, artist.
M,S,T,R,D,F,H,P,E,A,X=[1<<n for n in range(11)]
profiles=[
 (1,'Berserker','Dano corpo a corpo',0,M,0),(1,'Armsman','Lança / área',0,S,3),
 (1,'Shield Miller','Tanque / escudo',0,T,4),(1,'Hidden Soldier','Tiro / precisão',1,R,1),
 (1,'Sentinel','Longa distância / sobrevivência',1,R,1),(1,'Infiltrator','Emboscada / esquiva',1,D,2),
 (1,'Wizard','Dano de Force',2,F,0),(1,'Astraler','Force / controle',2,F,0),
 (1,'Holy Chandra','Cura / suporte',2,H,2),(1,'Armor Rider','Piloto; equipamentos fora do MAU',0,P,2),
 (1,'Metal Smith','Especialista / suporte',0,E,2),
 (2,'Templar','Dano corpo a corpo',0,M,0),(2,'Guardian','Lança / área',0,S,3),
 (2,'Black Knight','Tanque / escudo',0,T,4),(2,'Adventurer','Arco / precisão',1,R,1),
 (2,'Stealer','Longa distância / sobrevivência',1,R,1),(2,'Assassin','Emboscada / esquiva',1,D,2),
 (2,'Warlock','Dano de Force',2,F,0),(2,'Dark Priest','Force / controle',2,F,0),
 (2,'Grazier','Force / Animus',2,A,0),(2,'Artist','Especialista / defesa',0,X,2),
]
pieces=[('helmetitem','h','Capacete'),('upperitem','u','Peitoral'),('loweritem','l','Calça'),
        ('gauntletitem','g','Luvas'),('shoeitem','s','Botas')]
gear=[];sets=[];jewels=[]
def allowed(civil,race):
    return '1' in civil[:2] if race==1 else '1' in civil[2:4]
with sqlite3.connect(database.resolve().as_uri()+'?mode=ro',uri=True) as con:
    con.row_factory=sqlite3.Row;con.execute('PRAGMA query_only=ON')
    def read(table,code,race):
        rows=con.execute(f'SELECT i.*,s.m_NameTag_4 english,s.m_NameTag_2 portuguese FROM {table} i '
                        f'JOIN {table}_str s ON s.m_strCode=i.m_strCode WHERE i.m_strCode=?',(code,)).fetchall()
        if len(rows)!=1:raise ValueError(f'Non-unique or missing: {code}')
        row=rows[0]
        assert row['m_bExist']==1 and catalog[code][5]=='1',f'Inactive {code}'
        assert allowed(row['m_strCivil'],race),f'Race mismatch: {code}'
        return row
    def add(table,code,race,group,roles,label,note,armor_set=-1,quantity=1):
        r=read(table,code,race)
        gear.append(dict(code=code,race=race,group=group,roles=roles,label=label,note=note,
            armor_set=armor_set,quantity=quantity,name=r['portuguese'] or r['english'],english=r['english'],
            level=r['m_nLevelLim'],bullet=r['m_strBulletType'] if 'm_strBulletType' in r.keys() else '',
            fix_part=r['m_nFixPart'] if 'm_nFixPart' in r.keys() else None))
        return r
    for race,letter,ancient,archon in [(1,'b','Palmas','Victory Leader'),(2,'c','KnightWalker',"Decem's Messenger")]:
        for family,family_letter,pt in [(0,'w',0),(1,'r',1),(2,'f',3)]:
            family_name=['Warrior','Ranger','Force'][family]
            variants=[(letter+family_letter+'c50',f'Ancient {ancient} — {family_name}',50),
                      (letter+'c'+family_letter+'50',f'Archon {archon} — {family_name}',50),
                      (letter+family_letter+'b55',f'Intense B — {family_name}',55),
                      (letter+family_letter+'u55',f'Strength Intense C — {family_name}',55)]
            for suffix,title,level in variants:
                def complete(s):
                    try:return all(read(t,'i'+p+s,race)['m_nExpertID1']==pt for t,p,_ in pieces)
                    except (ValueError,AssertionError):return False
                if not complete(suffix) and level==55:
                    suffix=suffix[:-2]+'50';level=50;title+=' (alternativa ativa 50)'
                assert complete(suffix),f'No complete active set: {race}/{title}'
                index=len(sets);sets.append(dict(race=race,family=family,name=f'{title}, nível {level}'))
                for table,part,label in pieces:
                    r=add(table,'i'+part+suffix,race,0,0,label,'Requisitos de PT/classe continuam valendo; bônus de set não calculados.',index)
                    assert r['m_nLevelLim']==level and r['m_nExpertID1']==pt
        for table,suffix,expected in [('amuletitem','hs05',"Giant Mutant's"),('amuletitem','hd05',"Flame Predator's"),
             ('amuletitem','ht05',"Stormknife Claw's"),('amuletitem','hb05',"Vampiric Butcher's"),
             ('ringitem','hh05',"DarkFog Master's"),('ringitem','hg05',"Infinite Memory's"),
             ('ringitem','hb05',"Hora BaalHamon's"),('ringitem','hq05',"DarkHall Queen's")]:
            code=('ia' if table=='amuletitem' else 'ii')+letter+suffix;r=read(table,code,race)
            assert r['english'].startswith(expected),code
            effects=[]
            names={3:'precisão',4:'esquiva',6:'ataque',7:'defesa',17:'vampirismo'}
            for n in range(1,5):
                k,v=r[f'm_nEff{n}Code'],r[f'm_fEff{n}Unit']
                if not k or not v:continue
                effects.append(f'{v*100:.0f}% {names[k]}' if k in (6,7,17) else f'{v:g} {names.get(k,"efeito "+str(k))}')
            jewels.append(dict(race=race,code=code,name=r['english'],effects=' / '.join(effects)))
        for code,roles,label,note in [
          ('iwswb55',M,'Espada Intense 55','Duas mãos; não é Relic.'),('iwaxb55',M,'Machado Intense 55','Duas mãos.'),
          ('iwswd01',M,'Man Eater — Relic High','Relic local de nível 45, não 55.'),
          ('iwspb55',S,'Lança Intense 55','Duas mãos.'),('iwspd02',S,'Vengeance — Relic High','Relic de nível 45.'),
          ('iwsxf55',S,'Leon Lança C (3)','Leon C, duas mãos.'),
          ('iwknb55',T|D|H|P|E|X,'Sabre Intense 55','Uma mão. Não é faca de arremesso.'),
          ('iwknd02',T|D|P|E|X,'Izen Ritter — Relic High','Uma mão; requisito local de nível 45.'),
          ('iwkxf55',T|P|E|X,'Leon Sabre C (3)','Uma mão.'),
          ('iwbod01',R|D,'Valkyrie — Relic High','Arco de nível 45, munição C. Não é lança-chamas.'),
          ('iwbob55',R|D,'Arco Intense 55','Duas mãos, munição C.'),
          ('iwbxf55',R|D,'Leon Arco C (3)','Duas mãos, munição C.'),
          ('iwfib55',R,'Gatling Intense 55','Munição G. Não confundir com Beast Relic.'),
          ('iwfxf55',R,'Leon Gatling C (3)','Munição G.'),
          ('iwstd02',F|H|A,'Accelleon — Relic High','Cajado de nível 45, duas mãos.'),
          ('iwstb55',F|H|A,'Cajado Intense 55','Duas mãos, não pode equipar escudo junto.'),
          ('iwtxf55',F|H|A,'Leon Cajado C (3)','Duas mãos.'),
          ('iwest55',F|H|A,'Elven Staff','Cajado de nível 55, duas mãos.')]:
            add('weaponitem',code,race,1,roles,label,note)
        for code,label in [('idbcb55','Escudo Intense 55'),('idbta56','Escudo Superior C 55')]:
            add('shielditem',code,race,2,T|H|P|E|X,label,'Somente com arma de uma mão; não junto de cajado/arco/arma de duas mãos.')
        for code,label in [('ibfir37','Carregador Tera Vulcan — FG'),('ibbow47','Tera Beam Cell — CD, para arcos')]:
            add('bulletitem',code,race,3,R|D,label,'Confira o tipo compatível na arma.',quantity=99)
        add('cloakitem','ik'+letter+letter+'006',race,4,2047,'Jetpack / capa 50','Respeite os requisitos do item; não altera o desempenho de MAU ou Animus.')

assert len(profiles)==21 and len(sets)==24 and len(jewels)==16
assert all(sum(i['armor_set']==n for i in gear)==5 for n in range(24))
for race,name,role,family,flag,default in profiles:
    assert sum(s['race']==race and s['family']==family for s in sets)==4,name
    assert any(i['race']==race and i['group']==1 and i['roles']&flag for i in gear),name
for race in (1,2):
    selected={i['code']:i for i in gear if i['race']==race}
    assert selected['iwfib55']['bullet'] in selected['ibfir37']['bullet']
    assert selected['iwbob55']['bullet'] in selected['ibbow47']['bullet']
    for code in ['iwknb55','iwknd02','iwkxf55']:assert selected[code]['fix_part']==8
q=lambda x:json.dumps(x,ensure_ascii=False)
lines=['// Generated from read-only local content by gerar_bellato_cora.py.','#pragma once','namespace rf_other {',
 'struct Profile { int race; const char *name,*role; int family,roleMask,defaultBuild; };',
 'struct ArmorSet { int race,family; const char* name; };',
 'struct Gear { const char *code,*name,*english,*label,*note; int race,group,armorSet,level,quantity,roles; };',
 'struct Jewel { int race; const char *code,*name,*effects; };','inline constexpr Profile kProfiles[] = {']
for race,name,role,family,flag,default in profiles:
    lines.append(f'    {{{race}, {q(name)}, {q(role)}, {family}, {flag}, {default}}},')
lines+=['};','inline constexpr ArmorSet kArmorSets[] = {']
for s in sets:lines.append(f'    {{{s["race"]}, {s["family"]}, {q(s["name"])}}},')
lines+=['};','inline constexpr Gear kGear[] = {']
for i in gear:
    lines.append('    {'+', '.join([q(i[k]) for k in ['code','name','english','label','note']]+[str(i[k]) for k in ['race','group','armor_set','level','quantity','roles']])+'},')
lines+=['};','inline constexpr Jewel kJewels[] = {']
for j in jewels:lines.append(f'    {{{j["race"]}, {q(j["code"])}, {q(j["name"])}, {q(j["effects"])}}},')
lines+=['};','}', '']
(folder/'bellato_cora.h').write_text('\n'.join(lines),encoding='utf-8')
(folder/'bellato_cora_verificados.json').write_text(json.dumps(dict(profiles=profiles,armor_sets=sets,gear=gear,jewels=jewels,
    player_data_accessed=False,set_totals_verified=False),ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
print(f'Validated {len(profiles)} Bellato/Cora profiles, {len(sets)} full sets, {len(gear)} equipment rows and {len(jewels)} jewels.')
