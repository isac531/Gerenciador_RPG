#pragma once

#include "../control/ControleCampanha.h"
#include "../log/ILogger.h"
#include "../model/Campanha.h"
#include "ComandoComResultado.h"

// Comando do UC05 Gerenciar campanha, operacao Criar. Resultado: o ID gerado.
class CriarCampanhaComando : public ComandoComResultado<int> {
public:
    CriarCampanhaComando(ControleCampanha& controle, Campanha campanha, ILogger& logger);

    std::string descricaoFalha() const override;

protected:
    int executarComResultado() override;

private:
    ControleCampanha& controle_;
    Campanha campanha_;
    ILogger& logger_;
};
