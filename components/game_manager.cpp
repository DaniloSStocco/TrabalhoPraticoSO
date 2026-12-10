#include "game_manager.hpp"

GameManager::GameManager() {
    arma.nBalas = 10;
    mutex_estat.acquire();
    estat.tick_inicio = Clock::now();
    estat.jogo_rodando = true;
    mutex_estat.release();

    // uso de Threads.
    // cada processo fica responsável por uma funcionalidade do jogo, gerar patos, atualizar suas posições etc
    processos.push_back(thread(&GameManager::gerar_patos, this));
    processos.push_back(thread(&GameManager::atualizar_patos, this));
    processos.push_back(thread(&GameManager::renderizar_tela, this));
    processos.push_back(thread(&GameManager::receber_entrada, this));
}

void GameManager::receber_entrada(){
    //mutex_patos.acquire();
    while(esta_rodando()) {
        char at = input.ler_tecla();
        if (!esta_rodando()) break;
        if(at == 'A' || at == 'a') { 
            mutex_estat.acquire();
            arma.mover_mira(-1,0);
            mutex_estat.release();
        }
        if(at == 'D' || at == 'd') { 
            mutex_estat.acquire();
            arma.mover_mira(1,0);
            mutex_estat.release();
        }
        if(at == 'W' || at == 'w') { 
            mutex_estat.acquire();
            arma.mover_mira(0,-1);
            mutex_estat.release();
        }
        if(at == 'S' || at == 's') { 
            mutex_estat.acquire();
            arma.mover_mira(0,1);
            mutex_estat.release();
        }
        if(at == ' ' || at == '\n' || at == '\r') atirar();
    }
}

void GameManager::renderizar_tela() {
    while (esta_rodando()) {
        mutex_estat.acquire();
        mutex_patos.acquire();
        vector<Pato> patos_copia = patos;
        Estatistica estat_copia = estat;
        Arma arma_copia = arma;
        mutex_patos.release();
        mutex_estat.release();

        tela.atualizar_tela(patos_copia, arma_copia, estat_copia);
        this_thread::sleep_for(chrono::milliseconds(33)); // aprox 30fps
    }
}

void GameManager::gerar_patos() {
    while (esta_rodando()) {
        limitador_pato.acquire();

        if (!esta_rodando()) {
            break;
        }

        mutex_estat.acquire();
        int delay_atual = estat.delayger;
        bool limite_rodada_ok = (estat.rodadaat != 5 || estat.patos_tela_at < 1);
        bool pode_gerar = limite_rodada_ok && (estat.patos_mortos + estat.patos_tela_at < estat.meta_patos);
        
        if (pode_gerar) {
            mutex_patos.acquire();
            patos.push_back(Pato());
            mutex_patos.release();
            estat.patos_tela_at++;
        }
        mutex_estat.release();

        if (!pode_gerar) {
            limitador_pato.release();
            this_thread::sleep_for(chrono::milliseconds(50));
            continue;
        }

        this_thread::sleep_for(chrono::milliseconds(delay_atual));
    }
}

void GameManager::atualizar_patos() {
    while(esta_rodando()) {
        time_point agora = Clock::now();

        mutex_patos.acquire();

        for (int i = (int)patos.size() - 1; i >= 0; i--) { // de tras p frente pq qnd for deletar, o indice i nn muda
            std::chrono::duration<float> duracao = agora - patos[i].nascimento;
            float tempo_decorrido = duracao.count();

            patos[i].atualizar(tempo_decorrido);

            int x = patos[i].coord.x;

            // saiu da tela (18x32 -> X entre 1..32, Y entre 1..18)
            if(x <= 4 && patos[i].vel < 0){
                patos[i].rebater(4);
            }else if(x >= 30 && patos[i].vel > 0){
                patos[i].rebater(29);
            }
        }

        mutex_patos.release();

        mutex_estat.acquire();
        estat.tempo_at = chrono::duration<float>(agora - estat.tick_inicio).count();
        if(estat.patos_mortos >= estat.meta_patos){
            mutex_patos.acquire();
            passar_rodada();
            mutex_patos.release();
        }else if (estat.tempo_at > estat.tempo_limite || arma.nBalas <= 0) {
            estat.jogo_rodando = false;
            estat.mensagem_final = "GAME OVER! Pressione qualquer tecla para sair...\n";
        }
        if (estat.rodadaat == 9) {
            estat.jogo_rodando = false;
            estat.mensagem_final = "Você venceu, obrigado por jogar nosso jogo :) Pressione qualquer tecla para sair...\n";
        }
        mutex_estat.release();

        this_thread::sleep_for(chrono::milliseconds(16)); // pausa de 16ms
    }
}

GameManager::~GameManager() {
    mutex_estat.acquire();
    estat.jogo_rodando = false;
    mutex_estat.release();

    limitador_pato.release(1);

    for (int i = 0; i < (int)processos.size(); i++) {
        if (processos[i].joinable()) {
            processos[i].join();
        }
    }
}

bool GameManager::esta_rodando() {
    mutex_estat.acquire();
    bool rodando = estat.jogo_rodando;
    mutex_estat.release();
    return rodando;
}

void GameManager::atirar() {
    mutex_estat.acquire();
    if (!estat.jogo_rodando) {
        mutex_estat.release();
        return;
    }
    mutex_patos.acquire();

    if (arma.nBalas > 0) {
        arma.nBalas--;

        for (int i = (int)patos.size() - 1; i >= 0; i--) {
            Coordenada coord = patos[i].coord;
            if (arma.checar_acerto(coord)) {
                patos[i].vilarFlango();

                estat.patos_mortos++;
                estat.patos_tela_at--;

                patos.erase(patos.begin() + i);
                limitador_pato.release();
            }
        }
    }

    mutex_patos.release();
    mutex_estat.release();
}

string GameManager::get_mensagem_final() {
    mutex_estat.acquire();
    string msg = estat.mensagem_final;
    mutex_estat.release();
    return msg;
}

void GameManager::passar_rodada(){
    estat.rodadaat++;
    estat.patos_mortos = 0;
    estat.tick_inicio = Clock::now();
    estat.tempo_at = 0;
    if(estat.rodadaat == 2){
        estat.meta_patos = 10;
        arma.nBalas = 11;
    }else if(estat.rodadaat == 3){
        estat.meta_patos = 15;
        arma.nBalas = 17;
        limitador_pato.release();
        estat.tempo_limite = 45;
    }else if(estat.rodadaat == 4){
        estat.meta_patos = 20;
        arma.nBalas = 19;
        limitador_pato.release();
        estat.delayger = 300;
        estat.tempo_limite = 60;
    }else if(estat.rodadaat == 5){
        estat.meta_patos = 3;
        arma.nBalas = 4;
        estat.tempo_limite = 40;
    }else if(estat.rodadaat == 6){
        limitador_pato.release();
        limitador_pato.release();
        estat.meta_patos = 30;
        arma.nBalas = 35;
        estat.tempo_limite = 60;
    }else if(estat.rodadaat == 7){
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        limitador_pato.release();
        estat.tempo_limite = 120;
        estat.delayger = 75;
        estat.meta_patos = 100;
        arma.nBalas = 150;
    }else if(estat.rodadaat == 8){
        estat.meta_patos = 1;
        arma.nBalas = 1;
    }
    

}