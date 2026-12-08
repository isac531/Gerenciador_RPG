#pragma once

#include <map>

#include "../business/repository/ICampanhaRepositorio.h"

// Guarda as campanhas apenas na RAM; os dados se perdem ao sair.
class RepositorioCampanhaMemoria : public ICampanhaRepositorio {
public:
    int adicionar(const Campanha& campanha) override;
    bool atualizar(const Campanha& campanha) override;
    bool remover(int id) override;
    std::optional<Campanha> buscar(int id) const override;
    std::vector<Campanha> listarTodos() const override;
    std::vector<Campanha> listarPorMestre(int idMestre) const override;
    std::size_t quantidade() const override;

protected:
    // Estado completo, usado pela versao em arquivo para carregar os dados
    // e para desfazer uma alteracao quando a gravacao falha.
    struct Estado {
        std::map<int, Campanha> campanhas;
        int proximoId = 1;
    };

    Estado estado_;
};
