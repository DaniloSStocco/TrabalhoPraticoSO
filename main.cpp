#include "game_manager.hpp"

int main() {
    srand((int)time(NULL));

    GameManager jogo;

    while (jogo.esta_rodando()) {
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    this_thread::sleep_for(chrono::milliseconds(50));
    cout << jogo.get_mensagem_final() << flush;

    return 0;
}