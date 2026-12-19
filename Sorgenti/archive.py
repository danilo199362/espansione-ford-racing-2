"""Bundle the same isolated runtime for both GUI and manual conversion."""
import hashlib
from pathlib import Path
import zipfile

def package(output):
    root=Path(__file__).resolve().parent
    runtime=root/'vendor/python-3.12.8-embed-amd64.zip'
    if hashlib.sha256(runtime.read_bytes()).hexdigest()!='8d3f33be9eb810f23c102f08475af2854e50484b8e4e06275e937be61ce3d2fb':
        raise ValueError('Embedded Python 3.12.8 x64 archive mismatch')
    with zipfile.ZipFile(runtime) as python, zipfile.ZipFile(output,'w') as bundle:
        def add(name,data):
            info=zipfile.ZipInfo(name)
            info.create_system=0
            bundle.writestr(info,data,compress_type=zipfile.ZIP_DEFLATED)
        for name in ('python.exe','python312.dll','python312.zip','vcruntime140.dll','vcruntime140_1.dll','LICENSE.txt','python312._pth','unicodedata.pyd'):
            add(name,python.read(name))
        for file in sorted((root/'Generazione').iterdir()):
            if file.suffix in ('.py','.inc','.txt','.json'):
                add(file.name,file.read_bytes())

