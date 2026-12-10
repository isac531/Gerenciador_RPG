#include "ControleCampanha.h"

#include <string>
#include <utility>

#include "../checagem/CadeiasChecagem.h"
#include "../exception/Excecoes.h"
#include "../validation/RegrasCampanha.h"

// Para criar uma nova regra de campanha: implemente IRegraCampanha e registre aqui.
ControleCampanha::ControleCampanha(ICampanhaRepositorio& campanhas,
                                   const IUsuarioRepositorio& usuarios,
                                   const IPersonagemRepositorio& personagens,
                                   const PublicadorExclusoes& exclusoes,
                                   ControleLogin::Relogio relogio)
    : campanhas_(campanhas), usuarios_(usuarios),
      exclusoes_(exclusoes), relogio_(std::move(relogio)) {
    regras_.push_back(std::make_unique<NomeCampanhaRegra>());
    regras_.push_back(std::make_unique<DescricaoCampanhaRegra>());
    regras_.push_back(std::make_unique<LimiteJogadoresRegra>());
    regras_.push_back(std::make_unique<LimiteNaoMenorQueParticipantesRegra>());
    regras_.push_back(std::make_unique<NomeCampanhaUnicoRegra>(campanhas));
    podeEntrar_ = CadeiasChecagem::entrarNaCampanha(campanhas, usuarios, personagens);
    podeEditar_ = CadeiasChecagem::mestreDaCampanha(campanhas, "editar a campanha");
    podeExcluir_ = CadeiasChecagem::mestreDaCampanha(campanhas, "excluir a campanha");
}

void ControleCampanha::validar(const Campanha& campanha) const {
    for (const auto& regra : regras_) {
        regra->validar(campanha);
    }
}

PedidoCampanha ControleCampanha::verificar(const ChecagemCampanha& cadeia, int idCampanha,
                                          int idUsuario, int idPersonagem) {
    PedidoCampanha pedido;
    pedido.idCampanha = idCampanha;
    pedido.idUsuario = idUsuario;
    pedido.idPersonagem = idPersonagem;
    cadeia.verificar(pedido);
    return pedido;
}

int ControleCampanha::criar(const Campanha& campanha) {
    const std::optional<Usuario> mestre = usuarios_.buscar(campanha.getIdMestre());
    if (!mestre) {
        throw IdInvalidoException("Nao existe usuario com esse ID para ser o mestre.");
    }
    if (mestre->getPapel() != Papel::MESTRE) {
        throw PermissaoNegadaException("Apenas usuarios com papel Mestre podem criar campanhas.");
    }
    // Campanha nova: sem participacoes e sempre ativa, mesmo que o chamador
    // tenha informado outra coisa.
    DadosCampanha dados = campanha.getDados();
    dados.status = StatusCampanha::ATIVA;
    const Campanha nova(campanha.getIdMestre(), std::move(dados));
    validar(nova);
    return campanhas_.adicionar(nova);
}

void ControleCampanha::editar(int idUsuario, int idCampanha, const DadosCampanha& dados) {
    const Campanha atual = *verificar(*podeEditar_, idCampanha, idUsuario).campanha;
    const Campanha editada = atual.comDados(dados);
    validar(editada);
    campanhas_.atualizar(editada);
}

bool ControleCampanha::excluir(int idUsuario, int idCampanha) {
    if (!campanhas_.buscar(idCampanha)) {
        return false;
    }
    verificar(*podeExcluir_, idCampanha, idUsuario);
    return remover(idCampanha);
}

bool ControleCampanha::remover(int idCampanha) {
    // Dependentes primeiro (historico de rolagens), como na exclusao de usuario.
    exclusoes_.avisarExclusaoCampanha(idCampanha);
    return campanhas_.remover(idCampanha);
}

std::size_t ControleCampanha::excluirDoMestre(int idMestre) {
    std::size_t excluidas = 0;
    for (const Campanha& campanha : campanhas_.listarPorMestre(idMestre)) {
        if (remover(campanha.getId())) {
            ++excluidas;
        }
    }
    return excluidas;
}

void ControleCampanha::entrar(int idCampanha, int idJogador, int idPersonagem) {
    const PedidoCampanha pedido = verificar(*podeEntrar_, idCampanha, idJogador, idPersonagem);
    const Participacao participacao(idPersonagem, idJogador, relogio_(),
                                    StatusParticipacao::ATIVA);
    campanhas_.atualizar(pedido.campanha->comParticipacao(participacao));
}

void ControleCampanha::sair(int idUsuario, int idCampanha, int idPersonagem) {
    const std::optional<Campanha> campanha = campanhas_.buscar(idCampanha);
    if (!campanha) {
        throw IdInvalidoException("Nao existe campanha com esse ID.");
    }
    if (!campanha->personagemParticipa(idPersonagem)) {
        throw IdInvalidoException("Esse personagem nao participa da campanha.");
    }
    const int idDono = campanha->participacaoAtivaDoPersonagem(idPersonagem)->getIdJogador();
    if (idUsuario != idDono && !campanha->ehMestre(idUsuario)) {
        throw PermissaoNegadaException(
            "Apenas o dono do personagem ou o mestre da campanha pode tirar o personagem dela.");
    }
    campanhas_.atualizar(campanha->comSaidaDoPersonagem(idPersonagem));
}

std::size_t ControleCampanha::removerPersonagem(int idPersonagem) {
    std::size_t afetadas = 0;
    for (const Campanha& campanha : campanhas_.listarTodos()) {
        const Campanha sem = campanha.semParticipacoesDoPersonagem(idPersonagem);
        if (sem.getParticipacoes().size() != campanha.getParticipacoes().size()) {
            campanhas_.atualizar(sem);
            ++afetadas;
        }
    }
    return afetadas;
}

void ControleCampanha::aoExcluirUsuario(int idUsuario) {
    excluirDoMestre(idUsuario);
}

void ControleCampanha::aoExcluirPersonagem(int idPersonagem) {
    removerPersonagem(idPersonagem);
}

std::optional<Campanha> ControleCampanha::buscar(int id) const {
    return campanhas_.buscar(id);
}

std::vector<Campanha> ControleCampanha::listar() const {
    return campanhas_.listarTodos();
}

std::size_t ControleCampanha::quantidade() const {
    return campanhas_.quantidade();
}
