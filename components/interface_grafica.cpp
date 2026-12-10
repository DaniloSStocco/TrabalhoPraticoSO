#include "interface_grafica.hpp"

Tela::Tela() {
    apagar();
    cout << "\033[?25l"; // esconde cursor
}

Tela::~Tela() {
    // apagar();
    cout << "\033[?25h"; // mostra cursor
}

void Tela::apagar() {
    cout << "\033[2J\033[1;1H";
}

void Tela::mover_cursor() {
    cout << "\033[H";
}

string Tela::pegar_jogo(vector<Pato>& patos, Arma arma, Estatistica estat) {
    Coordenada mira = arma.mira;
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

        if (px >= 4 && px <= 29 && py >= 2 && py <= 17) {
            patos[i].imprimirPato(matriz, 20);

        }
    }
    if (matriz[mira.y][mira.x] != ' ' || (matriz[mira.y-1][mira.x] != ' ' && matriz[mira.y-1][mira.x] != '#') || (matriz[mira.y+1][mira.x] != ' ' && matriz[mira.y+1][mira.x] != '#')) {
        matriz[mira.y][mira.x] = 'X';
    } else {
        matriz[mira.y][mira.x] = '+';
    }

    // Converte a matriz para uma única string
    string quadro = "";
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 34; x++) {
            quadro += matriz[y][x];
        }
        if(y == 6) quadro += "        Rodada: " + to_string(estat.rodadaat);
        else if(y == 9) quadro += "        Patos: " + to_string(estat.meta_patos - estat.patos_mortos) + "              ";
        else if(y == 12) quadro += "        Balas: " + to_string(arma.nBalas) + "           ";
        else if(y == 15) quadro += "        Tempo: " + to_string((int)round(estat.tempo_limite - estat.tempo_at)) + "         ";

        quadro += '\n';
    }

    return quadro;
}

void Tela::atualizar_tela(vector<Pato>& patos, Arma arma, Estatistica estat) {
    mover_cursor();
    cout << pegar_jogo(patos, arma, estat) << flush;
}