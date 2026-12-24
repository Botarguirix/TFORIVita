# TFORIVita

Port del juego The Friends of Ringo Ishikawa para PS Vita (se hizo antes de saber que hace años había uno ya hecho).

Es un motor propio que ejecuta el `data.win` **original** de la versión de Steam (App 846110). Hace falta tu propia copia legal. No es oficial ni está afiliado con los autores del juego.

El repositorio contiene solo el motor y las herramientas: ni datos, ni código, ni arte, ni música del juego.

## Estado: 0.1.2, sin una partida entera jugada por una persona
Descarga: [Releases](https://github.com/Botarguirix/TFORIVita/releases). El VPK lleva solo el motor.

- En una Vita real (PCH-1001, firmware 3.65) se ha visto: el prólogo entero hasta el día 2, guardar (automático y a mano), cerrar y continuar la partida, y los 33 lugares de la ciudad, a unos 60 fps. Las pruebas se hacen con mandos automáticos.
- También en la Vita, a 60 fps: peleas en la ciudad contra 2 y contra 4 rivales, la ciudad en el día 102 y la batalla del instituto (hasta 4 rivales a la vez, con la entrada forzada).
- La historia principal, escena a escena hasta los créditos, también a 60 fps en la Vita (saltando de una a otra, con ayudas en las peleas).
- También a 60 fps: clases, examen y actividades (póquer, billar, estudiar, dormir, café, parque, pesca, bicicleta, ping-pong, consola, videoclub…).
- Sin probar: una partida entera de seguido, día a día, jugada por una persona.

Detalle en [docs/ROADMAP.md](docs/ROADMAP.md) y [docs/TESTING.md](docs/TESTING.md).

## Copiar los archivos (tal cual, sin convertir)
De `Steam/steamapps/common/The friends of Ringo Ishikawa/` a `ux0:data/tfori/`: `data.win` y `options.ini`.
En la Vita: HENkaku/Ensō y `ur0:data/libshacccg.suprx`. El primer arranque tarda cerca de un minuto porque prepara las imágenes una sola vez.

## Compilar
- PC (MSYS2 UCRT64, SDL2, bzip2): `cmake -S . -B build/pc -G Ninja && ninja -C build/pc`
- Vita (VitaSDK, vitaGL): `cmake -S . -B build/vita -G Ninja -DVITA=ON && ninja -C build/vita` → `musgo.vpk`

## Probar en PC
`build/pc/musgo "<ruta>/data.win" [--sala N] [--pasos N] [--captura f.bmp]`

*English: engine-only PS Vita runner that loads your own original Steam `data.win`. In testing. No game content is included.*
