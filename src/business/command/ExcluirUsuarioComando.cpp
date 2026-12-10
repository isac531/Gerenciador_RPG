#include "ExcluirUsuarioComando.h"

#include <string>

ExcluirUsuarioComando::ExcluirUsuarioComando(ControleUsuarios& usuarios, int id, ILogger& logger)
    : usuarios_(usuarios), id_(id), logger_(logger) {}

std::string ExcluirUsuarioComando::descricaoFalha() const {
    return "Falha ao excluir usuario";
}

bool ExcluirUsuarioComando::executarComResultado() {
    const bool excluido = usuarios_.excluirConta(id_);
    if (excluido) {
        logger_.info("Usuario excluido: ID " + std::to_string(id_));
    }
    return excluido;
}
