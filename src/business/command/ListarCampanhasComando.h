#pragma once

#include <vector>

#include "../control/ControleCampanha.h"
#include "../model/Campanha.h"
#include "ComandoComResultado.h"

// Comando do UC05 Gerenciar campanha, operacao Listar. Resultado: campanhas
// em ordem de ID.
class ListarCampanhasComando : public ComandoComResultado<std::vector<Campanha>> {
public:
    explicit ListarCampanhasComando(const ControleCampanha& controle);

    std::string descricaoFalha() const override;

protected:
    std::vector<Campanha> executarComResultado() override;

private:
    const ControleCampanha& controle_;
};
