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

    Coordenada(int x, int y);

    Coordenada mover(int xi, int yi);
};