#!/usr/bin/env bash
# En que se va el tiempo de la logica en PC: tools/perfil.sh <escena> [pasos]
cd "$(dirname "$0")/.."; export PATH=/c/msys64/ucrt64/bin:$PATH; mkdir -p build/perfil work/pruebas/perfil/partidas; R=$PWD
for f in ccn motor eventos ext dib img son mods recorrido main plat_pc; do [ build/perfil/$f.o -nt src/$f.cpp ] && [ build/perfil/$f.o -nt src/motor.h ] || g++ -std=gnu++17 -O2 -pg -no-pie -Isrc -I/c/msys64/ucrt64/include/SDL2 -c src/$f.cpp -o build/perfil/$f.o 2>/dev/null & done; wait
g++ -pg -no-pie -o build/perfil/faraon.exe build/perfil/*.o -Wl,--stack,67108864 -lSDL2 -lopengl32 -lz -lvorbisfile -lvorbis -logg || exit 1
cd build/perfil; export RM_PARTIDAS="$(cygpath -m $R)/work/pruebas/perfil/partidas"; timeout 80 ./faraon.exe --rapido --salida ../../work/fotos/perfil --escena $1 --pasos ${2:-6000} --guion 0:der:180,60:o:20,100:x,130:o:25,230:der:200,350:o:25,450:der:300 | grep ritmo | tail -1 | cut -c1-130; gprof -b -p faraon.exe gmon.out 2>/dev/null | c++filt | sed -n 6,${LINEAS:-24}p | cut -c1-190
