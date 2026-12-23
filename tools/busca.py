"""Busca en el juego del usuario, solo para diagnosticar el motor.
busca.py data.win var NOMBRE   -> que codigos leen (L) o escriben (E) esa variable
busca.py data.win crea N       -> que codigos mencionan la constante N junto a una llamada a instance_create"""
import struct,sys,bisect
d=open(sys.argv[1],'rb').read();u=lambda o:struct.unpack_from('<I',d,o)[0];C={};p=8
while p<len(d)-8: C[d[p:p+4]]=(p+8,u(p+4));p+=8+u(p+4)
st=lambda o:d[o:o+u(o-4)].decode('utf8','replace')
o=C[b'CODE'][0];cod=sorted((e+12+struct.unpack_from('<i',d,e+12)[0],st(u(e))) for e in (u(o+4+4*i) for i in range(u(o))));ini=[x[0] for x in cod]
de=lambda a:cod[bisect.bisect_right(ini,a)-1][1]
r={}
if sys.argv[2]=='var':
    b,s=C[b'VARI']
    for i in range((s-12)//20):
        q=b+12+20*i
        if st(u(q))==sys.argv[3]:
            a=u(q+16)
            for _ in range(u(q+12)): k=de(a)+(' E' if d[a+3]==0x45 else ' L');r[k]=r.get(k,0)+1;a+=u(a+4)&0x7ffffff
else:
    n=int(sys.argv[3]);b=C[b'FUNC'][0];llam=[]
    for i in range(u(b)):
        q=b+4+12*i
        if 'instance_create' in st(u(q)):
            a=u(q+8)-4
            for _ in range(u(q+4)): llam.append(a);a+=u(a+4)&0x7ffffff
    pat=struct.pack('<hBB',n,0x0f,0x84)
    for a in llam:
        if pat in d[a-16:a]: k=de(a);r[k]=r.get(k,0)+1
print(sys.argv[2:],r)
