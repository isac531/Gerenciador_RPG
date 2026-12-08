#include "RealizarRolagemComando.h"

#include <utility>

#include "../exception/Excecoes.h"

RealizarRolagemComando::RealizarRolagemComando(ControleRolagem& controle, int idCampanha,
                                               int idUsuario, std::string expressao,
                                               std::string motivo, ILogger& logger)
    : controle_(controle), idCampanha_(idCampanha), idUsuario_(idUsuario),
      expressao_(std::move(expressao)), motivo_(std::move(motivo)), logger_(logger) {}

std::string RealizarRolagemComando::descricaoFalha() const {
    return "Falha ao realizar rolagem";
}

Rolagem RealizarRolagemComando::executarComResultado() {
    const std::string campanha = std::to_string(idCampanha_);
    const std::string usuario = std::to_string(idUsuario_);
    try {
        const Rolagem rolagem = controle_.rolar(idCampanha_, idUsuario_, expressao_, motivo_);
        logger_.info("Rolagem realizada: ID " + std::to_string(rolagem.getId()) + ", campanha " +
                     campanha + ", usuario " + usuario + ", " + rolagem.expressao() + " = " +
                     std::to_string(rolagem.total()));
        return rolagem;
    } catch (const PermissaoNegadaException& e) {
        logger_.aviso("Rolagem na campanha " + campanha + " recusada (usuario " + usuario +
                      "): " + e.what());
        throw;
    } catch (const RolagemInvalidaException& e) {
        logger_.aviso("Rolagem na campanha " + campanha + " recusada: " + e.what());
        throw;
    }
}
