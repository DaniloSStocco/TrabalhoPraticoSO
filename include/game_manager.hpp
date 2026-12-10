#include "bibliotecas.hpp"
#include "patos.hpp"
#include "interface_grafica.hpp"
#include "arma.hpp"
#include "input.hpp"
#include "estatistica.hpp"

class GameManager{
private:
    Arma arma;
    counting_semaphore<50> limitador_pato{3}; //limite maior para quando quisermos aumentar o numero maximo
    vector<thread> processos;
    binary_semaphore mutex_patos{1}; // garante que somente um processo mexa no vetor de patos por vez
    binary_semaphore mutex_estat{1};
    Tela tela;
    Input input;
    
public:
    vector <Pato> patos;
    Estatistica estat;
    GameManager();
    ~GameManager();

    bool esta_rodando();
    void renderizar_tela();
    void atualizar_patos();
    void gerar_patos();
    void atirar();
    void receber_entrada();
    void passar_rodada();
    string get_mensagem_final();
};