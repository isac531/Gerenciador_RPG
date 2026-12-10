#pragma once

#include <cstddef>

#include "../control/ControleCampanha.h"
#include "../control/ControlePersonagem.h"
#include "../control/ControleRolagem.h"
#include "../control/ControleUsuarios.h"
#include "ComandoComResultado.h"

// Quantidade de entidades cadastradas (RF12).
struct QuantidadeEntidades {
    std::size_t usuarios = 0;
    std::size_t personagens = 0;
    std::size_t campanhas = 0;
    std::size_t rolagens = 0;

    std::size_t total() const { return usuarios + personagens + campanhas + rolagens; }
};

// Comando do UC15 Consultar quantidade de entidades (coordena quatro controles).
class ContarEntidadesComando : public ComandoComResultado<QuantidadeEntidades> {
public:
    ContarEntidadesComando(const ControleUsuarios& usuarios, const ControlePersonagem& personagens,
                           const ControleCampanha& campanhas, const ControleRolagem& rolagens);

    std::string descricaoFalha() const override;

protected:
    QuantidadeEntidades executarComResultado() override;

private:
    const ControleUsuarios& usuarios_;
    const ControlePersonagem& personagens_;
    const ControleCampanha& campanhas_;
    const ControleRolagem& rolagens_;
};
