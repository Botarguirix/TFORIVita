# The friends of Ringo Ishikawa PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🟦 visto en Vita3K · 🖥️ solo en PC · ⬜ sin probar · ⚠️ estimación.
**Objetivo del usuario (23-12-2026): apuntar siempre a 50-60 fps en la consola.** Cada escena se mide ahí; PC y Vita3K no valen como medida.

## Qué falta
| Lo puede hacer la IA | Solo el usuario | Abierto |
|---|---|---|
| Actividades: no queda ninguna conocida sin probar. (No hay comedor, sino dos cafeterías; las citas solo se han visto en diálogos y el único trabajo encontrado en el código es el del videoclub) | Jugar un rato en la consola y decir si se ve y se maneja bien | |
| Tirones al entrar y al guardar: ya no se ven (0 imágenes repetidas en pantalla en los recorridos medidos). Quedan fotogramas sueltos de 26-31 ms, que tapa la cola de la pantalla | Escuchar el sonido | |
| Tirón suelto de 64-76 ms (casi todo dibujo, 3-4 imágenes repetidas), una vez por pasada larga el 27-12; no salía el 24-12 con el mismo motor. Sospecha: la pantalla al atenuarse por falta de botones | Decir si lo nota jugando | |
| Motor compartido con Fading Afternoon (ya enseña su primera escena en PC con este motor) y Arrest of a Stone Buddha: [estudio](MOTOR_COMPARTIDO.md) | Decidir dónde vive el motor | |
| Portada (LiveArea): en la .73 sale la genérica; falta mirarla tras reiniciar la consola (en TransistorVita, al reinstalar, el menú enseñaba la anterior hasta reiniciar). El icono ya se ve bien. | Subir relojes, si hiciera falta | |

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
| H2g | Historia: las 16 escenas principales (de la 3 a la 18), con la pelea del café, la de los 23 rivales del instituto y el final hasta los créditos, a 60 fps y con los mismos pasos que en PC. Mandos automáticos: se salta de una escena a otra, las esperas de días no se juegan, y en las peleas se rellena la vida de Ringo y, en la grande, se baja la de los rivales | ✅ |
| H2h | Actividades: máquina de póquer, billar, máquina de música, leer, estudiar, dormir, café, barras del parque, báscula, máquina expendedora y taquilla, sin errores y sin fotogramas lentos al usarlas salvo al guardar (Ringo colocado con `--actividad`) | ✅ |
| H2i | Clases (sala `rm_school_17`, forzada con `--llama`): 60 fps, un fotograma de 29 ms al entrar | ✅ |
| H2j | Pesca (un lance entero), consola, solitario, bicicleta, ping-pong y trabajo del videoclub: 60 fps, un fotograma de 26-31 ms como mucho. Puestos a la fuerza (el aviso de `npc_id` del ping-pong era de eso: entrando por la mesa no sale) | ✅ |
| H2k | Examen del sábado y notas en el tablón, clase de la mañana con la charla de después, ping-pong con un compañero y solitario de la azotea, dar leche al gato e investigar en casa: 60 fps, 0 errores; solo tirones al cambiar de lugar (26-42 ms). Objetos, día y hora puestos con `--llama` | ✅ |
| H2l | Entrar en los 33 lugares, 5 escenas de la historia seguidas y guardar tres veces sin que la pantalla repita ninguna imagen (mandos automáticos) | ✅ |
| H3 | Partida completa jugable de seguido, por una persona | ⬜ |
| H4 | 50-60 fps medidos: tren, andén, 22 salas forzadas y los 33 lugares de la ciudad con la partida del día 2, a 58,6-60, y peleas de ciudad contra 2 y contra 4 a 60; la batalla del instituto, también a 60 | en parte ✅ |
| H5 | Publicación: 0.1.4 (VPK público solo con el motor y arte propio, más la herramienta del VPK personal) | ✅ |

## Reglas nuevas de publicación (28-12-2026)
Guías 35 y 36 de VitaComun4Claude (en GitHub; la copia local va por detrás).
- ✅ **Herramienta del VPK personal** (`tools/personal/`, `VpkPersonal.exe`): comprueba el SHA-256 del `data.win`, mete los originales sin convertir en el VPK del motor, admite 4 imágenes propias y dice qué lleva. Pide el motor 0.1.4, que busca el juego dentro del VPK si no está en `ux0:data/tfori/`. Probada en PC desde el zip, y su VPK arranca en la Vita con los datos de dentro, hasta el título a 59,9 fps ✅ (28-12). Sin probar en la Vita: jugar una partida con ese VPK, y las imágenes propias en la LiveArea.
- 🖥️ **README** con el SHA-256 admitido, las dos formas de instalar y qué lleva cada VPK.
- ✅ **Release 0.1.4** con el VPK público y el zip de la herramienta (28-12).
- El usuario decidió el 28-12 publicar la 0.1.4 **con** los atajos nativos. La guía 35 dice que los atajos nativos que reescriben código del juego no se suben. `runner/atajos.cpp` y parte de `runner/dib.cpp` lo hacen para 3 scripts, y ya están en el repositorio y en el VPK público. Quitarlos devuelve tirones al entrar en lugares (medidas en «Atajos nativos»).
- El VPK público ya sirve solo: ejecuta el `data.win` original copiado a la consola.

## Última build
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | fps | Relojes | Estado |
|---|---|---|---|---|---|---|
| 23-12-2026 (0.1.0-alpha) | `c141f09547ded9f2fb9170a98e689aacde3cec1f03e993bb9b029982394dc362` | 40 MiB de montón, con todo el código ya preparado (reserva 128) + 36 MiB de vitaGL (reserva 104) | 77 de 96 MiB | 60 (pelea: 5-7 ms de trabajo por fotograma) | 444/222 (los pide el programa) | ✅ |
| 23-12-2026 (tras la alpha, sin publicar) | `c841110148059bdf2612eeef496d38797034bd202c756e8c2c0a21e58f1ee5d6` | 39 MiB de montón + 36 MiB de vitaGL | 77 de 96 MiB | 60 en las actividades; sentarse al póquer, 91 ms (antes 271) | 444/222 | ✅ |
| 24-12-2026 (0.1.1) | `cf67e97b1fb9e58778120ea36a8d40c1464f33664e3cc0ea447731974f260cc0` | 40 MiB de montón + 36 MiB de vitaGL | 77 de 96 MiB | 59,9-60 en los 33 lugares; guardar y continuar bien | 444/222 | ✅ |
| 24-12-2026 (0.1.2) | `d8c60bd3f7ef4199c7798df8ec2066ea077a85fe132c5d4d7d0b5659d5b7bda7` | 40 MiB de montón + 36 MiB de vitaGL | 77 de 96 MiB | 59,9-60 en los 33 lugares; guardar 36-38 ms (antes 46-49); guardar y continuar bien | 444/222 | ✅ |
| 24-12-2026 (0.1.3; medido con `5415…f1c0`, mismo motor y versión 0.1.2) | `33df4b81f2f5c50f44ed08c183ac7cebeb8831a0c57f087815905a6a456e531d` | 39 MiB de montón + 36 MiB de vitaGL | 77 de 96 MiB | 59,9 en los 33 lugares; peor entrada 31 ms (antes 46), guardar 24-27 ms (antes 36-38), 0 imágenes repetidas | 444/222 | ✅ |
| 27-12-2026 (0.1.3, el VPK publicado) | `33df4b81f2f5c50f44ed08c183ac7cebeb8831a0c57f087815905a6a456e531d` | 39 MiB de montón + 36 MiB de vitaGL | 77 de 96 MiB | 59,9 en los 33 lugares, peor entrada 32 ms; historia a 60; guardar 24-27 ms; continuar bien; 0 errores. Un tirón suelto de 64-76 ms en 3 de las pasadas largas, sin causa demostrada | 444/222 | ✅ |
| 28-12-2026 (0.1.4: VPK de jugar y de pruebas, y busca el juego dentro del VPK) | jugar `90e087bde06b16c2bcdf0c701324a264ade61ef3f275f89ec2ec0afa44a6e312`, pruebas `b7110ae75165468194b85aa1deadf3f711fbd02b1f832e93588797066efecd86` | 39 MiB de montón + 36 MiB de vitaGL | 77 de 96 MiB | 59,9 en los 33 lugares; historia a 60; guardar y continuar bien; 0 errores, ningún fotograma de más de 31 ms y 0 imágenes repetidas tras el arranque | 444/222 | ✅ |

Medidas en una PCH-1001 con firmware 3.65, DMR y CapUnlocker. Sonido: 0,1-0,9 ms por cada 21 ms de audio. Primer arranque: unos 55 s (prepara las imágenes una vez); los siguientes, unos 15 s.

## Atajos nativos
| Qué | Ganancia medida en la Vita (23 lugares) | Cómo se desactiva |
|---|---|---|
| Zonas sólidas inclinadas (`object95`) calculadas en el procesador, sin superficies. Formas idénticas a las de la gráfica en PC (155 de 155) | Entrar: media 87 → 55 ms, máximo 161 → 68; fotogramas de más de 25 ms tras entrar: 14 → 0 | `RM_SIN_ATAJOS=1` (PC) |
| Leer y escribir un dato suelto de `sv_st.db` sin convertir el archivo entero (`read_sv_st_value`, `set_sv_st_value`). Archivo idéntico byte a byte al del PC | Entrar en 23 lugares de la historia: media 62 → 46 ms, máximo 93 → 72; lógica 36 → 18 ms. Fotogramas de más de 25 ms en 3 min 40 s: 72 → 49 | `RM_SIN_ATAJOS=1` (PC) |

Todo el código del juego (1079 códigos) no pide ninguna función que falte en el motor (`RM_FALTAS=1` en PC, 24-12-2026). No prueba que las actividades sin probar funcionen.

## Recortes hechos (desactivables)
| Recorte | Por qué | Cómo se desactiva |
|---|---|---|
| Páginas grandes en 8 bits con paleta por celda de 64×64. Aproximadas: 24 de 4096 celdas en la página 1 y 35 de 4096 en la 2; el resto, exactas | En RGBA son 200 MiB y el límite es 112 | En PC es opcional (`RM_DXT=1` lo activa); en la Vita no cabe de otra forma |
