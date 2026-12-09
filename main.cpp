#include "game_manager.hpp"

int main() {
    // Seed para o rand() dos patos não repetir sempre a mesma trajetória
    srand((unsigned int)time(NULL));
    cout << "aaa" << endl;
    // Ao instanciar, o construtor já dispara as threads (gerar, atualizar e renderizar)
    GameManager jogo;

    // Mantém o jogo rodando por 20 segundos para teste visual
    this_thread::sleep_for(chrono::seconds(20));

    // Ao sair do main(), o destrutor ~GameManager() é chamado automaticamente,
    // encerra os loops, dá join() nas threads e restaura o terminal.
    return 0;
}