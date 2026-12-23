# Salas de Pharaoh Rebirth+

Listado generado de los datos del juego con `salas_md.py crear` (solo nombres; nada del juego entra al repositorio).
Se rellena con `salas_md.py rellenar` tras cada recorrido; solo la columna Notas se escribe a mano.

Cómo se carga una sala: cada sala es una pantalla de 640×480 de una fase: `escena-columna.fila` (la 9-4.2 es la escena 9, columna 4, fila 2). El salto es el del propio mapa del juego (`modsIrA`, escena + textos globales `$0-$6`) y luego se coloca al jugador en el suelo más centrado (`src/recorrido.cpp`; `warp.txt` y `tour.txt`). La lista sale de los suelos de los datos con `faraon.exe --salas`.

Leyenda: ✅ visto en la Vita (carga y 60 fps) · ⚠️ carga pero baja de 60 fps · ❌ falla · ⬜ sin probar

## Estado por sala

| # | Sala | Estado | Carga | fps | Peor frame | Notas |
|---|---|---|---|---|---|---|
| 1 | 10-0.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 2 | 10-1.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 3 | 10-10.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 4 | 10-10.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 5 | 10-10.4 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 6 | 10-11.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 7 | 10-11.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 8 | 10-12.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 9 | 10-12.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 10 | 10-13.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 11 | 10-13.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 12 | 10-17.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 13 | 10-2.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 14 | 10-2.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 15 | 10-22.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 16 | 10-22.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 17 | 10-22.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 18 | 10-23.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 19 | 10-23.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 20 | 10-24.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 21 | 10-24.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 22 | 10-24.5 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 23 | 10-25.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 24 | 10-25.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 25 | 10-26.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 26 | 10-26.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 27 | 10-27.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 28 | 10-27.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 29 | 10-28.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 30 | 10-28.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 31 | 10-29.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 32 | 10-29.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 33 | 10-3.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 34 | 10-3.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 35 | 10-30.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 36 | 10-32.2 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 37 | 10-4.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 38 | 10-4.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 39 | 10-5.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 40 | 10-5.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 41 | 10-6.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 42 | 10-6.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 43 | 10-7.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 44 | 10-7.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 45 | 10-8.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 46 | 10-8.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 47 | 10-9.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 48 | 10-9.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 49 | 11-0.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 50 | 11-2.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 51 | 11-2.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 52 | 11-2.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 53 | 11-3.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 54 | 11-3.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 55 | 11-3.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 56 | 11-4.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 57 | 11-4.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 58 | 11-4.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 59 | 11-5.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 60 | 11-5.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 61 | 11-5.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 62 | 12-0.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 63 | 12-1.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 64 | 12-10.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 65 | 12-11.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 66 | 12-12.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 67 | 12-12.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 68 | 12-12.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 69 | 12-13.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 70 | 12-13.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 71 | 12-13.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 72 | 12-14.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 73 | 12-14.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 74 | 12-14.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 75 | 12-14.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 76 | 12-15.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 77 | 12-15.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 78 | 12-15.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 79 | 12-15.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 80 | 12-15.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 81 | 12-16.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 82 | 12-16.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 83 | 12-16.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 84 | 12-16.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 85 | 12-16.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 86 | 12-16.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 87 | 12-17.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 88 | 12-17.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 89 | 12-17.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 90 | 12-17.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 91 | 12-17.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 92 | 12-17.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 93 | 12-18.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 94 | 12-18.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 95 | 12-19.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 96 | 12-19.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 97 | 12-19.5 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 98 | 12-19.6 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 99 | 12-19.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 100 | 12-2.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 101 | 12-20.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 102 | 12-20.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 103 | 12-20.6 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 104 | 12-20.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 105 | 12-21.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 106 | 12-21.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 107 | 12-22.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 108 | 12-23.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 109 | 12-24.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 110 | 12-25.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 111 | 12-26.0 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 112 | 12-3.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 113 | 12-4.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 114 | 12-5.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 115 | 12-5.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 116 | 12-6.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 117 | 12-7.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 118 | 12-8.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 119 | 12-9.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 120 | 13-0.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 121 | 13-1.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 122 | 13-10.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 123 | 13-10.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 124 | 13-11.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 125 | 13-11.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 126 | 13-11.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 127 | 13-12.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 128 | 13-12.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 129 | 13-12.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 130 | 13-13.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 131 | 13-13.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 132 | 13-13.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 133 | 13-14.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 134 | 13-14.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 135 | 13-14.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 136 | 13-15.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 137 | 13-15.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 138 | 13-15.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 139 | 13-16.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 140 | 13-16.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 141 | 13-17.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 142 | 13-17.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 143 | 13-18.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 144 | 13-18.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 145 | 13-19.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 146 | 13-19.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 147 | 13-19.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 148 | 13-2.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 149 | 13-20.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 150 | 13-20.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 151 | 13-20.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 152 | 13-21.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 153 | 13-21.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 154 | 13-22.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 155 | 13-22.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 156 | 13-23.0 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 157 | 13-23.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 158 | 13-23.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 159 | 13-24.0 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 160 | 13-24.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 161 | 13-25.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 162 | 13-26.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 163 | 13-27.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 164 | 13-28.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 165 | 13-29.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 166 | 13-3.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 167 | 13-30.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 168 | 13-31.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 169 | 13-32.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 170 | 13-33.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 171 | 13-34.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 172 | 13-35.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 173 | 13-35.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 174 | 13-36.0 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 175 | 13-36.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 176 | 13-4.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 177 | 13-5.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 178 | 13-5.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 179 | 13-5.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 180 | 13-6.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 181 | 13-6.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 182 | 13-6.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 183 | 13-7.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 184 | 13-7.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 185 | 13-7.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 186 | 13-8.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 187 | 13-8.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 188 | 13-8.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 189 | 13-9.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 190 | 13-9.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 191 | 13-9.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 192 | 14-0.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 193 | 14-1.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 194 | 14-10.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 195 | 14-10.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 196 | 14-10.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 197 | 14-10.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 198 | 14-10.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 199 | 14-10.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 200 | 14-11.1 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 201 | 14-11.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 202 | 14-12.1 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 203 | 14-12.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 204 | 14-13.1 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 205 | 14-13.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 206 | 14-14.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 207 | 14-15.1 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 208 | 14-2.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 209 | 14-3.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 210 | 14-3.1 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 211 | 14-3.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 212 | 14-4.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 213 | 14-4.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 214 | 14-4.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 215 | 14-4.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 216 | 14-5.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 217 | 14-5.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 218 | 14-5.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 219 | 14-5.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 220 | 14-6.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 221 | 14-6.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 222 | 14-6.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 223 | 14-6.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 224 | 14-6.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 225 | 14-6.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 226 | 14-7.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 227 | 14-7.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 228 | 14-7.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 229 | 14-7.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 230 | 14-7.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 231 | 14-7.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 232 | 14-8.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 233 | 14-8.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 234 | 14-8.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 235 | 14-8.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 236 | 14-8.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 237 | 14-8.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 238 | 14-9.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 239 | 14-9.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 240 | 14-9.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 241 | 14-9.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 242 | 14-9.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 243 | 14-9.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 244 | 15-0.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 245 | 15-1.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 246 | 15-10.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 247 | 15-10.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 248 | 15-10.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 249 | 15-11.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 250 | 15-11.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 251 | 15-11.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 252 | 15-12.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 253 | 15-12.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 254 | 15-12.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 255 | 15-13.1 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 256 | 15-13.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 257 | 15-14.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 258 | 15-15.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 259 | 15-15.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 260 | 15-16.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 261 | 15-16.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 262 | 15-16.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 263 | 15-17.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 264 | 15-17.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 265 | 15-17.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 266 | 15-18.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 267 | 15-18.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 268 | 15-18.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 269 | 15-19.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 270 | 15-19.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 271 | 15-19.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 272 | 15-2.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 273 | 15-20.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 274 | 15-20.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 275 | 15-21.0 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 276 | 15-21.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 277 | 15-22.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 278 | 15-23.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 279 | 15-23.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 280 | 15-3.1 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 281 | 15-3.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 282 | 15-4.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 283 | 15-5.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 284 | 15-6.0 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 285 | 15-6.1 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 286 | 15-6.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 287 | 15-6.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 288 | 15-7.0 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 289 | 15-7.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 290 | 15-7.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 291 | 15-7.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 292 | 15-8.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 293 | 15-8.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 294 | 15-8.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 295 | 15-9.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 296 | 15-9.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 297 | 15-9.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 298 | 16-0.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 299 | 16-1.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 300 | 16-10.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 301 | 16-10.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 302 | 16-11.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 303 | 16-11.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 304 | 16-12.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 305 | 16-12.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 306 | 16-13.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 307 | 16-13.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 308 | 16-14.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 309 | 16-14.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 310 | 16-15.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 311 | 16-15.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 312 | 16-16.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 313 | 16-16.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 314 | 16-17.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 315 | 16-17.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 316 | 16-18.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 317 | 16-18.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 318 | 16-19.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 319 | 16-19.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 320 | 16-2.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 321 | 16-20.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 322 | 16-21.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 323 | 16-21.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 324 | 16-22.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 325 | 16-22.7 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 326 | 16-23.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 327 | 16-23.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 328 | 16-24.6 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 329 | 16-24.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 330 | 16-25.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 331 | 16-26.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 332 | 16-26.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 333 | 16-26.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 334 | 16-3.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 335 | 16-4.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 336 | 16-5.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 337 | 16-6.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 338 | 16-7.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 339 | 16-8.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 340 | 16-9.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 341 | 16-9.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 342 | 7-0.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 343 | 7-0.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 344 | 7-1.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 345 | 7-1.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 346 | 7-10.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 347 | 7-11.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 348 | 7-13.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 349 | 7-13.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 350 | 7-14.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 351 | 7-14.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 352 | 7-15.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 353 | 7-15.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 354 | 7-16.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 355 | 7-16.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 356 | 7-17.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 357 | 7-17.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 358 | 7-18.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 359 | 7-18.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 360 | 7-18.2 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 361 | 7-19.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 362 | 7-19.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 363 | 7-19.2 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 364 | 7-2.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 365 | 7-2.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 366 | 7-20.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 367 | 7-20.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 368 | 7-20.2 | ⬜ |  |  |  | 🖥️ PC: fuera del límite de la cámara (techo o macizo de roca) |
| 369 | 7-21.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 370 | 7-22.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 371 | 7-23.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 372 | 7-24.0 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 373 | 7-24.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 374 | 7-25.0 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 375 | 7-25.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 376 | 7-26.0 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 377 | 7-26.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 378 | 7-3.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 379 | 7-3.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 380 | 7-4.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 381 | 7-4.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 382 | 7-5.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 383 | 7-5.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 384 | 7-6.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 385 | 7-6.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 386 | 7-7.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 387 | 7-8.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 388 | 7-9.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 389 | 8-0.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 390 | 8-1.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 391 | 8-10.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 392 | 8-10.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 393 | 8-10.10 | ⬜ |  |  |  | 🖥️ PC: bien |
| 394 | 8-10.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 395 | 8-10.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 396 | 8-10.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 397 | 8-10.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 398 | 8-10.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 399 | 8-10.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 400 | 8-10.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 401 | 8-10.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 402 | 8-11.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 403 | 8-11.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 404 | 8-11.10 | ⬜ |  |  |  | 🖥️ PC: bien |
| 405 | 8-11.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 406 | 8-11.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 407 | 8-11.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 408 | 8-11.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 409 | 8-11.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 410 | 8-11.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 411 | 8-11.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 412 | 8-11.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 413 | 8-12.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 414 | 8-12.10 | ⬜ |  |  |  | 🖥️ PC: bien |
| 415 | 8-12.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 416 | 8-12.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 417 | 8-12.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 418 | 8-12.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 419 | 8-12.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 420 | 8-12.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 421 | 8-12.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 422 | 8-12.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 423 | 8-13.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 424 | 8-13.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 425 | 8-13.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 426 | 8-13.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 427 | 8-13.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 428 | 8-13.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 429 | 8-13.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 430 | 8-13.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 431 | 8-13.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 432 | 8-14.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 433 | 8-14.1 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 434 | 8-14.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 435 | 8-14.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 436 | 8-14.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 437 | 8-14.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 438 | 8-14.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 439 | 8-14.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 440 | 8-14.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 441 | 8-15.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 442 | 8-15.2 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 443 | 8-15.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 444 | 8-15.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 445 | 8-15.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 446 | 8-15.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 447 | 8-15.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 448 | 8-15.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 449 | 8-15.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 450 | 8-16.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 451 | 8-16.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 452 | 8-16.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 453 | 8-16.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 454 | 8-16.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 455 | 8-16.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 456 | 8-16.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 457 | 8-16.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 458 | 8-16.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 459 | 8-16.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 460 | 8-17.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 461 | 8-17.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 462 | 8-17.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 463 | 8-17.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 464 | 8-17.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 465 | 8-17.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 466 | 8-17.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 467 | 8-17.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 468 | 8-17.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 469 | 8-17.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 470 | 8-18.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 471 | 8-18.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 472 | 8-18.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 473 | 8-18.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 474 | 8-18.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 475 | 8-18.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 476 | 8-18.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 477 | 8-19.0 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 478 | 8-2.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 479 | 8-3.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 480 | 8-4.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 481 | 8-5.10 | ⬜ |  |  |  | 🖥️ PC: bien |
| 482 | 8-5.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 483 | 8-5.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 484 | 8-6.10 | ⬜ |  |  |  | 🖥️ PC: bien |
| 485 | 8-6.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 486 | 8-6.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 487 | 8-7.10 | ⬜ |  |  |  | 🖥️ PC: bien |
| 488 | 8-7.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 489 | 8-7.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 490 | 8-7.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 491 | 8-7.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 492 | 8-8.10 | ⬜ |  |  |  | 🖥️ PC: bien |
| 493 | 8-8.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 494 | 8-8.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 495 | 8-8.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 496 | 8-8.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 497 | 8-8.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 498 | 8-8.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 499 | 8-9.10 | ⬜ |  |  |  | 🖥️ PC: bien |
| 500 | 8-9.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 501 | 8-9.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 502 | 8-9.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 503 | 8-9.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 504 | 8-9.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 505 | 8-9.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 506 | 9-0.5 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 507 | 9-1.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 508 | 9-10.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 509 | 9-11.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 510 | 9-12.2 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 511 | 9-12.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 512 | 9-12.5 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 513 | 9-12.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 514 | 9-13.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 515 | 9-13.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 516 | 9-13.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 517 | 9-13.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 518 | 9-13.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 519 | 9-14.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 520 | 9-14.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 521 | 9-14.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 522 | 9-14.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 523 | 9-14.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 524 | 9-15.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 525 | 9-15.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 526 | 9-15.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 527 | 9-15.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 528 | 9-15.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 529 | 9-15.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 530 | 9-15.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 531 | 9-16.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 532 | 9-16.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 533 | 9-16.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 534 | 9-16.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 535 | 9-16.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 536 | 9-16.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 537 | 9-16.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 538 | 9-17.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 539 | 9-17.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 540 | 9-17.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 541 | 9-17.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 542 | 9-17.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 543 | 9-17.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 544 | 9-17.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 545 | 9-17.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 546 | 9-17.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 547 | 9-18.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 548 | 9-18.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 549 | 9-18.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 550 | 9-18.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 551 | 9-18.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 552 | 9-18.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 553 | 9-18.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 554 | 9-18.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 555 | 9-18.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 556 | 9-19.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 557 | 9-19.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 558 | 9-19.10 | ⬜ |  |  |  | 🖥️ PC: bien |
| 559 | 9-19.11 | ⬜ |  |  |  | 🖥️ PC: bien |
| 560 | 9-19.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 561 | 9-19.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 562 | 9-19.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 563 | 9-19.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 564 | 9-19.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 565 | 9-19.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 566 | 9-19.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 567 | 9-19.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 568 | 9-2.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 569 | 9-20.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 570 | 9-20.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 571 | 9-20.10 | ⬜ |  |  |  | 🖥️ PC: bien |
| 572 | 9-20.11 | ⬜ |  |  |  | 🖥️ PC: bien |
| 573 | 9-20.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 574 | 9-20.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 575 | 9-20.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 576 | 9-20.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 577 | 9-20.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 578 | 9-20.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 579 | 9-20.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 580 | 9-20.9 | ⬜ |  |  |  | 🖥️ PC: bien |
| 581 | 9-21.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 582 | 9-21.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 583 | 9-21.11 | ⬜ |  |  |  | 🖥️ PC: bien |
| 584 | 9-21.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 585 | 9-21.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 586 | 9-21.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 587 | 9-21.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 588 | 9-21.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 589 | 9-21.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 590 | 9-22.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 591 | 9-22.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 592 | 9-22.10 | ⬜ |  |  |  | 🖥️ PC: bien |
| 593 | 9-22.11 | ⬜ |  |  |  | 🖥️ PC: bien |
| 594 | 9-22.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 595 | 9-22.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 596 | 9-22.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 597 | 9-22.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 598 | 9-22.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 599 | 9-22.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 600 | 9-22.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 601 | 9-23.0 | ⬜ |  |  |  | 🖥️ PC: bien |
| 602 | 9-23.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 603 | 9-23.2 | ⬜ |  |  |  | 🖥️ PC: bien |
| 604 | 9-23.3 | ⬜ |  |  |  | 🖥️ PC: bien |
| 605 | 9-23.4 | ⬜ |  |  |  | 🖥️ PC: bien |
| 606 | 9-23.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 607 | 9-23.6 | ⬜ |  |  |  | 🖥️ PC: bien |
| 608 | 9-23.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 609 | 9-23.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 610 | 9-24.1 | ⬜ |  |  |  | 🖥️ PC: bien |
| 611 | 9-24.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 612 | 9-25.7 | ⬜ |  |  |  | 🖥️ PC: bien |
| 613 | 9-25.8 | ⬜ |  |  |  | 🖥️ PC: bien |
| 614 | 9-3.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 615 | 9-4.5 | ⬜ |  |  |  | 🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando |
| 616 | 9-5.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 617 | 9-6.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 618 | 9-7.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 619 | 9-8.5 | ⬜ |  |  |  | 🖥️ PC: bien |
| 620 | 9-9.5 | ⬜ |  |  |  | 🖥️ PC: bien |

## Salas que no se recorren (0)

(ninguna)

## Salas especiales

- Escena 9: la moto del principio sujeta al jugador; se entra como «Continuar» (`$6='1'`).
- Escena 10: por debajo de y=500 el conejo se ahoga sin el objeto 415 (buceo); el recorrido se lo da.
- Escena 14: cartel «5 hours earlier» unos 6 s, salvo con la marca `s93` (línea 263 de la partida).
- Escena 16: todos los jefes seguidos. Saltar salas deja jefes vivos (Hapi y Medjed atrapan al jugador desde lejos): por eso cada sala recarga la fase (`LIMPIA`).
- Al llegar por teletransporte pueden salir dos diálogos a la vez o a medias: son escenas disparadas fuera de orden, no fallos.
