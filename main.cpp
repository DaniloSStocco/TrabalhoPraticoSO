#include "game_manager.hpp"

int main() {
    srand((int)time(NULL));
    cout << "aaa" << endl;

    GameManager jogo;

    while (jogo.estat.jogo_rodando) {
        this_thread::sleep_for(chrono::milliseconds(100));
    }
    
    return 0;
}