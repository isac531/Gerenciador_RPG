#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "../model/Campanha.h"
#include "../model/Personagem.h"

// Ficha completa de um participante, como o mestre a ve no escudo.
struct FichaNoEscudo {
    std::string loginJogador;
    Personagem personagem;
    // Rolagens que o jogador fez nesta campanha.
    std::size_t rolagens = 0;
};

// Escudo do Mestre (UC06, RF26): o que so o mestre da campanha ve. A
// campanha, a ficha completa de cada personagem com participacao ativa e o
// total de rolagens. Montada pelo EscudoMestre e entregue so pelo proxy.
struct VisaoEscudo {
    Campanha campanha;
    std::vector<FichaNoEscudo> fichas;
    std::size_t totalRolagens = 0;
};
