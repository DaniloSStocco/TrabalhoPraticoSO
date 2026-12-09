#include "game_manager.hpp"

GameManager::GameManager() {
    tick_inicio = Clock::now();
    jogo_rodando = true;

    // uso de Threads.
    // cada processo fica responsável por uma funcionalidade do jogo, gerar patos, atualizar suas posições etc
    processos.push_back(thread(&GameManager::gerar_patos, this));
    processos.push_back(thread(&GameManager::atualizar_patos, this));
    processos.push_back(thread(&GameManager::renderizar_tela, this));
}

void GameManager::renderizar_tela() {
    while (jogo_rodando) {
        mutex_patos.acquire();
        tela.atualizar_tela(patos);
        mutex_patos.release();

        this_thread::sleep_for(chrono::milliseconds(33)); // aprox 30 fps
    }
}

void GameManager::gerar_patos() {
    while (jogo_rodando) {
        limitador_pato.acquire();

        if (!jogo_rodando) {
            break;
        }

        mutex_patos.acquire();
        patos.push_back(Pato());
        mutex_patos.release();

        // Intervalo para não spawnar os 3 patos no mesmo instante
        this_thread::sleep_for(chrono::milliseconds(800));
    }
}

void GameManager::atualizar_patos() {
    while(jogo_rodando) {
        time_point agora = Clock::now();

        mutex_patos.acquire();

        for (int i = (int)patos.size() - 1; i >= 0; i--) { // de tras p frente pq qnd for deletar, o indice i nn muda
            std::chrono::duration<float> duracao = agora - patos[i].nascimento;
            float tempo_decorrido = duracao.count();

            patos[i].atualizar(tempo_decorrido);

            int x = patos[i].coord.x;
            int y = patos[i].coord.y;

            // saiu da tela (18x32 -> X entre 1..32, Y entre 1..18)
            if (x < 1 || x > 32 || y < 1 || y > 18) {
                patos.erase(patos.begin() + i);
                limitador_pato.release();
            }
        }

        mutex_patos.release();
        this_thread::sleep_for(chrono::milliseconds(16)); // pausa de 16ms
    }
}

GameManager::~GameManager() {
    jogo_rodando = false;
    limitador_pato.release(3);

    for (int i = 0; i < (int)processos.size(); i++) {
        if (processos[i].joinable()) {
            processos[i].join();
        }
    }
}