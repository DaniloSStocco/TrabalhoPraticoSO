#include <bibliotecas.hpp>

class Coordenada{
public:
    int x;
    int y;
    
    void andar(int xi, int yi){
        this->x += xi;
        this->y += yi;
    }

    void mover(int xi, int yi){
        this->x = xi;
        this->y = yi;
    }
};

class Equation{
public: // ax+b
    float a;
    float b;

    float res(float x) {
        return a*x + b;
    }
}