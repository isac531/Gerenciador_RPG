#include "FabricaMemoria.h"

#include "RepositorioAcessoMemoria.h"
#include "RepositorioCampanhaMemoria.h"
#include "RepositorioMemoria.h"
#include "RepositorioPersonagemMemoria.h"

std::unique_ptr<IUsuarioRepositorio> FabricaMemoria::criarRepositorioUsuarios() const {
    return std::make_unique<RepositorioMemoria>();
}

std::unique_ptr<IPersonagemRepositorio> FabricaMemoria::criarRepositorioPersonagens() const {
    return std::make_unique<RepositorioPersonagemMemoria>();
}

std::unique_ptr<IAcessoRepositorio> FabricaMemoria::criarRepositorioAcessos() const {
    return std::make_unique<RepositorioAcessoMemoria>();
}

std::unique_ptr<ICampanhaRepositorio> FabricaMemoria::criarRepositorioCampanhas() const {
    return std::make_unique<RepositorioCampanhaMemoria>();
}

TipoArmazenamento FabricaMemoria::tipo() const {
    return TipoArmazenamento::MEMORIA;
}
