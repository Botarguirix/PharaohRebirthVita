# Pruebas de Pharaoh Rebirth+

Herramientas de prueba (no se tiran: acaban en el menú de trucos). Ver `../_VitaComun/conocimiento/06_PRUEBAS_Y_VERIFICACION.md`.

| Herramienta | Cómo se activa | Para qué |
|---|---|---|
| Prueba en PC | `tools/pc.sh <nombre> --escena n --pasos n --guion "tic:boton:dur,…" --fotos a,b` | Hoja de fotos y registro en `work/fotos/` |
| Repetir botones | `--guion "tic:boton:dur:cada:veces"` | Pulsaciones repetidas |
| Teletransporte | `--tele "tic:x:y[:pasos],…"` | Llevar al jugador a un punto |
| **Recorrido de salas** | PC: `tools/recorrido.sh [cuadros] ["7 8 9…"]` → registros y hojas de fotos en `work/recorrido/`. Consola: `tour.txt` en `ux0:data/pharaorebirth/` y entrar en una partida | Las 620 salas, una por una (unos 80 s en PC) |
| `tour.txt` | `FRAMES n`, `DESDE i`, `LIMPIA` (recarga la fase en cada sala), `FOTOS` (solo PC), y `todas`, una escena (`9`) o una sala (`9-4.2`) | Vaciarlo al acabar |
| `warp.txt` | una sala: `9-4.2` | Ir a esa sala al entrar en la partida |
| Rellenar SALAS | consola: `salas_md.py rellenar docs/SALAS.md <registro>`; PC: `py tools/salas_notas.py` (solo Notas) | ✅ solo con registros de la consola |
| Jefe | `tools/jefe.sh <nombre> <escena> <x:y> <oi> <paso>` | Lo coloca, pelea y le quita la vida |
| Cambiar un valor | `--pon "tic:oi:valor:n[:cada:veces]"` (valor -1 = contador) | Vida, estados |
| Saltar diálogos / música sin sonido | `--salta` · `--mudo` | Finales y créditos en modo rápido |
| Mirar un objeto o variable | `PR_MIRA=oi PR_CADA=n` · `PR_GLOB=n` · `PR_INST=texto` · `PR_PLANO=esc:x0:y0:x1:y1` | Posición y valores · cambios de una global · dónde está · paredes |
| Botones al azar | `--azar <semilla>` (empieza al acabar el guion) | Buscar caídas |
| Lista de objetos | `--lista <tic>` | Capas y objetos en ese momento, también en Vita |
| Igualdad | `tools/iguales.sh ref` antes del cambio y `tools/iguales.sh` después | Que una mejora de velocidad no cambie el juego (10 escenas) |
| Perfil | `tools/perfil.sh <escena>` | En qué se va el tiempo de la lógica |
| Vita3K | `V3K_VENTANA=10,20 tools/v3k_resumen.sh <segundos> "<args>"` | Emulador propio en `work/vita3k` |
| Pruebas en la consola | `ux0:data/pharaorebirth/prueba.txt` con los mismos argumentos | Guion sin tocar los botones; borrar al acabar |
| **Una prueba en la consola** | `tools/ciclo.sh <nombre> "<prueba.txt>" "<tour.txt>" w40 cap:x …` | Pone los archivos, lanza, captura, cierra y deja el registro en `work/vita_<nombre>.txt` |
| Perfil en la consola | `--perfil` en `prueba.txt` → líneas `[perfil]` | Qué condición (`cond tipo:-número`) o acción se lleva el tiempo; muestreo cada 0,5 ms desde otro núcleo. «fuera» = espera a la pantalla y cargas |
| Compilar con medidas (PGO) | `tools/vita_pgo.sh gen` → `VPK2=build/pgov/pharaorebirth.vpk tools/deploy.sh --no-launch` → `tools/ciclo.sh` con un `tour.txt` de varias fases → bajar `pgo.bin` → `tools/vita_pgo.sh use work/pgo.bin` | Lógica más rápida. Repetir si cambia el motor; las medidas no van a git |
| MODS | SELECT | Letra, pantalla, suavizado, fps, L2 y R2, logros e ir a una escena |
| Logros | `tools/logros_steam.sh` y copiar `work/logros/` a `ux0:data/pharaorebirth/logros/`; `--logro gun` enseña un aviso sin ganarlo | Aviso arriba 4 s; lista en el menú de empezar, en la pausa (triángulo) y en MODS |

## Ciclo en la Vita
1. `tools/va.sh system snapshot` → IP y `foreground`.
2. `tools/deploy.sh` → sube con nombre único, instala, lanza.
3. `bash ../_VitaComun/herramientas/vita/vita_pasos.sh . w20 cap:inicio CROSS w5 cap:menu`.
4. Cerrar la app y bajar el log (nunca leerlo con el juego abierto).
