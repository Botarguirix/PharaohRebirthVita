# Pharaoh Rebirth+ PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🖥️ solo en PC o Vita3K · ⬜ sin probar · ⚠️ estimación.

## Qué falta
| Lo puede hacer la IA | Solo el usuario | Abierto |
|---|---|---|
| Jefes que faltan en consola: ver morir las últimas formas (escenas 13 y 15) y preparar las pruebas de la 12 y la 16 | Probar los mandos y el sonido en la mano | Aviso «sin hacer: condición -6:-9» (cualquier tecla): sin efecto visto |
| Ver la LiveArea abierta | Jugar de principio a fin | Cruces blancas en las esquinas de la pantalla de idioma: ¿salen en el original? |
| Llegar jugando a las 17 salas que el salto no alcanza ([SALAS](SALAS.md)) | Comparar el sonido con el original de oído | Altura del salto frente al original |
| Táctil | Subir relojes a 500/222 si hiciera falta (más calor y desgaste) | «Arial» y «Tahoma» no se reparten: se usa otra letra del juego |

## Probado
| Qué | Estado |
|---|---|
| Guardar en el tótem y «Continue» | 🖥️ PC · 🖥️ Vita3K |
| Jefe helicóptero → «To be continued» → escena → mapa → fase 0 | 🖥️ PC (con teletransporte) |
| «Game over» y volver a la fase | 🖥️ PC |
| Botones al azar en 13 escenas, unos 2 min de juego en cada una: sin caídas | 🖥️ PC |
| Recorrido automático de 620 salas: 571 bien, 32 fuera de la cámara (techos), 17 a las que el salto no llega; sin cierres | 🖥️ PC ([SALAS](SALAS.md)) |
| El mismo recorrido en la consola, sin cierres: 576 a 55 fps o más, 1 por debajo (9-12.2, 53,7 la primera vez), 43 sin medir porque el salto no deja al jugador en la sala | ✅ ([SALAS](SALAS.md)) |
| Jefes de las fases 0 a 8: pelean, mueren y sale su escena (excepción: muerte de la segunda forma del rey del fuego, fase 6, sin ver) | 🖥️ PC (con teletransporte y vida quitada) |
| Fase 9, todos los jefes seguidos: helicóptero, escorpión, Hapi, Medjed, excavadora, y las dos formas de Sehur, vistos y vencidos; gigante de arena, tren y André sin confirmar aquí; salida de la fase ⬜ | 🖥️ PC |
| Finales 1, 2 y 3: diálogo, créditos, «Thank you» y vuelta al mapa | 🖥️ PC |
| Puntuación y mapa (elegir fase, guardar) | 🖥️ PC |
| Tienda | no existe: ningún evento del juego gasta el dinero |
| Botones al azar en las 10 fases (escenas 7 a 16), 1-2 min cada una: sin cierres ni errores; VRAM hasta 95,1 de 96 MiB | ✅ |
| Jefes en la consola (teletransporte y vida quitada): 8, 9, 10 y 14 pelean y mueren; 13 y 15 pelean pero la última forma sigue con vida tras los golpes de prueba; 12 y 16 sin probar (no se reprodujeron bien ni en PC; el «game over» de la 16 lo causaba la prueba) | ✅ parcial |

## Hitos
| # | Hito | Estado |
|---|---|---|
| H0 | Viabilidad y camino elegido | hecho ([VIABILIDAD](VIABILIDAD.md)) |
| H1 | Motor propio en PC: lee `usagi.exe` original; las 23 escenas cargan | 🖥️ |
| H2 | VPK arranca: menú, dificultad y fase 0 | ✅ |
| H3 | Partida completa jugable | ⬜ |
| H4 | 55-60 fps medidos en las zonas pesadas (objetivo del usuario: no hace falta clavar 60) | en curso |
| H5 | Publicación (VPK público solo con el motor) | ⬜ |

## Pendiente de arreglar
- MODS dejaba elegir la última escena, vacía: corregido en `src/mods.cpp`, sin instalar en la consola.

## Medido en la consola (23-12-2026)
| Qué | Estado |
|---|---|
| Sala 9-12.2, primera entrada: 59,9 fps, peor cuadro 16,8 ms (antes un tirón de 117 ms). Los 145 efectos (17,7 MiB) se cargan al arrancar, en 4,2 s de fondo | ✅ |
| Sonido: 0,10-0,48 ms por mezcla (antes 1,36), con NEON (`src/mezcla.inc`) | ✅ |
| Diez salas de las fases 9, 10, 13 y 16 que se pudieron medir: 59,9-60 fps, peor cuadro 25 ms | ✅ |
| VRAM: máximo 94,2 de 96 MiB (fase 13). La hoja de letras vive en RAM. Los lienzos de capa no se borran a propósito: borrar y crear framebuffers puede colgar vitaGL | ✅ |
| Primera conversación entera (unos 30 s, equis en cada frase): 60 fps | ✅ |
| Logros: «Bienvenida» ganado jugando, aviso, guardado y lista (menú de empezar y pausa). Los otros 29, solo en PC forzando el objeto del juego | ✅ parcial |
| MODS con logros y «L2 y R2» a la vista | ✅; ⬜ usar L2 y R2 con los dedos |
| LiveArea personal (`tools/make_livearea_personal.py`; con `-DPUBLICO=1` va la original): burbuja vista; fondo instalado | ✅ burbuja; ⬜ pantalla de la LiveArea |

- Charla con Andre y Fernand (fase 11, 24-12-2026) ✅: unos 80 s a 60 fps con el jefe atacando a la vez; lógica 4,1-5,2 ms, VRAM 79,1 de 96 MiB, sonido 0,13-0,31 ms. Se repite con `--escena 11 --tele 120:3380:350:90 --guion 320:x:4:40:120,500:der:30:200:20`.
- `[parado]` en el registro: el sistema tuvo el juego en pausa (visto 32,8 s); no es un cuelgue del juego. Visto tres veces (32,8 s al arrancar, 6,1 s y 5,4 s); causa sin saber. La charla con Andre, repetida sin capturas de pantalla, no paró, pero una prueba no basta para culpar a las capturas. `[cuelgue]`: 10 s sin dibujar, con el punto donde estaba.

## Cómo funciona
- `src/ccn` lee los datos de Multimedia Fusion 2 · `src/motor` objetos y choques · `src/eventos` eventos · `src/ext` extensiones · `src/dib` dibujo · `src/img` imágenes · `src/son` sonido · `src/mods` menú MODS (SELECT) · `src/logros` logros (acción 102 de Steamworks) · `src/jpg.h` iconos JPG.
- Imágenes: la consola las comprime (DXT5) la primera vez y las guarda en `cache/imagenes.bin`. Van en hojas compartidas de 2048×2048, tope 72 MiB; caben enteras todas las escenas (la mayor, 18 hojas).
- La primera vez, los núcleos libres preparan de fondo las 8664 imágenes (189 MiB en `cache/`, unos 4 min) y paran si el juego va justo ✅. Con la caché hecha, una fase carga en unos 8 s; sin ella, la fase 0 tardaba 69 s ✅.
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
- `glTexSubImage2D` sobre una textura en uso copia la textura entera: cada letra nueva costaba 60 ms. Se escribe directo en su memoria (`vglGetTexDataPointer`).
- Velocidad de la lógica: medir en la consola (`--perfil`) antes de tocar. Compactar los datos dio un 3 %; lo que pesaba eran los choques: 24 600 rectángulos releídos por paso para 1,5 objetos, divisiones por fila (la Vita no divide por hardware) y un 95 % de preguntas repetidas. Con eso y PGO, la fase 1 bajó de 12,2 a 8,8 ms y la fase 2 pasó de dibujar 254 a 600 cuadros de cada 600 ✅.
- El agente no repite una subida idéntica aunque el archivo ya no esté en la consola: `tools/ciclo.sh` les pone una marca de hora.
- El recorrido necesita una partida guardada (la fase 2 no suelta la moto sin ella).
- Escribir el registro abría y cerraba un archivo en la tarjeta y paraba el juego ~100 ms cada 10 s (37 de los 38 tirones de más de 70 ms del recorrido). Lo escribe un hilo aparte.
- El recorrido saltaba en mitad de peleas y dejaba sonando sus bucles: hasta 31 sonidos a la vez y 9 ms por mezcla. Ahora calla todo antes de saltar, y la mezcla usa coma fija y no hace esperar al juego. Escena 16: 16-26.6 de 40 a 59,9 fps, y 16-24.7, 16-25.7 y 16-26.7 de 48-52 a 60 ✅.

## Última build
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | fps | Relojes | Estado |
|---|---|---|---|---|---|---|
| 23-12-2026 | `d04a7e527e49ceb0bb2e051e0542a8b95cfe76aa29d1eff5269a17ccaa8751c2` (`tools/vita_pgo.sh use`) | montón 19,9 de 96 MiB ✅; vitaGL reserva 36,5 MiB más ✅ | 95,2 de 96 MiB en el recorrido ✅ (muy justo) | 55 o más en todas las salas medidas menos una ✅ | 444/222, los pone el juego | ✅ Consola (PCH-1010, 3.65): menú, dificultad, fases 0, 1 y 2. Recorrido de 620 salas hecho |

## Recortes hechos (desactivables)
| Recorte | Por qué | Cómo se desactiva |
|---|---|---|
