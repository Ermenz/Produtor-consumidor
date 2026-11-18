#include "Mutex.h"

Mutex::Mutex()
{
    bloqueado = false;
}

void Mutex::trava()
{
    while (bloqueado.exchange(true))
    {
        // espera ocupada
    }
}

void Mutex::destrava()
{
    bloqueado.store(false);
}
