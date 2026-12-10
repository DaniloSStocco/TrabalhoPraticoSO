#include "patos.hpp"

float randomizar(float min, float max) {
    static random_device rd;
    static mt19937 gen(rd());
    uniform_real_distribution<float> dist(min, max);
    return dist(gen);
}

Pato::Pato() {
    // tela é 20x34 (18x32 + bordas

    nascimento = std::chrono::steady_clock::now();
    vivo = true;
    float posY = randomizar(2.0, 17.0);
    float posX;
    if(randomizar(0.0, 1.0) > 0.5) {
        posX = 1.0;
        vel = 1.0;
    } else {
        posX = 31.0;
        vel = -1.0;
    }

    x0 = posX;
    coord = Coordenada((int)posX, (int)posY);
    

    float fposY = randomizar(3.0, 17.0);
    float fposX = 32.0 - posX; // se for 31 vira 1, se for 1 vira 31
    Coordenada cF((int)fposX, (int)fposY);

    eq.calcularDoisPontos(coord, cF);
    vel *= randomizar(6.0, 11.0);
}

void Pato::atualizar(float tempoDecorrido) {
    float novoX = x0 + (vel * tempoDecorrido);
    float novoY = eq.res(novoX);

    coord.x = (int)novoX;
    coord.y = (int)novoY;
}

//feito separando a matriz das linhas pq o C++ reclama
void Pato::imprimirPato(char matriz[][34], [[maybe_unused]] int nlinhas){
    int px = coord.x; 
    int py = coord.y;
    if(vel > 0){
        /*      -//\o>
        //      //  \\  */
        matriz[py][px-3] = '-';
        if(px%4 < 2){
            matriz[py][px-2] = '/'; 
            matriz[py][px-1] = '/';
            matriz[py][px] = '\\'; 

            matriz[py+1][px-3] = '/';
            matriz[py+1][px-2] = '/';

            matriz[py+1][px+1] = '\\';
            matriz[py+1][px+2] = '\\';
        }
        //      \\  //
        //      -\\/o>
        else{
            matriz[py][px-2] = '\\'; 
            matriz[py][px-1] = '\\';
            matriz[py][px] = '/'; 

            matriz[py-1][px-3] = '\\';
            matriz[py-1][px-2] = '\\';

            matriz[py-1][px+1] = '/';
            matriz[py-1][px+2] = '/';
        }
        matriz[py][px+1] = 'o';
        matriz[py][px+2] = '>';
    }
    else{
        /*/      <o/\\-
        //       //  \\ */
        matriz[py][px-3] = '<'; 
        matriz[py][px-2] = 'o'; 
        if(px%4 < 2){
            matriz[py][px-1] = '/'; 
            matriz[py][px] = '\\'; 
            matriz[py][px+1] = '\\'; 

            matriz[py+1][px-3] = '/';
            matriz[py+1][px-2] = '/';

            matriz[py+1][px+1] = '\\';
            matriz[py+1][px+2] = '\\';
        }
        //      \\  //
        //      <o\//-
        else{
            matriz[py][px-1] = '\\'; 
            matriz[py][px] = '/'; 
            matriz[py][px+1] = '/';

            matriz[py-1][px-3] = '\\';
            matriz[py-1][px-2] = '\\';

            matriz[py-1][px+1] = '/';
            matriz[py-1][px+2] = '/';
        }
        matriz[py][px+2] = '-';
    }
}

void Pato::vilarFlango() {
    vivo = false;
    // usa se tiver animação, mas acho q nn
    //animação de morte?
}

void Pato::rebater(int x){
    x0 = x;
    coord.x = x;
    vel*= -1;
    nascimento = std::chrono::steady_clock::now();

    float fposY = randomizar(3.0, 17.0);
    float fposX = 32.0 - x;
    Coordenada cF((int)fposX, (int)fposY);

    eq.calcularDoisPontos(coord, cF);
}