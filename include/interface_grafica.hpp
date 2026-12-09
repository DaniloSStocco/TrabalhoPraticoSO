#pragma once

#include "bibliotecas.hpp"
#include "patos.hpp"
#include "arma.hpp"

class Tela {
private:
    string pegar_jogo(vector<Pato>& patos, Coordenada mira);
    void mover_cursor();

public:
    Tela();
    ~Tela();

    void apagar();
    void atualizar_tela(vector<Pato>& patos, Coordenada mira);
};