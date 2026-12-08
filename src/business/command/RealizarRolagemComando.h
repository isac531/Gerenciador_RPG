#pragma once

#include <string>

#include "../control/ControleRolagem.h"
#include "../log/ILogger.h"
#include "../model/Rolagem.h"
#include "ComandoComResultado.h"

// Comando do UC08 Fazer rolagem. Resultado: a rolagem guardada, com o ID, os
// valores sorteados e o total.
class RealizarRolagemComando : public ComandoComResultado<Rolagem> {
public:
    RealizarRolagemComando(ControleRolagem& controle, int idCampanha, int idUsuario,
                           std::string expressao, std::string motivo, ILogger& logger);

    std::string descricaoFalha() const override;

protected:
    Rolagem executarComResultado() override;

private:
    ControleRolagem& controle_;
    int idCampanha_;
    int idUsuario_;
    std::string expressao_;
    std::string motivo_;
    ILogger& logger_;
};
