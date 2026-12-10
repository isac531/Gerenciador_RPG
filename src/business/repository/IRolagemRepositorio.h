#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "../model/Rolagem.h"

// Contrato de armazenamento do historico de rolagens, no mesmo molde dos
// outros repositorios. Implementacoes em src/infra. A rolagem nao e editada:
// so se guarda, consulta e apaga junto com a campanha ou o autor.
// Implementacoes que acessam disco lancam FalhaArmazenamentoException.
class IRolagemRepositorio {
public:
    virtual ~IRolagemRepositorio() = default;

    // Atribui o proximo ID livre (nunca reaproveitado, ADR-0003), guarda e
    // retorna o ID. O ID que vier na rolagem recebida e ignorado.
    virtual int adicionar(const Rolagem& rolagem) = 0;

    virtual std::optional<Rolagem> buscar(int id) const = 0;

    // Rolagens da campanha, da mais antiga para a mais recente (ordem de ID).
    virtual std::vector<Rolagem> listarPorCampanha(int idCampanha) const = 0;

    // Apaga as rolagens da campanha; retorna quantas foram apagadas.
    virtual std::size_t removerDaCampanha(int idCampanha) = 0;

    // Apaga as rolagens feitas pelo usuario; retorna quantas foram apagadas.
    virtual std::size_t removerDoUsuario(int idUsuario) = 0;

    virtual std::size_t quantidade() const = 0;
};
