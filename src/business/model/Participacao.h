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
// status (glossario: Participacao). Imutavel: cada mudanca gera uma copia.
//
// A Participacao nao tem ID nem repositorio proprio: a Campanha a guarda na
// lista de participacoes (ADR-0010), e a Rolagem a referencia pelos IDs da
// campanha, do jogador e do personagem (ADR-0011).
//
// - idJogador: dono do personagem (o jogador que ocupa a vaga);
// - dataEntrada: segundos desde 01/01/1970 (UTC).
class Participacao {
public:
    Participacao() = default;
    Participacao(int idPersonagem, int idJogador, std::int64_t dataEntrada,
                 StatusParticipacao status = StatusParticipacao::ATIVA);

    int getIdPersonagem() const;
    int getIdJogador() const;
    std::int64_t getDataEntrada() const;
    StatusParticipacao getStatus() const;

    // ATIVA: o personagem ocupa uma vaga e o jogador pode rolar dados na campanha.
    bool estaAtiva() const;
    bool ehDoJogador(int idJogador) const;
    bool ehDoPersonagem(int idPersonagem) const;

    // Copia com o status SAIU (o historico da participacao e mantido).
    Participacao encerrada() const;

private:
    int idPersonagem_ = 0;
    int idJogador_ = 0;
    std::int64_t dataEntrada_ = 0;
    StatusParticipacao status_ = StatusParticipacao::ATIVA;
};
