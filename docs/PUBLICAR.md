# TFORIVita 0.1.3

Motor propio para jugar en PS Vita a **tu copia de Steam** de *The friends of Ringo Ishikawa*. Lee el `data.win` original tal cual.

**Nadie lo ha jugado aún entero de seguido** (ver Problemas conocidos). Guarda copias de tu partida (`ux0:data/tfori/partidas/`).

## Aviso
- No es oficial ni está afiliado con los autores del juego. **No incluye nada del juego**: ni datos, ni código, ni arte, ni música. Hace falta tu copia legal.
- Versión probada: Steam, App 846110, build 24302590. Otras versiones o tiendas: sin probar.
- Hecho con ayuda de IA (Claude).

## Instalar
1. Vita con HENkaku/Ensō y `ur0:data/libshacccg.suprx`.
2. Instala `TFORIVita-0.1.3.vpk` con VitaShell.
3. Copia `data.win` y `options.ini` de `Steam/steamapps/common/The friends of Ringo Ishikawa/` a `ux0:data/tfori/`.
4. El primer arranque tarda cerca de un minuto: prepara las imágenes una sola vez.

**SELECT + START** abre las opciones del port: ver FPS, gatillos táctiles y dibujo a la mitad.

## Medido en una Vita real (PCH-1001, 3.65)
- 60 fps en las 16 escenas de la historia (de la 3 a la 18) hasta los créditos, las peleas y los 33 lugares de la ciudad (medido con compilaciones anteriores del mismo día).
- Con este mismo motor (el VPK solo cambia el número de versión): los 33 lugares de la ciudad a 59,9 fps sin errores, y guardar y continuar. 5 escenas de la historia, con una compilación casi igual.
- Con compilaciones anteriores: clases, examen y actividades (póquer, billar, música, leer, estudiar, dormir, café, parque, báscula, expendedora, taquilla, pesca, bicicleta, ping-pong, solitario, consola, videoclub, el gato) a 60 fps.
- Nuevo en 0.1.3: ya no se ven tirones al entrar en un lugar ni al guardar. En los recorridos medidos la pantalla no repite ninguna imagen; el peor fotograma al entrar baja de 46 a unos 31 ms y guardar, de 36-38 a 24-27 ms. **Actualizar**: instala el VPK encima; las partidas y los datos se quedan.
- Memoria: unos 76 MiB de RAM y 77 de VRAM. Relojes 444/222 MHz.

## Problemas conocidos
- Las actividades se han probado con mandos automáticos y objetos, día y hora puestos a mano, no jugando de forma normal.
- **Nadie lo ha jugado entero de seguido.** Las pruebas usan mandos automáticos y saltan de escena en escena, con ayudas en las peleas.
- Quedan fotogramas sueltos de 26-31 ms al entrar o guardar; en las medidas no se llegan a ver.
- El sonido y el tacto de los controles están sin valorar por una persona.
- Los logros de Steam no se guardan.
- Probado solo en una PCH-1001. En PS TV y otros modelos, sin probar.

Si falla, abre una *issue* con el registro `ux0:data/tfori/registro.txt` y di qué estabas haciendo.

---
**English:** engine-only PS Vita runner that loads your own original Steam `data.win` (App 846110). No game content included; unofficial. Copy `data.win` and `options.ini` to `ux0:data/tfori/`. Every story scene has been run on real hardware with automated input, but nobody has played it start to finish yet. Back up your saves.

SHA-256 del VPK: `33df4b81f2f5c50f44ed08c183ac7cebeb8831a0c57f087815905a6a456e531d`
