#include "../include/garfo.h"

//recebe os vetores de garfos e de filosofos.
//expliquei melhor no construtor do filosofo.cpp
Garfo::Garfo(int id_set, std::vector<Filosofo>& filosos_set, std::vector<std::unique_ptr<Garfo>>& garfos_set) : id(id_set), filosofos(filosos_set), garfos(garfos_set){
    estado = Garfo::Estado::LIVRE;
}

//expliquei no filosofo.cpp
extern void print_estado(std::vector<Filosofo>& filosofos , std::vector<std::unique_ptr<Garfo>>& garfos);

auto Garfo::get_estado() -> Garfo::Estado{
    return estado;
}

//sempre que seta estado printa
auto Garfo::set_estado(Garfo::Estado estado_set) -> void{
    estado = estado_set;
    print_estado(filosofos, garfos);
    return;

}