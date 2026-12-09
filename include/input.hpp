#pragma once
#include <termios.h>
#include <unistd.h>

class Input {
private:
    struct termios config_original;

public:
    Input();
    ~Input();

    char ler_tecla();
};