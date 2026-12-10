#pragma once

#include <map>

#include "../business/repository/IRolagemRepositorio.h"

// Guarda o historico de rolagens apenas na RAM; os dados se perdem ao sair.
class RepositorioRolagemMemoria : public IRolagemRepositorio {
public:
    int adicionar(const Rolagem& rolagem) override;
    std::optional<Rolagem> buscar(int id) const override;
    std::vector<Rolagem> listarPorCampanha(int idCampanha) const override;
    std::size_t removerDaCampanha(int idCampanha) override;
    std::size_t removerDoUsuario(int idUsuario) override;
    std::size_t quantidade() const override;

protected:
    // Estado completo, usado pela versao em arquivo para carregar os dados
    // e para desfazer uma alteracao quando a gravacao falha.
    struct Estado {
        std::map<int, Rolagem> rolagens;
        int proximoId = 1;
    };

    Estado estado_;
};
