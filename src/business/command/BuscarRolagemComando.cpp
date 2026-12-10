#include "BuscarRolagemComando.h"

BuscarRolagemComando::BuscarRolagemComando(const ControleRolagem& controle, int id, int idUsuario)
    : controle_(controle), id_(id), idUsuario_(idUsuario) {}

std::string BuscarRolagemComando::descricaoFalha() const {
    return "Falha ao buscar rolagem";
}

std::optional<Rolagem> BuscarRolagemComando::executarComResultado() {
    return controle_.buscar(id_, idUsuario_);
}
