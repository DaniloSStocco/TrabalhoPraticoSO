#pragma once

#include "coordenada.hpp"
#include "equacao_mov.hpp"

class Pato {
    public:
        Coordenada coord;
        EquacaoMov eq;
        bool vivo;
        float vel;

        Pato();
        void atualizar(float tempoDecorrido);
        void virarFlango();
        // void nascer(Coordenada coord);
        // //voar
        // void morrer();
};

