import re
def counts(body):
 t=re.sub(rb'//[^\n]*',b'',body)
 return tuple(len(re.findall(rb'(?m)^\s*:'+tag+rb'\b',t)) for tag in [b'MASS',b'COLLISION_SPHERE'])
