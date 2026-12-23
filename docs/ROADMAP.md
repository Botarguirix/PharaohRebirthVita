# Pharaoh Rebirth+ PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🖥️ solo en PC o Vita3K · ⬜ sin probar · ⚠️ estimación.

## Qué falta
| Lo puede hacer la IA | Solo el usuario | Abierto |
|---|---|---|
| Instalar en una consola y medir fps, RAM y VRAM | Elegir la consola y dar permiso | Aviso «sin hacer: condición -6:-9» (cualquier tecla): sin efecto visto |
| Recorrido de las 620 salas en la consola (`tour.txt`) | Jugar de principio a fin | Cruces blancas en las esquinas de la pantalla de idioma: ¿salen en el original? |
| Llegar jugando a las 17 salas que el salto no alcanza ([SALAS](SALAS.md)) | Comparar el sonido con el original de oído | Altura del salto frente al original |
| Logros locales, táctil | Subir relojes a 500/222 si hiciera falta (más calor y desgaste) | «Arial» y «Tahoma» no se reparten: se usa otra letra del juego |

## Probado
| Qué | Estado |
|---|---|
| Guardar en el tótem y «Continue» | 🖥️ PC · 🖥️ Vita3K |
| Jefe helicóptero → «To be continued» → escena → mapa → fase 0 | 🖥️ PC (con teletransporte) |
| «Game over» y volver a la fase | 🖥️ PC |
| Botones al azar en 13 escenas, unos 2 min de juego en cada una: sin caídas | 🖥️ PC |
| Recorrido automático de 620 salas: 571 bien, 32 fuera de la cámara (techos), 17 a las que el salto no llega; sin cierres | 🖥️ PC ([SALAS](SALAS.md)) |
| Jefes de las fases 0 a 8: pelean, mueren y sale su escena (excepción: muerte de la segunda forma del rey del fuego, fase 6, sin ver) | 🖥️ PC (con teletransporte y vida quitada) |
| Fase 9, todos los jefes seguidos: helicóptero, escorpión, Hapi, Medjed, excavadora, y las dos formas de Sehur, vistos y vencidos; gigante de arena, tren y André sin confirmar aquí; salida de la fase ⬜ | 🖥️ PC |
| Finales 1, 2 y 3: diálogo, créditos, «Thank you» y vuelta al mapa | 🖥️ PC |
| Puntuación y mapa (elegir fase, guardar) | 🖥️ PC |
| Tienda | no existe: ningún evento del juego gasta el dinero |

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
- Salir del lienzo principal y volver a él a mitad de cuadro borra lo dibujado en Vita3K (escenario en blanco con capas en modo «sumar»): las capas con efecto se dibujan antes, cada una en su lienzo, y luego solo se pegan.

- Un objeto que choca con otros no se duerme nunca al salir de la pantalla (salvo que tenga puesto el sueño manual). Sin esa regla, «Thank you for playing» se quedaba parado.
- Texto: `3:80` da el número de párrafo y `3:81` el texto; al revés, los créditos ponían «#38» en vez de las fotos.
- Un salto que no comprueba que el jugador ha llegado da «bien» falsos: la escena 9 dio 115 enseñando la misma moto. Comprobar jugador y cámara, y mirar siempre las fotos.
- Un jefe que se queda vivo tras un salto sigue actuando desde lejos: recargar la fase en cada sala.

## Última build
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | fps | Relojes | Estado |
|---|---|---|---|---|---|---|
| 23-12-2026 | `2231b17c6a5bb0745d39b4fca0931a1a38826effe62422b3601aeb693955fdc1` | montón 18 de 96 MiB 🖥️; total ⬜ | texturas 72 MiB 🖥️; total ⬜ (Vita3K da lecturas de 111,6 de 112 y también negativas: medir en consola) | 60 en Vita3K 🖥️ | ⬜ | Recorrido de 620 salas en PC; muestra de 13 salas en Vita3K (12 a 60 fps; la 14-3.1 queda fuera de la cámara) |

## Recortes hechos (desactivables)
| Recorte | Por qué | Cómo se desactiva |
|---|---|---|
