#pragma once

#include <random>

#include "ISorteador.h"

// Sorteador do sistema: gerador Mersenne Twister (std::mt19937) iniciado com
// uma semente de std::random_device, com distribuicao uniforme.
class SorteadorPadrao : public ISorteador {
public:
    SorteadorPadrao();

    // Semente fixa: sempre a mesma sequencia (uso em testes e depuracao).
    explicit SorteadorPadrao(unsigned int semente);

    int sortear(int minimo, int maximo) override;

private:
    std::mt19937 gerador_;
};
