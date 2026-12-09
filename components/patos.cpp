#include "patos.hpp"

float randomizar(float min, float max) {
    static random_device rd;
    static mt19937 gen(rd());
    uniform_real_distribution<float> dist(min, max);
    return dist(gen);
}

Pato::Pato() {
    // tela é 20x34 (18x32 + bordas

    nascimento = std::chrono::steady_clock::now();
    vivo = true;
    float posY = randomizar(1.0, 19.0);
    float posX;
    if(randomizar(0.0, 1.0) > 0.5) {
        posX = 1.0;
        vel = 1.0;
    } else {
        posX = 31.0;
        vel = -1.0;
    }

    x0 = posX;
    coord = Coordenada((int)posX, (int)posY);
    

    float fposY = randomizar(1.0, 19.0);
    float fposX = 32.0 - posX; // se for 31 vira 1, se for 1 vira 31
    Coordenada cF((int)fposX, (int)fposY);

    eq.calcularDoisPontos(coord, cF);
    vel *= randomizar(6.0, 11.0);
}

void Pato::atualizar(float tempoDecorrido) {
    float novoX = x0 + (vel * tempoDecorrido);
    float novoY = eq.res(novoX);

    coord.x = (int)novoX;
    coord.y = (int)novoY;
}

void Pato::vilarFlango() {
    vivo = false;
    // usa se tiver animação, mas acho q nn
}