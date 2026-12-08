#include "BuscarCampanhaComando.h"

BuscarCampanhaComando::BuscarCampanhaComando(const ControleCampanha& controle, int id)
    : controle_(controle), id_(id) {}

std::string BuscarCampanhaComando::descricaoFalha() const {
    return "Falha ao buscar campanha";
}

std::optional<Campanha> BuscarCampanhaComando::executarComResultado() {
    return controle_.buscar(id_);
}
