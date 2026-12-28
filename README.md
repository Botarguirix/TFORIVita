# TFORIVita

Port del juego The Friends of Ringo Ishikawa para PS Vita (se hizo antes de saber que hace años había uno ya hecho).

Es un motor propio que ejecuta el `data.win` **original** de la versión de Steam (App 846110). Hace falta tu propia copia legal. No es oficial ni está afiliado con los autores del juego.

El repositorio contiene solo el motor y las herramientas: ni datos, ni código, ni arte, ni música del juego.

## Estado: 0.1.4, sin una partida entera jugada por una persona
Descarga: [Releases](https://github.com/Botarguirix/TFORIVita/releases). El VPK público lleva solo el motor.

- En una Vita real (PCH-1001, firmware 3.65) se ha visto: el prólogo entero hasta el día 2, guardar (automático y a mano), cerrar y continuar la partida, y los 33 lugares de la ciudad, a unos 60 fps. Las pruebas se hacen con mandos automáticos.
- También en la Vita, a 60 fps: peleas en la ciudad contra 2 y contra 4 rivales, la ciudad en el día 102 y la batalla del instituto (hasta 4 rivales a la vez, con la entrada forzada).
- La historia principal, escena a escena hasta los créditos, también a 60 fps en la Vita (saltando de una a otra, con ayudas en las peleas).
- También a 60 fps: clases, examen y actividades (póquer, billar, estudiar, dormir, café, parque, pesca, bicicleta, ping-pong, consola, videoclub…).
- Sin probar: una partida entera de seguido, día a día, jugada por una persona.

Detalle en [docs/ROADMAP.md](docs/ROADMAP.md) y [docs/TESTING.md](docs/TESTING.md).

## Qué hace falta
- El juego en Steam, build 24302590. SHA-256 de su `data.win`: `a5161bd81114b505e86df2cfd417fdc67ef95212a95a16bf38547782a90189e1`. Otras versiones no se han probado.
- En la Vita: HENkaku/Ensō y `ur0:data/libshacccg.suprx`.

## Instalar: dos formas
| | VPK público | VPK personal |
|---|---|---|
| Qué lleva | Solo el motor y el arte del port | Lo mismo, más tu copia del juego y, si quieres, tus imágenes |
| Archivos del juego | Los copias tú a la consola | Van dentro |
| De dónde sale | [Releases](https://github.com/Botarguirix/TFORIVita/releases) | Lo haces en tu PC. **No se comparte** |
| Estado | 0.1.4, vista en la Vita | En la Vita se ha visto arrancar hasta el título; el motor es el mismo |

El motor es el mismo en los dos, con los mismos atajos nativos, así que el rendimiento debería ser igual. El primer arranque tarda cerca de un minuto porque la consola prepara las imágenes una sola vez.

### VPK público
Instálalo y copia, tal cual, `data.win` y `options.ini` de `Steam/steamapps/common/The friends of Ringo Ishikawa/` a `ux0:data/tfori/`.

### VPK personal (Windows, sin instalar nada)
1. Descomprime `TFORIVita-…-herramienta-VPK-personal.zip` (adjunto en el release).
2. Si quieres, pon tus imágenes en `imagenes/`: `icono`, `carga`, `boton` y `fondo` (`.png`, `.jpg` o `.bmp`).
3. Arrastra la carpeta del juego encima de `VpkPersonal.exe`. Comprueba la versión y deja el VPK en `personal/`.

Usa la misma aplicación y conserva las partidas (`ux0:data/tfori/partidas`). Si en `ux0:data/tfori/` hay un `data.win`, se usa ese. El código está en [tools/personal](tools/personal).

## Compilar
- PC (MSYS2 UCRT64, SDL2, bzip2): `cmake -S . -B build/pc -G Ninja && ninja -C build/pc`
- Vita (VitaSDK, vitaGL): `cmake -S . -B build/vita -G Ninja -DVITA=ON && ninja -C build/vita` → `musgo.vpk` (de jugar) y `musgo_pruebas.vpk` (pruebas automáticas, aplicación aparte)
- Herramienta del VPK personal: `python tools/personal/haz_paquete.py` → `build/release/`

## Probar en PC
`build/pc/musgo "<ruta>/data.win" [--sala N] [--pasos N] [--captura f.bmp]`

*English: engine-only PS Vita runner that loads your own original Steam `data.win`. In testing. No game content is included.*
