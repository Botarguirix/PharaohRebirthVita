// Pruebas de salas (guia comun TELETRANSPORTE_Y_RECORRIDO_DE_SALAS): warp.txt y tour.txt. Una sala = una pantalla de 640x480 de una fase, "escena-columna.fila".
#pragma once
#include "motor.h"
void modsIrA(int escena);                                    // salto como el del mapa: la fase empieza por el principio
void recInicia(const std::string& tour,const std::string& warp,bool rapido); void recListado();
uint32_t recPaso();                                          // antes de cada paso: botones de mas
bool recCuadro(double dt,std::string& foto);                 // tras cada cuadro; foto = nombre si toca; true = recorrido acabado
