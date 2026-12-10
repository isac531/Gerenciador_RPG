#include "SairDaCampanhaComando.h"

#include <string>

#include "../exception/Excecoes.h"

SairDaCampanhaComando::SairDaCampanhaComando(ControleCampanha& controle, int idUsuario,
                                             int idCampanha, int idPersonagem, ILogger& logger)
    : controle_(controle), idUsuario_(idUsuario), idCampanha_(idCampanha),
      idPersonagem_(idPersonagem), logger_(logger) {}

void SairDaCampanhaComando::executar() {
    const std::string campanha = std::to_string(idCampanha_);
    try {
        controle_.sair(idUsuario_, idCampanha_, idPersonagem_);
        logger_.info("Personagem " + std::to_string(idPersonagem_) + " saiu da campanha " +
                     campanha);
    } catch (const PermissaoNegadaException& e) {
        logger_.aviso("Saida da campanha " + campanha + " recusada (usuario " +
                      std::to_string(idUsuario_) + "): " + e.what());
        throw;
    }
}

std::string SairDaCampanhaComando::descricaoFalha() const {
    return "Falha ao sair da campanha";
}
