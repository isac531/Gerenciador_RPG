#pragma once

#include <vector>

#include "../control/ControleRolagem.h"
#include "../model/Rolagem.h"
#include "ComandoComResultado.h"

// Comando do UC22 Listar rolagens da campanha. Resultado: o historico, da
// rolagem mais antiga para a mais recente.
class ListarRolagensComando : public ComandoComResultado<std::vector<Rolagem>> {
public:
    ListarRolagensComando(const ControleRolagem& controle, int idCampanha, int idUsuario);

    std::string descricaoFalha() const override;

protected:
    std::vector<Rolagem> executarComResultado() override;

private:
    const ControleRolagem& controle_;
    int idCampanha_;
    int idUsuario_;
};
