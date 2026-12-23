# Viabilidad: Pharaoh Rebirth+ en PS Vita (23-12-2026)

Leyenda: ✅ visto en la consola · 🖥️ medido en PC · ⚠️ estimación sin confirmar.

| Dato | Valor |
|---|---|
| Tienda, App ID, build | Steam · 441280 · 1047913 |
| Archivo principal | `data/usagi.exe`, 65 460 842 bytes, SHA-256 `cd741597c84fea7b5d6842ec68fe58841bc149ddc881b2c9a5906cc8fd0ffa32` |
| Lanzador | `PharaohRebirth.exe`, SHA-256 `4d7f0686231065a1df87856e84fb7414b13e4be562d320bd52adf4c8ded23901`. Lleva SteamStub: **no se usa ni se toca** |
| Motor | Multimedia Fusion 2 / Fusion 2.5, build 284 Unicode. `usagi.exe` = runtime estándar (540 KB) + datos anexados, sin DRM |
| Lógica | 23 frames, 53 339 grupos de eventos (144 731 condiciones, 161 230 acciones), legibles como datos 🖥️ |
| API usada | 59 condiciones, 163 acciones, 103 expresiones distintas; 21 extensiones 🖥️ |
| Movimientos internos de Fusion | Ninguno: todo va por eventos y valores alterables 🖥️ |
| Imágenes | 8587, 215 Mpx (820 MiB en RGBA, 45 MB comprimidas en el .exe) 🖥️ |
| Texturas por fase | Peor caso `stage_09`: 332 MiB en RGBA, **83 MiB a 8 bits por píxel** (límite 112 MiB de VRAM) 🖥️ |
| Audio | 41 OGG (103 MB, en streaming) + 145 WAV dentro del .exe (17 MB) 🖥️ |
| Resolución y ritmo | 640×480 a 60 pasos/s → 725×544 centrado en 960×544 |
| Shaders | 6 objetos con efecto; extensión Perspective (deformación de fondo) |

## Caminos posibles
| Camino | Trabajo | Riesgo | fps esperados |
|---|---|---|---|
| **Runner propio en C++ que interpreta los eventos de Fusion** | Alto | Fidelidad de los detalles del runtime; se resuelve leyendo el runtime original (Ghidra) | 60 ⚠️ |
| Recompilar x86 → C el runtime y las extensiones | Muy alto | Win32, GDI y D3D9 enteros por debajo; CPU [CPU-bound] | 20-40 ⚠️ |

## Recomendación
Runner propio, el camino que mejor ha salido en los demás ports («¿Trae bytecode? Sí: runner propio»). Ventajas:
- La Vita lee **`usagi.exe` tal cual**: cumple la regla de conversión sin excepciones, ni siquiera código traducido.
- El VPK solo lleva el motor, así que se podría publicar.

## Render: vitaGL
El original dibuja sprites 2D con D3D9. vitaGL basta para cuadros con mezcla y pocos efectos. vkvita no aplica (no es Vulkan y es GPL-3.0). sceGxm directo, solo si las mediciones lo piden.

## Riesgos
| Recurso | Riesgo |
|---|---|
| CPU [CPU-bound] | Unos 4000 grupos de eventos por paso y fase; el coste real está en las colisiones por píxel ⚠️ |
| VRAM [VMEM-bound] | Obliga a texturas de 8 bits o DXT5 y carga bajo demanda |
| RAM [RAM-bound] | Máscaras de colisión y datos comprimidos en memoria (45 MB de imágenes) |
| Relojes | 500/222 MHz los sube el usuario con PSVshell (más calor y desgaste) |
