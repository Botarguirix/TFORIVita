# Pruebas de The friends of Ringo Ishikawa

| Herramienta | Cómo se activa | Para qué |
|---|---|---|
| `tools/prueba.sh NOMBRE PASOS CADA [opciones]` | PC | Prueba con capturas; `--mando` es el guion de botones |
| `--mira obj#k.variable` | opción | Anota los cambios de una variable de la instancia k |
| `RM_RAMAS="código paso"` + `tools/ramas.py` | entorno, PC | Cada decisión que toma un código en un paso |
| `--rama "código paso[,código paso]"` | opción, PC y Vita | Lo mismo desde `prueba.txt`, y además qué se compara. Sirve para comparar la Vita con el PC línea a línea |
| `--llama "PASO[+CADA],script,args"` | opción, PC y Vita, se puede repetir | Llama a un script o función del motor como `obj_stats_10`. `nombre=valor` pone antes una variable, `$nombre` la pasa como argumento, `%XX` para letras no ASCII |
| `--mide 1` | opción, PC y Vita | En cada `[lento]` añade `[dibujo]`: qué códigos de dibujo tardan, superficies creadas y envío a la gráfica; y `[logica]`, qué funciones del motor tardan |
| `--actividad PASO,LUGAR,K` | opción, PC y Vita | Lleva a Ringo al triángulo K de ese lugar (juegos, estudiar, dormir…) para pulsar ahí con `--mando`; lista los triángulos y su tipo. `work/act.sh` (PC) y `work/vact.sh` (Vita) |
| `--precarga 0` | opción | No prepara el código al arrancar (para medir la diferencia) |
| `tools/busca.py` | PC | Qué códigos leen o escriben una variable |
| `RM_DXT=1` | entorno, PC | Usa las mismas páginas de 8 bits que la Vita |
| `RM_PCM=archivo` | entorno, PC | Guarda el sonido mezclado |
| `tools/v3k.sh SEGUNDOS` | PC | Vita3K aislado en `work/vita3k`. Mirar `work/vita3k.png`: las capturas internas salen negras en el emulador |

## Avanzar días y provocar batallas
Todo parte de la partida del día 2 (`work/partidas/z6`), con `--mando "280=CUAD:5,500=ABA:4,700=CUAD:5,1000=CRUZ:3*12/25"`.
- **Otro día u hora**: `--llama "900,time_hour_plus,HORAS"` y después `--lugares 1400,240`. `work/dias.sh HORAS...` lanza varios a la vez.
- **Batalla del instituto** (23 rivales, hasta 4 a la vez): `--llama "900,dialog_line_check_b,action_string=xxx%D0%91:4" --lugares 1400,900000,26` (26 = lugar 58).
- **Con un compañero**: además `--llama "885,ds_list_add,$nakama_list,52"`. Usar el 52 (el del juego): con números inventados salen errores que no son del motor.
- En cada sala solo salen hasta 4 rivales; los demás están en otras salas.
- Las capturas cada N pasos pueden salir iguales si N es múltiplo del ritmo del golpe; no es un atasco.

## Fallos resueltos (para no repetirlos)
- `enemy_id > 0` con una instancia daba falso: nadie atacaba. Una instancia se compara por su número.
- **Los rivales de la ciudad no atacaban, solo en la Vita**: una instancia salía distinta de sí misma. `Val` guarda 8 bytes y en la Vita un puntero ocupa 4; al crear la referencia los otros 4 quedaban con basura y `comparar` mira los 8. Ahora los constructores los ponen a cero (`vm.h`). El PC no lo enseña. Afecta a cualquier motor que comparta este `vm.h`.
- **Tirón de 92 ms al empezar una pelea y de 196 ms al entrar en la ciudad** (`[CPU-bound]`): cada código se preparaba la primera vez que se usaba. Ahora se preparan los 1079 al arrancar (2,6 s y 16 MiB); quedan 0 y 78 ms. `[lento]` dice cuánto fue «preparar codigo».
- **Tirón de hasta 161 ms al entrar en un lugar** (`[CPU-bound]` en el dibujo): crear una superficie nueva cuesta unos 6 ms en la Vita y `object95` creaba de 5 a 11. Atajo `atajoForma` (`dib.cpp`). En otros juegos, mirar `[dibujo] N superficies nuevas`.
- Un sprite de un solo cuadro también dispara «fin de animación»: los destellos no se borraban.
- **Palanca real**: nunca marca cero. El juego toma cualquier valor distinto de 0 como dirección y pide `gamepad_set_axis_deadzone(0.2)`, que el motor ignoraba: «abajo» quedaba pulsado y el menú no respondía. Vita3K no lo enseña.
- **Letras y dibujos con columnas comidas en la Vita**: posiciones acabadas en .5 sobre un atlas de 4096. Las piezas sin escalar se ajustan al píxel (`cuadra` en `gfx.cpp`). En PC sale idéntico.
- **Una fila perdida en toda la pantalla**: `glViewport` de vitaGL hace `height >> 1` y con una superficie de 135 filas dibuja 134. Vista par y se compensa en la matriz (`enlazaFbo` y `prepara` en `gfx.cpp`). Vale para cualquier juego con superficies de lado impar.
- **Tirón de 45 ms cada 5 s**: era el propio registro escribiendo en la tarjeta. Ahora escribe otro hilo.
- **Tirón de 190 ms al guardar**: el juego reescribe archivos de 240 KB. Ahora quedan en memoria y los escribe otro hilo; baja a 50-60 ms.
- **Guardar, de ~90 a ~50 ms** (medido en la Vita guardando en la ranura usada): leer líneas con dos `memchr` en vez de mirar letra a letra (36 → 4 ms) y convertir las tablas a hexadecimal de golpe (27 → 17 ms). La partida sale idéntica byte a byte.
- **Guardar, de 46-49 a 36-38 ms**: dos letras hexadecimales de golpe con una tabla, casillas a cero ya escritas de antemano y sin copiar el archivo entero al cerrarlo ni al devolver un texto. En PC, partidas idénticas; en la Vita solo cambia la fecha.
- **Con las dos ranuras usadas** el archivo ronda 960 KB, pasaba del límite en memoria (512 KB) y la primera lectura tardaba 280 ms. Límite subido a 2 MB por archivo.
- **Probar en una consola con la partida de alguien**: copiarla al PC con su SHA-256, mover `partidas/` a `partidas_usuario_FECHA/`, probar con otra carpeta y volver a moverla. El juego no llega a escribir en la buena.
- Para forzar un guardado: `--llama "1201,save_g_auto@obj_DB_39,1"` (el último número es la ranura). **Escribe en la partida**: copiar antes `partidas/` y reponerla después subiendo con un nombre nuevo y moviendo (vita-agent da por hecha una subida ya repetida).
- **Cierre en la Vita al visitar muchos lugares** (`[VMEM-bound]` no: límite de vitaGL). Había un framebuffer real por tamaño de superficie y la ciudad pide 112 tamaños; al usar el n.º 48 caía en `glClear`. Ahora hay un grupo fijo de 8 que se reutilizan (`marco` en `gfx.cpp`). El PC no lo enseña. Los 33 lugares pasan seguidos en la consola del proyecto.
- **Escena parada para siempre tras el parque**: el juego compara `path_position == 1` y el motor se pasaba de 1. Ahora acaba justo en 1.
- **Tirones de ~25 ms de más al entrar y de ~38 ms al cerrar un diálogo** (`[CPU-bound]`): para mirar un número el juego pasaba 240 KB de texto a una tabla de 9999 casillas. Atajo `celdaArchivo` (`fn.cpp`), solo si todas las casillas son números. En otros juegos: buscar `ds_grid_read` en scripts que leen un solo valor.
- `--perfil A,B` (versión `PERFIL`): qué funciones gastan entre dos pasos. Vale para un fotograma concreto.
- **Error de un fotograma en `gml_Script_animation` al cambiar de sala**: tras `room_goto` el motor cortaba el paso a mitad y aun así dibujaba la sala vieja. GameMaker deja acabar la fase en curso, no dibuja la vieja y da el primer paso de la nueva en el mismo fotograma. Ahora se hace igual (`Runner::paso` y el bucle de `main.cpp`).
- **Jugar escenas de la historia**: `grid_settings[8,1]` es la escena que toca y `grid_scenes[5,n]=1` la deja lista; se entra con `--llama "950,room_goto,location=L,hour=H,…,6"`. Muchas piden ir solo: vaciar antes `nakama_list` (si no, no empiezan, como en el original). El texto avanza con □; un □ delante de una puerta la abre y se pierde la escena.
- **Tirones de 40-60 ms cuando varios personajes eligen camino, y al entrar en un lugar** (`[CPU-bound]`): el juego recorre sus tablas fila a fila para encontrar las del lugar. La VM reconoce ese bucle (`O_BUSCA` en `vm.cpp`, 48 en todo el juego) y salta a la fila buena; solo se saltan filas que el original descarta. Comprobado: 5.905 huellas del estado en 59.000 pasos, 296 capturas y las partidas, iguales.
- **Zonas inclinadas (`object95`), de 38 a 9 ms**: se rellenan por filas en vez de punto a punto. Mismos puntos en 59.692 triángulos al azar.
- Con `PERFIL` y `--perfil 1,1`, el registro detalla cada fotograma de más de 25 ms (`[plento]`) y el cambio de sala por partes (`[tramo]`).
- **Entradas de las escenas 3 a 10 en la Vita** (19, mismas pulsaciones): 64 → 46 → 37 ms de media y 93 → 72 → 49 de máximo; fotogramas de más de 40 ms en toda la tanda, 28 → 21 → 4.
- **Rival que no ataca**: era la prueba, que dejaba la guardia puesta. Sin guardia, pega.
- Faltaban `path_positionprevious`, `view_xview`/`view_yview` y la fecha (`current_day`, `current_month`…): sin ella el guardado automático fallaba.
- **La partida se escribía encima de la anterior**: un corte en ese momento la rompía. Ahora se escribe en `.tmp` y se sustituye al final; `recuperaPartidas` arregla el resto al arrancar (`[partida]` en el registro). Probado en la Vita guardando sin parar y cerrando el juego.
- Volcados `psp2core-*.psp2dmp`: `python -I tools/volcado.py VOLCADO build/vita/musgo` dice en qué función cayó.
- Descomprimir una página de 4096×4096 entera agotaba la memoria: ahora se hace por tiras.

- **Tirón de 271 ms al sentarse al póquer**: el juego guarda dos veces seguidas y el motor, al cerrar el archivo, volvía a crear las carpetas; `sceIoMkdir` espera a que la tarjeta termine la escritura anterior. Cada carpeta se crea ahora una vez: 91 ms. Vale para cualquier motor que escriba en otro hilo.
- **Unos 14 ms de más al entrar en un lugar y al guardar**: era el freno del propio motor. Al cambiar de sala medía medio fotograma, se creía adelantado y se dormía justo en el más pesado. Pista: en `[lento]`, lógica + dibujo + espera no sumaban el total. La pantalla ya frena al llenarse su cola (2 fotogramas, 33 ms), así que ahora no se duerme y esa reserva tapa el tirón; el dibujo solo se salta si se debe más de un fotograma (antes 4 ms). En 5 escenas, fotogramas de más de 25 ms: 17 → 2.
- **`N repetidos en pantalla`** (línea `[fps]`): refrescos menos imágenes enviadas. Es lo que ve el jugador; un fotograma de 30 ms con 0 repetidos no se nota. La primera línea cuenta también la carga. Mirar la pantalla desde otro hilo da falsos avisos.
- **Prueba que se corta sin error ni volcado**: los mandos automáticos no cuentan como botones, la consola apaga la pantalla y el juego se congela (sigue abierto y continúa al encenderse). Mandar `tools/va.sh screen on` cada 6 s mientras se mide. Comprobar siempre que el registro acaba en `[resumen]`.
- **Medidas repetidas en la Vita**: si `prueba.txt` es idéntico a uno ya subido, vita-agent lo da por subido y queda el anterior. Añadir `--marca` y la hora.
- **Actividades con condición** (`--actividad 1400,LUGAR,K` más `--llama`): examen, `room_goto` a la sala 18 con `dayofweek=6,hour=9`; clase, lugar 59 con `hour=9`; ping-pong, lugar 53 con el objeto 49 a 2 y un compañero en `$nakama_list`; solitario de la azotea, lugar 53 con `$grid_npc,13,46,0`; gato, lugar 20 con el objeto 21 y `$grid_settings,74,1,1`. El número de sala de `room_goto` es el que sale en `[sala]`, no el del nombre.
- **Las actividades guardan la partida**: reponer una limpia antes de cada medida (`work/repon.sh`), con la del usuario apartada.

## LiveArea personal
`python tools/livearea_personal.py ICONO CARGA BOTON FONDO` la monta en `vita/sce_sys_personal/` (fuera de git). Se compila aparte: `cmake -S . -B build/personal ... -DARTE_PERSONAL=ON`. Con arte del juego, ese VPK no se publica.

## Dos VPK desde la 0.1.4
| VPK | Title ID | Qué hace |
|---|---|---|
| `musgo.vpk` (de jugar) | `TFRI00001` | No lee `prueba.txt`: nada automático. Es el que se publica |
| `musgo_pruebas.vpk` (de pruebas) | `TFRI00002` | Lee `prueba.txt` y mantiene la pantalla encendida |

Llevan el mismo `eboot.bin`; los distingue el archivo `pruebas.txt` de dentro. El registro empieza por `[version] VPK de jugar` o `de pruebas`. Comparten `ux0:data/tfori/`, así que la partida del usuario se aparta igual.

## Herramienta del VPK personal
- `python tools/personal/haz_paquete.py`: compila `VpkPersonal.exe` y deja el zip en `build/release/`. Se niega si el VPK lleva algo que no sea el motor y el arte del repositorio.
- El registro dice `[datos] juego dentro del VPK` cuando usa los archivos de dentro. Para probarlo, `ux0:data/tfori/data.win` no debe existir: apartarlo con otro nombre, no borrarlo.
- Casos que debe rechazar: otra versión del juego, carpeta sin `data.win`, motor anterior a la 0.1.4, VPK de pruebas, imagen dañada y falta del motor.
- `GetConsoleProcessList` devuelve 0 si no hay consola: comparar con `==1` para saber si se abrió con doble clic; con `<2` se queda esperando una tecla.

## Ciclo en la Vita
1. Permiso del usuario y turno: `../_VitaComun/guias/TURNOS_DE_VITAS.md`.
2. `tools/va.sh system snapshot` → IP y `foreground`.
3. `tools/deploy.sh` → sube con nombre único, instala, lanza.
4. Cerrar la app y bajar el log (nunca leerlo con el juego abierto).
5. `ux0:data/tfori/prueba.txt` lleva las opciones, una por línea (`--mando`, `--recorrido 400,90`…). Al acabar, moverlo a `pruebas/` para que el juego arranque normal.
6. En el registro: `[fps]`, `[tiempo]`, `[mem]` y `[lento]` (cada fotograma de más de 25 ms, con lo que gastó en lógica, dibujo y espera).
7. Ciudad: `--lugares PASO,N[,DESDE]` visita los lugares con una partida empezada (`[lugar]`, `[fallo]`). `tools/va.sh fs upload` necesita `--overwrite` si el archivo ya existe.
