#pragma once

#include "../control/ControleCampanha.h"
#include "../control/ControlePersonagem.h"
#include "../control/ControleUsuarios.h"
#include "../log/ILogger.h"
#include "ComandoComResultado.h"

// Comando do UC04 Excluir conta: exclui o usuario, os personagens dele, as
// campanhas que ele conduz e a participacao dos personagens dele em outras
// campanhas (coordena tres controles). Resultado: false se o ID nao existir.
class ExcluirUsuarioComando : public ComandoComResultado<bool> {
public:
    ExcluirUsuarioComando(ControlePersonagem& personagens, ControleUsuarios& usuarios,
                          ControleCampanha& campanhas, int id, ILogger& logger);

    std::string descricaoFalha() const override;

protected:
    bool executarComResultado() override;

private:
    ControlePersonagem& personagens_;
    ControleUsuarios& usuarios_;
    ControleCampanha& campanhas_;
    int id_;
    ILogger& logger_;
};
