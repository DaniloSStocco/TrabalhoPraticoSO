#include "equacao_mov.hpp"

float EquacaoMov::res(float x) {
    return (a * x) + b;
}

void EquacaoMov::calcularDoisPontos(Coordenada p1, Coordenada p2) {
    float x1 = (float)(p1.x);
    float y1 = (float)(p1.y);
    float x2 = (float)(p2.x);
    float y2 = (float)(p2.y);

    if (x2 == x1) {
        x2 += 0.001f; // evita divisão por zero
    }

    a = (y2 - y1) / (x2 - x1);
    b = y1 - (a * x1);
    return;
}