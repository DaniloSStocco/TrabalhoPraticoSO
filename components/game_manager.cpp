#include "game_manager.hpp"

// Vetor das threads
// Semaforo limitador
// Vetor dos patos
// Game tick (inicio)
// 

GameManager::GameManager() {
    //instanciar elementos: arma e patos
    
}

void GameManager::atualizar_pato(Pato pato) {
    limitador_pato.acquire();

    
    // acquire semaforo
    // atualiza patos
    // release semaforo
    limitador_pato.release();
    return;
}
