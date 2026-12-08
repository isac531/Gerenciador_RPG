#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "../model/Campanha.h"

// Contrato de armazenamento de campanhas (com as participacoes de cada uma),
// no mesmo molde de IPersonagemRepositorio. Implementacoes em src/infra.
// Implementacoes que acessam disco lancam FalhaArmazenamentoException.
class ICampanhaRepositorio {
public:
    virtual ~ICampanhaRepositorio() = default;

    // Atribui o proximo ID livre (nunca reaproveitado, ADR-0003), guarda e
    // retorna o ID. O ID que vier na campanha recebida e ignorado.
    virtual int adicionar(const Campanha& campanha) = 0;

    // Substitui a campanha de mesmo ID (dados e participacoes). Retorna
    // false se o ID nao existir.
    virtual bool atualizar(const Campanha& campanha) = 0;

    // Retorna false se o ID nao existir.
    virtual bool remover(int id) = 0;

    virtual std::optional<Campanha> buscar(int id) const = 0;

    // Campanhas em ordem crescente de ID.
    virtual std::vector<Campanha> listarTodos() const = 0;

    // Campanhas do mestre, em ordem crescente de ID.
    virtual std::vector<Campanha> listarPorMestre(int idMestre) const = 0;

    virtual std::size_t quantidade() const = 0;
};
