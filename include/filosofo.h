#pragma once

#include <bits/stdc++.h>
#include "garfo.h"

class Filosofo{
    public:

    //enum class dos estados
    enum class Estado{
        PENSANDO = 'P',
        FOME = 'F',
        COMENDO = 'C',
    };

    //construtor da classe; preciso da lista de garfos e filosofos para fazer o print no setter
    Filosofo(int id, std::vector<Filosofo>& filosofos_set ,std::vector<std::unique_ptr<Garfo>>& garfos_set);
    auto get_estado() -> Estado;
    auto set_estado(Estado estado_set) -> void;
    auto comer() -> void;
    
    //funcao geral onde as threads sao rodadas; dela as threads podem chamar as outras
    auto pensando() -> void;
    auto tentar_comer() -> void;

    private:

    Estado estado;
    int id;

    //vetor de ponteiros de garfos
    std::vector<std::unique_ptr<Garfo>>& garfos;

    //vetor de filosofos
    std::vector<Filosofo>& filosofos;
};