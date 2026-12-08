#include "ListarRolagensComando.h"

ListarRolagensComando::ListarRolagensComando(const ControleRolagem& controle, int idCampanha,
                                             int idUsuario)
    : controle_(controle), idCampanha_(idCampanha), idUsuario_(idUsuario) {}

std::string ListarRolagensComando::descricaoFalha() const {
    return "Falha ao listar rolagens";
}

std::vector<Rolagem> ListarRolagensComando::executarComResultado() {
    return controle_.listarDaCampanha(idCampanha_, idUsuario_);
}
