"""Render real client models in an isolated Blender background process.

Requires Blender 5.3 and a reviewed checkout of Cardboard-box-a/cbb-rf-online-addon.
No addon is installed into user preferences. Original client files are only read;
the importer operates on copies in --out/stage. Rendered proprietary assets must
remain outside the source repository. Run --help using ordinary Python.
"""
import argparse
import hashlib
import json
import pathlib
import re
import shutil
import struct
import subprocess
import sys
import zipfile

MODELS={'00000':'YOUNGFLEM','0B007':'DAGNU','0B107':'DAGAN','0B207':'DAGON',
        '06D07':'BELPHEGOR','0AC07':'BLINK'}

def hash_file(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()

def prepare(args):
    client=args.client.resolve();out=args.out.resolve();addon=args.addon.resolve()
    source=client/'Character/Monster'
    stage=out/'stage/Character/Monster'
    for kind in ['Mesh','Bone','Tex']:(stage/kind).mkdir(parents=True,exist_ok=True)
    refs=set();jobs=[];originals={}
    for code in args.codes.split(','):
        stem=MODELS.get(code)
        if stem is None:raise ValueError(f'No reviewed model mapping for {code}')
        job=dict(code=code,model_stem=stem,mapping='explicit name-matched model; Resource.edf index not decoded',files=[])
        for kind,extension in [('Mesh','.msh'),('Bone','.bn'),('Bone','.bbx')]:
            matches=[p for p in (source/kind).iterdir() if p.stem.casefold()==stem.casefold() and p.suffix.casefold()==extension]
            if not matches:
                if extension!='.bbx':raise FileNotFoundError(f'{stem}{extension}')
                continue
            src=matches[0];dst=stage/kind/src.name
            shutil.copy2(src,dst);originals[str(src)]=hash_file(src)
            job['files'].append(str(dst))
            if kind=='Mesh':
                refs.update(x.decode('ascii').casefold() for x in re.findall(rb'[A-Za-z0-9_ .\-]{3,120}\.dds',src.read_bytes(),re.I))
                job['mesh']=str(dst)
            if extension=='.bn':job['bone']=str(dst)
        jobs.append(job)
    found=set();texture_sources={}
    for src in (source/'Tex').iterdir():
        reference=re.sub(r'^\d+[_-]','',src.name).casefold()
        if src.suffix.casefold()=='.dds' and reference in refs:
            if reference in texture_sources:raise ValueError(f'Ambiguous texture alias: {reference}')
            # This installation prefixes loose DDS files with a numeric index.
            # Copy under the mesh's exact texture reference; originals stay intact.
            shutil.copy2(src,stage/'Tex'/reference);originals[str(src)]=hash_file(src)
            found.add(reference);texture_sources[reference]=str(src)
        elif src.suffix.casefold()=='.rfs':
            with src.open('rb') as f:
                n=struct.unpack('<I',f.read(4))[0]
                if n>100000 or 4+n*64>src.stat().st_size:continue
                names=[]
                for _ in range(n):
                    name=f.read(56).split(b'\0',1)[0].decode('euc-kr',errors='replace').casefold()
                    offset,size=struct.unpack('<II',f.read(8));names.append(name)
                wanted=set(names)&refs
            if wanted:
                shutil.copy2(src,stage/'Tex'/src.name);originals[str(src)]=hash_file(src);found.update(wanted)
    # Pillow is a declared addon dependency; unpack the supplied Windows wheel
    # into this temporary workspace, without modifying Blender installation.
    deps=out/'dependencies';deps.mkdir(exist_ok=True)
    wheels=list((addon/'cbb_rf_online_addon/wheels').glob('pillow-*-cp313-cp313-win_amd64.whl'))
    if len(wheels)!=1:raise ValueError('Expected one addon-supplied Pillow CP313 Windows wheel')
    with zipfile.ZipFile(wheels[0]) as z:z.extractall(deps)
    if refs-found:raise RuntimeError('Texture references unresolved; refuse untextured thumbnails: '+', '.join(sorted(refs-found)))
    manifest=dict(client_read_only=True,jobs=jobs,original_hashes=originals,texture_sources=texture_sources,
                  texture_refs=sorted(refs),texture_refs_found=sorted(found),
                  addon_commit=subprocess.check_output(['git','-C',str(addon),'rev-parse','HEAD'],text=True).strip(),
                  addon_url='https://github.com/Cardboard-box-a/cbb-rf-online-addon')
    (out/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf-8')
    command=[str(args.blender),'--background','--factory-startup','--python',str(pathlib.Path(__file__).resolve()),
             '--','--inside-blender','--out',str(out),'--addon',str(addon)]
    with (out/'blender-render.log').open('w',encoding='utf-8') as log:
        result=subprocess.run(command,stdout=log,stderr=subprocess.STDOUT)
    assert all(hash_file(pathlib.Path(p))==h for p,h in originals.items()),'Client originals changed'
    print(json.dumps(dict(blender_exit=result.returncode,jobs=len(jobs),textures_found=len(found),
                          textures_expected=len(refs),originals_unchanged=True,output=str(out))))
    return result.returncode

def render(args):
    import types
    import importlib
    import math
    import bpy
    from mathutils import Vector
    out=args.out.resolve();manifest=json.loads((out/'manifest.json').read_text(encoding='utf-8'))
    sys.path.insert(0,str(out/'dependencies'))
    # Load only the reviewed import modules; avoid enabling the full addon or
    # touching user preferences/startup files.
    package=types.ModuleType('cbb_rf_online_addon')
    package.__path__=[str(args.addon.resolve()/'cbb_rf_online_addon')]
    sys.modules[package.__name__]=package
    utils=importlib.import_module(package.__name__+'.utils')
    shared=importlib.import_module(package.__name__+'.rf_shared')
    bn=importlib.import_module(package.__name__+'.bn_skeleton')
    msh=importlib.import_module(package.__name__+'.msh')
    utils.register();shared.register();bn.register();msh.register()
    results=[]
    for job in manifest['jobs']:
        try:
            for obj in list(bpy.data.objects):bpy.data.objects.remove(obj,do_unlink=True)
            for material in list(bpy.data.materials):bpy.data.materials.remove(material,do_unlink=True)
            for image in list(bpy.data.images):bpy.data.images.remove(image,do_unlink=True)
            bone=pathlib.Path(job['bone']);mesh=pathlib.Path(job['mesh'])
            bpy.ops.cbb.bn_skeleton_import(directory=str(bone.parent),files=[dict(name=bone.name)])
            bpy.ops.cbb.msh_import(directory=str(mesh.parent),files=[dict(name=mesh.name)],preserve_parenting_relationships=False)
            objects=[o for o in bpy.context.scene.objects if o.type=='MESH' and len(o.data.vertices)>8
                     and not any('bone shapes' in c.name.lower() for c in o.users_collection)]
            if not objects:raise RuntimeError('Importer produced no model geometry')
            loaded=[i for i in bpy.data.images if i.source=='FILE']
            if not loaded or any(i.size[0]==0 or pathlib.Path(i.filepath).suffix.casefold()=='.msh' for i in loaded):
                raise RuntimeError('Importer did not load valid model textures')
            for o in bpy.context.scene.objects:
                if o.type=='MESH' and o not in objects:o.hide_render=True
            points=[o.matrix_world@Vector(corner) for o in objects for corner in o.bound_box]
            low=Vector(tuple(min(p[i] for p in points) for i in range(3)))
            high=Vector(tuple(max(p[i] for p in points) for i in range(3)))
            center=(low+high)*0.5;size=(high-low).length
            if size<=0:raise RuntimeError('Empty bounds')
            scene=bpy.context.scene
            scene.render.engine='BLENDER_EEVEE'
            scene.render.resolution_x=256;scene.render.resolution_y=256;scene.render.resolution_percentage=100
            scene.render.image_settings.file_format='PNG';scene.render.image_settings.color_mode='RGBA'
            scene.render.film_transparent=True
            scene.world=bpy.data.worlds.new('Thumbnail world');scene.world.use_nodes=True
            scene.world.node_tree.nodes.get('Background').inputs['Color'].default_value=(0.25,0.25,0.25,1)
            scene.world.node_tree.nodes.get('Background').inputs['Strength'].default_value=0.5
            camera_data=bpy.data.cameras.new('Thumbnail camera');camera=bpy.data.objects.new('Thumbnail camera',camera_data)
            scene.collection.objects.link(camera)
            camera.location=center+Vector((0,-size*1.6,size*0.35))
            camera.rotation_euler=(center-camera.location).to_track_quat('-Z','Y').to_euler()
            camera_data.type='ORTHO';camera_data.ortho_scale=max(high.z-low.z,high.x-low.x)*1.25
            camera_data.clip_end=max(1000,size*10);scene.camera=camera
            for name,offset,power in [('Key',(-1,-1,1.5),1.0),('Fill',(1,-0.4,0.5),0.65)]:
                data=bpy.data.lights.new(name,'AREA');data.energy=size*size*20*power;data.shape='DISK';data.size=size
                light=bpy.data.objects.new(name,data);scene.collection.objects.link(light)
                light.location=center+Vector(offset)*size
                light.rotation_euler=(center-light.location).to_track_quat('-Z','Y').to_euler()
            scene.view_settings.view_transform='Standard'
            output=out/(job['code']+'.png');scene.render.filepath=str(output)
            bpy.ops.render.render(write_still=True)
            results.append(dict(code=job['code'],output=str(output),mesh_objects=len(objects),
                                vertices=sum(len(o.data.vertices) for o in objects),
                                texture_images=[i.name for i in bpy.data.images if i.source=='FILE']))
        except Exception as e:
            import traceback
            traceback.print_exc();results.append(dict(code=job['code'],error=str(e)))
    (out/'render-results.json').write_text(json.dumps(results,ensure_ascii=False,indent=2),encoding='utf-8')
    if any('error' in r for r in results):raise RuntimeError('One or more monster renders failed; see render-results.json')

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--client',type=pathlib.Path,default=pathlib.Path('cliente-nativo'))
    parser.add_argument('--addon',type=pathlib.Path,required=True)
    parser.add_argument('--out',type=pathlib.Path,default=pathlib.Path('downloads/monster-icons-investigation'))
    parser.add_argument('--blender',type=pathlib.Path,default=pathlib.Path('D:/Program Files/Blender Foundation/Blender 5.3/blender.exe'))
    parser.add_argument('--codes',default='0B007,0B107,0B207,0AC07')
    parser.add_argument('--inside-blender',action='store_true')
    argv=sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else sys.argv[1:]
    args=parser.parse_args(argv)
    if args.inside_blender:render(args);return 0
    return prepare(args)

if __name__=='__main__':raise SystemExit(main())
