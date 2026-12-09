#pragma once
#include <cstdlib>
#include <unistd.h>

class Input {
public:
    Input() {
        system("stty -icanon -echo min 0 time 1");
    }

    ~Input() {
        system("stty sane");
    }

    char ler_tecla() {
        char c = '\0';
        read(STDIN_FILENO, &c, 1);
        return c;
    }
};