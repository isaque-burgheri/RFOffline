"""Prepare local UI images using the official rfassets extractor and content indices.

Images stay in the client and are never part of the source repository.
No account/character database is opened. Original client assets are only read.
"""
import argparse
import collections
import json
import pathlib
import re
import shutil
import sqlite3
import subprocess

def main():
    root=pathlib.Path(__file__).resolve().parents[2]
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--client',type=pathlib.Path,default=root/'cliente-nativo')
    parser.add_argument('--server',type=pathlib.Path,default=root/'rf2232-v0.8.2')
    parser.add_argument('--pack',type=pathlib.Path,default=root/'downloads/gm-icon-source')
    parser.add_argument('--monsters',type=pathlib.Path)
    parser.add_argument('--rebuild',action='store_true')
    args=parser.parse_args()
    if not (args.client/'SpriteImage').is_dir():raise SystemExit('Client SpriteImage directory missing')
    if args.rebuild or not (args.pack/'manifest.json').is_file():
        subprocess.run([str(args.server/'server/windows/rfassets.exe'),'-client',str(args.client),
                        '-data-path',str(args.server),'-out',str(args.pack)],check=True)
    destination=args.client/'gm-assets'
    destination.mkdir(parents=True,exist_ok=True)
    # Copy only item icons, not the maps, translations or unrelated UI atlas pack.
    shutil.copytree(args.pack/'icons',destination/'items',dirs_exist_ok=True)
    entries={};duplicates=set();missing=collections.Counter()
    db=args.server/'db/gamedata_rf2232.db'
    with sqlite3.connect(db.resolve().as_uri()+'?mode=ro',uri=True) as con:
        con.execute('PRAGMA query_only=ON')
        for (table,) in con.execute("SELECT name FROM sqlite_master WHERE type='table' AND name LIKE '%item'"):
            columns={r[1] for r in con.execute(f'PRAGMA table_info("{table}")')}
            if not {'m_strCode','m_nIconIDX'}.issubset(columns):continue
            for code,index in con.execute(f'SELECT m_strCode,m_nIconIDX FROM "{table}"'):
                if not re.fullmatch('[A-Za-z0-9]{1,32}',str(code)) or not isinstance(index,int) or index<=0:
                    missing[table]+=1;continue
                image=f'items/{table}/{index}.png'
                if not (destination/image).is_file():missing[table]+=1;continue
                if code in entries and entries[code]!=image:duplicates.add(code)
                entries[code]=image
    for code in duplicates:entries.pop(code,None)
    text='# RFOffline item icons v1\n'+''.join(code+'\t'+path+'\n' for code,path in sorted(entries.items()))
    tmp=destination/'items.tsv.tmp';tmp.write_text(text,encoding='utf-8');tmp.replace(destination/'items.tsv')
    portraits=[]
    if args.monsters:
        (destination/'monsters').mkdir(exist_ok=True)
        for image in args.monsters.glob('*.png'):
            if re.fullmatch('[A-Za-z0-9]{1,32}',image.stem):
                shutil.copy2(image,destination/'monsters'/image.name);portraits.append(image.stem)
    # Retain only non-private provenance in the generated report.
    result=dict(item_codes_with_images=len(entries),ambiguous_image_codes=sorted(duplicates),
                missing_rows_by_table=dict(missing),monster_portraits=portraits,
                source='local client sprites, rfassets PNG export and local m_nIconIDX',
                player_data_modified=False)
    (destination/'report.json').write_text(json.dumps(result,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print(json.dumps(dict(item_codes_with_images=len(entries),monster_portraits=portraits)))
    return 0

if __name__=='__main__':raise SystemExit(main())
