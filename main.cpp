#include <bits/stdc++.h>
#include "include/filosofo.h"
#include "include/garfo.h"

#define N 5

//jeito burro de printar
void print_estado(std::vector<Filosofo>& filosofos , std::vector<std::unique_ptr<Garfo>>& garfos){


//mutex estatico: todas sets que chamarem essa funcao vao usar o mesmo mutex
    static std::mutex mutex;
    std::unique_lock<std::mutex> lck(mutex);

    //jeito burro de printar (to cansado chefe)
    std::cout << (char)filosofos[0].get_estado() << ',' << (char)filosofos[1].get_estado() << ',' << (char)filosofos[2].get_estado() << ',' << (char)filosofos[3].get_estado() << ',' << (char)filosofos[4].get_estado() << ',' <<  (char)garfos[0]->get_estado() << ',' <<  (char)garfos[1]->get_estado() << ',' <<  (char)garfos[2]->get_estado() << ',' <<  (char)garfos[3]->get_estado() << ',' <<  (char)garfos[4]->get_estado(); 
    std::cout << '\n';
}

int main(){

    //print inicial pra garantir a primeira ordem correta
    std::cout << "P,P,P,P,P,L,L,L,L,L" << '\n';

    //vetor de ponteiros para garfos
    std::vector<std::unique_ptr<Garfo>> garfos_vetor;
    garfos_vetor.reserve(N);

    //vetor de filosofos
    std::vector<Filosofo> filosofos_vetor;
    filosofos_vetor.reserve(N);

    //vetor de threads
    std::vector<std::thread> threads_vetor;
    threads_vetor.reserve(N);

    for(int i = 0; i < N; i++){
        //inicializa os garfos dentro do vetor de ponteiros para garfos
        garfos_vetor.push_back(std::make_unique<Garfo>(i, filosofos_vetor, garfos_vetor));
    }

    for(int i =0; i < N; i++){
        //inicializo os filosofos e coloco dentro do vetor de filosofos
        //nao precisaria disso, mas os objetos morreriam fora do escopo
        //e levariam as threads junto
        filosofos_vetor.emplace_back(i, filosofos_vetor, garfos_vetor);
        //inicializo as threads de cada filosofo e mando pra funcao pensando 
        threads_vetor.emplace_back(&Filosofo::pensando, &filosofos_vetor[i]);
    }   
    
    //thread que mantem o codigo vivo ate o control c
    while(true){
        std::this_thread::sleep_for(std::chrono::microseconds(500));
    }

    //depois do control c ele joina as threads
    for(auto& thread : threads_vetor){
        if(thread.joinable()) thread.join();
    }

}