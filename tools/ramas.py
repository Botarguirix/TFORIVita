"""Junta la traza RM_RAMAS con el listado de gmdis: ramas.py registro.log listado.txt [instancia]"""
import re,sys
L=[l.rstrip() for l in open(sys.argv[2],encoding='utf8',errors='replace')]; dic={}; q=[]
for i,l in enumerate(L):
    m=re.match(r'\s*([0-9a-f]+) (.*)',l)
    if m: dic[int(m[1],16)]=i
pri=min(k for k,i in dic.items() if re.search(r' b[tf]\.',L[i]))
T=[(int(a,16),b) for a,b in re.findall(r'\[rama\] \S+ ([0-9a-f]+) (salta|sigue)',open(sys.argv[1],encoding='utf8',errors='replace').read())]
base=T[0][0]-pri; k=-1; quiero=int(sys.argv[3]) if len(sys.argv)>3 else 0
for a,b in T:
    if a-base==pri: k+=1
    if k!=quiero: continue
    i=dic[a-base]; t=[]
    for l in reversed(L[max(0,i-14):i]):
        o=re.sub(r"^\s*[0-9a-f]+ ",'',l)
        if re.match(r'(b[tf]?|popz|pop)\.',o): break
        t.append(re.sub(r"\(\('(\w+)'.*",r'\1',o))
    print(f'{a-base:5x} {b}',' | '.join(reversed(t))[:230])
