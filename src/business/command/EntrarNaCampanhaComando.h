#pragma once

#include "../control/ControleCampanha.h"
#include "../log/ILogger.h"
#include "IComando.h"

// Comando dos UC09 Entrar em campanha e UC10 Associar personagem: o jogador
// entra na campanha com um personagem dele. Nao devolve valor; se a entrada
// for recusada, executar() lanca a excecao do controle.
class EntrarNaCampanhaComando : public IComando {
public:
    EntrarNaCampanhaComando(ControleCampanha& controle, int idCampanha, int idJogador,
                            int idPersonagem, ILogger& logger);

    void executar() override;
    std::string descricaoFalha() const override;

private:
    ControleCampanha& controle_;
    int idCampanha_;
    int idJogador_;
    int idPersonagem_;
    ILogger& logger_;
};
