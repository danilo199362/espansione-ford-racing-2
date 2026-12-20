"""Verifica prima della distribuzione. Uso: python verifica_coppia.py "cartella patch 25.2" """
from pathlib import Path
import hashlib,sys,re

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest().upper()

def check(patch):
    expansion=Path(__file__).resolve().parent
    package=(expansion/'Package.cs').read_text(encoding='utf-8-sig')
    installer=(patch/'Sorgenti'/'Installer.cs').read_text(encoding='utf-8-sig')
    table=dict(re.findall(r'\{"([A-F0-9]{64})","([^"]+)"\}',package))
    key=digest(patch/'DLL/FR2Mod/FR2Race21.dll')
    def require(ok,message):
        if not ok: raise ValueError(message)
    require(key in table,"Modulo di gara assente in Package.cs")
    version=table[key]
    if '25.3' in installer and (patch/"DLL/plugins/FR2Stock253.asi").is_file():
        version=version.replace("25.2","25.3")
    require(('DLL Patch '+version+'"' in installer) or ('DLL '+version.replace(' (Private)',' privata')+'"' in installer),"Versione o edizione della patch diversa")
    require(digest(patch/'DLL/plugins/FR2Mod21.asi') in package,"Plugin base non riconosciuto")
    require(digest(patch/'DLL/dsound.dll') in package,"Loader non riconosciuto")
    require(digest(patch/'DLL/plugins/FR2Lan25.asi') in package,"Modulo LAN 25 non riconosciuto")
    files={p.relative_to(expansion.parent/'DLL').as_posix() for p in (expansion.parent/'DLL').rglob('*') if p.is_file()}
    require(files=={'FR2Mod/FR2X82.dll'},"Modulo estraneo nell'espansione")
    print("OK",version,"- DLL separata, nessun plugin della patch nel pacchetto")
    
if __name__=='__main__':
    if len(sys.argv)<2: raise SystemExit(__doc__)
    for arg in sys.argv[1:]:check(Path(arg).resolve())

