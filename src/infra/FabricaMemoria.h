#pragma once

#include "../business/repository/FabricaRepositorio.h"

// Fabrica concreta (ConcreteFactory): produz repositorios que guardam tudo na RAM.
class FabricaMemoria : public FabricaRepositorio {
public:
    std::unique_ptr<IUsuarioRepositorio> criarRepositorioUsuarios() const override;
    std::unique_ptr<IPersonagemRepositorio> criarRepositorioPersonagens() const override;
    std::unique_ptr<IAcessoRepositorio> criarRepositorioAcessos() const override;
    std::unique_ptr<ICampanhaRepositorio> criarRepositorioCampanhas() const override;
    std::unique_ptr<IRolagemRepositorio> criarRepositorioRolagens() const override;
    TipoArmazenamento tipo() const override;
};
