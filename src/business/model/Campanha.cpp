#include "Campanha.h"

#include <algorithm>
#include <utility>

namespace {

bool estaAtiva(const Participacao& participacao) {
    return participacao.status == StatusParticipacao::ATIVA;
}

}  // namespace

Campanha::Campanha(int idMestre, DadosCampanha dados)
    : Campanha(SEM_ID, idMestre, std::move(dados)) {}

Campanha::Campanha(int id, int idMestre, DadosCampanha dados)
    : id_(id), idMestre_(idMestre), dados_(std::move(dados)) {}

Campanha Campanha::comId(int id) const {
    Campanha copia = *this;
    copia.id_ = id;
    return copia;
}

Campanha Campanha::comDados(DadosCampanha dados) const {
    Campanha copia = *this;
    copia.dados_ = std::move(dados);
    return copia;
}

Campanha Campanha::comParticipacoes(std::vector<Participacao> participacoes) const {
    Campanha copia = *this;
    copia.participacoes_ = std::move(participacoes);
    return copia;
}

Campanha Campanha::comParticipacao(const Participacao& participacao) const {
    Campanha copia = *this;
    copia.participacoes_.push_back(participacao);
    return copia;
}

Campanha Campanha::comSaidaDoPersonagem(int idPersonagem) const {
    Campanha copia = *this;
    for (Participacao& participacao : copia.participacoes_) {
        if (participacao.idPersonagem == idPersonagem && estaAtiva(participacao)) {
            participacao.status = StatusParticipacao::SAIU;
        }
    }
    return copia;
}

Campanha Campanha::semParticipacoesDoPersonagem(int idPersonagem) const {
    Campanha copia = *this;
    copia.participacoes_.erase(
        std::remove_if(copia.participacoes_.begin(), copia.participacoes_.end(),
                       [idPersonagem](const Participacao& participacao) {
                           return participacao.idPersonagem == idPersonagem;
                       }),
        copia.participacoes_.end());
    return copia;
}

int Campanha::getId() const {
    return id_;
}

int Campanha::getIdMestre() const {
    return idMestre_;
}

const DadosCampanha& Campanha::getDados() const {
    return dados_;
}

const std::string& Campanha::getNome() const {
    return dados_.nome;
}

const std::string& Campanha::getDescricao() const {
    return dados_.descricao;
}

int Campanha::getLimiteJogadores() const {
    return dados_.limiteJogadores;
}

StatusCampanha Campanha::getStatus() const {
    return dados_.status;
}

const std::vector<Participacao>& Campanha::getParticipacoes() const {
    return participacoes_;
}

std::size_t Campanha::quantidadeJogadoresAtivos() const {
    return static_cast<std::size_t>(
        std::count_if(participacoes_.begin(), participacoes_.end(), estaAtiva));
}

bool Campanha::jogadorParticipa(int idJogador) const {
    return std::any_of(participacoes_.begin(), participacoes_.end(),
                       [idJogador](const Participacao& participacao) {
                           return estaAtiva(participacao) && participacao.idJogador == idJogador;
                       });
}

bool Campanha::personagemParticipa(int idPersonagem) const {
    return std::any_of(participacoes_.begin(), participacoes_.end(),
                       [idPersonagem](const Participacao& participacao) {
                           return estaAtiva(participacao) &&
                                  participacao.idPersonagem == idPersonagem;
                       });
}

bool Campanha::estaCheia() const {
    if (dados_.limiteJogadores <= 0) {
        return true;
    }
    return quantidadeJogadoresAtivos() >= static_cast<std::size_t>(dados_.limiteJogadores);
}
