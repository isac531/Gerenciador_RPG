#include "CriarCampanhaComando.h"

#include <string>
#include <utility>

#include "../exception/Excecoes.h"

CriarCampanhaComando::CriarCampanhaComando(ControleCampanha& controle, Campanha campanha,
                                           ILogger& logger)
    : controle_(controle), campanha_(std::move(campanha)), logger_(logger) {}

std::string CriarCampanhaComando::descricaoFalha() const {
    return "Falha ao criar campanha";
}

int CriarCampanhaComando::executarComResultado() {
    const std::string mestre = std::to_string(campanha_.getIdMestre());
    try {
        const int id = controle_.criar(campanha_);
        logger_.info("Campanha criada: ID " + std::to_string(id) + ", mestre " + mestre);
        return id;
    } catch (const PermissaoNegadaException& e) {
        logger_.aviso("Criacao de campanha recusada (usuario " + mestre + "): " + e.what());
        throw;
    } catch (const CampanhaInvalidaException& e) {
        logger_.aviso("Criacao de campanha recusada (usuario " + mestre + "): " + e.what());
        throw;
    }
}
