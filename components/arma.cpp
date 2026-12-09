#include "arma.hpp"
#include "game_manager.hpp"

Arma::Arma (){
    // here
    mira.x = 10;
    mira.y = 10;
}
void Arma::mudar_balas(int x){
    nBalas += x;
    if(nBalas < 0) nBalas = 0;
    else if(nBalas > maxBalas) nBalas = maxBalas;
}

Coordenada Arma::mover_mira(int at_x, int at_y) {
    mira.x += at_x;
    mira.y += at_y;
    mira.x = max(mira.x,1);
    mira.x = min(mira.x, 32);
    mira.y = max(mira.y,1);
    mira.y = min(mira.y, 18);

    return mira;
}

bool Arma::checar_acerto(Coordenada coord){
    return (abs(coord.y-mira.y) <= 1 && mira.x - coord.x >= -3 && mira.x - coord.x <= 2); // Sprite do pato é 1x6 e guardamos a posição do inicio
    //demos tambem uma hitbox invisivel do pato um pra baixo e um pra cima, pra não ficar frustrante
}