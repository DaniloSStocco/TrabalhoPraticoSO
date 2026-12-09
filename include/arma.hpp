#pragma once
#include "coordenada.hpp"

class Arma{
public:
    Coordenada mira;
    int nBalas;
    int maxBalas = 10000;
    Arma();
    //Retorna a mira e reduz uma bala
    Coordenada tiro();
    Coordenada mover_mira(int x, int y);
    bool checar_acerto(Coordenada coord);
    void mudar_balas(int x);
};