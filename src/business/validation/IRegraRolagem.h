#pragma once

#include "../model/DadosRolagem.h"

// Interface de uma regra de validacao do pedido de rolagem (antes do
// sorteio). Cada regra concreta lanca a sua propria RolagemInvalidaException.
class IRegraRolagem {
public:
    virtual ~IRegraRolagem() = default;

    virtual void validar(const DadosRolagem& dados) const = 0;
};
