#pragma once

#include <iostream>
#include <vector>
#include <semaphore>
#include <thread>
#include <chrono>

class Coordenada{
public:
    int x;
    int y;
    
    void andar(int xi, int yi);
    void mover(int xi, int yi, enum direcao);
};

class Equation{
public: // ax+b
    float a;
    float b;

    float res(float x);
}