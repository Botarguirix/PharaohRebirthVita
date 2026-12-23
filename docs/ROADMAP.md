# Pharaoh Rebirth+ PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🖥️ solo en PC o Vita3K · ⬜ sin probar · ⚠️ estimación.

## Qué falta
| Lo puede hacer la IA | Solo el usuario | Abierto |
|---|---|---|
| Instalar en una consola y medir fps, RAM y VRAM | Elegir la consola y dar permiso | Aviso «sin hacer: condición -6:-9» (cualquier tecla): sin efecto visto |
| Recorrer todas las fases (jefes, finales, mapa, tienda) | Jugar de principio a fin | Cruces blancas en las esquinas de la pantalla de idioma: ¿salen en el original? |
| Arreglar el escenario en blanco | Comparar el sonido con el original de oído | Altura del salto frente al original |
| Logros locales, táctil | Subir relojes a 500/222 si hiciera falta (más calor y desgaste) | «Arial» y «Tahoma» no se reparten: se usa otra letra del juego |

## Fallo abierto (lo primero)
- **Escenario en blanco en Vita3K** cuando el juego pone la capa 6 en modo «sumar» (fase 0, al cargar partida y tras la introducción). Solo se ven las barras de vida; el juego sigue a 60. En PC se ve bien, también con las mismas hojas DXT5. Descartado: cambiar el borrado del lienzo aparte, cambiar la mezcla y no pegar ese lienzo (sigue blanco). Falta mirar qué pasa al cambiar de lienzo a mitad de cuadro. ⬜ en consola.

## Probado
| Qué | Estado |
|---|---|
| Guardar en el tótem y «Continue» | 🖥️ PC · en Vita3K escribe la partida y la carga (con el fallo de arriba) |
| Jefe helicóptero → «To be continued» → escena → mapa → fase 0 | 🖥️ PC (con teletransporte) |
| «Game over» y volver a la fase | 🖥️ PC |
| Botones al azar en 13 escenas, unos 2 min de juego en cada una: sin caídas | 🖥️ PC |
| Resto de jefes, finales, tienda, puntuación | ⬜ |

## Hitos
| # | Hito | Estado |
|---|---|---|
| H0 | Viabilidad y camino elegido | hecho ([VIABILIDAD](VIABILIDAD.md)) |
| H1 | Motor propio en PC: lee `usagi.exe` original; las 23 escenas cargan | 🖥️ |
| H2 | VPK arranca: menú, dificultad, fase 0 y fase 13 | 🖥️ Vita3K · ⬜ consola |
| H3 | Partida completa jugable | ⬜ |
| H4 | 60 fps medidos en las zonas pesadas | ⬜ |
| H5 | Publicación (VPK público solo con el motor) | ⬜ |

## Cómo funciona
- `src/ccn` lee los datos de Multimedia Fusion 2 · `src/motor` objetos y choques · `src/eventos` eventos · `src/ext` extensiones · `src/dib` dibujo · `src/img` imágenes · `src/son` sonido · `src/mods` menú MODS (SELECT).
- Imágenes: la consola las comprime (DXT5) la primera vez y las guarda en `cache/imagenes.bin`. Van en hojas compartidas de 2048×2048, tope 72 MiB; caben enteras todas las escenas (la mayor, 18 hojas).
- Lógica siempre a 60 pasos; si un cuadro tarda, se salta el dibujo (como mucho 2 seguidos), nunca la lógica.

## Lecciones
- vitaGL redondea cada textura comprimida a potencia de dos: sueltas, 82 MiB se volvían 148.
- En Vita3K, dos hilos leyendo el mismo archivo con `sceIoPread` leen basura: candado.
- En Vita3K las fotos hechas por el propio juego salen negras: usar `V3K_VENTANA` (foto de la ventana).

## Última build
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | fps | Relojes | Estado |
|---|---|---|---|---|---|---|

## Recortes hechos (desactivables)
| Recorte | Por qué | Cómo se desactiva |
|---|---|---|
