#pragma once

#include "bibliotecas.hpp"
// #include "patos.hpp"
// #include "arma.hpp"

class Tela {
public:
    Tela();
    ~Tela();
    void apagar();
    // void atualizar_tela(vector <Pato> patos, Arma arma, Estatistica estat);
    void atualizar_tela();
private:
    // string pegar_estat(Estatistica estat);
    // string pegar_jogo(vector <Pato> patos, Arma arma, Estatistica estat);
    void mover_cursor();
};
