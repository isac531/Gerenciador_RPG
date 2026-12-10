#include "ExcluirUsuarioComando.h"

#include <string>

ExcluirUsuarioComando::ExcluirUsuarioComando(ControlePersonagem& personagens,
                                             ControleUsuarios& usuarios,
                                             ControleCampanha& campanhas, ControleRolagem& rolagens,
                                             int id, ILogger& logger)
    : personagens_(personagens), usuarios_(usuarios), campanhas_(campanhas),
      rolagens_(rolagens), id_(id), logger_(logger) {}

std::string ExcluirUsuarioComando::descricaoFalha() const {
    return "Falha ao excluir usuario";
}

bool ExcluirUsuarioComando::executarComResultado() {
    // Dependentes primeiro: se a exclusao falhar no meio, o usuario continua
    // existindo e nenhum personagem, campanha ou rolagem fica sem dono.
    for (const Campanha& campanha : campanhas_.listar()) {
        if (campanha.ehMestre(id_)) {
            rolagens_.excluirDaCampanha(campanha.getId());
        }
    }
    rolagens_.excluirDoUsuario(id_);
    campanhas_.excluirDoMestre(id_);
    for (const Personagem& personagem : personagens_.listar()) {
        if (personagem.getIdDono() == id_) {
            campanhas_.removerPersonagem(personagem.getId());
        }
    }
    personagens_.excluirDoDono(id_);
    const bool excluido = usuarios_.excluirConta(id_);
    if (excluido) {
        logger_.info("Usuario excluido: ID " + std::to_string(id_));
    }
    return excluido;
}
