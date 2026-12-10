#include "ExcluirCampanhaComando.h"

#include <string>

#include "../exception/Excecoes.h"

ExcluirCampanhaComando::ExcluirCampanhaComando(ControleCampanha& controle,
                                               ControleRolagem& rolagens, int idUsuario,
                                               int idCampanha, ILogger& logger)
    : controle_(controle), rolagens_(rolagens), idUsuario_(idUsuario), idCampanha_(idCampanha),
      logger_(logger) {}

std::string ExcluirCampanhaComando::descricaoFalha() const {
    return "Falha ao excluir campanha";
}

bool ExcluirCampanhaComando::executarComResultado() {
    try {
        const bool excluida = controle_.excluir(idUsuario_, idCampanha_);
        if (excluida) {
            rolagens_.excluirDaCampanha(idCampanha_);
            logger_.info("Campanha excluida: ID " + std::to_string(idCampanha_));
        }
        return excluida;
    } catch (const PermissaoNegadaException& e) {
        logger_.aviso("Exclusao de campanha " + std::to_string(idCampanha_) +
                      " recusada (usuario " + std::to_string(idUsuario_) + "): " + e.what());
        throw;
    }
}
