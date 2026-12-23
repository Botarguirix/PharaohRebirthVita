# Pharaoh Rebirth+ para PS Vita

Port no oficial de *Pharaoh Rebirth+* (versión de Steam) a PS Vita. Es un motor propio en C++ que lee los datos originales de tu copia del juego e interpreta sus eventos (Multimedia Fusion 2).

**Aquí no hay nada del juego.** Para jugarlo necesitas tu propia copia de Steam.

## Estado

> **En desarrollo. Todavía no se ha probado en una PS Vita**, solo en PC y en el emulador Vita3K. No hay VPK para descargar.

| Qué | Cómo está |
|---|---|
| Fases, jefes, finales, mapa y puntuación | Probados en PC con ayudas (saltos a la sala y vida quitada a los jefes). Quedan partes sin confirmar |
| Partida completa jugada de principio a fin | Sin probar |
| Recorrido de 620 salas | 571 bien en PC; 49 no se alcanzan con el salto automático |
| Velocidad | 60 fps en una muestra de salas en Vita3K. En consola, sin medir |
| Memoria | Sin medir en consola. La de vídeo puede ir muy justa |
| Guardar y continuar | Funciona en PC y Vita3K |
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

- **SELECT** abre el menú MODS: letra, tamaño de pantalla, suavizado, contador de fps e ir a una fase.

## Organización

| Carpeta | Contenido |
|---|---|
| `src/` | El motor |
| `tools/` | Herramientas de prueba ([docs/TESTING.md](docs/TESTING.md)) |
| `docs/` | Estado, salas, pruebas y viabilidad |
| `vita/` | Iconos, pantalla de inicio y fuentes (ver [licencias](vita/fuentes/LICENCIAS.md)) |

## Créditos

*Pharaoh Rebirth+* es obra de KROBON (programación y gráficos) y PEPO / PEPOSOFT (música). Este port no tiene relación con sus autores.
