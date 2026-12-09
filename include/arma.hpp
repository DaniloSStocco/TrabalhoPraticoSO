#pragma once
#include "coordenada.hpp"

class Arma{
public:
    Coordenada mira;
    int nBalas;

    //Retorna a mira e reduz uma bala
    Coordenada tiro();
};