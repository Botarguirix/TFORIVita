# The friends of Ringo Ishikawa PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🟦 visto en Vita3K · 🖥️ solo en PC · ⬜ sin probar · ⚠️ estimación.
**Objetivo del usuario (23-12-2026): apuntar siempre a 50-60 fps en la consola.** Cada escena se mide ahí; PC y Vita3K no valen como medida.

## Qué falta
| Lo puede hacer la IA | Solo el usuario | Abierto |
|---|---|---|
| Jugar capítulos avanzados (solo se ha jugado el prólogo y el día 2) | Jugar un rato en la consola y decir si se ve y se maneja bien | Rendimiento en peleas de ciudad con más de 2 rivales |
| Bajar los tirones: 50-60 ms al guardar, ~80 ms al entrar en un lugar de la ciudad (antes 100-196) y uno de ~35 ms poco después | Escuchar el sonido | |
| Quitar los restos de Rusted Moss (logros y menú MODS en `extra.cpp`, `atajos.cpp`); fuente propia del menú | Subir relojes, si hiciera falta | |

## Hitos
| # | Hito | Estado |
|---|---|---|
| H0 | Viabilidad y camino elegido | 🖥️ |
| H1 | Arnés de PC: menú, partida nueva, pelea del tren, diálogo, andén, tutorial de golpes | 🖥️ |
| H2a | El VPK arranca en Vita3K y llega al andén | 🟦 |
| H2b | El VPK arranca en la Vita, pelea del tren, diálogo y andén (mandos automáticos) | ✅ |
| H2c | Guardar (automático y a mano), cerrar el juego y continuar, todo en la Vita; también cerrándolo a mitad de una escritura | ✅ |
| H2d | Prólogo entero hasta el día 2 y guardado automático, a 60 fps (mandos automáticos) | ✅ |
| H2e | Pelea en la ciudad contra 2 rivales: atacan, reciben y caen; 60 fps sin fotogramas de más de 25 ms (mandos automáticos) | ✅ |
| H3 | Partida completa jugable | ⬜ |
| H4 | 50-60 fps medidos: tren, andén, 22 salas forzadas y los 33 lugares de la ciudad con la partida del día 2, a 58,6-60, y una pelea de ciudad contra 2 a 60; faltan peleas con más rivales | en parte ✅ |
| H5 | Publicación (VPK público solo con el motor) | ⬜ |

## Última build
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | fps | Relojes | Estado |
|---|---|---|---|---|---|---|
| 23-12-2026 | `063b1910522343da189437e75ddb0cfd39495a652100add04252fdd2ac071a84` | 39 MiB de montón, con todo el código ya preparado (reserva 128) + 36 MiB de vitaGL (reserva 104) | 75 de 96 MiB | 60 (pelea: 5-7 ms de trabajo por fotograma) | 444/222 (los pide el programa) | ✅ |

Medidas en una PCH-1001 con firmware 3.65, DMR y CapUnlocker. Sonido: 0,1-0,9 ms por cada 21 ms de audio. Primer arranque: unos 55 s (prepara las imágenes una vez); los siguientes, unos 15 s.

## Recortes hechos (desactivables)
| Recorte | Por qué | Cómo se desactiva |
|---|---|---|
| Páginas grandes en 8 bits con paleta por celda de 64×64. Aproximadas: 24 de 4096 celdas en la página 1 y 35 de 4096 en la 2; el resto, exactas | En RGBA son 200 MiB y el límite es 112 | En PC es opcional (`RM_DXT=1` lo activa); en la Vita no cabe de otra forma |
