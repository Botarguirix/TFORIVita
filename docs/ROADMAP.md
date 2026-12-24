# The friends of Ringo Ishikawa PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🟦 visto en Vita3K · 🖥️ solo en PC · ⬜ sin probar · ⚠️ estimación.
**Objetivo del usuario (23-12-2026): apuntar siempre a 50-60 fps en la consola.** Cada escena se mide ahí; PC y Vita3K no valen como medida.

## Qué falta
| Lo puede hacer la IA | Solo el usuario | Abierto |
|---|---|---|
| Jugar la historia de los días avanzados (jugados: prólogo y día 2; los demás solo recorridos) | Jugar un rato en la consola y decir si se ve y se maneja bien | Rivales que se quedan en guardia si Ringo golpea al aire (¿igual en el original?) |
| Bajar los tirones: ~50 ms al guardar (antes ~90; lo que más pesa: pasar las tablas a texto, 17 ms), 50-68 ms al entrar en un lugar de la ciudad (antes hasta 161) | Escuchar el sonido | |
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
| H2e | Pelea en la ciudad contra 2 rivales: atacan, reciben y caen; 60 fps sin fotogramas de más de 25 ms. Y contra la banda de 4 (Ringo pierde, despierta en casa y se guarda): 60 fps, uno de 26 ms al empezar; mismos golpes, paso a paso, que en PC (mandos automáticos) | ✅ |
| H2f | Ciudad en el día 102 (33 lugares, 59,7-60 fps, sin fallos) y batalla del instituto con un compañero, hasta 4 rivales a la vez, a 60 fps; entrada forzada con `--llama` | ✅ |
| H3 | Partida completa jugable | ⬜ |
| H4 | 50-60 fps medidos: tren, andén, 22 salas forzadas y los 33 lugares de la ciudad con la partida del día 2, a 58,6-60, y peleas de ciudad contra 2 y contra 4 a 60; la batalla del instituto, también a 60 | en parte ✅ |
| H5 | Publicación (VPK público solo con el motor) | ⬜ |

## Última build
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | fps | Relojes | Estado |
|---|---|---|---|---|---|---|
| 23-12-2026 | `858ba54fc3962ec97dcde25956e7c2cfb190574cb4a543f6c65ed8eefeb9c868` | 39 MiB de montón, con todo el código ya preparado (reserva 128) + 36 MiB de vitaGL (reserva 104) | 75 de 96 MiB | 60 (pelea: 5-7 ms de trabajo por fotograma) | 444/222 (los pide el programa) | ✅ |

Medidas en una PCH-1001 con firmware 3.65, DMR y CapUnlocker. Sonido: 0,1-0,9 ms por cada 21 ms de audio. Primer arranque: unos 55 s (prepara las imágenes una vez); los siguientes, unos 15 s.

## Atajos nativos
| Qué | Ganancia medida en la Vita (23 lugares) | Cómo se desactiva |
|---|---|---|
| Zonas sólidas inclinadas (`object95`) calculadas en el procesador, sin superficies. Formas idénticas a las de la gráfica en PC (155 de 155) | Entrar: media 87 → 55 ms, máximo 161 → 68; fotogramas de más de 25 ms tras entrar: 14 → 0 | `RM_SIN_ATAJOS=1` (PC) |

## Recortes hechos (desactivables)
| Recorte | Por qué | Cómo se desactiva |
|---|---|---|
| Páginas grandes en 8 bits con paleta por celda de 64×64. Aproximadas: 24 de 4096 celdas en la página 1 y 35 de 4096 en la 2; el resto, exactas | En RGBA son 200 MiB y el límite es 112 | En PC es opcional (`RM_DXT=1` lo activa); en la Vita no cabe de otra forma |
