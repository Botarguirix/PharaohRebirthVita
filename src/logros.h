#pragma once
#include "motor.h"
void logrosInicia(); void logroGana(const std::string& id,bool prueba=false); int logrosHechos(); int logrosTotal();
void logrosAbre(); bool logrosAbierto(); void logrosPasa(); bool logrosPaso(uint32_t pulsado); void logrosDibuja(); void logrosAviso();
void dibIconos(const uint8_t* rgba); void dibIcono(int k,float x,float y,float lado,int alfa); void dibImagen(int img,float x,float y,float w,float h); void dibTitulo(float x,float y,int alto,const char* s,uint32_t bgr); void dibMarco(float x,float y,float w,float h);
