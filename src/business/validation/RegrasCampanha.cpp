#include "RegrasCampanha.h"

#include <algorithm>
#include <cctype>
#include <string>

#include "../exception/Excecoes.h"

namespace {

bool estaEntre(int valor, int minimo, int maximo) {
    return valor >= minimo && valor <= maximo;
}

}  // namespace

void NomeCampanhaRegra::validar(const Campanha& campanha) const {
    const std::string& nome = campanha.getNome();
    const bool vazio = std::all_of(nome.begin(), nome.end(), [](unsigned char c) {
        return std::isspace(c) != 0;
    });
    if (vazio || nome.size() > TAMANHO_MAXIMO_NOME_CAMPANHA) {
        throw NomeCampanhaInvalidoException();
    }
}

void DescricaoCampanhaRegra::validar(const Campanha& campanha) const {
    if (campanha.getDescricao().size() > TAMANHO_MAXIMO_DESCRICAO_CAMPANHA) {
        throw DescricaoCampanhaInvalidaException();
    }
}

void LimiteJogadoresRegra::validar(const Campanha& campanha) const {
    if (!estaEntre(campanha.getLimiteJogadores(), LIMITE_JOGADORES_MINIMO,
                   LIMITE_JOGADORES_MAXIMO)) {
        throw LimiteJogadoresInvalidoException();
    }
}

void LimiteNaoMenorQueParticipantesRegra::validar(const Campanha& campanha) const {
    const int limite = campanha.getLimiteJogadores();
    if (limite > 0 && campanha.quantidadeJogadoresAtivos() > static_cast<std::size_t>(limite)) {
        throw LimiteMenorQueParticipantesException();
    }
}

NomeCampanhaUnicoRegra::NomeCampanhaUnicoRegra(const ICampanhaRepositorio& repositorio)
    : repositorio_(repositorio) {}

void NomeCampanhaUnicoRegra::validar(const Campanha& campanha) const {
    for (const Campanha& existente : repositorio_.listarPorMestre(campanha.getIdMestre())) {
        if (existente.getId() != campanha.getId() && existente.getNome() == campanha.getNome()) {
            throw NomeCampanhaEmUsoException();
        }
    }
}
