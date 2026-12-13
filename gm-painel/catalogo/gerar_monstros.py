"""Generate the monster catalog from content SQLite in read-only mode.

%moncall grammar is documented by Old School Ops and also present in the local
gameserver binary's help strings. This generator never runs any GM command.
"""
import collections
import json
import pathlib
import re
import unicodedata
import sqlite3

folder=pathlib.Path(__file__).resolve().parent
db=folder.parents[1]/'rf2232-v0.8.2/db/gamedata_rf2232.db'
favorites={'0B007','0B107','0B207','0AF07','0AC07','0AD07','06D07','05807','04903',
           '00000','00001','00002','00003','0B30B','04603','04803','05A0B','05B0B','06C23'}
grade_names={0:'Normal',1:'Ace',2:'Boss',3:'Champion',4:'Elite',5:'Hero',6:'Solo Dungeon'}
def clean(value):
    return re.sub(r'[\r\n\t\x00]+',' ',str(value or '')).strip()
def fold(value):
    return unicodedata.normalize('NFKD',value).encode('ascii','ignore').decode().lower()
with sqlite3.connect(db.resolve().as_uri()+'?mode=ro',uri=True) as con:
    con.row_factory=sqlite3.Row
    con.execute('PRAGMA query_only=ON')
    rows=con.execute('SELECT * FROM monstercharacter ORDER BY m_dwIndex,_rid').fetchall()
    strings={r['m_dwIndex']:dict(r) for r in con.execute('SELECT * FROM monstercharacter_str ORDER BY _rid')}
    code_counts=collections.Counter(clean(r['m_strCode']) for r in rows)
    monsters={}
    for r in rows:
        code=clean(r['m_strCode'])
        if not re.fullmatch(r'[A-Za-z0-9]{1,32}',code):
            raise ValueError(f'Non-command-safe monster code: {code!r}')
        if code in monsters:
            continue
        string=strings.get(r['m_dwIndex'],{})
        assert string.get('m_strCode')==r['m_strCode'], f'Monster name index mismatch: {code}'
        english=clean(string.get('m_NameTag_4')) or code
        name=clean(string.get('m_NameTag_2')) or english
        grade=int(r['m_nMobGrade'])
        boss=grade==2
        special=any(x in english.lower() for x in ('guard','holystone','holy stone','chip','npc'))
        ambiguous=code_counts[code]>1
        blocked=special or ambiguous
        note=('Código duplicado: criação bloqueada por ambiguidade.' if ambiguous else
              'Nome sugere guarda/ator especial; bloqueio conservador para testes.' if special else
              'Boss: invocação limitada a uma unidade e exige confirmação.' if boss else
              'Invoca ao redor do personagem. Comece com uma unidade em área afastada.')
        monsters[code]=dict(code=code,name=name,english=english,grade=grade,
            category=grade_names.get(grade,'Outro'),level=int(r['m_fLevel']),
            hp=float(r['m_fMaxHP']),boss=boss,blocked=blocked,special=special,
            ambiguous=ambiguous,favorite=code in favorites,note=note,
            search=fold(' '.join([code,name,english,grade_names.get(grade,'')])) )
items=list(monsters.values())
assert len(items)==len(set(r['m_strCode'] for r in rows))
assert all(code in monsters for code in favorites)
assert monsters['0AC07']['english'].startswith('Blink(')
assert monsters['04903']['blocked']
assert monsters['0B007']['boss'] and not monsters['0B007']['blocked']
q=lambda x:json.dumps(x,ensure_ascii=False)
lines=['// Generated read-only by gerar_monstros.py. No account/character data.',
       '#pragma once','namespace rf_monsters {',
       'struct Monster { const char *code,*name,*english,*category,*note,*search; int grade,level; double hp; bool boss,blocked,favorite; };',
       'inline constexpr Monster kMonsters[] = {']
for i in items:
    lines.append('    {'+', '.join([q(i[k]) for k in ['code','name','english','category','note','search']]+
        [str(i[k]) for k in ['grade','level','hp']]+[str(i[k]).lower() for k in ['boss','blocked','favorite']])+'},')
lines += ['};','inline constexpr int kMonsterCount=sizeof(kMonsters)/sizeof(kMonsters[0]);','}', '']
(folder/'monstros_gm.h').write_text('\n'.join(lines),encoding='utf-8')
result=dict(source='gamedata_rf2232.db / monstercharacter + monstercharacter_str; read-only',
    command='%moncall CODE COUNT',command_staff_level=2,server_documented_limit=100,
    panel_normal_limit=10,panel_boss_limit=1,spawn_executed=False,
    command_documentation='https://oldschoolops.com/docs/games/rf/gm-commands/',
    raw_rows=len(rows),unique_codes=len(items),boss_count=sum(i['boss'] for i in items),
    blocked_count=sum(i['blocked'] for i in items),duplicate_codes=sorted(k for k,v in code_counts.items() if v>1),
    corrections=[dict(provided='0A207',verified='0AC07',monster='Blink'),
        dict(provided='%fullmiracle',verified='%heal'),
        dict(provided='%no neverdie / %no matchless / %no beggar',verified='Run the toggle command again without no')],
    classification_notes='Boss uses m_nMobGrade=2. Name-based special is only a conservative filter, not verified actor classification: ordinary monsters such as Flym Guard may match. Names containing guard, holystone, holy stone, chip or npc are conservatively blocked; HSK remains blocked. Duplicate codes are blocked. Presence in content does not validate AI/loot/runtime spawning.',
    monsters=items)
(folder/'monstros_verificados.json').write_text(json.dumps(result,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
print(json.dumps({k:result[k] for k in ['raw_rows','unique_codes','boss_count','blocked_count','duplicate_codes','spawn_executed']}))
