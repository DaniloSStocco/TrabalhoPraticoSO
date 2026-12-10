#pragma once
#include "estatistica.hpp"
#include "bibliotecas.hpp"
#include "patos.hpp"
#include "arma.hpp"

class Tela {
private:
    string pegar_jogo(vector<Pato>& patos, Arma arma, Estatistica estat);
    void mover_cursor();

public:
    Tela();
    ~Tela();

    void apagar();
    void atualizar_tela(vector<Pato>& patos, Arma arma, Estatistica estat);
};