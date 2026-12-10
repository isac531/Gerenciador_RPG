#pragma once

#include <optional>

#include "../control/ControleCampanha.h"
#include "../model/Campanha.h"
#include "ComandoComResultado.h"

// Comando de consulta de uma campanha (usado pelo UC05 para mostrar os dados
// atuais). Resultado: a campanha, ou std::nullopt se o ID nao existir.
class BuscarCampanhaComando : public ComandoComResultado<std::optional<Campanha>> {
public:
    BuscarCampanhaComando(const ControleCampanha& controle, int id);

    std::string descricaoFalha() const override;

protected:
    std::optional<Campanha> executarComResultado() override;

private:
    const ControleCampanha& controle_;
    int id_;
};
