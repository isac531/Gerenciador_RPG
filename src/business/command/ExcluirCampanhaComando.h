#pragma once

#include "../control/ControleCampanha.h"
#include "../control/ControleRolagem.h"
#include "../log/ILogger.h"
#include "ComandoComResultado.h"

// Comando do UC20 Excluir campanha: exclui a campanha e o historico de
// rolagens dela (coordena dois controles). Resultado: false se o ID nao
// existir.
class ExcluirCampanhaComando : public ComandoComResultado<bool> {
public:
    ExcluirCampanhaComando(ControleCampanha& controle, ControleRolagem& rolagens, int idUsuario,
                           int idCampanha, ILogger& logger);

    std::string descricaoFalha() const override;

protected:
    bool executarComResultado() override;

private:
    ControleCampanha& controle_;
    ControleRolagem& rolagens_;
    int idUsuario_;
    int idCampanha_;
    ILogger& logger_;
};
