#include "CadeiasChecagem.h"

#include "ChecagensCampanha.h"

namespace CadeiasChecagem {

std::unique_ptr<ChecagemCampanha> entrarNaCampanha(const ICampanhaRepositorio& campanhas,
                                                   const IUsuarioRepositorio& usuarios,
                                                   const IPersonagemRepositorio& personagens) {
    auto cadeia = std::make_unique<CampanhaExisteChecagem>(campanhas);
    cadeia
        ->encadear(std::make_unique<UsuarioExisteChecagem>(
            usuarios, "Nao existe usuario com esse ID para ser o jogador."))
        .encadear(std::make_unique<PapelExigidoChecagem>(
            Papel::JOGADOR, "Apenas usuarios com papel Jogador podem entrar em campanhas."))
        .encadear(std::make_unique<PersonagemExisteChecagem>(personagens))
        .encadear(std::make_unique<PersonagemDoUsuarioChecagem>())
        .encadear(std::make_unique<CampanhaAtivaChecagem>())
        .encadear(std::make_unique<AindaNaoParticipaChecagem>())
        .encadear(std::make_unique<CampanhaComVagaChecagem>());
    return cadeia;
}

std::unique_ptr<ChecagemCampanha> usarRolagens(const ICampanhaRepositorio& campanhas,
                                               const IUsuarioRepositorio& usuarios) {
    auto cadeia = std::make_unique<CampanhaExisteChecagem>(campanhas);
    cadeia->encadear(usuarioExiste(usuarios))
        .encadear(std::make_unique<MestreOuParticipanteChecagem>());
    return cadeia;
}

std::unique_ptr<ChecagemCampanha> usuarioExiste(const IUsuarioRepositorio& usuarios) {
    return std::make_unique<UsuarioExisteChecagem>(usuarios, "Nao existe usuario com esse ID.");
}

std::unique_ptr<ChecagemCampanha> mestreDaCampanha(const ICampanhaRepositorio& campanhas,
                                                   const std::string& acao) {
    auto cadeia = std::make_unique<CampanhaExisteChecagem>(campanhas);
    cadeia->encadear(std::make_unique<MestreDaCampanhaChecagem>(acao));
    return cadeia;
}

}  // namespace CadeiasChecagem
