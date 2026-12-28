# Checkpoint

Se reescribe entero en cada paso (regla: guía 28 de VitaComun). Lo terminado va al [ROADMAP](ROADMAP.md).

**Fecha:** 28-12-2026. Sesión: «port de Ringo Ishikawa».

## Versión buena
- **0.1.4**, publicada en GitHub el 28-12. VPK: `build/release/TFORIVita-0.1.4.vpk` (SHA-256 `90e087bd…e312`). Probada en la Vita con mandos automáticos.
- Zip personal para otra Vita: `build/zip_vita/ThefriendsofRingoIshikawaVita-0.1.3-otra-vita.zip`. Lleva datos del juego: **no se sube ni se comparte**. No se ha instalado en ninguna otra Vita.

## Hecho y a medias
- **Dos VPK (0.1.4).** El mismo programa: `build/vita/musgo.vpk` (de jugar, `TFRI00001`) y `build/vita/musgo_pruebas.vpk` (de pruebas, `TFRI00002`, con la marca `pruebas.txt`). El de jugar ya no lee `prueba.txt`; el de pruebas mantiene la pantalla encendida. Archivos: `CMakeLists.txt`, `comun/plat*`, `runner/main.cpp`. **Estado: instalados y probados en la Vita el 28-12 ✅ (el de jugar ignora `prueba.txt`; el de pruebas mantiene la pantalla encendida solo). Registros en `work/vita/r14_*`.**
- **Herramienta del VPK personal** (guías 35 y 36): `tools/personal/`; zip en `build/release/TFORIVita-0.1.4-herramienta-VPK-personal.zip` (SHA-256 `36de77ec01a29c91014e0ceb087c426104ecc1ffba7847f83a142e7a7c4ff645`), hecho con el motor `90e087bd…`. Probada en PC; el VPK que sale arranca en la Vita hasta el título ✅. Si cambia el motor, rehacer el zip.
- **Motor compartido** con Fading Afternoon y Arrest of a Stone Buddha: solo estudiado, sin separar nada. El usuario lo empezó y lo **canceló** el 27-12: no seguir sin que lo pida. Todo en [MOTOR_COMPARTIDO.md](MOTOR_COMPARTIDO.md).

## Siguientes pasos
1. `work/segura.sh` ya usa `TFRI00002`; `work/tanda14.sh` es la prueba completa (con el turno ya tomado). Antes, `turnos.sh estado` y permiso del usuario.
2. Los 3 atajos nativos siguen en lo público por decisión del usuario (28-12).
5. (Cancelado hasta que lo pida) Separar en un archivo lo que es de Ringo y comprobar huellas idénticas: `bash work/huellas.sh gua girac giraa girab girap` (compara `build/pc/musgo_ref.exe`, el motor bueno, con `build/pc/musgo.exe`).
6. (Ídem) Preguntar al usuario dónde vive el motor (repositorio nuevo, nombre, público o no).

## En marcha
Nada en marcha y ninguna consola reservada.

## Trampas
- Los identificadores de commit anteriores al 27-12 ya no valen: se reescribió el historial para quitar un correo.
- La partida del usuario está en `ux0:data/tfori/partidas`. Nunca probar encima: `work/segura.sh poner` y `quitar`.
- Los botones simulados no mantienen encendida la pantalla en la 0.1.3: el juego se congela a mitad de la prueba.
- `work/saga/` tiene los datos extraídos de Arrest: son del juego, git los ignora.
- La carpeta `../_VitaComun` de este PC va atrasada y tiene cambios de otras sesiones. Para aportar, usar un clon limpio de GitHub.
