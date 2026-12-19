"""Offline comparison. Input: FR2 with expansion 0.83 and the local FR3 data.
Estimate relative low-gear pull, NOT a measured 0-100 time.
"""
from pathlib import Path
import math,sys,re,statistics,hashlib
models="MODEL_T MODEL_A GALAXY_64 FALCON_XB_GT CAPRI_RS2600_70 THUNDERBIRD_66 CAPRI_78 MONDEO_ST220 PUMA 46_CONVERTIBLE LIGHTNING_SVT_2004 RANCH_1972 FAIRLANE_66 RS200 ESCORT_RS2000_73 F1_1948 FR100 FOCUS_AIR_FORCE ESCORT_RS RS500 GT70 FALCON_XR8 MUSTANG_GTR MUSTANG_2005".split()
def table(folder,name):
    text=(folder/(name+'.DAT')).read_text('latin1')
    text=re.sub(r'//.*','',text).split(':END')[0]
    tag='CAR_TYPE' if name.startswith('CAR') else 'TYPE'
    seq=re.split('(?m)^:'+tag+r'\s+(\S+)',text)
    return dict(zip(map(str.upper,seq[1::2]),seq[2::2]))
def field(data,key):
    return re.findall('(?m)^:'+key+r'\s+(\S+)',data)[-1].upper()
def resolve(db,key):
    data=db[key]
    return (resolve(db,field(data,'INHERIT_TYPE')) if ':INHERIT_TYPE' in data else '')+data
def read(folder,expanded):
    cars=table(folder,'CARDATA')
    eng=table(folder,'ENGDATA')
    bodies=table(folder,'BODYDATA')
    settings=table(folder,'CARSET80' if expanded else 'CARSETUP')
    result={}
    for name in list(cars)+(['X%02d'%j for j in range(24)] if expanded else []):
        imported=name not in cars
        def component(key):
            return name if imported else field(cars[name],'CAR_'+key+'_TYPE')
        group='' if imported else field(cars[name],'CAR_GROUP_TYPE')
        if group=='STOCK':continue
        engine=resolve(eng,component('ENGINE'))
        body=bodies[component('BODY')]
        setup=settings[component('SETUP')]
        # Ignore aliases without their own gearing or mass distribution.
        gears=re.findall(r'(?m)^\s*[012],\s*([0-9.]+)',setup)
        if len(gears)!=3 or ':MASS ' not in body:continue
        mass=sum(float(x) for x in re.findall(r'(?m)^:MASS\s+\w+,?\s+([0-9.]+)',body+'\n'+setup))
        curve=[float(v) for v in re.findall(r'(?m)^\s*\d+\.?\d*\s+([0-9.]+)',engine.split(':TORQUE_ARRAY')[-1])]
        final,first,second=map(float,gears)
        factor=float(field(engine,'TORQUE_MODIFIER'))
        pull=max(curve)*factor*final*math.sqrt(first*second)/mass
        result[name]=(group,factor,pull,curve,gears)
    return result
def main(fr2,fr3):
    left=Path(fr2)/'DATA/ASCII/CARS'
    right=Path(fr3)/'DATA/ASCII/CARS'
    assert hashlib.sha256((left/'ENGDATA.DAT').read_bytes()).hexdigest()=='d16095c11a5d151497ff6117ad28b7c1af608b2f3317bc57ac592444fd7f94e7'
    a,b=read(left,True),read(right,False)
    ratios={}
    targets={}
    for g in ('CLASSIC','MODERN','PERFORMANCE','OFFROAD'):
        common=sorted(k for k in a.keys() & b.keys() if a[k][0]==b[k][0]==g)
        ratios[g]=statistics.median(a[k][1]/b[k][1] for k in common)
        targets[g]=statistics.median(row[2] for row in a.values() if row[0]==g)
        print(g,len(common),round(ratios[g],3),round(targets[g],3))
    rows=['id,model,group,FR3_modifier,FR2_083_modifier,FR2_084_modifier,original_pull_index,adjusted_pull_index']
    for i,model in enumerate(models):
        key='X%02d'%i
        g,factor,reference,curve,gears=b[model]
        _,actual,pull,loaded,ratios2=a[key]
        assert factor==actual and curve==loaded and gears==ratios2, (key,model)
        # No vintage equivalent in FR2. Keep the two vintage cars unchanged.
        # Bound the estimate to a band about the native class median; never boost.
        scale=1
        if g in ratios:
            center=targets[g]/pull
            typical=statistics.median(v[2] for v in b.values() if v[0]==g)
            # Retain part of the original FR3 spread even within one class.
            rank=max(.84,min(1.16,math.sqrt(reference/typical)))
            scale=min(1,.5*max(.90*center,min(1.10*center,ratios[g]))+.5*rank*center)
        new=round(actual*scale,4)
        rows.append(f'{key},{model},{g},{factor},{actual},{new},{pull:.3f},{pull*new/actual:.3f}')
    Path(__file__).with_name('balance84.csv').write_text('\n'.join(rows)+'\n',encoding='ascii')
if __name__=='__main__':main(*sys.argv[1:])
