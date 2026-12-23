#pragma once
#include "motor.h"
struct Mods { int fuente=0,pantalla=0; bool suave=true,fps=false; }; extern Mods mods;
void modsInicia(); bool modsPaso(uint32_t pulsado); bool modsAbierto(); void modsDibuja(double fps,double ms);
void dibLetraMods(const std::string& ruta); void dibLetrero(float x,float y,int alto,const char* s,uint32_t bgr); void dibCaja(float x,float y,float w,float h,uint32_t argb); void sonPausaTodo(bool p);
