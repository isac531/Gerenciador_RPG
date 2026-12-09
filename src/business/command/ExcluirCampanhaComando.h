#pragma once

#include "../control/ControleCampanha.h"
#include "../log/ILogger.h"
#include "ComandoComResultado.h"

// Comando do UC20 Excluir campanha. O historico de rolagens dela e apagado
// pelo observador avisado pelo ControleCampanha (Observer, ADR-0012).
// Resultado: false se o ID nao existir.
class ExcluirCampanhaComando : public ComandoComResultado<bool> {
public:
    ExcluirCampanhaComando(ControleCampanha& controle, int idUsuario, int idCampanha,
                           ILogger& logger);

    std::string descricaoFalha() const override;

protected:
    bool executarComResultado() override;

private:
    ControleCampanha& controle_;
    int idUsuario_;
    int idCampanha_;
    ILogger& logger_;
};
