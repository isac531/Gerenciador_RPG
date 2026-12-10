#include "EditarCampanhaComando.h"

#include <string>
#include <utility>

#include "../exception/Excecoes.h"

EditarCampanhaComando::EditarCampanhaComando(ControleCampanha& controle, int idUsuario,
                                             int idCampanha, DadosCampanha dados, ILogger& logger)
    : controle_(controle), idUsuario_(idUsuario), idCampanha_(idCampanha),
      dados_(std::move(dados)), logger_(logger) {}

void EditarCampanhaComando::executar() {
    const std::string campanha = std::to_string(idCampanha_);
    try {
        controle_.editar(idUsuario_, idCampanha_, dados_);
        logger_.info("Campanha editada: ID " + campanha);
    } catch (const PermissaoNegadaException& e) {
        logger_.aviso("Edicao de campanha " + campanha + " recusada (usuario " +
                      std::to_string(idUsuario_) + "): " + e.what());
        throw;
    } catch (const CampanhaInvalidaException& e) {
        logger_.aviso("Edicao de campanha " + campanha + " recusada: " + e.what());
        throw;
    }
}

std::string EditarCampanhaComando::descricaoFalha() const {
    return "Falha ao editar campanha";
}
