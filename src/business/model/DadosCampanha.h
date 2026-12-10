#pragma once

#include <string>

#include "StatusCampanha.h"

// Dados editaveis de uma campanha (glossario: Campanha). Agrupa o que a
// interface le e o que a edicao substitui, no mesmo molde da Ficha do
// personagem. O ID, o mestre e as participacoes nao fazem parte dos dados.
//
// A descricao guarda o cenario e a historia da campanha. O sistema de regras
// e sempre D&D 5e (visao, escopo negativo), por isso nao ha campo para ele.
struct DadosCampanha {
    std::string nome;
    std::string descricao;
    int limiteJogadores = 5;
    StatusCampanha status = StatusCampanha::ATIVA;
};
