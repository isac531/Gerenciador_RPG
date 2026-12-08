#include "Rolagem.h"

#include <numeric>
#include <utility>

#include "ExpressaoRolagem.h"

Rolagem::Rolagem(int idCampanha, int idUsuario, int idPersonagem, DadosRolagem dados,
                 std::vector<int> resultados, std::int64_t dataHora)
    : idCampanha_(idCampanha), idUsuario_(idUsuario), idPersonagem_(idPersonagem),
      dados_(std::move(dados)), resultados_(std::move(resultados)), dataHora_(dataHora) {}

Rolagem Rolagem::comId(int id) const {
    Rolagem copia = *this;
    copia.id_ = id;
    return copia;
}

int Rolagem::getId() const {
    return id_;
}

int Rolagem::getIdCampanha() const {
    return idCampanha_;
}

int Rolagem::getIdUsuario() const {
    return idUsuario_;
}

int Rolagem::getIdPersonagem() const {
    return idPersonagem_;
}

const DadosRolagem& Rolagem::getDados() const {
    return dados_;
}

const std::vector<int>& Rolagem::getResultados() const {
    return resultados_;
}

std::int64_t Rolagem::getDataHora() const {
    return dataHora_;
}

bool Rolagem::foiDoMestre() const {
    return idPersonagem_ == SEM_ID;
}

int Rolagem::soma() const {
    return std::accumulate(resultados_.begin(), resultados_.end(), 0);
}

int Rolagem::total() const {
    return soma() + dados_.modificador;
}

std::string Rolagem::expressao() const {
    return formatarExpressao(dados_);
}
