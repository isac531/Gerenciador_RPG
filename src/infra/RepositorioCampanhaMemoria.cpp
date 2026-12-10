#include "RepositorioCampanhaMemoria.h"

int RepositorioCampanhaMemoria::adicionar(const Campanha& campanha) {
    const int id = estado_.proximoId++;
    estado_.campanhas.emplace(id, campanha.comId(id));
    return id;
}

bool RepositorioCampanhaMemoria::atualizar(const Campanha& campanha) {
    const auto encontrada = estado_.campanhas.find(campanha.getId());
    if (encontrada == estado_.campanhas.end()) {
        return false;
    }
    encontrada->second = campanha;
    return true;
}

bool RepositorioCampanhaMemoria::remover(int id) {
    return estado_.campanhas.erase(id) > 0;
}

std::optional<Campanha> RepositorioCampanhaMemoria::buscar(int id) const {
    const auto encontrada = estado_.campanhas.find(id);
    if (encontrada == estado_.campanhas.end()) {
        return std::nullopt;
    }
    return encontrada->second;
}

std::vector<Campanha> RepositorioCampanhaMemoria::listarTodos() const {
    std::vector<Campanha> todas;
    todas.reserve(estado_.campanhas.size());
    for (const auto& entrada : estado_.campanhas) {
        todas.push_back(entrada.second);
    }
    return todas;
}

std::vector<Campanha> RepositorioCampanhaMemoria::listarPorMestre(int idMestre) const {
    std::vector<Campanha> doMestre;
    for (const auto& entrada : estado_.campanhas) {
        if (entrada.second.getIdMestre() == idMestre) {
            doMestre.push_back(entrada.second);
        }
    }
    return doMestre;
}

std::size_t RepositorioCampanhaMemoria::quantidade() const {
    return estado_.campanhas.size();
}
