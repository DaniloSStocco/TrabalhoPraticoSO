#include "interface_grafica.hpp"

Tela::Tela() {
    apagar();
    cout << "\033[?25l"; // esconde cursor
}

Tela::~Tela() {
    apagar();
    cout << "\033[?25h"; // mostra cursor
}

void Tela::apagar() {
    cout << "\033[2J\033[1;1H";
}

void Tela::mover_cursor() {
    cout << "\033[H";
}

string Tela::pegar_jogo(const vector<Pato>& patos) {
    char matriz[20][34];

    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 34; x++) {
            if (y == 0 || y == 19 || x == 0 || x == 33) {
                matriz[y][x] = '#';
            } else {
                matriz[y][x] = ' ';
            }
        }
    }

    // Posiciona os patos ativos na matriz
    for (int i = 0; i < (int)patos.size(); i++) {
        int px = patos[i].coord.x;
        int py = patos[i].coord.y;

        if (px >= 1 && px <= 32 && py >= 1 && py <= 18) {
            matriz[py][px] = 'P';
        }
    }

    // Converte a matriz para uma única string
    string quadro = "";
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 34; x++) {
            quadro += matriz[y][x];
        }
        quadro += '\n';
    }

    return quadro;
}

void Tela::atualizar_tela(const vector<Pato>& patos) {
    mover_cursor();
    cout << pegar_jogo(patos) << flush;
}