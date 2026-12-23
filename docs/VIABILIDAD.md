# Viabilidad: The friends of Ringo Ishikawa en PS Vita

| Dato | Valor |
|---|---|
| Tienda, App ID, build | Steam · 846110 · 24302590 |
| Archivo principal, tamaño, SHA-256 | `data.win` · 119.870.436 bytes · `a5161bd81114b505e86df2cfd417fdc67ef95212a95a16bf38547782a90189e1` |
| Motor y versión | GameMaker 2.3+ (bytecode 17, no YYC) |
| Tamaño del código / funciones usadas | 4,8 MiB, 1357 códigos, 575 scripts · 592 funciones enlazadas, 0 sin enlazar (algunas de Steam/Xbox son neutras) |
| Texturas (sin comprimir / comprimidas) frente a 112 MiB | 200 MiB / 63 MiB |
| Audio y vídeo | 155 sonidos dentro de `data.win` (102 MiB, se leen del archivo) |
| Resolución original → 960×544 | 240×135 ×4 = 960×540 |
| Shaders, DLL, extensiones | 1 shader (letras SDF) · extensiones Steamworks y Superedit |

## Caminos posibles
| Camino | Trabajo | Riesgo | fps esperados |
|---|---|---|---|
| **Motor propio que ejecuta el `data.win` del usuario** (elegido) | Motor heredado de RustedMossVita más lo que pide este juego | Diferencias de comportamiento con GameMaker | 60 medidos en la pelea del tren y el andén |
| Traducir el código a C++ | Mucho más | El VPK llevaría código derivado del juego | — |

## Recomendación
Motor propio. El VPK no lleva nada del juego. Si la consola no llega a 50-60 fps, se optimizan las rutinas que señale la medida.

## Otros ports del juego (buscado el 23-12-2026)
- **PS Vita, 2023, autor desconocido**: solo se encontraron fichas (GameBrew, versión 2023 del 15-04-2023). Sin código ni repositorio localizado. Hay una copia en archive.org de ~1,1 GB que por su tamaño parece llevar los datos del juego: no se ha bajado.
- **PSP**: https://github.com/safinartur/ringo-psp, sobre Butterscotch, licencia AGPL-3.0. Sirve para comparar ideas; no copiar código sin aceptar esa licencia.
- Repositorio del usuario para este port: https://github.com/Botarguirix/TFORIVita (público; el 23-12-2026 solo tiene el README).
