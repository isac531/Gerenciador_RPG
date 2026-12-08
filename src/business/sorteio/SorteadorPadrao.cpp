#include "SorteadorPadrao.h"

SorteadorPadrao::SorteadorPadrao() : gerador_(std::random_device{}()) {}

SorteadorPadrao::SorteadorPadrao(unsigned int semente) : gerador_(semente) {}

int SorteadorPadrao::sortear(int minimo, int maximo) {
    std::uniform_int_distribution<int> distribuicao(minimo, maximo);
    return distribuicao(gerador_);
}
