#include "ControleRolagem.h"

#include <utility>

#include "../exception/Excecoes.h"
#include "../model/ExpressaoRolagem.h"
#include "../validation/RegrasRolagem.h"

// Para criar uma nova regra de rolagem: implemente IRegraRolagem e registre aqui.
ControleRolagem::ControleRolagem(IRolagemRepositorio& rolagens,
                                 const ICampanhaRepositorio& campanhas,
                                 const IUsuarioRepositorio& usuarios, ISorteador& sorteador,
                                 ControleLogin::Relogio relogio)
    : rolagens_(rolagens), campanhas_(campanhas), usuarios_(usuarios), sorteador_(sorteador),
      relogio_(std::move(relogio)) {
    regras_.push_back(std::make_unique<QuantidadeDadosRegra>());
    regras_.push_back(std::make_unique<TipoDadoRegra>());
    regras_.push_back(std::make_unique<ModificadorRolagemRegra>());
    regras_.push_back(std::make_unique<MotivoRolagemRegra>());
}

void ControleRolagem::validar(const DadosRolagem& dados) const {
    for (const auto& regra : regras_) {
        regra->validar(dados);
    }
}

void ControleRolagem::exigirUsuario(int idUsuario) const {
    if (!usuarios_.buscar(idUsuario)) {
        throw IdInvalidoException("Nao existe usuario com esse ID.");
    }
}

std::optional<Participacao> ControleRolagem::exigirAcesso(const Campanha& campanha,
                                                          int idUsuario) const {
    if (campanha.ehMestre(idUsuario)) {
        return std::nullopt;
    }
    const std::optional<Participacao> participacao = campanha.participacaoAtivaDoJogador(idUsuario);
    if (!participacao) {
        throw SemParticipacaoAtivaException();
    }
    return participacao;
}

Rolagem ControleRolagem::rolar(int idCampanha, int idUsuario, const std::string& expressao,
                               const std::string& motivo) {
    const std::optional<Campanha> campanha = campanhas_.buscar(idCampanha);
    if (!campanha) {
        throw IdInvalidoException("Nao existe campanha com esse ID.");
    }
    exigirUsuario(idUsuario);
    const std::optional<Participacao> participacao = exigirAcesso(*campanha, idUsuario);
    const int idPersonagem = participacao ? participacao->getIdPersonagem() : SEM_ID;

    DadosRolagem dados = analisarExpressao(expressao);
    dados.motivo = motivo;
    validar(dados);

    std::vector<int> resultados;
    resultados.reserve(static_cast<std::size_t>(dados.quantidade));
    for (int i = 0; i < dados.quantidade; ++i) {
        resultados.push_back(sorteador_.sortear(1, dados.faces));
    }

    const Rolagem rolagem(idCampanha, idUsuario, idPersonagem, std::move(dados),
                          std::move(resultados), relogio_());
    const int id = rolagens_.adicionar(rolagem);
    return rolagem.comId(id);
}

std::vector<Rolagem> ControleRolagem::listarDaCampanha(int idCampanha, int idUsuario) const {
    const std::optional<Campanha> campanha = campanhas_.buscar(idCampanha);
    if (!campanha) {
        throw IdInvalidoException("Nao existe campanha com esse ID.");
    }
    exigirUsuario(idUsuario);
    exigirAcesso(*campanha, idUsuario);
    return rolagens_.listarPorCampanha(idCampanha);
}

std::optional<Rolagem> ControleRolagem::buscar(int id, int idUsuario) const {
    exigirUsuario(idUsuario);
    const std::optional<Rolagem> rolagem = rolagens_.buscar(id);
    if (!rolagem) {
        return std::nullopt;
    }
    const std::optional<Campanha> campanha = campanhas_.buscar(rolagem->getIdCampanha());
    if (!campanha) {
        return std::nullopt;  // historico sem campanha: nao ha a quem pertenca
    }
    exigirAcesso(*campanha, idUsuario);
    return rolagem;
}

std::size_t ControleRolagem::excluirDaCampanha(int idCampanha) {
    return rolagens_.removerDaCampanha(idCampanha);
}

std::size_t ControleRolagem::excluirDoUsuario(int idUsuario) {
    return rolagens_.removerDoUsuario(idUsuario);
}

void ControleRolagem::aoExcluirUsuario(int idUsuario) {
    excluirDoUsuario(idUsuario);
}

void ControleRolagem::aoExcluirCampanha(int idCampanha) {
    excluirDaCampanha(idCampanha);
}

std::size_t ControleRolagem::quantidade() const {
    return rolagens_.quantidade();
}
