# Salas de Pharaoh Rebirth+

Listado generado de los datos del juego con `salas_md.py crear` (solo nombres; nada del juego entra al repositorio).
Se rellena con `salas_md.py rellenar` tras cada recorrido; solo la columna Notas se escribe a mano.

Cómo se carga una sala: cada sala es una pantalla de 640×480 de una fase: `escena-columna.fila` (la 9-4.2 es la escena 9, columna 4, fila 2). El salto es el del propio mapa del juego (`modsIrA`, escena + textos globales `$0-$6`) y luego se coloca al jugador en el suelo más centrado (`src/recorrido.cpp`; `warp.txt` y `tour.txt`). La lista sale de los suelos de los datos con `faraon.exe --salas`.

Leyenda: ✅ medido en la Vita (55 fps o más) · ⚠️ carga pero baja de 55 fps · ❌ sin medir: el salto no deja al jugador en la sala · ⬜ sin probar

## Estado por sala

| # | Sala | Estado | Carga | fps | Peor frame | Notas |
|---|---|---|---|---|---|---|
| 1 | 10-0.0 | ✅ | 9419 ms | 59.9 | 21.49 ms | 🖥️ PC: bien |
| 2 | 10-1.0 | ✅ | 354 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 3 | 10-10.0 | ✅ | 380 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 4 | 10-10.1 | ✅ | 434 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 5 | 10-10.4 | ✅ | 477 ms | 59.9 | 16.73 ms | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 6 | 10-11.0 | ✅ | 381 ms | 58.0 | 64.02 ms | 🖥️ PC: bien |
| 7 | 10-11.1 | ✅ | 434 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 8 | 10-12.0 | ✅ | 405 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 9 | 10-12.1 | ✅ | 439 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 10 | 10-13.0 | ✅ | 384 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 11 | 10-13.1 | ✅ | 444 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 12 | 10-17.3 | ✅ | 476 ms | 59.9 | 19.38 ms | 🖥️ PC: bien |
| 13 | 10-2.0 | ✅ | 353 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 14 | 10-2.1 | ✅ | 412 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 15 | 10-22.0 | ✅ | 9122 ms | 60.1 | 18.45 ms | 🖥️ PC: bien |
| 16 | 10-22.1 | ✅ | 442 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 17 | 10-22.4 | ✅ | 482 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 18 | 10-23.0 | ✅ | 390 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 19 | 10-23.1 | ✅ | 448 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 20 | 10-24.0 | ✅ | 393 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 21 | 10-24.1 | ✅ | 450 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 22 | 10-24.5 | ❌ |  |  |  | el jugador no esta donde se puso: (15472,2655), camara (14720,2400); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 23 | 10-25.0 | ✅ | 343 ms | 60.0 | 27.52 ms | 🖥️ PC: bien |
| 24 | 10-25.1 | ✅ | 456 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 25 | 10-26.0 | ✅ | 400 ms | 60.2 | 16.83 ms | 🖥️ PC: bien |
| 26 | 10-26.1 | ✅ | 457 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 27 | 10-27.0 | ✅ | 398 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 28 | 10-27.1 | ✅ | 557 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 29 | 10-28.0 | ✅ | 401 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 30 | 10-28.1 | ✅ | 462 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 31 | 10-29.0 | ✅ | 409 ms | 59.9 | 17.45 ms | 🖥️ PC: bien |
| 32 | 10-29.1 | ✅ | 466 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 33 | 10-3.0 | ✅ | 355 ms | 59.9 | 18.29 ms | 🖥️ PC: bien |
| 34 | 10-3.1 | ✅ | 412 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 35 | 10-30.0 | ✅ | 405 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 36 | 10-32.2 | ❌ |  |  |  | el jugador no esta donde se puso: (21008,1215), camara (21120,960); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 37 | 10-4.0 | ✅ | 367 ms | 59.9 | 19.48 ms | 🖥️ PC: bien |
| 38 | 10-4.1 | ✅ | 416 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 39 | 10-5.0 | ✅ | 369 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 40 | 10-5.1 | ✅ | 416 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 41 | 10-6.0 | ✅ | 367 ms | 59.9 | 17.18 ms | 🖥️ PC: bien |
| 42 | 10-6.1 | ✅ | 423 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 43 | 10-7.0 | ✅ | 373 ms | 59.9 | 18.49 ms | 🖥️ PC: bien |
| 44 | 10-7.1 | ✅ | 422 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 45 | 10-8.0 | ✅ | 372 ms | 58.5 | 50.37 ms | 🖥️ PC: bien |
| 46 | 10-8.1 | ✅ | 425 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 47 | 10-9.0 | ✅ | 376 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 48 | 10-9.1 | ✅ | 429 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 49 | 11-0.0 | ✅ | 2000 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 50 | 11-2.0 | ✅ | 436 ms | 60.0 | 17.95 ms | 🖥️ PC: bien |
| 51 | 11-2.1 | ✅ | 331 ms | 60.0 | 18.07 ms | 🖥️ PC: bien |
| 52 | 11-2.2 | ✅ | 327 ms | 60.0 | 17.54 ms | 🖥️ PC: bien |
| 53 | 11-3.0 | ✅ | 308 ms | 60.0 | 17.89 ms | 🖥️ PC: bien |
| 54 | 11-3.1 | ✅ | 316 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 55 | 11-3.2 | ✅ | 330 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 56 | 11-4.0 | ✅ | 328 ms | 59.9 | 16.72 ms | 🖥️ PC: bien |
| 57 | 11-4.1 | ✅ | 317 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 58 | 11-4.2 | ✅ | 332 ms | 59.0 | 49.64 ms | 🖥️ PC: bien |
| 59 | 11-5.0 | ✅ | 302 ms | 60.0 | 18.36 ms | 🖥️ PC: bien |
| 60 | 11-5.1 | ✅ | 311 ms | 59.9 | 45.21 ms | 🖥️ PC: bien |
| 61 | 11-5.2 | ✅ | 322 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 62 | 12-0.6 | ✅ | 433 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 63 | 12-1.6 | ✅ | 418 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 64 | 12-10.6 | ✅ | 439 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 65 | 12-11.6 | ✅ | 299 ms | 60.0 | 17.58 ms | 🖥️ PC: bien |
| 66 | 12-12.3 | ✅ | 351 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 67 | 12-12.4 | ✅ | 368 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 68 | 12-12.6 | ✅ | 299 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 69 | 12-13.3 | ✅ | 352 ms | 58.0 | 72.74 ms | 🖥️ PC: bien |
| 70 | 12-13.4 | ✅ | 369 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 71 | 12-13.6 | ✅ | 299 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 72 | 12-14.3 | ✅ | 356 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 73 | 12-14.4 | ✅ | 375 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 74 | 12-14.6 | ✅ | 301 ms | 60.0 | 17.72 ms | 🖥️ PC: bien |
| 75 | 12-14.7 | ✅ | 316 ms | 59.0 | 46.29 ms | 🖥️ PC: bien |
| 76 | 12-15.3 | ✅ | 359 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 77 | 12-15.4 | ✅ | 378 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 78 | 12-15.5 | ✅ | 386 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 79 | 12-15.6 | ✅ | 306 ms | 60.1 | 19.22 ms | 🖥️ PC: bien |
| 80 | 12-15.7 | ✅ | 7918 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 81 | 12-16.0 | ✅ | 1708 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 82 | 12-16.3 | ✅ | 362 ms | 58.0 | 77.08 ms | 🖥️ PC: bien |
| 83 | 12-16.4 | ✅ | 379 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 84 | 12-16.5 | ✅ | 393 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 85 | 12-16.6 | ✅ | 307 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 86 | 12-16.7 | ✅ | 299 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 87 | 12-17.0 | ✅ | 304 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 88 | 12-17.3 | ✅ | 368 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 89 | 12-17.4 | ✅ | 384 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 90 | 12-17.5 | ✅ | 399 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 91 | 12-17.6 | ✅ | 304 ms | 60.0 | 17.79 ms | 🖥️ PC: bien |
| 92 | 12-17.7 | ✅ | 304 ms | 60.0 | 17.98 ms | 🖥️ PC: bien |
| 93 | 12-18.5 | ✅ | 533 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 94 | 12-18.7 | ✅ | 310 ms | 60.0 | 17.80 ms | 🖥️ PC: bien |
| 95 | 12-19.0 | ✅ | 358 ms | 60.0 | 18.64 ms | 🖥️ PC: bien |
| 96 | 12-19.1 | ✅ | 360 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 97 | 12-19.5 | ❌ |  |  |  | el jugador no esta donde se puso: (12154,2719), camara (11520,3100); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 98 | 12-19.6 | ❌ |  |  |  | el jugador no esta donde se puso: (12359,3308), camara (11520,3100); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 99 | 12-19.7 | ✅ | 320 ms | 59.9 | 16.78 ms | 🖥️ PC: bien |
| 100 | 12-2.6 | ✅ | 428 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 101 | 12-20.0 | ✅ | 361 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 102 | 12-20.1 | ✅ | 362 ms | 59.9 | 16.78 ms | 🖥️ PC: bien |
| 103 | 12-20.6 | ❌ |  |  |  | el jugador no esta donde se puso: (12999,3308), camara (11520,3100); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 104 | 12-20.7 | ✅ | 310 ms | 60.0 | 17.64 ms | 🖥️ PC: bien |
| 105 | 12-21.0 | ✅ | 358 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 106 | 12-21.1 | ✅ | 361 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 107 | 12-22.0 | ✅ | 360 ms | 59.9 | 21.80 ms | 🖥️ PC: bien |
| 108 | 12-23.0 | ✅ | 360 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 109 | 12-24.0 | ✅ | 361 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 110 | 12-25.0 | ✅ | 362 ms | 59.0 | 52.74 ms | 🖥️ PC: bien |
| 111 | 12-26.0 | ❌ |  |  |  | el jugador no esta donde se puso: (16556,383), camara (2282,0); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 112 | 12-3.6 | ✅ | 470 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 113 | 12-4.6 | ✅ | 421 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 114 | 12-5.5 | ✅ | 384 ms | 59.9 | 16.72 ms | 🖥️ PC: bien |
| 115 | 12-5.6 | ✅ | 426 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 116 | 12-6.6 | ✅ | 426 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 117 | 12-7.6 | ✅ | 430 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 118 | 12-8.6 | ✅ | 433 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 119 | 12-9.6 | ✅ | 437 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 120 | 13-0.2 | ✅ | 425 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 121 | 13-1.2 | ✅ | 429 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 122 | 13-10.1 | ✅ | 372 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 123 | 13-10.2 | ✅ | 419 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 124 | 13-11.0 | ✅ | 330 ms | 59.9 | 20.29 ms | 🖥️ PC: bien |
| 125 | 13-11.1 | ✅ | 375 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 126 | 13-11.2 | ✅ | 303 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 127 | 13-12.0 | ✅ | 331 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 128 | 13-12.1 | ✅ | 378 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 129 | 13-12.2 | ✅ | 311 ms | 60.0 | 18.57 ms | 🖥️ PC: bien |
| 130 | 13-13.0 | ✅ | 334 ms | 59.9 | 45.80 ms | 🖥️ PC: bien |
| 131 | 13-13.1 | ✅ | 383 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 132 | 13-13.2 | ✅ | 318 ms | 60.0 | 16.83 ms | 🖥️ PC: bien |
| 133 | 13-14.0 | ✅ | 340 ms | 60.0 | 17.65 ms | 🖥️ PC: bien |
| 134 | 13-14.1 | ✅ | 385 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 135 | 13-14.2 | ✅ | 319 ms | 60.0 | 16.75 ms | 🖥️ PC: bien |
| 136 | 13-15.0 | ✅ | 347 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 137 | 13-15.1 | ✅ | 386 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 138 | 13-15.2 | ✅ | 317 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 139 | 13-16.1 | ✅ | 478 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 140 | 13-16.2 | ✅ | 320 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 141 | 13-17.1 | ✅ | 395 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 142 | 13-17.2 | ✅ | 387 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 143 | 13-18.1 | ✅ | 396 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 144 | 13-18.2 | ✅ | 327 ms | 60.0 | 18.73 ms | 🖥️ PC: bien |
| 145 | 13-19.0 | ✅ | 340 ms | 59.0 | 62.06 ms | 🖥️ PC: bien |
| 146 | 13-19.1 | ✅ | 401 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 147 | 13-19.2 | ✅ | 331 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 148 | 13-2.2 | ✅ | 9650 ms | 59.9 | 19.41 ms | 🖥️ PC: bien |
| 149 | 13-20.0 | ✅ | 345 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 150 | 13-20.1 | ✅ | 402 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 151 | 13-20.2 | ✅ | 333 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 152 | 13-21.1 | ✅ | 405 ms | 59.9 | 16.72 ms | 🖥️ PC: bien |
| 153 | 13-21.2 | ✅ | 332 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 154 | 13-22.1 | ✅ | 410 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 155 | 13-22.2 | ✅ | 333 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 156 | 13-23.0 | ❌ |  |  |  | el jugador no esta donde se puso: (15280,383), camara (14720,480); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 157 | 13-23.1 | ✅ | 412 ms | 59.9 | 16.77 ms | 🖥️ PC: bien |
| 158 | 13-23.2 | ✅ | 337 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 159 | 13-24.0 | ❌ |  |  |  | el jugador no esta donde se puso: (15440,383), camara (15360,480); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 160 | 13-24.2 | ✅ | 341 ms | 60.0 | 17.77 ms | 🖥️ PC: bien |
| 161 | 13-25.2 | ✅ | 349 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 162 | 13-26.2 | ✅ | 345 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 163 | 13-27.2 | ✅ | 348 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 164 | 13-28.2 | ✅ | 348 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 165 | 13-29.2 | ✅ | 350 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 166 | 13-3.2 | ✅ | 436 ms | 59.9 | 18.10 ms | 🖥️ PC: bien |
| 167 | 13-30.2 | ✅ | 353 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 168 | 13-31.2 | ✅ | 360 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 169 | 13-32.2 | ✅ | 357 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 170 | 13-33.2 | ✅ | 307 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 171 | 13-34.1 | ✅ | 414 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 172 | 13-35.0 | ✅ | 355 ms | 59.9 | 17.60 ms | 🖥️ PC: bien |
| 173 | 13-35.1 | ✅ | 419 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 174 | 13-36.0 | ❌ |  |  |  | el jugador no esta donde se puso: (23600,127), camara (23005,480); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 175 | 13-36.1 | ✅ | 423 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 176 | 13-4.2 | ✅ | 438 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 177 | 13-5.0 | ✅ | 9906 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 178 | 13-5.1 | ✅ | 368 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 179 | 13-5.2 | ✅ | 327 ms | 59.9 | 21.72 ms | 🖥️ PC: bien |
| 180 | 13-6.0 | ✅ | 318 ms | 59.9 | 25.21 ms | 🖥️ PC: bien |
| 181 | 13-6.1 | ✅ | 364 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 182 | 13-6.2 | ✅ | 445 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 183 | 13-7.0 | ✅ | 384 ms | 59.9 | 16.72 ms | 🖥️ PC: bien |
| 184 | 13-7.1 | ✅ | 365 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 185 | 13-7.2 | ✅ | 447 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 186 | 13-8.0 | ✅ | 324 ms | 60.0 | 17.90 ms | 🖥️ PC: bien |
| 187 | 13-8.1 | ✅ | 368 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 188 | 13-8.2 | ✅ | 307 ms | 60.0 | 17.85 ms | 🖥️ PC: bien |
| 189 | 13-9.0 | ✅ | 330 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 190 | 13-9.1 | ✅ | 369 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 191 | 13-9.2 | ✅ | 455 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 192 | 14-0.2 | ✅ | 348 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 193 | 14-1.2 | ✅ | 351 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 194 | 14-10.0 | ✅ | 309 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 195 | 14-10.1 | ✅ | 332 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 196 | 14-10.2 | ✅ | 379 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 197 | 14-10.3 | ✅ | 406 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 198 | 14-10.4 | ✅ | 472 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 199 | 14-10.5 | ✅ | 294 ms | 60.0 | 17.62 ms | 🖥️ PC: bien |
| 200 | 14-11.1 | ❌ |  |  |  | el jugador no esta donde se puso: (7504,895), camara (7180,960); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 201 | 14-11.2 | ✅ | 283 ms | 59.9 | 28.07 ms | 🖥️ PC: bien |
| 202 | 14-12.1 | ❌ |  |  |  | el jugador no esta donde se puso: (8144,895), camara (7820,960); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 203 | 14-12.2 | ✅ | 387 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 204 | 14-13.1 | ❌ |  |  |  | el jugador no esta donde se puso: (8496,895), camara (8172,960); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 205 | 14-13.2 | ✅ | 390 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 206 | 14-14.2 | ✅ | 389 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 207 | 14-15.1 | ❌ |  |  |  | el jugador no esta donde se puso: (9712,895), camara (8960,960); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 208 | 14-2.2 | ✅ | 353 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 209 | 14-3.0 | ✅ | 1852 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 210 | 14-3.1 | ❌ |  |  |  | el jugador no esta donde se puso: (2448,863), camara (1920,960); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 211 | 14-3.2 | ✅ | 412 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 212 | 14-4.0 | ✅ | 291 ms | 59.9 | 18.07 ms | 🖥️ PC: bien |
| 213 | 14-4.1 | ✅ | 316 ms | 59.9 | 17.47 ms | 🖥️ PC: bien |
| 214 | 14-4.2 | ✅ | 360 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 215 | 14-4.4 | ✅ | 409 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 216 | 14-5.0 | ✅ | 298 ms | 59.9 | 17.32 ms | 🖥️ PC: bien |
| 217 | 14-5.1 | ✅ | 322 ms | 60.0 | 19.76 ms | 🖥️ PC: bien |
| 218 | 14-5.2 | ✅ | 7991 ms | 59.7 | 41.24 ms | 🖥️ PC: bien |
| 219 | 14-5.4 | ✅ | 415 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 220 | 14-6.0 | ✅ | 298 ms | 59.8 | 34.43 ms | 🖥️ PC: bien |
| 221 | 14-6.1 | ✅ | 328 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 222 | 14-6.2 | ✅ | 368 ms | 59.9 | 16.78 ms | 🖥️ PC: bien |
| 223 | 14-6.3 | ✅ | 396 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 224 | 14-6.4 | ✅ | 416 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 225 | 14-6.5 | ✅ | 432 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 226 | 14-7.0 | ✅ | 296 ms | 59.9 | 25.42 ms | 🖥️ PC: bien |
| 227 | 14-7.1 | ✅ | 322 ms | 59.9 | 16.72 ms | 🖥️ PC: bien |
| 228 | 14-7.2 | ✅ | 370 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 229 | 14-7.3 | ✅ | 396 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 230 | 14-7.4 | ✅ | 419 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 231 | 14-7.5 | ✅ | 276 ms | 60.0 | 17.41 ms | 🖥️ PC: bien |
| 232 | 14-8.0 | ✅ | 306 ms | 60.0 | 17.66 ms | 🖥️ PC: bien |
| 233 | 14-8.1 | ✅ | 323 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 234 | 14-8.2 | ✅ | 288 ms | 59.6 | 44.09 ms | 🖥️ PC: bien |
| 235 | 14-8.3 | ✅ | 399 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 236 | 14-8.4 | ✅ | 425 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 237 | 14-8.5 | ✅ | 288 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 238 | 14-9.0 | ✅ | 315 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 239 | 14-9.1 | ✅ | 325 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 240 | 14-9.2 | ✅ | 377 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 241 | 14-9.3 | ✅ | 405 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 242 | 14-9.4 | ✅ | 426 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 243 | 14-9.5 | ✅ | 286 ms | 60.0 | 17.53 ms | 🖥️ PC: bien |
| 244 | 15-0.2 | ✅ | 8427 ms | 59.9 | 19.37 ms | 🖥️ PC: bien |
| 245 | 15-1.2 | ✅ | 386 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 246 | 15-10.0 | ✅ | 304 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 247 | 15-10.1 | ✅ | 338 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 248 | 15-10.2 | ✅ | 412 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 249 | 15-11.0 | ✅ | 306 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 250 | 15-11.1 | ✅ | 342 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 251 | 15-11.2 | ✅ | 421 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 252 | 15-12.0 | ✅ | 311 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 253 | 15-12.1 | ✅ | 342 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 254 | 15-12.2 | ✅ | 417 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 255 | 15-13.1 | ❌ |  |  |  | el jugador no esta donde se puso: (8403,895), camara (8320,960); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 256 | 15-13.2 | ✅ | 421 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 257 | 15-14.2 | ✅ | 422 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 258 | 15-15.1 | ✅ | 295 ms | 59.9 | 30.79 ms | 🖥️ PC: bien |
| 259 | 15-15.2 | ✅ | 427 ms | 59.9 | 18.81 ms | 🖥️ PC: bien |
| 260 | 15-16.0 | ✅ | 312 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 261 | 15-16.1 | ✅ | 292 ms | 60.1 | 17.76 ms | 🖥️ PC: bien |
| 262 | 15-16.2 | ✅ | 430 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 263 | 15-17.0 | ✅ | 313 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 264 | 15-17.1 | ✅ | 364 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 265 | 15-17.2 | ✅ | 392 ms | 60.1 | 17.85 ms | 🖥️ PC: bien |
| 266 | 15-18.0 | ✅ | 317 ms | 60.0 | 17.71 ms | 🖥️ PC: bien |
| 267 | 15-18.1 | ✅ | 364 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 268 | 15-18.2 | ✅ | 285 ms | 60.1 | 17.98 ms | 🖥️ PC: bien |
| 269 | 15-19.0 | ✅ | 325 ms | 59.0 | 46.44 ms | 🖥️ PC: bien |
| 270 | 15-19.1 | ✅ | 367 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 271 | 15-19.2 | ✅ | 294 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 272 | 15-2.2 | ✅ | 388 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 273 | 15-20.1 | ✅ | 372 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 274 | 15-20.2 | ✅ | 290 ms | 60.1 | 17.61 ms | 🖥️ PC: bien |
| 275 | 15-21.0 | ❌ |  |  |  | el jugador no esta donde se puso: (13740,1198), camara (13585,0); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 276 | 15-21.2 | ✅ | 296 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 277 | 15-22.2 | ✅ | 294 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 278 | 15-23.1 | ✅ | 298 ms | 59.9 | 16.91 ms | 🖥️ PC: bien |
| 279 | 15-23.2 | ✅ | 292 ms | 60.1 | 17.67 ms | 🖥️ PC: bien |
| 280 | 15-3.1 | ❌ |  |  |  | el jugador no esta donde se puso: (2256,927), camara (1936,960); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 281 | 15-3.2 | ✅ | 389 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 282 | 15-4.2 | ✅ | 393 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 283 | 15-5.2 | ✅ | 395 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 284 | 15-6.0 | ✅ | 8674 ms | 59.9 | 23.37 ms | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 285 | 15-6.1 | ✅ | 333 ms | 59.9 | 16.76 ms | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 286 | 15-6.2 | ✅ | 400 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 287 | 15-6.3 | ✅ | 304 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 288 | 15-7.0 | ❌ |  |  |  | el jugador no esta donde se puso: (4816,223), camara (4480,480); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 289 | 15-7.1 | ✅ | 337 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 290 | 15-7.2 | ✅ | 469 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 291 | 15-7.3 | ✅ | 298 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 292 | 15-8.0 | ✅ | 298 ms | 59.9 | 23.43 ms | 🖥️ PC: bien |
| 293 | 15-8.1 | ✅ | 331 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 294 | 15-8.2 | ✅ | 405 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 295 | 15-9.0 | ✅ | 299 ms | 60.0 | 16.77 ms | 🖥️ PC: bien |
| 296 | 15-9.1 | ✅ | 336 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 297 | 15-9.2 | ✅ | 408 ms | 59.9 | 16.72 ms | 🖥️ PC: bien |
| 298 | 16-0.0 | ✅ | 11288 ms | 59.0 | 51.71 ms | 🖥️ PC: bien |
| 299 | 16-1.0 | ✅ | 342 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 300 | 16-10.6 | ❌ |  |  |  | el jugador no esta donde se puso: (6736,3231), camara (6400,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 301 | 16-10.7 | ✅ | 427 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 302 | 16-11.6 | ❌ |  |  |  | el jugador no esta donde se puso: (7376,3295), camara (7052,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 303 | 16-11.7 | ✅ | 431 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 304 | 16-12.6 | ❌ |  |  |  | el jugador no esta donde se puso: (8016,3295), camara (7680,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 305 | 16-12.7 | ✅ | 424 ms | 59.9 | 16.86 ms | 🖥️ PC: bien |
| 306 | 16-13.6 | ❌ |  |  |  | el jugador no esta donde se puso: (8656,3295), camara (8320,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 307 | 16-13.7 | ✅ | 428 ms | 59.9 | 16.77 ms | 🖥️ PC: bien |
| 308 | 16-14.6 | ❌ |  |  |  | el jugador no esta donde se puso: (9072,3263), camara (8960,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 309 | 16-14.7 | ✅ | 449 ms | 60.5 | 22.41 ms | 🖥️ PC: bien |
| 310 | 16-15.6 | ❌ |  |  |  | el jugador no esta donde se puso: (10128,3263), camara (9540,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 311 | 16-15.7 | ✅ | 345 ms | 60.0 | 35.85 ms | 🖥️ PC: bien |
| 312 | 16-16.6 | ❌ |  |  |  | el jugador no esta donde se puso: (10576,3231), camara (10240,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 313 | 16-16.7 | ✅ | 401 ms | 59.7 | 26.17 ms | 🖥️ PC: bien |
| 314 | 16-17.6 | ❌ |  |  |  | el jugador no esta donde se puso: (11216,3295), camara (10880,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 315 | 16-17.7 | ✅ | 398 ms | 59.9 | 20.40 ms | 🖥️ PC: bien |
| 316 | 16-18.6 | ❌ |  |  |  | el jugador no esta donde se puso: (11856,3231), camara (11520,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 317 | 16-18.7 | ✅ | 360 ms | 59.2 | 44.89 ms | 🖥️ PC: bien |
| 318 | 16-19.6 | ❌ |  |  |  | el jugador no esta donde se puso: (12154,3231), camara (11520,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 319 | 16-19.7 | ✅ | 390 ms | 59.9 | 24.25 ms | 🖥️ PC: bien |
| 320 | 16-2.0 | ✅ | 342 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 321 | 16-20.7 | ✅ | 355 ms | 59.9 | 21.95 ms | 🖥️ PC: bien |
| 322 | 16-21.6 | ❌ |  |  |  | el jugador no esta donde se puso: (13776,3231), camara (13440,3354); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 323 | 16-21.7 | ✅ | 348 ms | 59.8 | 19.98 ms | 🖥️ PC: bien |
| 324 | 16-22.6 | ❌ |  |  |  | el jugador no esta donde se puso: (14074,3263), camara (13440,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 325 | 16-22.7 | ✅ | 340 ms | 60.0 | 25.33 ms | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 326 | 16-23.6 | ❌ |  |  |  | el jugador no esta donde se puso: (15184,3295), camara (14720,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 327 | 16-23.7 | ✅ | 364 ms | 60.7 | 20.70 ms | 🖥️ PC: bien |
| 328 | 16-24.6 | ❌ |  |  |  | el jugador no esta donde se puso: (15354,3263), camara (14720,3360); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 329 | 16-24.7 | ✅ | 318 ms | 60.0 | 20.38 ms | 🖥️ PC: bien |
| 330 | 16-25.7 | ✅ | 328 ms | 59.9 | 19.81 ms | 🖥️ PC: bien |
| 331 | 16-26.5 | ✅ | 10961 ms | 59.9 | 46.33 ms | 🖥️ PC: bien |
| 332 | 16-26.6 | ✅ | 320 ms | 59.9 | 19.37 ms | 🖥️ PC: bien |
| 333 | 16-26.7 | ✅ | 333 ms | 60.0 | 21.59 ms | 🖥️ PC: bien |
| 334 | 16-3.0 | ✅ | 421 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 335 | 16-4.0 | ✅ | 507 ms | 59.9 | 17.91 ms | 🖥️ PC: bien |
| 336 | 16-5.0 | ✅ | 440 ms | 59.9 | 18.96 ms | 🖥️ PC: bien |
| 337 | 16-6.0 | ✅ | 432 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 338 | 16-7.0 | ✅ | 461 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 339 | 16-8.0 | ✅ | 789 ms | 59.9 | 20.80 ms | 🖥️ PC: bien |
| 340 | 16-9.0 | ✅ | 641 ms | 60.0 | 20.77 ms | 🖥️ PC: bien |
| 341 | 16-9.7 | ✅ | 415 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 342 | 7-0.0 | ✅ | 285 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 343 | 7-0.1 | ✅ | 348 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 344 | 7-1.0 | ✅ | 300 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 345 | 7-1.1 | ✅ | 351 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 346 | 7-10.0 | ✅ | 393 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 347 | 7-11.0 | ✅ | 347 ms | 59.9 | 42.39 ms | 🖥️ PC: bien |
| 348 | 7-13.0 | ✅ | 279 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 349 | 7-13.1 | ✅ | 368 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 350 | 7-14.0 | ✅ | 281 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 351 | 7-14.1 | ✅ | 375 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 352 | 7-15.0 | ✅ | 283 ms | 59.0 | 46.71 ms | 🖥️ PC: bien |
| 353 | 7-15.1 | ✅ | 375 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 354 | 7-16.0 | ✅ | 285 ms | 59.9 | 16.72 ms | 🖥️ PC: bien |
| 355 | 7-16.1 | ✅ | 377 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 356 | 7-17.0 | ✅ | 288 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 357 | 7-17.1 | ✅ | 384 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 358 | 7-18.0 | ✅ | 292 ms | 59.0 | 57.90 ms | 🖥️ PC: bien |
| 359 | 7-18.1 | ✅ | 385 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 360 | 7-18.2 | ❌ |  |  |  | el jugador no esta donde se puso: (11888,1232), camara (11564,480); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 361 | 7-19.0 | ✅ | 293 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 362 | 7-19.1 | ✅ | 387 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 363 | 7-19.2 | ❌ |  |  |  | el jugador no esta donde se puso: (12528,1232), camara (12204,480); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 364 | 7-2.0 | ✅ | 302 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 365 | 7-2.1 | ✅ | 356 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 366 | 7-20.0 | ✅ | 295 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 367 | 7-20.1 | ✅ | 393 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 368 | 7-20.2 | ❌ |  |  |  | el jugador no esta donde se puso: (13136,1264), camara (12812,480); 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 369 | 7-21.1 | ✅ | 394 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 370 | 7-22.1 | ✅ | 396 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 371 | 7-23.1 | ✅ | 402 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 372 | 7-24.0 | ❌ |  |  |  | el jugador no esta donde se puso: (15696,272), camara (2560,0); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 373 | 7-24.1 | ❌ |  |  |  | el jugador no esta donde se puso: (15696,816), camara (2560,0); 🖥️ PC: bien |
| 374 | 7-25.0 | ❌ |  |  |  | el jugador no esta donde se puso: (16336,304), camara (2560,0); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 375 | 7-25.1 | ✅ | 407 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 376 | 7-26.0 | ❌ |  |  |  | el jugador no esta donde se puso: (16679,406), camara (2560,0); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 377 | 7-26.1 | ✅ | 411 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 378 | 7-3.0 | ✅ | 307 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 379 | 7-3.1 | ✅ | 359 ms | 59.9 | 16.90 ms | 🖥️ PC: bien |
| 380 | 7-4.0 | ✅ | 312 ms | 60.0 | 17.69 ms | 🖥️ PC: bien |
| 381 | 7-4.1 | ✅ | 361 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 382 | 7-5.0 | ✅ | 320 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 383 | 7-5.1 | ✅ | 365 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 384 | 7-6.0 | ✅ | 314 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 385 | 7-6.1 | ✅ | 366 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 386 | 7-7.0 | ✅ | 273 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 387 | 7-8.0 | ✅ | 283 ms | 59.9 | 42.35 ms | 🖥️ PC: bien |
| 388 | 7-9.0 | ✅ | 278 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 389 | 8-0.6 | ✅ | 369 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 390 | 8-1.6 | ✅ | 342 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 391 | 8-10.0 | ✅ | 1646 ms | 59.0 | 47.68 ms | 🖥️ PC: bien |
| 392 | 8-10.1 | ✅ | 359 ms | 59.9 | 16.78 ms | 🖥️ PC: bien |
| 393 | 8-10.10 | ✅ | 388 ms | 60.0 | 17.76 ms | 🖥️ PC: bien |
| 394 | 8-10.2 | ✅ | 372 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 395 | 8-10.3 | ✅ | 421 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 396 | 8-10.4 | ✅ | 436 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 397 | 8-10.5 | ✅ | 467 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 398 | 8-10.6 | ✅ | 444 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 399 | 8-10.7 | ✅ | 405 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 400 | 8-10.8 | ✅ | 546 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 401 | 8-10.9 | ✅ | 471 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 402 | 8-11.0 | ✅ | 337 ms | 60.0 | 17.90 ms | 🖥️ PC: bien |
| 403 | 8-11.1 | ✅ | 360 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 404 | 8-11.10 | ✅ | 322 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 405 | 8-11.2 | ✅ | 375 ms | 58.0 | 75.24 ms | 🖥️ PC: bien |
| 406 | 8-11.3 | ✅ | 403 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 407 | 8-11.4 | ✅ | 442 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 408 | 8-11.5 | ✅ | 319 ms | 60.1 | 18.20 ms | 🖥️ PC: bien |
| 409 | 8-11.6 | ✅ | 428 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 410 | 8-11.7 | ✅ | 313 ms | 59.9 | 23.69 ms | 🖥️ PC: bien |
| 411 | 8-11.8 | ✅ | 533 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 412 | 8-11.9 | ✅ | 473 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 413 | 8-12.0 | ✅ | 339 ms | 59.9 | 20.63 ms | 🖥️ PC: bien |
| 414 | 8-12.10 | ✅ | 317 ms | 60.0 | 18.22 ms | 🖥️ PC: bien |
| 415 | 8-12.2 | ✅ | 379 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 416 | 8-12.3 | ✅ | 407 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 417 | 8-12.4 | ✅ | 443 ms | 59.6 | 35.55 ms | 🖥️ PC: bien |
| 418 | 8-12.5 | ✅ | 326 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 419 | 8-12.6 | ✅ | 383 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 420 | 8-12.7 | ✅ | 412 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 421 | 8-12.8 | ✅ | 441 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 422 | 8-12.9 | ✅ | 310 ms | 60.0 | 19.63 ms | 🖥️ PC: bien |
| 423 | 8-13.0 | ✅ | 336 ms | 60.0 | 17.82 ms | 🖥️ PC: bien |
| 424 | 8-13.2 | ✅ | 380 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 425 | 8-13.3 | ✅ | 317 ms | 59.9 | 16.87 ms | 🖥️ PC: bien |
| 426 | 8-13.4 | ✅ | 444 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 427 | 8-13.5 | ✅ | 325 ms | 59.9 | 19.11 ms | 🖥️ PC: bien |
| 428 | 8-13.6 | ✅ | 387 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 429 | 8-13.7 | ✅ | 414 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 430 | 8-13.8 | ✅ | 435 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 431 | 8-13.9 | ✅ | 312 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 432 | 8-14.0 | ✅ | 345 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 433 | 8-14.1 | ❌ |  |  |  | el jugador no esta donde se puso: (9488,895), camara (9600,480); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 434 | 8-14.2 | ✅ | 313 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 435 | 8-14.3 | ✅ | 411 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 436 | 8-14.4 | ✅ | 449 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 437 | 8-14.5 | ✅ | 331 ms | 59.9 | 17.99 ms | 🖥️ PC: bien |
| 438 | 8-14.6 | ✅ | 392 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 439 | 8-14.8 | ✅ | 441 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 440 | 8-14.9 | ✅ | 310 ms | 59.9 | 16.77 ms | 🖥️ PC: bien |
| 441 | 8-15.1 | ✅ | 366 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 442 | 8-15.2 | ❌ |  |  |  | el jugador no esta donde se puso: (9776,1247), camara (8960,960); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 443 | 8-15.3 | ✅ | 414 ms | 59.9 | 19.58 ms | 🖥️ PC: bien |
| 444 | 8-15.4 | ✅ | 451 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 445 | 8-15.5 | ✅ | 335 ms | 60.0 | 17.79 ms | 🖥️ PC: bien |
| 446 | 8-15.6 | ✅ | 394 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 447 | 8-15.7 | ✅ | 314 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 448 | 8-15.8 | ✅ | 445 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 449 | 8-15.9 | ✅ | 316 ms | 60.0 | 18.19 ms | 🖥️ PC: bien |
| 450 | 8-16.0 | ✅ | 342 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 451 | 8-16.1 | ✅ | 368 ms | 58.0 | 71.99 ms | 🖥️ PC: bien |
| 452 | 8-16.2 | ✅ | 320 ms | 60.0 | 18.33 ms | 🖥️ PC: bien |
| 453 | 8-16.3 | ✅ | 416 ms | 60.3 | 16.76 ms | 🖥️ PC: bien |
| 454 | 8-16.4 | ✅ | 454 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 455 | 8-16.5 | ✅ | 339 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 456 | 8-16.6 | ✅ | 446 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 457 | 8-16.7 | ✅ | 420 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 458 | 8-16.8 | ✅ | 446 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 459 | 8-16.9 | ✅ | 320 ms | 60.0 | 18.45 ms | 🖥️ PC: bien |
| 460 | 8-17.0 | ✅ | 343 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 461 | 8-17.1 | ✅ | 371 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 462 | 8-17.2 | ✅ | 393 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 463 | 8-17.3 | ✅ | 422 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 464 | 8-17.4 | ✅ | 460 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 465 | 8-17.5 | ✅ | 335 ms | 60.0 | 18.05 ms | 🖥️ PC: bien |
| 466 | 8-17.6 | ✅ | 397 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 467 | 8-17.7 | ✅ | 424 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 468 | 8-17.8 | ✅ | 450 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 469 | 8-17.9 | ✅ | 322 ms | 60.0 | 17.00 ms | 🖥️ PC: bien |
| 470 | 8-18.0 | ✅ | 350 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 471 | 8-18.2 | ✅ | 394 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 472 | 8-18.3 | ✅ | 511 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 473 | 8-18.4 | ✅ | 460 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 474 | 8-18.5 | ✅ | 344 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 475 | 8-18.7 | ✅ | 425 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 476 | 8-18.8 | ✅ | 453 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 477 | 8-19.0 | ❌ |  |  |  | el jugador no esta donde se puso: (12208,223), camara (11520,0); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 478 | 8-2.6 | ✅ | 345 ms | 59.9 | 44.02 ms | 🖥️ PC: bien |
| 479 | 8-3.6 | ✅ | 530 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 480 | 8-4.6 | ✅ | 510 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 481 | 8-5.10 | ✅ | 1592 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 482 | 8-5.6 | ✅ | 434 ms | 59.0 | 57.38 ms | 🖥️ PC: bien |
| 483 | 8-5.9 | ✅ | 454 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 484 | 8-6.10 | ✅ | 352 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 485 | 8-6.6 | ✅ | 516 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 486 | 8-6.9 | ✅ | 458 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 487 | 8-7.10 | ✅ | 308 ms | 60.0 | 19.83 ms | 🖥️ PC: bien |
| 488 | 8-7.4 | ✅ | 425 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 489 | 8-7.5 | ✅ | 463 ms | 59.9 | 16.77 ms | 🖥️ PC: bien |
| 490 | 8-7.6 | ✅ | 444 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 491 | 8-7.9 | ✅ | 461 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 492 | 8-8.10 | ✅ | 372 ms | 60.0 | 17.98 ms | 🖥️ PC: bien |
| 493 | 8-8.4 | ✅ | 430 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 494 | 8-8.5 | ✅ | 469 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 495 | 8-8.6 | ✅ | 317 ms | 60.0 | 25.96 ms | 🖥️ PC: bien |
| 496 | 8-8.7 | ✅ | 325 ms | 60.0 | 20.46 ms | 🖥️ PC: bien |
| 497 | 8-8.8 | ✅ | 428 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 498 | 8-8.9 | ✅ | 464 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 499 | 8-9.10 | ✅ | 318 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 500 | 8-9.4 | ✅ | 433 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 501 | 8-9.5 | ✅ | 473 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 502 | 8-9.6 | ✅ | 444 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 503 | 8-9.7 | ✅ | 405 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 504 | 8-9.8 | ✅ | 432 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 505 | 8-9.9 | ✅ | 468 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 506 | 9-0.5 | ✅ | 528 ms | 59.9 | 16.75 ms | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 507 | 9-1.5 | ✅ | 528 ms | 60.0 | 22.28 ms | 🖥️ PC: bien |
| 508 | 9-10.5 | ✅ | 525 ms | 59.0 | 47.12 ms | 🖥️ PC: bien |
| 509 | 9-11.6 | ✅ | 526 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 510 | 9-12.2 | ⚠️ | 9256 ms | 53.7 | 116.32 ms | tirón de 117 ms la primera vez, luego 59,9; 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 511 | 9-12.4 | ✅ | 523 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 512 | 9-12.5 | ✅ | 526 ms | 59.9 | 16.74 ms | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 513 | 9-12.6 | ✅ | 527 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 514 | 9-13.2 | ✅ | 538 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 515 | 9-13.3 | ✅ | 524 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 516 | 9-13.4 | ✅ | 524 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 517 | 9-13.5 | ✅ | 526 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 518 | 9-13.6 | ✅ | 525 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 519 | 9-14.2 | ✅ | 525 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 520 | 9-14.3 | ✅ | 524 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 521 | 9-14.4 | ✅ | 527 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 522 | 9-14.5 | ✅ | 525 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 523 | 9-14.6 | ✅ | 525 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 524 | 9-15.0 | ✅ | 9643 ms | 59.9 | 21.70 ms | 🖥️ PC: bien |
| 525 | 9-15.1 | ✅ | 528 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 526 | 9-15.2 | ✅ | 523 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 527 | 9-15.3 | ✅ | 527 ms | 59.9 | 16.77 ms | 🖥️ PC: bien |
| 528 | 9-15.4 | ✅ | 539 ms | 59.7 | 24.03 ms | 🖥️ PC: bien |
| 529 | 9-15.5 | ✅ | 526 ms | 59.0 | 57.75 ms | 🖥️ PC: bien |
| 530 | 9-15.6 | ✅ | 524 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 531 | 9-16.0 | ✅ | 524 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 532 | 9-16.1 | ✅ | 526 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 533 | 9-16.2 | ✅ | 526 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 534 | 9-16.3 | ✅ | 526 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 535 | 9-16.4 | ✅ | 528 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 536 | 9-16.5 | ✅ | 529 ms | 59.9 | 17.61 ms | 🖥️ PC: bien |
| 537 | 9-16.6 | ✅ | 526 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 538 | 9-17.0 | ✅ | 525 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 539 | 9-17.1 | ✅ | 524 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 540 | 9-17.2 | ✅ | 527 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 541 | 9-17.3 | ✅ | 523 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 542 | 9-17.4 | ✅ | 526 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 543 | 9-17.5 | ✅ | 529 ms | 59.9 | 16.77 ms | 🖥️ PC: bien |
| 544 | 9-17.6 | ✅ | 526 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 545 | 9-17.7 | ✅ | 525 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 546 | 9-17.8 | ✅ | 536 ms | 59.9 | 16.77 ms | 🖥️ PC: bien |
| 547 | 9-18.0 | ✅ | 525 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 548 | 9-18.1 | ✅ | 527 ms | 58.0 | 72.02 ms | 🖥️ PC: bien |
| 549 | 9-18.2 | ✅ | 527 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 550 | 9-18.3 | ✅ | 525 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 551 | 9-18.4 | ✅ | 525 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 552 | 9-18.5 | ✅ | 524 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 553 | 9-18.6 | ✅ | 526 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 554 | 9-18.7 | ✅ | 523 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 555 | 9-18.8 | ✅ | 526 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 556 | 9-19.0 | ✅ | 525 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 557 | 9-19.1 | ✅ | 525 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 558 | 9-19.10 | ✅ | 525 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 559 | 9-19.11 | ✅ | 524 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 560 | 9-19.2 | ✅ | 525 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 561 | 9-19.3 | ✅ | 523 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 562 | 9-19.4 | ✅ | 538 ms | 60.0 | 17.94 ms | 🖥️ PC: bien |
| 563 | 9-19.5 | ✅ | 535 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 564 | 9-19.6 | ✅ | 524 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 565 | 9-19.7 | ✅ | 525 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 566 | 9-19.8 | ✅ | 536 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 567 | 9-19.9 | ✅ | 523 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 568 | 9-2.5 | ✅ | 528 ms | 59.9 | 17.66 ms | 🖥️ PC: bien |
| 569 | 9-20.0 | ✅ | 521 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 570 | 9-20.1 | ✅ | 524 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 571 | 9-20.10 | ✅ | 523 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 572 | 9-20.11 | ✅ | 525 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 573 | 9-20.2 | ✅ | 529 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 574 | 9-20.3 | ✅ | 524 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 575 | 9-20.4 | ✅ | 526 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 576 | 9-20.5 | ✅ | 526 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 577 | 9-20.6 | ✅ | 526 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 578 | 9-20.7 | ✅ | 528 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 579 | 9-20.8 | ✅ | 526 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 580 | 9-20.9 | ✅ | 525 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 581 | 9-21.0 | ✅ | 524 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 582 | 9-21.1 | ✅ | 525 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 583 | 9-21.11 | ✅ | 526 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 584 | 9-21.2 | ✅ | 525 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 585 | 9-21.3 | ✅ | 523 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 586 | 9-21.4 | ✅ | 524 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 587 | 9-21.5 | ✅ | 525 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 588 | 9-21.7 | ✅ | 538 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 589 | 9-21.8 | ✅ | 541 ms | 60.0 | 17.90 ms | 🖥️ PC: bien |
| 590 | 9-22.0 | ✅ | 526 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 591 | 9-22.1 | ✅ | 526 ms | 58.0 | 74.00 ms | 🖥️ PC: bien |
| 592 | 9-22.10 | ✅ | 521 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 593 | 9-22.11 | ✅ | 527 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 594 | 9-22.2 | ✅ | 526 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 595 | 9-22.3 | ✅ | 540 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 596 | 9-22.4 | ✅ | 527 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 597 | 9-22.5 | ✅ | 527 ms | 59.9 | 19.19 ms | 🖥️ PC: bien |
| 598 | 9-22.6 | ✅ | 528 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 599 | 9-22.7 | ✅ | 527 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 600 | 9-22.8 | ✅ | 525 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 601 | 9-23.0 | ✅ | 526 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 602 | 9-23.1 | ✅ | 525 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 603 | 9-23.2 | ✅ | 525 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 604 | 9-23.3 | ✅ | 525 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 605 | 9-23.4 | ✅ | 540 ms | 60.0 | 18.68 ms | 🖥️ PC: bien |
| 606 | 9-23.5 | ✅ | 525 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 607 | 9-23.6 | ✅ | 524 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 608 | 9-23.7 | ✅ | 526 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 609 | 9-23.8 | ✅ | 527 ms | 59.9 | 16.73 ms | 🖥️ PC: bien |
| 610 | 9-24.1 | ✅ | 526 ms | 59.9 | 19.05 ms | 🖥️ PC: bien |
| 611 | 9-24.8 | ✅ | 523 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 612 | 9-25.7 | ✅ | 530 ms | 59.9 | 16.76 ms | 🖥️ PC: bien |
| 613 | 9-25.8 | ✅ | 540 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 614 | 9-3.5 | ✅ | 526 ms | 60.0 | 38.27 ms | 🖥️ PC: bien |
| 615 | 9-4.5 | ❌ |  |  |  | el jugador no esta donde se puso: (2449,2626), camara (650,2400); 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 616 | 9-5.5 | ✅ | 531 ms | 60.0 | 18.67 ms | 🖥️ PC: bien |
| 617 | 9-6.5 | ✅ | 528 ms | 61.2 | 16.91 ms | 🖥️ PC: bien |
| 618 | 9-7.5 | ✅ | 527 ms | 59.9 | 16.75 ms | 🖥️ PC: bien |
| 619 | 9-8.5 | ✅ | 526 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |
| 620 | 9-9.5 | ✅ | 527 ms | 59.9 | 16.74 ms | 🖥️ PC: bien |

## Salas que no se recorren (0)

(ninguna)

## Salas especiales

- Escena 9: la moto del principio sujeta al jugador; se entra como «Continuar» (`$6='1'`).
- Escena 10: por debajo de y=500 el conejo se ahoga sin el objeto 415 (buceo); el recorrido se lo da.
- Escena 14: cartel «5 hours earlier» unos 6 s, salvo con la marca `s93` (línea 263 de la partida).
- Escena 16: todos los jefes seguidos. Saltar salas deja jefes vivos (Hapi y Medjed atrapan al jugador desde lejos): por eso cada sala recarga la fase (`LIMPIA`).
- Al llegar por teletransporte pueden salir dos diálogos a la vez o a medias: son escenas disparadas fuera de orden, no fallos.
