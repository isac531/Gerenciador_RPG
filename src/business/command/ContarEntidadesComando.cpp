#include "ContarEntidadesComando.h"

ContarEntidadesComando::ContarEntidadesComando(const ControleUsuarios& usuarios,
                                               const ControlePersonagem& personagens,
                                               const ControleCampanha& campanhas)
    : usuarios_(usuarios), personagens_(personagens), campanhas_(campanhas) {}

std::string ContarEntidadesComando::descricaoFalha() const {
    return "Falha ao contar entidades";
}

QuantidadeEntidades ContarEntidadesComando::executarComResultado() {
    QuantidadeEntidades quantidade;
    quantidade.usuarios = usuarios_.quantidade();
    quantidade.personagens = personagens_.quantidade();
    quantidade.campanhas = campanhas_.quantidade();
    return quantidade;
}
