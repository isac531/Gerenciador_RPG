#include "EntrarNaCampanhaComando.h"

#include <string>

#include "../exception/Excecoes.h"

EntrarNaCampanhaComando::EntrarNaCampanhaComando(ControleCampanha& controle, int idCampanha,
                                                 int idJogador, int idPersonagem,
                                                 ILogger& logger)
    : controle_(controle), idCampanha_(idCampanha), idJogador_(idJogador),
      idPersonagem_(idPersonagem), logger_(logger) {}

void EntrarNaCampanhaComando::executar() {
    const std::string campanha = std::to_string(idCampanha_);
    const std::string personagem = std::to_string(idPersonagem_);
    try {
        controle_.entrar(idCampanha_, idJogador_, idPersonagem_);
        logger_.info("Personagem " + personagem + " entrou na campanha " + campanha +
                     " (jogador " + std::to_string(idJogador_) + ")");
    } catch (const PermissaoNegadaException& e) {
        logger_.aviso("Entrada na campanha " + campanha + " recusada: " + e.what());
        throw;
    } catch (const ParticipacaoInvalidaException& e) {
        logger_.aviso("Entrada na campanha " + campanha + " recusada: " + e.what());
        throw;
    }
}

std::string EntrarNaCampanhaComando::descricaoFalha() const {
    return "Falha ao entrar na campanha";
}
