# TFORIVita 0.1.1

Motor propio para jugar en PS Vita a **tu copia de Steam** de *The friends of Ringo Ishikawa*. Lee el `data.win` original tal cual.

**Todavía hay partes sin probar** (ver Problemas conocidos). Guarda copias de tu partida (`ux0:data/tfori/partidas/`).

## Aviso
- No es oficial ni está afiliado con los autores del juego. **No incluye nada del juego**: ni datos, ni código, ni arte, ni música. Hace falta tu copia legal.
- Versión probada: Steam, App 846110, build 24302590. Otras versiones o tiendas: sin probar.
- Hecho con ayuda de IA (Claude).

## Instalar
1. Vita con HENkaku/Ensō y `ur0:data/libshacccg.suprx`.
2. Instala `TFORIVita-0.1.1.vpk` con VitaShell.
3. Copia `data.win` y `options.ini` de `Steam/steamapps/common/The friends of Ringo Ishikawa/` a `ux0:data/tfori/`.
4. El primer arranque tarda cerca de un minuto: prepara las imágenes una sola vez.

**SELECT + START** abre las opciones del port: ver FPS, gatillos táctiles y dibujo a la mitad.

## Medido en una Vita real (PCH-1001, 3.65)
- 60 fps en las 16 escenas de la historia (de la 3 a la 18) hasta los créditos, las peleas y los 33 lugares de la ciudad (medido con compilaciones anteriores del mismo día).
- Con este mismo VPK: los 33 lugares de la ciudad a 59,9-60 fps sin errores, y guardar y continuar.
- Con compilaciones anteriores: clases y actividades (póquer, billar, música, leer, estudiar, dormir, café, parque, báscula, expendedora, taquilla) a 60 fps.
- Nuevo: menos espera al guardar y al sentarse al póquer (271 → 91 ms).
- Memoria: unos 76 MiB de RAM y 77 de VRAM. Relojes 444/222 MHz.

## Problemas conocidos
- Las actividades se han probado con mandos automáticos y objetos, día y hora puestos a mano, no jugando de forma normal.
- **Nadie lo ha jugado entero de seguido.** Las pruebas usan mandos automáticos y saltan de escena en escena, con ayudas en las peleas.
- Tirón corto al entrar en algunos lugares y de unos 50 ms al guardar.
- El sonido y el tacto de los controles están sin valorar por una persona.
- Los logros de Steam no se guardan.
- Probado solo en una PCH-1001. En PS TV y otros modelos, sin probar.

Si falla, abre una *issue* con el registro `ux0:data/tfori/registro.txt` y di qué estabas haciendo.

---
**English:** engine-only PS Vita runner that loads your own original Steam `data.win` (App 846110). No game content included; unofficial. Copy `data.win` and `options.ini` to `ux0:data/tfori/`. Every story scene has been run on real hardware with automated input, but nobody has played it start to finish yet. Back up your saves.

SHA-256 del VPK: `cf67e97b1fb9e58778120ea36a8d40c1464f33664e3cc0ea447731974f260cc0`
