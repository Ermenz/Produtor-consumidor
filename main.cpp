#include <iostream>  /* Entrada e saída de dados (cout e endl) */
#include <thread>    /* Criação e execução de threads */
#include <chrono>    /* Controla intervalos de tempo entre operações */

#include "Mutex.h"   /* Classe Mutex criada pelo usuário */

using namespace std;

const int TAM = 5;   // Tamanho máximo do buffer

int buffer[TAM];     // Buffer compartilhado entre produtor e consumidor
int dentro = 0;      // Próxima posição onde o produtor irá inserir um item
int fora = 0;        // Próxima posição onde o consumidor irá retirar um item
int contador = 0;    // Quantidade de itens armazenados no buffer

Mutex mtx;           // Objeto utilizado para a exclusão mútua

// Função da thread produtora
void produtor()
{
    int item = 1;    // Item que será produzido

    while (true)
    {
        mtx.trava(); // Trava o mutex para acessar o buffer

        if (contador < TAM) // Verifica se ainda existe espaço no buffer
        {
            buffer[dentro] = item;

            cout << "Produtor produziu: "
                 << item << endl;

            dentro = (dentro + 1) % TAM; // Avança para a próxima posição de inserção

            contador++; // Incrementa a quantidade de itens no buffer
            item++;     // Prepara o próximo item a ser produzido
        }

        mtx.destrava(); // Libera o mutex para outras threads

        this_thread::sleep_for(
            chrono::seconds(1)); // Espera 1 segundo antes de produzir novamente
    }
}

// Função da thread consumidora
void consumidor()
{
    while (true)
    {
        mtx.trava(); // Trava o mutex para acessar o buffer com segurança

        if (contador > 0) // Verifica se existe item disponível para consumo
        {
            int item = buffer[fora];

            cout << "Consumidor consumiu: "
                 << item << endl;

            fora = (fora + 1) % TAM; // Avança para a próxima posição de retirada

            contador--; // Decrementa a quantidade de itens no buffer
        }

        mtx.destrava(); // Libera o mutex para outras threads

        this_thread::sleep_for(
            chrono::seconds(2)); // Espera 2 segundos antes de consumir novamente
    }
}

int main()
{
    // Criação das threads produtora e consumidora
    thread tProdutor(produtor);
    thread tConsumidor(consumidor);

    // Aguarda as threads terminarem
    tProdutor.join();
    tConsumidor.join();

    return 0;
}