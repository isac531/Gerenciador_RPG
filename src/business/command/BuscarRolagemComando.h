#pragma once

#include <optional>

#include "../control/ControleRolagem.h"
#include "../model/Rolagem.h"
#include "ComandoComResultado.h"

// Comando do UC23 Consultar rolagem. Resultado: a rolagem, ou std::nullopt se
// o ID nao existir.
class BuscarRolagemComando : public ComandoComResultado<std::optional<Rolagem>> {
public:
    BuscarRolagemComando(const ControleRolagem& controle, int id, int idUsuario);

    std::string descricaoFalha() const override;

protected:
    std::optional<Rolagem> executarComResultado() override;

private:
    const ControleRolagem& controle_;
    int id_;
    int idUsuario_;
};
