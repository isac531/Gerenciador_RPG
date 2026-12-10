#pragma once

#include <optional>

#include "../model/Campanha.h"
#include "../model/Participacao.h"
#include "../model/Personagem.h"
#include "../model/Usuario.h"

// Pedido que percorre uma cadeia de checagens (Chain of Responsibility,
// ADR-0013): quem quer agir, em qual campanha e, quando for o caso, com qual
// personagem. Cada elo que busca uma entidade guarda-a aqui, para que os
// elos seguintes e o controle nao precisem buscar de novo.
struct PedidoCampanha {
    int idCampanha = SEM_ID;
    int idUsuario = SEM_ID;
    int idPersonagem = SEM_ID;

    // Preenchidos pelos elos ao longo da cadeia.
    std::optional<Campanha> campanha;
    std::optional<Usuario> usuario;
    std::optional<Personagem> personagem;
    // Participacao ativa do usuario na campanha; vazia quando ele e o mestre.
    std::optional<Participacao> participacao;
};
