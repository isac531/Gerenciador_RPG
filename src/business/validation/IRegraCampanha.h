#pragma once

#include "../model/Campanha.h"

// Interface de uma regra de validacao da campanha.
// Cada regra concreta lanca a sua propria CampanhaInvalidaException.
// Recebe a campanha como ela ficaria (ao criar ou depois de editar).
class IRegraCampanha {
public:
    virtual ~IRegraCampanha() = default;

    virtual void validar(const Campanha& campanha) const = 0;
};
