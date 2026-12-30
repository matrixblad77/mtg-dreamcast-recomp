"""Rebuild from the pinned public game-free SDK (v0.9.15-beta Windows ZIP)."""
from pathlib import Path
import json,hashlib,zipfile,subprocess as sp,sys,os,re,shutil
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
src=Path(__file__).resolve().parent
port=src/'port'
fw=src/'dreamcomp'
version=re.search(r'constexpr auto release = "([^"]+)"',(port/'src/mtg_port_version.cpp').read_text())[1]
base=Path(sys.argv[1]).resolve()
out=Path(sys.argv[2]).resolve()
out.mkdir(exist_ok=True)
app=out/'Builder'
kit=app/'Native Kit'
recipe=json.loads((src/'recipe.json').read_bytes())
recipe['version']=version
fast='--version-only' in sys.argv
expect='59653a2d3e6c22b344321eda0c6ff501ca88a737e9c5a7d28fa68d42cd99a836' if fast else '7cbb056b85451748768c3964f9754bca5e4d9e99af473e8a8b0f38300d2525c0'
if sha(base)!=expect:raise ValueError('Unexpected baseline')
with zipfile.ZipFile(base) as z:
    for name in json.loads((src/'sdk-files.json').read_bytes()):
        if not (app/name).exists():z.extract(name,app)
compiler=app/'Toolchain/bin/x86_64-w64-mingw32-clang++.exe'
includes=[fw/x for x in ['include','engine/runtime/include','engine/translator/include','engine/render/include','engine/audio/include','engine/third_party/libchdr/include','engine/runtime/boot','src','src/frontend','engine/third_party/libchdr/deps/miniz-3.1.2','engine/render/src']]
includes.extend([port/'src',src/'third_party/rmlui/Include',src/'third_party/rmlui/Backends',src/'shader-headers'])
if not fast:includes.extend([Path(p).resolve(strict=True) for p in sys.argv[3:5]])
for name,path in json.loads((src/'units.json').read_bytes()).items():
    target=kit/'link'/name
    if fast and not name.startswith('06-'):
        with zipfile.ZipFile(base) as z:z.extract('Native Kit/link/'+name,app)
        continue
    if target.exists() and not name.startswith('06-'):continue
    print('Compiling',name,flush=True)
    sp.run([compiler,'-DDREAMCOMP_WITH_FRONTEND','-DRMLUI_SDL_VERSION_MAJOR=3','-DRMLUI_STATIC_LIB','-DMTG_TEXTURE_DEFAULT="HD_1080P_4X"',*recipe['compile_flags'],*(['-O3'] if name.startswith(('stability-','25-present')) else []),*['-I'+str(i) for i in includes],'-c',src/path,'-o',target],check=True)
h=hashlib.sha256()
for p in sorted(kit.rglob('*'),key=lambda p:p.relative_to(kit).as_posix()):
    if p.is_file() and p!=kit/'recipe.json':h.update(p.relative_to(kit).as_posix().encode()+b'\0'+bytes.fromhex(sha(p)))
recipe['inputs_sha256']=h.hexdigest()
(kit/'recipe.json').write_bytes(json.dumps(recipe,indent=2).encode())
scripts=app/'scripts'
scripts.mkdir(exist_ok=True)
for p in (port/'scripts').iterdir():
    if p.name in json.loads((src/'script-files.json').read_bytes()):shutil.copyfile(p,scripts/p.name)
pins=scripts/'pack-catalog.json'
catalog=json.loads(pins.read_bytes())
catalog['players']=[sha(kit/'recipe.json')]
pins.write_bytes(json.dumps(catalog,indent=2).encode())
store=scripts/'pack_store.py'
store.write_bytes(re.sub(rb'PIN = "[a-f0-9]{64}"',b'PIN = "'+sha(pins).encode()+b'"',store.read_bytes()))
for n in ['START-HERE.txt','THIRD_PARTY_NOTICES.md']:shutil.copyfile(src/n,app/n)
cs=out/'Version.cs'
cs.write_text('using System.Reflection;\n[assembly: AssemblyInformationalVersion("'+version+'")]\n[assembly: AssemblyFileVersion("'+version.replace('-beta','')+'")]\n')
sp.run([Path(os.environ['WINDIR'])/'Microsoft.NET/Framework64/v4.0.30319/csc.exe','/nologo','/target:winexe','/platform:x64','/out:'+str(app/'MTG-Player.exe'),port/'scripts/WindowsPortablePlayer.cs',port/'scripts/HDPanel.cs',cs],check=True)
target=out/('Magic-The-Gathering-Recomp-v'+version+'-Windows-x64.zip')
files=json.loads((src/'application-files.json').read_bytes())
helper=src/'MTG-Open-Builder.cmd'
shutil.copyfile(helper,app/helper.name)
if helper.name not in files:files.append(helper.name)
assert sorted(p.relative_to(app).as_posix() for p in app.rglob('*') if p.is_file())==sorted(files)
with zipfile.ZipFile(target,'x',zipfile.ZIP_DEFLATED,compresslevel=1) as z:
    for name in sorted(files):
        p=app/name
        raw=p.read_bytes()
        if any(x in raw for x in [b'0.9.15-beta','0.9.15-beta'.encode('utf-16le'),b'127.0.0.1:48922']):raise ValueError(name)
        z.write(p,name)
with zipfile.ZipFile(target) as z:assert z.testzip() is None
print(target,len(files),sha(target),flush=True)

