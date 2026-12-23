# Pruebas de Pharaoh Rebirth+

Herramientas de prueba (no se tiran: acaban en el menú de trucos). Ver `../_VitaComun/conocimiento/06_PRUEBAS_Y_VERIFICACION.md`.

| Herramienta | Cómo se activa | Para qué |
|---|---|---|
| Prueba en PC | `tools/pc.sh <nombre> --escena n --pasos n --guion "tic:boton:dur,…" --fotos a,b` | Hoja de fotos y registro en `work/fotos/` |
| Repetir botones | `--guion "tic:boton:dur:cada:veces"` | Pulsaciones repetidas |
| Teletransporte | `--tele "tic:x:y,…"` | Llevar al jugador a un punto |
| Botones al azar | `--azar <semilla>` (empieza al acabar el guion) | Buscar caídas |
| Lista de objetos | `--lista <tic>` | Capas y objetos en ese momento, también en Vita |
| Igualdad | `tools/iguales.sh ref` antes del cambio y `tools/iguales.sh` después | Que una mejora de velocidad no cambie el juego (10 escenas) |
| Perfil | `tools/perfil.sh <escena>` | En qué se va el tiempo de la lógica |
| Vita3K | `V3K_VENTANA=10,20 tools/v3k_resumen.sh <segundos> "<args>"` | Emulador propio en `work/vita3k` |
| Pruebas en la consola | `ux0:data/pharaorebirth/prueba.txt` con los mismos argumentos | Guion sin tocar los botones; borrar al acabar |
| MODS | SELECT | Letra, pantalla, suavizado, fps e ir a una escena |

## Ciclo en la Vita
1. `tools/va.sh system snapshot` → IP y `foreground`.
2. `tools/deploy.sh` → sube con nombre único, instala, lanza.
3. `bash ../_VitaComun/herramientas/vita/vita_pasos.sh . w20 cap:inicio CROSS w5 cap:menu`.
4. Cerrar la app y bajar el log (nunca leerlo con el juego abierto).
