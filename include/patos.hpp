#pragma once

#include "coordenada.hpp"
#include "equacao_mov.hpp"

class Pato {
    public:
        Coordenada coord;
        EquacaoMov eq;
        bool vivo;

        Pato();

        void nascer(Coordenada coord);
        //voar
        void morrer();
};

