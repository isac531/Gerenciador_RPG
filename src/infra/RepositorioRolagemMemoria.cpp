#include "RepositorioRolagemMemoria.h"

int RepositorioRolagemMemoria::adicionar(const Rolagem& rolagem) {
    const int id = estado_.proximoId++;
    estado_.rolagens.emplace(id, rolagem.comId(id));
    return id;
}

std::optional<Rolagem> RepositorioRolagemMemoria::buscar(int id) const {
    const auto encontrada = estado_.rolagens.find(id);
    if (encontrada == estado_.rolagens.end()) {
        return std::nullopt;
    }
    return encontrada->second;
}

std::vector<Rolagem> RepositorioRolagemMemoria::listarPorCampanha(int idCampanha) const {
    std::vector<Rolagem> daCampanha;
    for (const auto& entrada : estado_.rolagens) {
        if (entrada.second.getIdCampanha() == idCampanha) {
            daCampanha.push_back(entrada.second);
        }
    }
    return daCampanha;
}

std::size_t RepositorioRolagemMemoria::removerDaCampanha(int idCampanha) {
    std::size_t removidas = 0;
    for (auto it = estado_.rolagens.begin(); it != estado_.rolagens.end();) {
        if (it->second.getIdCampanha() == idCampanha) {
            it = estado_.rolagens.erase(it);
            ++removidas;
        } else {
            ++it;
        }
    }
    return removidas;
}

std::size_t RepositorioRolagemMemoria::removerDoUsuario(int idUsuario) {
    std::size_t removidas = 0;
    for (auto it = estado_.rolagens.begin(); it != estado_.rolagens.end();) {
        if (it->second.getIdUsuario() == idUsuario) {
            it = estado_.rolagens.erase(it);
            ++removidas;
        } else {
            ++it;
        }
    }
    return removidas;
}

std::size_t RepositorioRolagemMemoria::quantidade() const {
    return estado_.rolagens.size();
}
