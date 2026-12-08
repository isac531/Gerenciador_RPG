#include "FabricaArquivoBinario.h"

#include <utility>

#include "RepositorioAcessoArquivoBinario.h"
#include "RepositorioArquivoBinario.h"
#include "RepositorioCampanhaArquivoBinario.h"
#include "RepositorioRolagemArquivoBinario.h"
#include "RepositorioPersonagemArquivoBinario.h"

FabricaArquivoBinario::FabricaArquivoBinario(std::string caminhoUsuarios,
                                             std::string caminhoPersonagens,
                                             std::string caminhoAcessos,
                                             std::string caminhoCampanhas,
                                             std::string caminhoRolagens)
    : caminhoUsuarios_(std::move(caminhoUsuarios)),
      caminhoPersonagens_(std::move(caminhoPersonagens)),
      caminhoAcessos_(std::move(caminhoAcessos)),
      caminhoCampanhas_(std::move(caminhoCampanhas)),
      caminhoRolagens_(std::move(caminhoRolagens)) {}

std::unique_ptr<IUsuarioRepositorio> FabricaArquivoBinario::criarRepositorioUsuarios() const {
    return std::make_unique<RepositorioArquivoBinario>(caminhoUsuarios_);
}

std::unique_ptr<IPersonagemRepositorio> FabricaArquivoBinario::criarRepositorioPersonagens() const {
    return std::make_unique<RepositorioPersonagemArquivoBinario>(caminhoPersonagens_);
}

std::unique_ptr<IAcessoRepositorio> FabricaArquivoBinario::criarRepositorioAcessos() const {
    return std::make_unique<RepositorioAcessoArquivoBinario>(caminhoAcessos_);
}

std::unique_ptr<ICampanhaRepositorio> FabricaArquivoBinario::criarRepositorioCampanhas() const {
    return std::make_unique<RepositorioCampanhaArquivoBinario>(caminhoCampanhas_);
}

std::unique_ptr<IRolagemRepositorio> FabricaArquivoBinario::criarRepositorioRolagens() const {
    return std::make_unique<RepositorioRolagemArquivoBinario>(caminhoRolagens_);
}

TipoArmazenamento FabricaArquivoBinario::tipo() const {
    return TipoArmazenamento::ARQUIVO_BINARIO;
}
