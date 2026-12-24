"""Monta la LiveArea personal (fuera de git) con imagenes del usuario, para -DARTE_PERSONAL=ON.
Uso: python tools/livearea_personal.py ICONO CARGA BOTON FONDO"""
import os, sys
from PIL import Image, ImageOps
BASE = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'vita')
RAIZ = os.path.join(BASE, 'sce_sys_personal')

def guarda(origen, nombre, medida, centro=(.5, .5)):
    im = ImageOps.fit(Image.open(origen).convert('RGB'), medida, Image.LANCZOS, centering=centro)
    p = os.path.join(RAIZ, nombre); os.makedirs(os.path.dirname(p), exist_ok=True)
    # la Vita solo instala PNG de 8 bits con paleta de 256
    q = im.quantize(256, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.FLOYDSTEINBERG)
    pal = q.getpalette()[:768]; q.putpalette(pal + [0] * (768 - len(pal))); q.save(p, optimize=True)

icono, carga, boton, fondo = sys.argv[1:5]
guarda(icono, 'icon0.png', (128, 128))
guarda(carga, 'pic0.png', (960, 544))
guarda(boton, 'livearea/contents/startup.png', (280, 158))
guarda(fondo, 'livearea/contents/bg.png', (840, 500), (1, .5))   # los personajes estan a la derecha
with open(os.path.join(BASE, 'sce_sys/livearea/contents/template.xml'), encoding='utf8') as f: t = f.read().replace('content-rev="1"', 'content-rev="2"')   # para que la Vita refresque la pagina
open(os.path.join(RAIZ, 'livearea/contents/template.xml'), 'w', encoding='utf8', newline='\n').write(t)
