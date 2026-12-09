#pragma once

#include "coordenada.hpp"
#include "equacao_mov.hpp"

class Pato {
    public:
        chrono::time_point<std::chrono::steady_clock> nascimento;
        Coordenada coord;
        EquacaoMov eq;
        bool vivo;
        float vel;
        int x0 = 0;

        Pato();
        void atualizar(float tempoDecorrido);
        void imprimirPato(char matriz[][34], int nlinhas);
        void vilarFlango();
        void rebater(int x);
};

