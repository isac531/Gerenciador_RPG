#include "ControleCampanha.h"

#include <string>
#include <utility>

#include "../exception/Excecoes.h"
#include "../validation/RegrasCampanha.h"

// Para criar uma nova regra de campanha: implemente IRegraCampanha e registre aqui.
ControleCampanha::ControleCampanha(ICampanhaRepositorio& campanhas,
                                   const IUsuarioRepositorio& usuarios,
                                   const IPersonagemRepositorio& personagens,
                                   const PublicadorExclusoes& exclusoes,
                                   ControleLogin::Relogio relogio)
    : campanhas_(campanhas), usuarios_(usuarios), personagens_(personagens),
      exclusoes_(exclusoes), relogio_(std::move(relogio)) {
    regras_.push_back(std::make_unique<NomeCampanhaRegra>());
    regras_.push_back(std::make_unique<DescricaoCampanhaRegra>());
    regras_.push_back(std::make_unique<LimiteJogadoresRegra>());
    regras_.push_back(std::make_unique<LimiteNaoMenorQueParticipantesRegra>());
    regras_.push_back(std::make_unique<NomeCampanhaUnicoRegra>(campanhas));
}

void ControleCampanha::validar(const Campanha& campanha) const {
    for (const auto& regra : regras_) {
        regra->validar(campanha);
    }
}

Campanha ControleCampanha::exigirDoMestre(int idUsuario, int idCampanha,
                                          const char* acao) const {
    const std::optional<Campanha> campanha = campanhas_.buscar(idCampanha);
    if (!campanha) {
        throw IdInvalidoException("Nao existe campanha com esse ID.");
    }
    if (campanha->getIdMestre() != idUsuario) {
        throw PermissaoNegadaException(std::string("Apenas o mestre da campanha pode ") + acao +
                                       ".");
    }
    return *campanha;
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
    const Campanha atual = exigirDoMestre(idUsuario, idCampanha, "editar a campanha");
    const Campanha editada = atual.comDados(dados);
    validar(editada);
    campanhas_.atualizar(editada);
}

bool ControleCampanha::excluir(int idUsuario, int idCampanha) {
    if (!campanhas_.buscar(idCampanha)) {
        return false;
    }
    exigirDoMestre(idUsuario, idCampanha, "excluir a campanha");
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
    const std::optional<Campanha> campanha = campanhas_.buscar(idCampanha);
    if (!campanha) {
        throw IdInvalidoException("Nao existe campanha com esse ID.");
    }
    const std::optional<Usuario> jogador = usuarios_.buscar(idJogador);
    if (!jogador) {
        throw IdInvalidoException("Nao existe usuario com esse ID para ser o jogador.");
    }
    if (jogador->getPapel() != Papel::JOGADOR) {
        throw PermissaoNegadaException("Apenas usuarios com papel Jogador podem entrar em campanhas.");
    }
    const std::optional<Personagem> personagem = personagens_.buscar(idPersonagem);
    if (!personagem) {
        throw IdInvalidoException("Nao existe personagem com esse ID.");
    }
    if (personagem->getIdDono() != idJogador) {
        throw PermissaoNegadaException("O personagem nao pertence a esse jogador.");
    }
    if (campanha->getStatus() == StatusCampanha::ENCERRADA) {
        throw CampanhaEncerradaException();
    }
    if (campanha->jogadorParticipa(idJogador)) {
        throw JogadorJaParticipaException();
    }
    if (campanha->estaCheia()) {
        throw CampanhaCheiaException();
    }

    const Participacao participacao(idPersonagem, idJogador, relogio_(),
                                    StatusParticipacao::ATIVA);
    campanhas_.atualizar(campanha->comParticipacao(participacao));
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
