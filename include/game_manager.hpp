#include "bibliotecas.hpp"
#include "patos.hpp"
#include "interface_grafica.hpp"

using Clock = std::chrono::steady_clock;
using time_point = std::chrono::time_point<Clock>;

class GameManager{
private:
    counting_semaphore<3> limitador_pato{3};
    vector<thread> processos;
    binary_semaphore mutex_patos{1}; // garante que somente um processo mexa no vetor de patos por vez
    Tela tela;
    
public:
    vector <Pato> patos;
    time_point tick_inicio;
    bool jogo_rodando;
    GameManager();
    ~GameManager();

    void renderizar_tela();
    void atualizar_patos();
    void gerar_patos();

};