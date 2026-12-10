#pragma once

#include <cstddef>
#include <vector>

#include "../model/Usuario.h"
#include "../observer/PublicadorExclusoes.h"
#include "../repository/IUsuarioRepositorio.h"

// Controle dos casos de uso UC03 Listar usuarios e UC04 Excluir conta.
class ControleUsuarios {
public:
    // `exclusoes` avisa os dependentes antes de remover o usuario (ADR-0012).
    ControleUsuarios(IUsuarioRepositorio& repositorio, const PublicadorExclusoes& exclusoes);

    // Usuarios cadastrados em ordem crescente de ID.
    std::vector<Usuario> listar() const;

    // Avisa os observadores (que apagam os personagens, as campanhas e as
    // rolagens do usuario) e depois remove o usuario. Retorna false se o ID
    // nao existir, sem avisar ninguem. Pode lancar FalhaArmazenamentoException.
    bool excluirConta(int id);

    std::size_t quantidade() const;

private:
    IUsuarioRepositorio& repositorio_;
    const PublicadorExclusoes& exclusoes_;
};
