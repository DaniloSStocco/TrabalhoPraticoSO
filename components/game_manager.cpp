#include "game_manager.hpp"

// Vetor das threads
// Semaforo limitador
// Vetor dos patos
// Game tick (inicio)
// 

GameManager::GameManager() {
    //instanciar elementos: arma e patos
    counting_semaphore <3> limitador_pato(3);
}

void GameManager::atualizar_pato(Pato pato) {
    // acquire semaforo
    // atualiza patos
    // release semaforo
}
