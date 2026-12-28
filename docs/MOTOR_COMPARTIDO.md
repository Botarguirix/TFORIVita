# Un motor para los tres juegos de yeo

Estudio del 27-12-2026, para decidir si se separa el motor de este port y se usa en **Fading Afternoon** y **Arrest of a Stone Buddha**.
Leyenda: ✅ visto en la Vita · 🖥️ visto solo en PC · ⚠️ estimación o sin probar.

## Conclusión
- **Sí conviene separarlo.** Fading Afternoon ya arranca y enseña su primera escena jugable con el motor de Ringo **sin cambiarle nada** 🖥️.
- **Fading**: el código casi está; el trabajo es la **memoria de imágenes** (10 veces más que Ringo).
- **Arrest**: el juego es mucho más pequeño, pero usa un formato anterior de GameMaker que el motor **aún no lee**.
- Orden propuesto: separar el motor → Fading → Arrest.

## Los tres juegos
Datos leídos de las copias de Steam del usuario.

| | Ringo Ishikawa | Fading Afternoon | Arrest of a Stone Buddha |
|---|---|---|---|
| App ID / build | 846110 / 24302590 | 1687000 / 21324752 | 1151120 / 5830773 |
| Archivo principal | `data.win`, 120 MB | `data.win`, 706 MB | un solo `.exe` de 110 MB con un CAB dentro |
| SHA-256 | `a5161bd8…0189e1` | `5efe323afef920131dd2c48b152d72c5f63fd0f5d504994d840241c76e14ccc4` | `.exe`: `92a1e73a8d82657a0a5c09c5ba99e430cfae67054f9a773fad91941436bd781f` |
| Formato | GameMaker 2.3+, bytecode 17 | GameMaker 2.3+, bytecode 17 | GameMaker Studio 1.4, **bytecode 16** |
| Código | 5,1 MB, 1357 códigos | 8,4 MB, 1941 códigos | 0,3 MB, 475 códigos |
| Objetos / salas | 174 / 22 | 254 / 25 | 91 / 16 |
| Imágenes sin comprimir | 200 MiB, 6 páginas | **2060 MiB, 41 páginas** | 193 MiB, 4 páginas (PNG) |
| Zona usada, a 8 bits | 38 MiB | **466 MiB** | 48 MiB |
| Sonido | dentro, 102 MiB | dentro, 441 MiB | 33 dentro (6 MB) y 21 `.ogg` sueltos |
| Shaders | 1 (letras) | el mismo | ninguno |
| Ritmo | 60 pasos/s | ⚠️ 60, sin confirmar | 30 pasos/s en todas las salas |
| Tamaño de la imagen | 240×135 | 240×135 | salas de 1024×768; ⚠️ falta ver cómo lo encaja en la Vita |

## Qué se ha probado en PC
**Fading Afternoon** 🖥️, con el motor actual:
- 667 funciones enlazadas y 4 sin hacer: `texture_is_ready`, `texture_flush`, `texturegroup_get_status` (las tres de gestión de imágenes) y `get_string`.
- 342 scripts globales sin errores. Opciones → logos → título → dificultad → celda del principio, con el personaje moviéndose. 0 errores en 7.000 pasos.
- No se ha salido de la celda: falta saber qué pide la escena. **Nada probado en la Vita.**
- Solo esa escena usa 4 a 6 páginas de 4096×4096.
- De los 1941 códigos, 1147 se llaman igual que en Ringo, y unos 526 parecen idénticos (mismo tamaño y mismas operaciones; no se han comparado los datos).

**Arrest of a Stone Buddha**: el motor lo rechaza con «solo se admite bytecode 17». Su CAB se extrajo bien en PC y el `data.win` de dentro se lee.

## Qué se reutiliza
| Pieza | Archivos | Fading | Arrest |
|---|---|---|---|
| Vita y PC: pantalla, botones, táctil, sonido, registro, hilos | `comun/` | Tal cual | Tal cual |
| Máquina que ejecuta el código, preparación al arrancar, bucles de búsqueda | `vm.cpp`, `vm.h` | Tal cual 🖥️ | Ampliar: otras instrucciones y tablas de 2 dimensiones |
| Lectura del `data.win` | `datos.cpp` | Tal cual 🖥️ | Nueva parte: formato 16, páginas PNG, fondos y tiles de GM 1.4 |
| Salas, objetos y eventos | `juego.cpp` | Tal cual 🖥️ | Ampliar: salas sin capas, vistas y profundidad de GM 1.4 |
| Funciones de GameMaker | `fn*.cpp/.inc`, `dib.cpp` | Faltan 4 | Faltan unas 10 con trabajo real: `font_add` (letras desde `.ttf`), `audio_create_stream` (música suelta), `room_set_view`, `joystick_*`… |
| Imágenes a 8 bits con paleta por celda | `gfx.cpp`, `dxt.h`, `paleta.h` | Vale, **más carga por trozos** | Vale; ~49 MiB ⚠️ |
| Partidas en memoria, escritas aparte y sin pisar la anterior | `fn.cpp` | Tal cual ⚠️ | Tal cual ⚠️ |
| Ritmo de 60 y saltos de dibujo | `main.cpp` | Tal cual ⚠️ | Cambiar a 30 pasos/s |
| Menú del port, dos VPK, pruebas automáticas | `extra.cpp`, `main.cpp`, `CMakeLists.txt` | Tal cual, con otros nombres de objetos | Ídem |

**Atajos nativos de Ringo en Fading:** leer y cambiar un dato de `sv_st.db` se activan solos (2 de 3). El de las zonas inclinadas no, porque allí se llama `gml_Object_object95_Draw_0` en vez de `Draw_76`. Tiene el mismo tamaño: comprobar que hace lo mismo y añadir el nombre. En Ringo fue uno de los que más tirones quitó.

## Qué hay de Ringo metido en el motor
Es poco, y es lo que hay que sacar a un archivo por juego:
- `atajos.cpp` y parte de `dib.cpp` y `fn.cpp`: nombres de scripts y de `sv_st.db`.
- `main.cpp`: `obj_stats_10`, `obj_DB_39`, `obj_triangle_19` y `obj_world_player_14` en las órdenes de prueba. También restos de Rusted Moss (`map_data_`, `player_map_x_`), que se pueden quitar.
- `gfx.cpp`, `fn.cpp` y `main.cpp`: el tamaño 240×135.
- `CMakeLists.txt` y `plat_vita.cpp`: Title ID, nombre y carpeta `ux0:data/tfori`.

## Cómo separarlo (propuesta)
```
MotorYeoVita/            un repositorio con el motor, sin nada de ningún juego
  comun/  runner/  tools/
TFORIVita/               cada port: su configuración, su arte y sus documentos
FadingAfternoonVita/
ArrestStoneBuddhaVita/
  motor/                 el motor, fijado a una versión concreta (submódulo de git)
  juego.h  atajos.cpp    tamaño, ritmo, carpeta, Title ID, atajos y objetos de las pruebas
```
- **Fijar la versión del motor en cada port**: una mejora para Fading no puede estropear Ringo sin que alguien lo decida.
- **Regla al cambiar el motor:** pasar las 5 rutas de PC de Ringo y comparar huellas y partidas. Tienen que salir idénticas.
- **Primer paso sin riesgo:** separar dentro de este mismo repositorio y comprobar que Ringo da las mismas huellas. Solo después, sacarlo a otro.
- RustedMossVita es el abuelo de este motor. No entra en este plan: es otra sesión y tiene cambios propios.

## Riesgos, de mayor a menor
1. **Memoria de Fading** `[VMEM-bound]`. A 8 bits son unos 466 MiB y en la VRAM caben 112. Una página de 4096×4096 ocupa 16 MiB: entran unas 5, y la primera escena ya usa de 4 a 6. Hay que partir las páginas en trozos y cargar solo los que se dibujan, adelantándolos en otro hilo para que no haya tirones. Es el trabajo grande del port.
2. **Primer arranque de Fading.** Ringo tarda ~55 s en preparar 6 páginas. Con 41, ⚠️ entre 6 y 10 minutos la primera vez y unos 500 MB más en la tarjeta (además de los 706 MB del juego). Conviene prepararlas poco a poco o poder seguir si se corta.
3. **Formato de Arrest.** Hay que escribir la lectura de GameMaker 1.4. 12B6Vita (también bytecode 16) y Valdis (GameMaker 1.x) ya pasaron por ahí: leer sus documentos antes.
4. **Letras de Arrest.** Carga fuentes `.ttf`, una de 10 MB para chino. Hay solución conocida (`stb_truetype`) en la guía 17 de VitaComun.
5. **CPU de Fading.** El código es un 65 % mayor que el de Ringo. ⚠️ No se sabe si llega a 60 hasta medirlo en la consola.

## Archivos originales, sin convertir en PC
- **Fading:** copiar `data.win`, `options.ini` y ⚠️ `texgroup_spring_0.yytex` (falta confirmar para qué lo usa).
- **Arrest:** copiar el `.exe` de Steam tal cual y que la Vita saque lo de dentro. VitaComun ya tiene un extractor de CAB con LZX (`herramientas/convertidor/cab_lzx`), que es la compresión de este `.exe`. Falta probarlo con él.

## Lo aprendido en Ringo que vale para los dos
El detalle está en la [guía 31 de VitaComun](https://github.com/Botarguirix/VitaComun4Claude/blob/main/conocimiento/31_LECCIONES_RINGO_ISHIKAWA.md) y en [TESTING.md](TESTING.md). Lo que hay que tener desde el primer día:
- Preparar todo el código al arrancar, no la primera vez que se usa.
- No crear superficies al entrar en una sala; reutilizar un grupo fijo de framebuffers.
- Dejar que frene la pantalla: nada de esperas propias.
- Guardar en otro hilo, en un archivo nuevo que sustituye al anterior.
- Zona muerta del stick, alturas impares y valores a cero: fallos que solo salen en la Vita.
- Buscar tablas enteras leídas para un solo dato: los tres juegos son del mismo autor y Fading repite esos scripts.
- Dos VPK, uno de jugar y otro de pruebas, y la partida del usuario siempre apartada.

## Pasos
1. Separar dentro de este repositorio lo que es de Ringo (`juego.h`) y comprobar huellas idénticas en PC y una pasada en la Vita.
2. Sacar el motor a su repositorio. **Decide el usuario**: nombre y si es público.
3. Fading en PC: salir de la celda, hacer las 4 funciones y activar el tercer atajo.
4. Fading: imágenes por trozos. Medir en la Vita la primera escena antes de seguir.
5. Arrest: extraer el CAB, leer el formato 16 y llegar al título en PC.
