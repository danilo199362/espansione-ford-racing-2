"""Genera solo la cartella di copia. Compila localmente il convertitore C#."""
from pathlib import Path
import argparse, os, subprocess, tempfile
root=Path(__file__).resolve().parent
src=root/'Sorgenti'
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('FR2',type=Path,help='Ford Racing 2 PC 2004 senza espansione con patch DLL 25.86 o successiva compatibile')
parser.add_argument('FR3',type=Path,help='Dati locali di Ford Racing 3')
parser.add_argument('destinazione',type=Path,help='Una nuova cartella esterna a entrambi i giochi')
args=parser.parse_args()
csc=Path(os.environ['WINDIR'])/'Microsoft.NET/Framework64/v4.0.30319/csc.exe'
with tempfile.TemporaryDirectory() as work:
    app=Path(work)/'Convertitore082.exe'
    import sys
    sys.path.insert(0,str(src))
    from archive import package
    package(Path(work)/'generator.zip')
    inputs={
        'module':'DLL/FR2Mod/FR2X82.dll',
        'collection':'DLL/plugins/FR2Collection311.asi',
        'directions':'DLL/plugins/FR2Directions314.asi',
        'generator':Path(work)/'generator.zip','manifest':'Sorgenti/manifest.txt',
        'balance':'Sorgenti/balance84.csv',
        'balance87':'Sorgenti/balance87.csv',
        'balance287':'Sorgenti/balance287.csv',
    }
    subprocess.run([csc,'/nologo','/target:exe','/platform:x64','/optimize+',
        '/r:System.IO.Compression.dll','/main:Package','/define:EXPANSION','/out:'+str(app),
        *['/resource:'+str(root/f)+','+name for name,f in inputs.items()],
        *src.glob('*.cs')],check=True)
    subprocess.run([app,'--prepare',args.FR2.resolve(strict=True),
        args.FR3.resolve(strict=True),args.destinazione.resolve()],check=True)
print('Copia pronta. Includere anche FR2-Backup-Expansion.')
