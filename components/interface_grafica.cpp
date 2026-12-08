#include "interface_grafica.hpp"

// class Tela {
// private:
//     Tela() {
//         cout << "\033[?25l"; // esconde cursor
//         // cout << "\033[?25h"; // mostrar cursor
//     }
//     string pegar_estat(Estatistica estat) {

//     }

//     string pegar_jogo(vector& <Pato> patos, Arma arma) {

//     }

//     void mover_cursor() {
//         cout << "\033[H";
//     }
// public:
//     void apagar();
//     void atualizar_tela(vector& <Pato> patos, Arma arma, Estatistica estat) {
//         mover_cursor();
//         // cout << pegar_estat(estat) << endl << pegar_jogo(patos, arma) << endl;
//         cout << "a" << endl;
//     }
// }

Tela::Tela() {
    cout << "\033[?25l"; // esconde cursor
}
Tela::~Tela() {
    apagar();
    cout << "\033[?25h";
}

void Tela::apagar() {
    cout << "\033[2J\033[1;1H";
}

void Tela::atualizar_tela() {
    mover_cursor();
    cout << "a" << endl;
}

void Tela::mover_cursor() {
    cout << "\033[H";
}