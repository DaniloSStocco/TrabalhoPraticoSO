#pragma once

#include "bibliotecas.hpp"
#include "patos.hpp"

class Tela {
private:
    string pegar_jogo(const vector<Pato>& patos);
    void mover_cursor();

public:
    Tela();
    ~Tela();

    void apagar();
    void atualizar_tela(const vector<Pato>& patos);
};