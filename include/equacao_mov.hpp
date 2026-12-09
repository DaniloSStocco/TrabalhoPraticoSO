#pragma once
#include "bibliotecas.hpp"
#include "coordenada.hpp"

class EquacaoMov{
public: // ax+b
    float a;
    float b;

    float res(float x);
    void calcularDoisPontos(Coordenada p1, Coordenada p2);
};