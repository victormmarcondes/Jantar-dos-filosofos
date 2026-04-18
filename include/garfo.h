#pragma once

#include <bits/stdc++.h>

//apenas declara ao compilador que existe uma classe filosofo, mas nao tenta redeclarar nada
class Filosofo;

class Garfo{
    public:

    //enum class dos estados do garfo
    enum class Estado{
        LIVRE = 'L',
        OCUPADO = 'O',
    };

    //construtor do garfo; preciso dos vetores de garfos e filosofos pra passar pro printador no setter
    Garfo(int id, std::vector<Filosofo>& filosofos_set ,std::vector<std::unique_ptr<Garfo>>& garfos_set);

    //mutex do garfo; cada garfo tem seu proprio mutex
    std::mutex mutex;

    //getter e setter
    auto get_estado() -> Estado;
    auto set_estado(Estado estado_set) -> void;

    private:
    Estado estado;
    int id;

    //vetor de ponteiros de garfos e vetor de filosofos, para passar pro printador
    std::vector<std::unique_ptr<Garfo>>& garfos;
    std::vector<Filosofo>& filosofos;

};