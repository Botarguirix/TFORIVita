"""Hace el zip de la herramienta del VPK personal para adjuntarlo al release. Lista cerrada: nada del juego puede entrar.
Uso: python tools/personal/haz_paquete.py [VPK del motor]   (compila VpkPersonal.exe con g++ de MSYS2 UCRT64)"""
import hashlib, os, re, subprocess, sys, zipfile
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')); T = os.path.join(R, 'tools', 'personal')
SHA = 'a5161bd81114b505e86df2cfd417fdc67ef95212a95a16bf38547782a90189e1'   # data.win de Steam, build 24302590
DENTRO = {'eboot.bin', 'sce_sys/param.sfo', 'sce_sys/icon0.png', 'sce_sys/pic0.png'} | {'sce_sys/livearea/contents/' + f for f in ('bg.png', 'startup.png', 'template.xml')}
motor = sys.argv[1] if len(sys.argv) > 1 else os.path.join(R, 'build', 'vita', 'musgo.vpk')
with zipfile.ZipFile(motor) as z:
    if set(z.namelist()) != DENTRO: sys.exit(f'El VPK no es el publico: {set(z.namelist()) ^ DENTRO}')
    for n in DENTRO - {'eboot.bin', 'sce_sys/param.sfo'}:   # solo el arte propio, nunca el personal
        if z.read(n) != open(os.path.join(R, 'vita', n), 'rb').read(): sys.exit('Imagen que no es la del repositorio: ' + n)
    p = z.read('sce_sys/param.sfo')
v = re.search(rb'0(\d)\.(\d)(\d)\0', p); ver = '.'.join(x.decode() for x in v.groups()) if v else sys.exit('Sin version')
exe = os.path.join(R, 'build', 'herramienta', 'VpkPersonal.exe'); os.makedirs(os.path.dirname(exe), exist_ok=True)
env = dict(os.environ, PATH=r'C:\msys64\ucrt64\bin;' + os.environ['PATH'])
subprocess.run([r'C:\msys64\ucrt64\bin\g++.exe', '-std=c++20', '-O2', '-s', '-static', '-municode', f'-DSHA_JUEGO="{SHA}"', os.path.join(T, 'personal.cpp'), '-o', exe, '-lgdiplus', '-lole32', '-lbcrypt', '-lz', '-ladvapi32'], check=True, env=env)
b = open(exe, 'rb').read(); yo = os.environ.get('USERNAME', '')
if yo and (yo.encode() in b or yo.encode('utf-16-le') in b): sys.exit('El programa lleva el nombre de usuario de este PC')
texto = lambda f: open(os.path.join(T, f), encoding='utf8').read().replace('\n', '\r\n').encode()
sal = os.path.join(R, 'build', 'release', f'TFORIVita-{ver}-herramienta-VPK-personal.zip'); os.makedirs(os.path.dirname(sal), exist_ok=True)
with zipfile.ZipFile(sal, 'w', zipfile.ZIP_DEFLATED) as z:
    z.writestr('VpkPersonal.exe', b); z.write(motor, 'TFORIVita-motor.vpk'); z.writestr('LEEME.txt', texto('LEEME.txt')); z.writestr('imagenes/LEEME.txt', texto('LEEME_imagenes.txt')); z.write(os.path.join(R, 'LICENSE'), 'LICENSE.txt')
print(sal, os.path.getsize(sal), hashlib.sha256(open(sal, 'rb').read()).hexdigest()); print('motor', ver, hashlib.sha256(open(motor, 'rb').read()).hexdigest())
