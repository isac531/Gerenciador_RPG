#pragma once

#include <cstdint>

// Situacao do vinculo de um personagem com uma campanha (glossario:
// Participacao). Os valores numericos sao gravados no arquivo binario.
enum class StatusParticipacao : std::uint8_t {
    ATIVA = 1,
    SAIU = 2
};

inline const char* statusParticipacaoParaTexto(StatusParticipacao status) {
    switch (status) {
    case StatusParticipacao::ATIVA:
        return "Ativa";
    case StatusParticipacao::SAIU:
        return "Saiu";
    }
    return "Desconhecido";
}

// Converte o codigo numerico (1 = Ativa, 2 = Saiu).
// Retorna false se o codigo nao corresponder a nenhum status.
inline bool statusParticipacaoDeCodigo(int codigo, StatusParticipacao& status) {
    switch (codigo) {
    case static_cast<int>(StatusParticipacao::ATIVA):
        status = StatusParticipacao::ATIVA;
        return true;
    case static_cast<int>(StatusParticipacao::SAIU):
        status = StatusParticipacao::SAIU;
        return true;
    default:
        return false;
    }
}

// Vinculo entre um personagem e uma campanha, com a data de entrada e o
// status (glossario: Participacao). Objeto de valor: a Campanha guarda a
// lista de participacoes e as substitui por copias.
//
// - idJogador: dono do personagem (o jogador que ocupa a vaga);
// - dataEntrada: segundos desde 01/01/1970 (UTC).
struct Participacao {
    int idPersonagem = 0;
    int idJogador = 0;
    std::int64_t dataEntrada = 0;
    StatusParticipacao status = StatusParticipacao::ATIVA;
};
