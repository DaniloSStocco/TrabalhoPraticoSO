#pragma once

#include "bibliotecas.hpp"


class Estatistica{
public:
    time_point tick_inicio;
    bool jogo_rodando;
    int rodadaat = 1;
    int patos_mortos = 0;
    int meta_patos = 5;
    int patos_tela = 3;
    int patos_tela_at = 0;
    float tempo_limite = 30;
    float tempo_at = 0;
    int delayger = 800;
    string mensagem_final = "";
};