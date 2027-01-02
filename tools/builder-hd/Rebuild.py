"""Build the Windows player from a verified Corresponding Source directory."""
from pathlib import Path
import argparse
import json,hashlib,zipfile,subprocess as sp,sys,os,re,shutil
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()


def add_trophy_setting(code):
    """Extend the pinned settings menu and its existing confirmation flow."""
    edits = [
        ('std::string MenuUi::tab_general() {\n    std::string s;',
         '''std::string MenuUi::tab_general() {
    std::string s;
    if (cfg_.port && cfg_.port->id && std::strcmp(cfg_.port->id, "mtg") == 0)
        s += row_onoff(mtg::trophies::enabled_setting, "Trophies",
                       cfg_.settings->get_bool(mtg::trophies::enabled_setting, true),
                       "Earn new trophies during play. Turning this off keeps earned trophies. Local only. No trophy cloud sync. Back up the Local trophies folder with your VMU.",
                       true);'''),
        ('void MenuUi::select(const std::string& key, const std::string& value) {',
         '''void MenuUi::select(const std::string& key, const std::string& value) {
    if (key == mtg::trophies::enabled_setting) {
        const bool enabled = cfg_.settings->get_bool(key, true);
        want_focus_ = enabled ? "o-trophies_enabled-true" : "o-trophies_enabled-false";
        if (enabled && value == "false") {
            modal_ = {"Disable Trophies?",
                      "You will not earn new trophies while this setting is OFF. "
                      "Previously earned trophies will be preserved.",
                      "", ModalAction::DisableTrophies};
            modal_open_ = true;
            want_focus_ = "modal-cancel";
        } else if (!enabled && value == "true") {
            const bool saved = cfg_.settings->restore_defaults({}, {{mtg::trophies::enabled_setting, "true"}});
            toast_ = saved ? "Trophies enabled" : "Could not write the settings file";
            toast_until_ = SDL_GetTicks() + 2500;
            if (saved) want_focus_ = "o-trophies_enabled-true";
        }
        dirty_ = true;
        return;
    }'''),
        ('esc(modal_.text) + "</div>" +',
         '''esc(modal_.text) +
                    (modal_.action == ModalAction::DisableTrophies
                        ? "<br/><br/>Are you sure you want to disable trophies?" : "") + "</div>" +'''),
        (r'''    if (modal_.action != ModalAction::Message)
        s += "<div id=\"modal-cancel\" class=\"button focusable\" act=\"modal-ok\">Cancel</div>";''',
         r'''    if (modal_.action == ModalAction::DisableTrophies) {
        s += "<div id=\"modal-cancel\" class=\"button focusable\" act=\"modal-ok\">Keep Enabled</div>";
        s += "<div id=\"modal-disable-trophies\" class=\"button danger focusable\" "
             "act=\"disable-trophies\">Disable Trophies</div>";
    } else if (modal_.action != ModalAction::Message)
        s += "<div id=\"modal-cancel\" class=\"button focusable\" act=\"modal-ok\">Cancel</div>";'''),
        ('        else\n            want_focus_ = modal_.action == ModalAction::Quit',
         '''        else if (modal_.action == ModalAction::DisableTrophies)
            want_focus_ = cfg_.settings->get_bool(mtg::trophies::enabled_setting, true)
                ? "o-trophies_enabled-true" : "o-trophies_enabled-false";
        else
            want_focus_ = modal_.action == ModalAction::Quit'''),
        ('            restore_defaults();\n        return;',
         '''            restore_defaults();
        else if (kind == "disable-trophies" && modal_.action == ModalAction::DisableTrophies) {
            const bool saved = cfg_.settings->restore_defaults({}, {{mtg::trophies::enabled_setting, "false"}});
            toast_ = saved ? "Trophies disabled" : "Could not write the settings file";
            toast_until_ = SDL_GetTicks() + 2500;
            back();
        }
        return;'''),
    ]
    for before, after in edits:
        if code.count(before) != 1:
            raise ValueError("Unexpected settings menu source: " + before)
        code = code.replace(before, after)
    return code


parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source',required=True,type=Path,help='Extracted Corresponding Source root')
parser.add_argument('--sdk',required=True,type=Path,help='Pinned v0.9.15-beta Windows ZIP')
parser.add_argument('--output',required=True,type=Path,help='New output directory')
parser.add_argument('--sdl-include',required=True,type=Path)
parser.add_argument('--vulkan-include',required=True,type=Path)
args=parser.parse_args()
src=args.source.resolve(strict=True)
manifest=src/'source-manifest.json'
if not manifest.is_file():
    parser.error('--source must point to the extracted Corresponding Source ZIP')
for name,digest in json.loads(manifest.read_bytes()).items():
    candidate=(src/name).resolve()
    if not candidate.is_relative_to(src) or not candidate.is_file() or sha(candidate)!=digest:
        raise ValueError('Missing or changed source input: '+name)
port=src/'port'
fw=src/'dreamcomp'
version=re.search(r'constexpr auto release = "([^"]+)"',(port/'src/mtg_port_version.cpp').read_text())[1]
if not re.fullmatch(r'\d+\.\d+\.\d+-beta(?:\.\d+)?',version):
    raise ValueError('Unsupported beta version: '+version)
numeric_version=version.replace('-beta','')
if numeric_version.count('.')==2:numeric_version+='.0'
base=args.sdk.resolve(strict=True)
out=args.output.resolve()
app=out/'Builder'
kit=app/'Native Kit'
recipe=json.loads((src/'recipe.json').read_bytes())
recipe['version']=version
expect='7cbb056b85451748768c3964f9754bca5e4d9e99af473e8a8b0f38300d2525c0'
if sha(base)!=expect:raise ValueError('Unexpected baseline')
for header in (args.sdl_include/'SDL3/SDL.h',args.vulkan_include/'vulkan/vulkan.h',src/'MTG-Open-Builder.cmd'):
    if not header.is_file():raise FileNotFoundError(header)
out.mkdir()
with zipfile.ZipFile(base) as z:
    for name in json.loads((src/'sdk-files.json').read_bytes()):
        z.extract(name,app)
# Ship the current VMU-only manifest. Trophy profiles stay local.
shutil.copyfile(port/'recomplauncher.json', app/'recomplauncher.json')
for config in (app/'mtg.toml', kit/'mtg.toml'):
    shutil.copyfile(port/'game/mtg.toml', config)
compiler=app/'Toolchain/bin/x86_64-w64-mingw32-clang++.exe'
includes=[fw/x for x in ['include','engine/runtime/include','engine/translator/include','engine/render/include','engine/audio/include','engine/third_party/libchdr/include','engine/runtime/boot','src','src/frontend','engine/third_party/libchdr/deps/miniz-3.1.2','engine/render/src']]
includes.extend([port/'src',src/'third_party/rmlui/Include',src/'third_party/rmlui/Backends',src/'shader-headers'])
includes.extend([args.sdl_include.resolve(),args.vulkan_include.resolve()])
# Apply the port changes to private build copies of the verified framework.
overlay = Path(__file__).resolve().parent
videos = json.loads((overlay / 'tutorial-videos.json').read_bytes())
for rel, digest in videos.items():
    if sha(overlay / rel) != digest:
        raise ValueError('Incorrect tutorial file: ' + rel)
includes.append(overlay)
for name,path in json.loads((src/'units.json').read_bytes()).items():
    if path in ('dreamcomp/src/core.cpp', 'dreamcomp/src/frontend/menu_ui.cpp'):
        original = src / path
        code = original.read_text(encoding='utf8')
        if original.name == 'core.cpp':
            anchor = 'config_path_ = flag_value(args, "--config");'
            assert code.count(anchor) == 1
            code = '#include "tutorial_videos.h"\n' + code.replace(anchor, anchor + '''
        if (id == "mtg" && !config_path_.empty() &&
            g_settings.get("tutorial_videos", "enhanced") != "original") {
            const auto root = config_path_.parent_path() / "TutorialVideos";
            if (complete_tutorial_set(root)) {
                args.push_back("--mod");
                args.push_back(root.string());
            } else {
                std::fprintf(stderr, "Tutorial Videos: incomplete set, using Original Dreamcast.\\n");
            }
        }''')
        else:
            if (port / 'src/mtg_trophy_rules.h').is_file():
                if 'DisableTrophies' in original.with_suffix('.h').read_text(encoding='utf8'):
                    code = add_trophy_setting(code)
                start = code.index('        // This is the same per-profile receipt')
                end = code.index('        break;', start)
                code = '#include "mtg_trophy_rules.h"\n' + code[:start] + r"""
        using namespace mtg::trophies;
        const auto root = receipts(cfg_.settings->file());
        const auto earned = read(root);
        const auto total = publishable(~Awards{});
        for (std::size_t i = 0; i < Count; ++i) {
            if (!total[i]) continue;
            const auto& d = catalog[i];
            const std::string id = std::string("trophy-") + d.key;
            const bool hidden = d.hidden && !earned[i];
            const std::string title = hidden ? "Hidden trophy" : d.name;
            const std::string grade = tier_name(d.tier);
            descs_[id] = {title, hidden ? "Keep playing to reveal this trophy." :
                esc(d.description) + "<br/><br/>" + grade + " trophy<br/>" +
                std::to_string((earned & total).count()) + " of " +
                std::to_string(total.count()) + " earned", true};
            if (i == ReadyForRematch && !hidden)
                descs_[id].text += "<br/>" + std::to_string(opposing_decks(root)) + " of 2 opposing decks";
            if (i == ThreeWaysToWin && !hidden)
                descs_[id].text += "<br/>" + std::to_string(training_decks(root)) + " of 3 different decks";
            if (i == ColorScholar && !hidden)
                descs_[id].text += "<br/>" + std::to_string(read_lessons(root).count()) + " of 5 lessons finished";
            // Let the status wrap below the title on narrow windows. A fixed
            // single-line height clips longer names when the window resizes.
            s += "<div class=\"prow\" style=\"height:auto;min-height:54dp;flex-wrap:wrap;\">"
                 "<div class=\"plabel\" style=\"flex:1 1 300dp;\">" + esc(title) +
                 "</div><div class=\"pvalue\"><span id=\"" + id +
                 "\" class=\"opt focusable\">" + grade + (earned[i] ? " / Earned" : " / Locked") +
                 "</span></div></div>";
        }
""" + code[end:]
            start = code.index('        s += row_radio("tutorial_video_preview"')
            end = code.index('        s += row_onoff("attract_demo"', start)
            code = code[:start] + '''        s += row_radio("tutorial_videos", "Tutorial Videos",
                       {{"enhanced", "Enhanced English"}, {"original", "Original Dreamcast"}},
                       draft_.get("tutorial_videos", "enhanced") == "original" ? "original" : "enhanced",
                       "Choose English narration or the original Japanese audio for About Magic. "
                       "Restart the game after changing this setting.", false);
''' + code[end:]
            code = code.replace('"skip_opening_movies", "attract_demo",',
                                '"skip_opening_movies", "tutorial_videos", "attract_demo",')
        includes.append(original.parent)
        path = out / original.name
        path.write_text(code, encoding='utf8')
    target=kit/'link'/name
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
cs.write_text('using System.Reflection;\n[assembly: AssemblyInformationalVersion("'+version+'")]\n[assembly: AssemblyFileVersion("'+numeric_version+'")]\n')
sp.run([Path(os.environ['WINDIR'])/'Microsoft.NET/Framework64/v4.0.30319/csc.exe','/nologo','/target:winexe','/platform:x64','/out:'+str(app/'MTG-Player.exe'),port/'scripts/WindowsPortablePlayer.cs',port/'scripts/HDPanel.cs',cs],check=True)
target=out/('Magic-The-Gathering-Recomp-v'+version+'-Windows-x64.zip')
files=json.loads((src/'application-files.json').read_bytes())
for rel in videos:
    (app / rel).parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(overlay / rel, app / rel)
    files.append(rel)
helper=src/'MTG-Open-Builder.cmd'
shutil.copyfile(helper,app/helper.name)
if helper.name not in files:files.append(helper.name)
required={'MTG-Player.exe','recomplauncher.json',helper.name}
if len({name.casefold() for name in files})!=len(files) or not required.issubset(files):
    raise ValueError('Duplicate Windows paths or missing required ZIP root entries.')
if sorted(p.relative_to(app).as_posix() for p in app.rglob('*') if p.is_file())!=sorted(files):
    raise ValueError('Windows package contents differ from its inventory.')
with zipfile.ZipFile(target,'x',zipfile.ZIP_DEFLATED,compresslevel=1) as z:
    for name in sorted(files):
        p=app/name
        raw=p.read_bytes()
        if any(x in raw for x in [b'0.9.15-beta','0.9.15-beta'.encode('utf-16le'),b'127.0.0.1:48922']):raise ValueError(name)
        z.write(p,name)
with zipfile.ZipFile(target) as z:assert z.testzip() is None
print(target,len(files),sha(target),flush=True)

