#include "../include/coordenada.hpp"

class Arma{
    Coordenada mira;
    int nBalas;

    //Retorna a mira no momento do tiro e reduz uma bala
    Coordenada tiro(){
        if(this->nBalas > 0){
            this->nBalas--;
            return this->mira;
        }
        printf("\nSem balas");
    }
};