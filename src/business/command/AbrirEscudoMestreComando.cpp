#include "AbrirEscudoMestreComando.h"

#include <string>

#include "../exception/Excecoes.h"

AbrirEscudoMestreComando::AbrirEscudoMestreComando(const IEscudoMestre& escudo, int idCampanha,
                                                   int idUsuario, ILogger& logger)
    : escudo_(escudo), idCampanha_(idCampanha), idUsuario_(idUsuario), logger_(logger) {}

std::string AbrirEscudoMestreComando::descricaoFalha() const {
    return "Falha ao abrir o escudo do mestre";
}

VisaoEscudo AbrirEscudoMestreComando::executarComResultado() {
    const std::string campanha = std::to_string(idCampanha_);
    try {
        VisaoEscudo visao = escudo_.abrir(idCampanha_, idUsuario_);
        logger_.info("Escudo do mestre aberto: campanha " + campanha);
        return visao;
    } catch (const PermissaoNegadaException& e) {
        logger_.aviso("Escudo da campanha " + campanha + " recusado (usuario " +
                      std::to_string(idUsuario_) + "): " + e.what());
        throw;
    }
}
