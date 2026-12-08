#pragma once

#include <cstddef>

#include "../control/ControleCampanha.h"
#include "../control/ControlePersonagem.h"
#include "../control/ControleUsuarios.h"
#include "ComandoComResultado.h"

// Quantidade de entidades cadastradas (RF12).
struct QuantidadeEntidades {
    std::size_t usuarios = 0;
    std::size_t personagens = 0;
    std::size_t campanhas = 0;

    std::size_t total() const { return usuarios + personagens + campanhas; }
};

// Comando do UC15 Consultar quantidade de entidades (coordena tres controles).
class ContarEntidadesComando : public ComandoComResultado<QuantidadeEntidades> {
public:
    ContarEntidadesComando(const ControleUsuarios& usuarios, const ControlePersonagem& personagens,
                           const ControleCampanha& campanhas);

    std::string descricaoFalha() const override;

protected:
    QuantidadeEntidades executarComResultado() override;

private:
    const ControleUsuarios& usuarios_;
    const ControlePersonagem& personagens_;
    const ControleCampanha& campanhas_;
};
