#include "filosofo.h"
#include "garfo.h"

//contrutor do filosofo; como eu passo os vetores por referencia
//eu inicializo as variaveis antes do corpo, pq referencias nao
//podem referenciar nao referenciar algo :(
Filosofo::Filosofo(int id_set, std::vector<Filosofo>& filosos_set, std::vector<std::unique_ptr<Garfo>>& garfos_set) : id(id_set), filosofos(filosos_set), garfos(garfos_set){
    estado = Filosofo::Estado::PENSANDO;
}

//getter do estado
auto Filosofo::get_estado() -> Filosofo::Estado{
    return estado;
}

//declara pro compilador que existe uma funcao fora do escopo da filosofo.cpp
//que tem esse exato nome e recebe esses exatos argumentos
extern void print_estado(std::vector<Filosofo>& filosofos , std::vector<std::unique_ptr<Garfo>>& garfos);

//setter do estado; chama a print estado pra q cada vez q troque o estado printe tbm
auto Filosofo::set_estado(Estado estado_set) ->void{
    estado = estado_set;
    print_estado(filosofos, garfos);
    return;
}

//come e dorme, bahiano nato
auto Filosofo::comer() -> void{

    set_estado(Filosofo::Estado::COMENDO);

    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    return;
}

//faz o jogo de mutexes
auto Filosofo::tentar_comer() -> void{
    
    //descobre qual eh o garfo esquerdo e o direito
    auto garfo_esq = id;
    auto garfo_dir = (id + 1) % 5;

    //cria dois locks, um para o mutex do garfo esquerdo e um para o mutex do garfo direito
    std::unique_lock<std::mutex> lock1(garfos[garfo_esq]->mutex, std::defer_lock);
    std::unique_lock<std::mutex> lock2(garfos[garfo_dir]->mutex, std::defer_lock);

    //espera os dois garfos estarem livres para poder ocupar eles
    //nao possui espera ocupada. Se o 1 esta livre e o dois ocupado
    //ele pega o 1, ve que o 2 ta ocupado, libera o 1, e dorme ate os dois estarem livres
    std::lock(lock1, lock2);

    //seta os garfos para ocupado
    garfos[garfo_esq]->set_estado(Garfo::Estado::OCUPADO);
    garfos[garfo_dir]->set_estado(Garfo::Estado::OCUPADO);

    //come
    comer();

    //depois que come, seta os garfos para livre
    garfos[garfo_esq]->set_estado(Garfo::Estado::LIVRE);
    garfos[garfo_dir]->set_estado(Garfo::Estado::LIVRE);
    return;
}

auto Filosofo::pensando() -> void{
    while(1){
        //30% de chance de ficar com fome; da pra mudar
        if(rand() % 100 <= 30){
            set_estado(Filosofo::Estado::FOME);

            //chama a tenta comer pra fazer o jogo com os mutexes
            tentar_comer();

            set_estado(Filosofo::Estado::PENSANDO);
        }

        //dorme para nao sobrecarregar a CPU e nao printar em massa
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}