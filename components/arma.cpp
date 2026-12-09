#include "arma.hpp"

Coordenada Arma::tiro() {
    if(this->nBalas > 0){
        this->nBalas--;
        return this->mira;
    }
    cout << "Sem balas" << endl;

};