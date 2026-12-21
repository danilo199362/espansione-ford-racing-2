from pathlib import Path as P
import os,sys,struct,hashlib,shutil,re,zlib
here=P(__file__).resolve().parent
sys.path.insert(0,str(here))
two,three,seed,work=[P(x).resolve() for x in (os.environ[k] for k in ('FR2_INPUT','FR3_INPUT','FR2_SEED','FR2_WORK'))]
if not __debug__:raise SystemExit('Python -O is not supported')
os.environ['SOURCE_FR3']=str(three)
game=work/'game'
os.chdir(game)
def put(path,data):
 p=P(path)
 assert p.resolve().is_relative_to(game)
 p.parent.mkdir(parents=True,exist_ok=True)
 p.write_bytes(data)
def save(files):
 for p,d in files.items():put(p,d)

for n in ('CAR','GRAPHICS','TRACK'):
 path=P('UI',n+'.UI')
 put(path,(two/path).read_bytes())
import collection,garage,style08,garage09,tracks12,patch12
put('UI/CMODE.UI',style08.screen(collection.screen((two/'UI/CMODE.UI').read_bytes())))
put('UI/GRAPHICS.UI',collection.textures(P('UI/GRAPHICS.UI').read_bytes()))
put('UI/CAR.UI',garage09.layout(garage.carui(P('UI/CAR.UI').read_bytes())))
text=P('UI/PCCON.UI').read_bytes()
j=text.index(b':OBJECT_ID TURBOX')
put('UI/PCCON.UI',text[:j]+text[j:].replace(b':TEXT TXT_OPTIONS_CONTROLS_INPUT_GEAR_DOWN',b'//:TEXT 0'))
routes=sorted(p.name.upper() for p in (seed/'3DDATA/TRACKS').iterdir())
shutil.copytree(two/'DATA/ASCII/CARS','DATA/ASCII/CARS')

put('UI/TRACK.UI',tracks12.ui(P('UI/TRACK.UI').read_text()))
row=br':CREATE_TEXTURE_GRAPHIC "GRAPHICS\GAME\TRACKS\BAY_A.PSD" 1 0'
raw=P('UI/GRAPHICS.UI').read_bytes()
assert raw.count(row)==1
extra=[row.replace(b'BAY_A',b'Z'+t.encode()) for t in routes if t.endswith('F')]
put('UI/GRAPHICS.UI',raw.replace(row,b'\r\n'.join([row]+extra)))
import profiles27
save(profiles27.generate(three))
import wheels19,wheels28,chassis29,stability30,lights31,install36,install60,install53
cars=P('3DDATA/CARS')
shutil.copytree(two/cars,cars,dirs_exist_ok=True)
rows=(here/'rows.txt').read_text().splitlines()
for line in rows:
 name,spec=line.split(';')
 path=P(name)
 if not (name.startswith('3DDATA\\CARS\\X') or name.startswith('GRAPHICS\\GAME')) or path.name.lower().startswith('paint'):continue
 k=spec.split('|')[0]
 put(path,([two,three,seed][int(k[0])]/k[1:]).read_bytes())
for i in range(24):
 tag=f'X{i:02}'
 p=cars/tag/'BININFO.BIN'
 put(p,patch12.model(p.read_bytes(),tag))
for path in (work/'paint').glob('*/paint[ABCD].dxt'):put(cars/path.parent.name/path.name,path.read_bytes())
save(wheels19.build())
save(wheels28.build())
save(chassis29.build())
save(stability30.chassis())
save(lights31.build())
save(install36.mass())
import geometry211
save(geometry211.build(three))
import handling212
save(handling212.build(three))
for i in range(24):save(install36.build(i))
import rs200_24
put(*rs200_24.fix())
save(install60.stops())
import trim297
for i in (6,10):save(trim297.convert(i))
import rims2982
for i in range(24):save(rims2982.convert(i))
import classic2983
for i in classic2983.MODELS:save(classic2983.convert(i))
import sport2983
for i in sport2983.MODELS:save(sport2983.convert(i))
import flames987
for i in range(24):save(flames987.convert(i,P(".")))
os.environ['SOURCE_FR2']=str(two)
import audit64
save(audit64.profiles()[0])
matrix=P('GRAPHICS/GAME/MATRIX')
template=zlib.decompress((two/matrix/'49COUPED.DXG').read_bytes()[4:])
for path in matrix.glob('X*.DXG'):put(path,garage09.frame(path.read_bytes(),template))
for path in P('GRAPHICS/GAME/MODEICON').glob('*'):put(path,style08.pad(path.read_bytes(),path.suffix.upper()=='.PAG'))

put('GRAPHICS/INGAME/RELAY53.DXG',install53.ray53())

import scene06,sectors34,patch15
for tag in routes:
 folder=P('3DDATA/TRACKS')/tag
 for name in ['3dobjs.xbx','3dobjsp.xbx','textures.dxt','3dmodels.txt',tag+'.cfg',tag+'.dat']:
  path=folder/name
  original=path
  if name.endswith('.cfg'):original=P('3DDATA/TRACKS/CONFIGS')/name
  if name.endswith('.dat'):original=P('DATA/ASCII/TRACKS')/name
  put(P('tmp')/tag/name,((seed if name.endswith('.xbx') else three)/original).read_bytes())
scene06.prepare(three,P('tmp'),game)
for tag in patch15.targets:
 path=patch15.path(tag)
 put(path,patch15.build(tag,path.read_bytes()))

save(stability30.tracks(routes))
for folder in sectors34.tracks():
 head,stream=sectors34.convert(folder)
 put(folder/'3dobjs.xbx',head)
 put(folder/'3dobjsp.xbx',stream)
import england
for tag in ('ENGBF','ENGBR'):
 p=P('3DDATA/TRACKS')/tag
 save(england.rails(p))
 put(*england.leaves(tag))
 save(england.trees(tag))
 save(england.relocate(tag))
 save(england.bake(tag)[0])

import dials26
for view in ['in','out']:
 put(dials26.target(view),dials26.build(two,view))

for tag in ('JAPAF','JAPAR'):
 p=P('3DDATA/TRACKS')/tag
 put(p/'3dobjs.xbx',sectors34.city_lamp_faces(p))

import terrain284
put("FR2Mod/Terrain284.dat",terrain284.build(three))
