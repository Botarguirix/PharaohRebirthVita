# Pharaoh Rebirth+ para PS Vita

Port no oficial de *Pharaoh Rebirth+* (versión de Steam) a PS Vita. Es un motor propio en C++ que lee los datos originales de tu copia del juego e interpreta sus eventos (Multimedia Fusion 2).

**Aquí no hay nada del juego.** Para jugarlo necesitas tu propia copia de Steam.

## Estado

> **En desarrollo. Ya arranca y se juega en una PS Vita** (PCH-1010, firmware 3.65), pero nadie ha jugado todavía una partida completa. La versión 0.8 se descarga en [Releases](https://github.com/Botarguirix/PharaohRebirthVita/releases/latest).

| Qué | Cómo está |
|---|---|
| Arranque, menú, dificultad y primeras fases | Vistos en la consola |
| Recorrido automático de 620 salas en la consola | Sin cierres: 576 a 55 fps o más, 1 un poco por debajo y 43 sin medir porque el salto automático no deja al jugador en la sala |
| Botones al azar en las 10 fases, 1 o 2 minutos en cada una | Sin cierres |
| Jefes en la consola (con ayudas: salto a la sala y vida quitada) | Cuatro vistos morir; en otros dos pelean pero no se vio el final; dos sin probar |
| Finales, mapa y puntuación | Probados solo en PC |
| Partida completa jugada de principio a fin | Sin probar |
| Memoria de vídeo | Muy justa: hasta 95 de los 96 MiB reservados |
| Sonido | Falta compararlo de oído con el original |
| Guardar y continuar | Funciona en PC y Vita3K; en la consola, sin comprobar aparte |
| Idiomas | Los del juego: inglés y japonés. No hay español |

El detalle está en [docs/ROADMAP.md](docs/ROADMAP.md) y [docs/SALAS.md](docs/SALAS.md).

## Qué hace falta

- Una PS Vita con HENkaku o Ensō.
- `libshacccg.suprx` en `ur0:data/`.
- *Pharaoh Rebirth+* en Steam (App ID 441280). Probado con la build 1047913.

## Datos del juego

Copia la carpeta `data` del juego, tal cual, a la consola:

```
Steam\steamapps\common\Pharaoh Rebirth\data\   →   ux0:data/pharaorebirth/data/
```

Dentro deben quedar `usagi.exe`, `config`, `font` y `sound`. No hay que convertir nada en el PC: la propia consola prepara las imágenes la primera vez y las guarda en `ux0:data/pharaorebirth/cache/`.

`PharaohRebirth.exe` (el lanzador) no se usa.

## Compilar

Estas órdenes son las del equipo de desarrollo; no se han probado desde una descarga limpia.

**PS Vita** (con [VitaSDK](https://vitasdk.org), Ninja y vitaGL instalados):

```bash
cmake -S . -B build/vita -G Ninja -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake" -DFINAL=1
ninja -C build/vita
```

Sale `build/vita/pharaorebirth.vpk` (Title ID `PHRB00001`), que se instala con VitaShell.

**PC, para pruebas** (MSYS2 UCRT64 con SDL2, zlib y libvorbis):

```bash
cmake -S . -B build/pc -G Ninja
ninja -C build/pc
```

El ejecutable busca el juego en la carpeta habitual de Steam; con la variable `PR_DATOS` se le indica otra.

## Uso

- **SELECT** abre el menú MODS: letra, tamaño de pantalla, suavizado, contador de fps, L2 y R2, logros e ir a una fase.
- La mitad de arriba del panel trasero hace de L2/R2; por ahora no se puede desactivar.

## Organización

| Carpeta | Contenido |
|---|---|
| `src/` | El motor |
| `tools/` | Herramientas de prueba ([docs/TESTING.md](docs/TESTING.md)) |
| `docs/` | Estado, salas, pruebas y viabilidad |
| `vita/` | Iconos, pantalla de inicio y fuentes (ver [licencias](vita/fuentes/LICENCIAS.md)) |

## Créditos

*Pharaoh Rebirth+* es obra de KROBON (programación y gráficos) y PEPO / PEPOSOFT (música). Este port no tiene relación con sus autores.
