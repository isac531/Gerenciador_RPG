#pragma once

#include "../control/ControleUsuarios.h"
#include "../log/ILogger.h"
#include "ComandoComResultado.h"

// Comando do UC04 Excluir conta. Os dependentes do usuario (personagens,
// campanhas que ele conduz, rolagens e participacoes) sao apagados pelos
// observadores avisados pelo ControleUsuarios (Observer, ADR-0012); o
// comando nao conhece nenhum deles. Resultado: false se o ID nao existir.
class ExcluirUsuarioComando : public ComandoComResultado<bool> {
public:
    ExcluirUsuarioComando(ControleUsuarios& usuarios, int id, ILogger& logger);

    std::string descricaoFalha() const override;

protected:
    bool executarComResultado() override;

private:
    ControleUsuarios& usuarios_;
    int id_;
    ILogger& logger_;
};
