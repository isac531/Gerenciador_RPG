#pragma once

#include "../control/ControleCampanha.h"
#include "../log/ILogger.h"
#include "IComando.h"

// Comando do UC09 Entrar em campanha (fluxo de saida): o personagem deixa a
// campanha e a participacao passa a SAIU. Nao devolve valor; se a saida for
// recusada, executar() lanca a excecao do controle.
class SairDaCampanhaComando : public IComando {
public:
    SairDaCampanhaComando(ControleCampanha& controle, int idUsuario, int idCampanha,
                          int idPersonagem, ILogger& logger);

    void executar() override;
    std::string descricaoFalha() const override;

private:
    ControleCampanha& controle_;
    int idUsuario_;
    int idCampanha_;
    int idPersonagem_;
    ILogger& logger_;
};
