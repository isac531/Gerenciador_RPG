#pragma once

#include "../control/ControleCampanha.h"
#include "../control/ControlePersonagem.h"
#include "../log/ILogger.h"
#include "ComandoComResultado.h"

// Comando do UC14 Excluir personagem: exclui o personagem e tira a participacao
// dele das campanhas (coordena dois controles). Resultado: false se o ID nao
// existir.
class ExcluirPersonagemComando : public ComandoComResultado<bool> {
public:
    ExcluirPersonagemComando(ControlePersonagem& controle, ControleCampanha& campanhas, int id,
                             ILogger& logger);

    std::string descricaoFalha() const override;

protected:
    bool executarComResultado() override;

private:
    ControlePersonagem& controle_;
    ControleCampanha& campanhas_;
    int id_;
    ILogger& logger_;
};
