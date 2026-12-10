#include "ControleRolagem.h"

#include <utility>

#include "../checagem/CadeiasChecagem.h"
#include "../model/ExpressaoRolagem.h"
#include "../validation/RegrasRolagem.h"

// Para criar uma nova regra de rolagem: implemente IRegraRolagem e registre aqui.
ControleRolagem::ControleRolagem(IRolagemRepositorio& rolagens,
                                 const ICampanhaRepositorio& campanhas,
                                 const IUsuarioRepositorio& usuarios, ISorteador& sorteador,
                                 ControleLogin::Relogio relogio)
    : rolagens_(rolagens), campanhas_(campanhas), sorteador_(sorteador),
      relogio_(std::move(relogio)) {
    regras_.push_back(std::make_unique<QuantidadeDadosRegra>());
    regras_.push_back(std::make_unique<TipoDadoRegra>());
    regras_.push_back(std::make_unique<ModificadorRolagemRegra>());
    regras_.push_back(std::make_unique<MotivoRolagemRegra>());
    podeUsarRolagens_ = CadeiasChecagem::usarRolagens(campanhas, usuarios);
    usuarioExiste_ = CadeiasChecagem::usuarioExiste(usuarios);
}

void ControleRolagem::validar(const DadosRolagem& dados) const {
    for (const auto& regra : regras_) {
        regra->validar(dados);
    }
}

PedidoCampanha ControleRolagem::exigirAcesso(int idCampanha, int idUsuario) const {
    PedidoCampanha pedido;
    pedido.idCampanha = idCampanha;
    pedido.idUsuario = idUsuario;
    podeUsarRolagens_->verificar(pedido);
    return pedido;
}

Rolagem ControleRolagem::rolar(int idCampanha, int idUsuario, const std::string& expressao,
                               const std::string& motivo) {
    const PedidoCampanha acesso = exigirAcesso(idCampanha, idUsuario);
    const int idPersonagem =
        acesso.participacao ? acesso.participacao->getIdPersonagem() : SEM_ID;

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
    exigirAcesso(idCampanha, idUsuario);
    return rolagens_.listarPorCampanha(idCampanha);
}

std::optional<Rolagem> ControleRolagem::buscar(int id, int idUsuario) const {
    PedidoCampanha pedido;
    pedido.idUsuario = idUsuario;
    usuarioExiste_->verificar(pedido);
    const std::optional<Rolagem> rolagem = rolagens_.buscar(id);
    if (!rolagem || !campanhas_.buscar(rolagem->getIdCampanha())) {
        return std::nullopt;  // historico sem campanha: nao ha a quem pertenca
    }
    exigirAcesso(rolagem->getIdCampanha(), idUsuario);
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
