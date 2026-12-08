#include "ListarCampanhasComando.h"

ListarCampanhasComando::ListarCampanhasComando(const ControleCampanha& controle)
    : controle_(controle) {}

std::string ListarCampanhasComando::descricaoFalha() const {
    return "Falha ao listar campanhas";
}

std::vector<Campanha> ListarCampanhasComando::executarComResultado() {
    return controle_.listar();
}
