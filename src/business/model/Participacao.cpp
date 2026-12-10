#include "Participacao.h"

Participacao::Participacao(int idPersonagem, int idJogador, std::int64_t dataEntrada,
                           StatusParticipacao status)
    : idPersonagem_(idPersonagem), idJogador_(idJogador), dataEntrada_(dataEntrada),
      status_(status) {}

int Participacao::getIdPersonagem() const {
    return idPersonagem_;
}

int Participacao::getIdJogador() const {
    return idJogador_;
}

std::int64_t Participacao::getDataEntrada() const {
    return dataEntrada_;
}

StatusParticipacao Participacao::getStatus() const {
    return status_;
}

bool Participacao::estaAtiva() const {
    return status_ == StatusParticipacao::ATIVA;
}

bool Participacao::ehDoJogador(int idJogador) const {
    return idJogador_ == idJogador;
}

bool Participacao::ehDoPersonagem(int idPersonagem) const {
    return idPersonagem_ == idPersonagem;
}

Participacao Participacao::encerrada() const {
    return Participacao(idPersonagem_, idJogador_, dataEntrada_, StatusParticipacao::SAIU);
}
