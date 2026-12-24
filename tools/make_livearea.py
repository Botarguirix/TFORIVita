"""Dibuja el icono y la LiveArea del VPK publico: arte propio, sin nada del juego. Uso: python tools/make_livearea.py"""
import os, random
from PIL import Image, ImageDraw, ImageFont
RAIZ = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'vita', 'sce_sys')

def escena(w, h, suelo=.80, semilla=4):
    """Ciudad al atardecer en pixeles gordos: se dibuja pequena y se amplia."""
    e = 4; W, H = w // e + 1, h // e + 1; im = Image.new('RGB', (W, H)); d = ImageDraw.Draw(im); r = random.Random(semilla)
    c = [(38, 32, 66), (84, 52, 92), (160, 78, 96), (226, 128, 92), (246, 186, 120)]; s = int(H * suelo)
    for y in range(s):
        t = y / max(1, s - 1) * (len(c) - 1); i = min(int(t), len(c) - 2); f = round((t - i) * 4) / 4
        d.line((0, y, W, y), tuple(int(c[i][k] * (1 - f) + c[i + 1][k] * f) for k in range(3)))
    R = max(5, H // 9); d.ellipse((W * .70 - R, s * .62 - R, W * .70 + R, s * .62 + R), (255, 224, 160))
    for col, alto, ven in (((96, 58, 92), .46, None), ((44, 34, 62), .30, (250, 204, 120))):
        x = -3
        while x < W:
            a = r.randint(7, 15); y = s - int(H * alto * r.uniform(.45, 1)); d.rectangle((x, y, x + a, s), col)
            if ven:
                for vy in range(y + 2, s - 2, 3):
                    for vx in range(x + 2, x + a - 1, 3):
                        if r.random() < .3: d.point((vx, vy), ven)
            x += a + r.randint(0, 3)
    d.rectangle((0, s, W, H), (28, 24, 40)); d.line((0, s, W, s), (120, 96, 120)); d.line((0, s + 3, W, s + 3), (70, 58, 82))
    for x in range(2, W, 9): d.line((x, s + 1, x - 1, s + 3), (70, 58, 82))
    for x in range(int(W * .12), W, max(24, W // 4)): d.line((x, int(H * .22), x, s), (20, 16, 30)); d.line((x - 4, int(H * .27), x + 4, int(H * .27)), (20, 16, 30))
    return im.resize((W * e, H * e), Image.NEAREST).crop((0, 0, w, h))

def texto(im, x, y, t, alto, col=(255, 240, 214)):
    f = ImageFont.load_default(16); b = f.getbbox(t); m = Image.new('L', (b[2] - b[0] + 2, b[3] - b[1] + 2)); ImageDraw.Draw(m).text((1 - b[0], 1 - b[1]), t, 255, font=f)
    k = max(1, round(alto / m.height)); m = m.point(lambda v: 255 if v > 110 else 0).resize((m.width * k, m.height * k), Image.NEAREST); x = int(x - m.width / 2)
    o = (20, 16, 30); g = 2 if k < 4 else 3
    for dx, dy, c in [(a * g, b * g, o) for a in (-1, 0, 1) for b in (-1, 0, 1)] + [(0, 0, col)]: im.paste(c, (x + dx, y + dy), m)

def guarda(im, nombre):
    p = os.path.join(RAIZ, nombre); os.makedirs(os.path.dirname(p), exist_ok=True); q = im.convert('RGB').quantize(256, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.FLOYDSTEINBERG)
    pal = q.getpalette()[:768]; q.putpalette(pal + [0] * (768 - len(pal))); q.save(p, optimize=True); z = Image.open(p); assert z.mode == 'P' and len(z.getpalette()) == 768, p

i = escena(128, 128, .84); texto(i, 64, 32, 'TFoRI', 26); texto(i, 64, 64, 'VITA', 26, (250, 204, 120)); guarda(i, 'icon0.png')
i = escena(960, 544); texto(i, 480, 90, 'TFoRI Vita', 90); texto(i, 480, 205, 'unofficial port', 34, (250, 204, 120)); guarda(i, 'pic0.png')
i = escena(840, 500); texto(i, 420, 36, 'TFoRI Vita', 64); texto(i, 420, 116, 'needs your own Steam copy', 24, (250, 204, 120)); guarda(i, 'livearea/contents/bg.png')
i = escena(280, 158, .84, 9); texto(i, 140, 26, 'START', 40); guarda(i, 'livearea/contents/startup.png')
open(os.path.join(RAIZ, 'livearea/contents/template.xml'), 'w', encoding='utf8', newline='\n').write('''<?xml version="1.0" encoding="utf-8"?>
<livearea style="a1" format-ver="01.00" content-rev="2">
  <livearea-background>
    <image>bg.png</image>
  </livearea-background>
  <gate>
    <startup-image>startup.png</startup-image>
  </gate>
</livearea>
''')
