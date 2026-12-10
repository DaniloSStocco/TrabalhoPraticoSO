#include "game_manager.hpp"

GameManager::GameManager() {
    arma.nBalas = 10;
    mutex_patos.acquire();
    estat.tick_inicio = Clock::now();
    estat.jogo_rodando = true;
    mutex_patos.release();

    // uso de Threads.
    // cada processo fica responsável por uma funcionalidade do jogo, gerar patos, atualizar suas posições etc
    processos.push_back(thread(&GameManager::gerar_patos, this));
    processos.push_back(thread(&GameManager::atualizar_patos, this));
    processos.push_back(thread(&GameManager::renderizar_tela, this));
    processos.push_back(thread(&GameManager::receber_entrada, this));
}

void GameManager::receber_entrada(){
    //mutex_patos.acquire();
    while(estat.jogo_rodando){
        char at = input.ler_tecla();
        if(at == 'A' || at == 'a') arma.mover_mira(-1,0);
        if(at == 'D' || at == 'd') arma.mover_mira(1,0);
        if(at == 'W' || at == 'w') arma.mover_mira(0,-1);
        if(at == 'S' || at == 's') arma.mover_mira(0,1);
        if(at == ' ' || at == '\n' || at == '\r') atirar();
    }
}

void GameManager::renderizar_tela() {
    while (estat.jogo_rodando) {
        mutex_patos.acquire();
        //mutex_estat.acquire();
        tela.atualizar_tela(patos, arma, estat);// acho q ss
        //mutex_estat.release();
        mutex_patos.release();

        this_thread::sleep_for(chrono::milliseconds(33)); // aprox 30 fps
    }
}

void GameManager::gerar_patos() {
    while (estat.jogo_rodando) {
        limitador_pato.acquire();

        if (!estat.jogo_rodando) {
            break;
        }
        //mutex_estat.acquire();
        if(estat.patos_mortos + estat.patos_tela_at < estat.meta_patos){
            mutex_patos.acquire();
            patos.push_back(Pato());
            mutex_patos.release();
            estat.patos_tela_at++;
        }else{
            limitador_pato.release();
        }
        //mutex_estat.release();
        // Intervalo para não spawnar os 3 patos no mesmo instante
        this_thread::sleep_for(chrono::milliseconds(estat.delayger));
    }
}

void GameManager::atualizar_patos() {
    while(estat.jogo_rodando) {
        time_point agora = Clock::now();

        mutex_patos.acquire();

        for (int i = (int)patos.size() - 1; i >= 0; i--) { // de tras p frente pq qnd for deletar, o indice i nn muda
            std::chrono::duration<float> duracao = agora - patos[i].nascimento;
            float tempo_decorrido = duracao.count();

            patos[i].atualizar(tempo_decorrido);

            int x = patos[i].coord.x;
            int y = patos[i].coord.y;

            // saiu da tela (18x32 -> X entre 1..32, Y entre 1..18)
            if(x <= 4 && patos[i].vel < 0){
                patos[i].rebater(4);
            }else if(x >= 30 && patos[i].vel > 0){
                patos[i].rebater(29);
            }
        }

        mutex_patos.release();

        estat.tempo_at = chrono::duration<float>(agora - estat.tick_inicio).count();
        if(estat.patos_mortos >= estat.meta_patos){
            passar_rodada();
        }else if(estat.tempo_at > estat.tempo_limite){
            estat.jogo_rodando = false;
            cout << "GAME OVER\n";
            //limitador_pato.release(3);
        }
        if(estat.rodadaat == 9){
            estat.jogo_rodando = false;
            cout << "Você venceu, obrigado por jogar nosso jogo :)\n";
            //limitador_pato.release(3);
        }

        

        this_thread::sleep_for(chrono::milliseconds(16)); // pausa de 16ms
    }
}

GameManager::~GameManager() {
    estat.jogo_rodando = false;
    limitador_pato.release(3);

    for (int i = 0; i < (int)processos.size(); i++) {
        if (processos[i].joinable()) {
            processos[i].join();
        }
    }
}

void GameManager::atirar() {
    if(arma.nBalas > 0){
        arma.nBalas--;
        
        mutex_patos.acquire();

        for(int i = (int)patos.size() - 1; i >= 0; i--) {
            Coordenada coord = patos[i].coord;
            if(arma.checar_acerto(coord)){
                patos[i].vilarFlango();
                
                mutex_estat.acquire();

                estat.patos_mortos++;
                estat.patos_tela_at--;
                
                mutex_estat.release();

                patos.erase(patos.begin() + i);
                limitador_pato.release();
            }
        }

        mutex_patos.release();

        return;
    }

};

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
        limitador_pato.acquire();
        limitador_pato.acquire();
        limitador_pato.acquire();
        limitador_pato.acquire();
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