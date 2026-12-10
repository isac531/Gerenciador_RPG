#include "ControleUsuarios.h"

ControleUsuarios::ControleUsuarios(IUsuarioRepositorio& repositorio,
                                   const PublicadorExclusoes& exclusoes)
    : repositorio_(repositorio), exclusoes_(exclusoes) {}

std::vector<Usuario> ControleUsuarios::listar() const {
    return repositorio_.listarTodos();
}

bool ControleUsuarios::excluirConta(int id) {
    if (!repositorio_.existe(id)) {
        return false;
    }
    // Dependentes primeiro: se a exclusao falhar no meio, o usuario continua
    // existindo e nada fica sem dono.
    exclusoes_.avisarExclusaoUsuario(id);
    return repositorio_.remover(id);
}

std::size_t ControleUsuarios::quantidade() const {
    return repositorio_.quantidade();
}
