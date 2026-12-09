#include "input.hpp"

Input::Input() {
    // Salva a configuração atual do terminal
    tcgetattr(STDIN_FILENO, &config_original);

    struct termios nova_config = config_original;
    // Desliga o modo canônico (não espera Enter) e o ECHO (não imprime a tecla na tela)
    nova_config.c_lflag &= ~(ICANON | ECHO);

    // Timeout de 0.1s (1 décimo de segundo) para a leitura não travar a thread para sempre
    nova_config.c_cc[VMIN] = 0;
    nova_config.c_cc[VTIME] = 1;

    // Aplica imediatamente
    tcsetattr(STDIN_FILENO, TCSANOW, &nova_config);
}

Input::~Input() {
    // Restaura o terminal ao normal quando o jogo fechar
    tcsetattr(STDIN_FILENO, TCSANOW, &config_original);
}

char Input::ler_tecla() {
    char c = '\0';
    if (read(STDIN_FILENO, &c, 1) > 0) {
        return c;
    }
    return '\0';
}