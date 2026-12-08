#pragma once

#include "../control/ControleCampanha.h"
#include "../log/ILogger.h"
#include "../model/DadosCampanha.h"
#include "IComando.h"

// Comando do UC05 Gerenciar campanha, operacao Editar. Nao devolve valor: se
// os dados forem invalidos, a campanha nao existir ou o usuario nao for o
// mestre, executar() lanca a excecao do controle.
class EditarCampanhaComando : public IComando {
public:
    EditarCampanhaComando(ControleCampanha& controle, int idUsuario, int idCampanha,
                          DadosCampanha dados, ILogger& logger);

    void executar() override;
    std::string descricaoFalha() const override;

private:
    ControleCampanha& controle_;
    int idUsuario_;
    int idCampanha_;
    DadosCampanha dados_;
    ILogger& logger_;
};
