#include "bibliotecas.hpp"
#include "patos.hpp"

class GameManager{
private:
    counting_semaphore<3> limitador_pato(3);
    vector<thread> processos;
public:
    GameManager();
    void atualizar_pato(Pato pato);

};