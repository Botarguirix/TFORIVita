# volcado.py X.psp2dmp ELF : hilos parados con error, registros y pila traducida a funciones (la base del eboot se toma del volcado)
import sys,gzip,struct,subprocess
d=open(sys.argv[1],'rb').read(); d=gzip.decompress(d) if d[:2]==b'\x1f\x8b' else d; elf=sys.argv[2]
u=lambda b,o:struct.unpack_from('<I',b,o)[0]; cs=lambda b,o:b[o:b.index(0,o)].decode('latin1')
ph,pn=u(d,28),struct.unpack_from('<H',d,44)[0]; seg=[];notas={}
for i in range(pn):
    t,o,va,_,fs,ms=struct.unpack_from('<6I',d,ph+32*i)
    if t==1: seg.append((va,d[o:o+fs]))
    if t==4:
        p=o
        while p+12<=o+fs:
            n,s,k=struct.unpack_from('<3I',d,p); p+=12; q=p+(n+3&~3); notas[k]=d[q:q+s]; p=q+(s+3&~3)
def lee(a):
    for va,b in seg:
        if va<=a and a+4<=va+len(b): return u(b,a-va)
mods=[]; b=notas[0x1005]; o=8
for _ in range(u(b,4)):
    n,nom=u(b,o+0x4c),cs(b,o+0x24); o+=0x50
    for j in range(n): mods.append((u(b,o+8),u(b,o+12),nom,j)); o+=0x14
    o+=0x10
e=open(elf,'rb').read(); ep,en=u(e,28),struct.unpack_from('<H',e,44)[0]
base=[struct.unpack_from('<8I',e,ep+32*i) for i in range(en)]; base=[x[2] for x in base if x[0]==1]
prop=max({m[2] for m in mods},key=lambda n:(n.lower().startswith(('musgo','eboot')),0)); print('modulo',prop,[hex(m[0]) for m in mods if m[2]==prop])
def tr(a):
    for s,z,n,j in mods:
        if s<=a<s+z: return (base[j]+a-s if n==prop else None),f'{n}@{j}+{a-s:x}'
    return None,'?'
def sim(l):
    r=subprocess.run(['C:/vitasdk/bin/arm-vita-eabi-addr2line','-Cfpse',elf]+[hex(x&~1) for x in l],capture_output=True,text=True).stdout.splitlines(); return r
hil={}; b=notas[0x1003]; o=8
for _ in range(u(b,4)): hil[u(b,o+4)]=(cs(b,o+8),u(b,o+0x74),u(b,o+0x9c)); o+=u(b,o)
b=notas[0x1004]; o=8; regs={}
for _ in range(u(b,4)): regs[u(b,o+4)]=[u(b,o+8+4*x) for x in range(16)]; o+=u(b,o)
for t,(n,r,pc) in hil.items():
    if not r and '-t' not in sys.argv: continue
    g=regs.get(t,[0]*16); print(f'\n== {n} motivo {r:#x} pc {pc:#x} {tr(pc)[1]} lr {g[14]:#x} {tr(g[14])[1]}'); print(' '.join(f'r{i}={x:x}' for i,x in enumerate(g)))
    l=[(k,tr(k)[0]) for k in(pc,g[14])]+[(v,tr(v)[0]) for v in(lee(g[13]+4*i) for i in range(1500)) if v and v&1 and tr(v)[0] and tr(v)[1].split('@')[1][0]=='0']
    l=[(a,x) for a,x in l if x][:60]
    for (a,x),s in zip(l,sim([x for _,x in l])): print(f'  {x:x} {s[:200]}')
print('\nmotivos: 0x30003 datos, 0x30002 instruccion indefinida, 0x30004 prefetch, 0x60080 division')
