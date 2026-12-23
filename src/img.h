// Almacen de imagenes: recorta, comprime en DXT5 y saca la silueta de choque una sola vez, y lo guarda en la carpeta cache de la consola.
#pragma once
#include "motor.h"
#include <memory>
struct Pieza { int w=0,h=0,rx=0,ry=0,rw=0,rh=0,tw=0,th=0; uint8_t fmt=0; Bytes px; Filas sil; };   // fmt 0 vacia, 1 DXT5, 2 RGBA; tw x th = medida real de la textura
typedef std::shared_ptr<Pieza> PiezaP;
void imgAbre(bool dxt); PiezaP imgPieza(int img); void imgPide(const std::vector<int>& L); bool imgLista(int& img,PiezaP& p); int imgFaltan(); int imgNuevas(const std::vector<int>& L); void imgGuarda(); void imgPreparaUna(int img); const Filas& imgSilueta(int img); std::string imgEstado();
void imgFondo(bool p);
