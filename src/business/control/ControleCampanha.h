#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

#include "../checagem/ChecagemCampanha.h"
#include "../model/Campanha.h"
#include "../observer/IObservadorExclusao.h"
#include "../observer/PublicadorExclusoes.h"
#include "../repository/ICampanhaRepositorio.h"
#include "../repository/IPersonagemRepositorio.h"
#include "../repository/IUsuarioRepositorio.h"
#include "../validation/IRegraCampanha.h"
#include "ControleLogin.h"

// Controle do CRUD de campanhas e da entrada de jogadores (UC05, UC09, UC10).
//
// Permissoes por papel (ADR-0002):
// - criar: so usuario com papel Mestre; ele passa a ser o mestre da campanha;
// - editar e excluir: so o mestre da campanha;
// - entrar: so usuario com papel Jogador, com um personagem dele;
// - sair: o dono do personagem ou o mestre da campanha;
// - buscar e listar: qualquer usuario.
// Ainda nao ha sessao (RF07 parcial): quem age e informado pelo ID.
// As permissoes de entrar, editar e excluir sao conferidas por cadeias de
// checagem (Chain of Responsibility, ADR-0013), montadas no construtor.
//
// Observer (ADR-0012): ao ser avisado de que um usuario vai ser excluido,
// exclui as campanhas que ele conduz; de que um personagem vai ser excluido,
// tira a participacao dele das campanhas. Ao excluir uma campanha, avisa os
// outros observadores (as rolagens apagam o historico dela).
class ControleCampanha : public IObservadorExclusao {
public:
    ControleCampanha(ICampanhaRepositorio& campanhas, const IUsuarioRepositorio& usuarios,
                     const IPersonagemRepositorio& personagens,
                     const PublicadorExclusoes& exclusoes,
                     ControleLogin::Relogio relogio = ControleLogin::agora);

    // Valida o mestre e os dados e cadastra; retorna o ID gerado.
    // Lanca IdInvalidoException (mestre inexistente), PermissaoNegadaException
    // (usuario nao e Mestre), CampanhaInvalidaException (e subclasses) ou
    // FalhaArmazenamentoException.
    int criar(const Campanha& campanha);

    // Substitui os dados da campanha `idCampanha`; o mestre, o ID e as
    // participacoes nao mudam. Lanca IdInvalidoException (campanha
    // inexistente), PermissaoNegadaException (`idUsuario` nao e o mestre),
    // CampanhaInvalidaException ou FalhaArmazenamentoException.
    void editar(int idUsuario, int idCampanha, const DadosCampanha& dados);

    // Confere a permissao, avisa os observadores e remove a campanha.
    // Retorna false se a campanha nao existir. Lanca
    // PermissaoNegadaException se `idUsuario` nao for o mestre; nesse caso
    // ninguem e avisado.
    bool excluir(int idUsuario, int idCampanha);

    // Exclui todas as campanhas do mestre; retorna quantas foram excluidas.
    std::size_t excluirDoMestre(int idMestre);

    // Poe o personagem de `idJogador` na campanha, com a data atual. Lanca
    // IdInvalidoException (campanha, jogador ou personagem inexistente),
    // PermissaoNegadaException (usuario nao e Jogador ou o personagem nao e
    // dele), ParticipacaoInvalidaException (campanha encerrada, cheia ou
    // jogador ja participando) ou FalhaArmazenamentoException.
    void entrar(int idCampanha, int idJogador, int idPersonagem);

    // Marca a participacao ativa do personagem como SAIU. Lanca
    // IdInvalidoException (campanha inexistente ou personagem sem
    // participacao ativa), PermissaoNegadaException (`idUsuario` nao e o dono
    // do personagem nem o mestre) ou FalhaArmazenamentoException.
    void sair(int idUsuario, int idCampanha, int idPersonagem);

    // Tira o personagem excluido de todas as campanhas (inclusive o historico
    // de saidas); retorna em quantas campanhas ele constava.
    std::size_t removerPersonagem(int idPersonagem);

    std::optional<Campanha> buscar(int id) const;
    std::vector<Campanha> listar() const;
    std::size_t quantidade() const;

    // IObservadorExclusao: o mestre ou o personagem vai ser excluido.
    void aoExcluirUsuario(int idUsuario) override;
    void aoExcluirPersonagem(int idPersonagem) override;

private:
    void validar(const Campanha& campanha) const;
    // Percorre a cadeia e devolve o pedido com a campanha ja buscada.
    static PedidoCampanha verificar(const ChecagemCampanha& cadeia, int idCampanha, int idUsuario,
                                    int idPersonagem = SEM_ID);
    // Avisa os observadores e remove a campanha (permissao ja conferida).
    bool remover(int idCampanha);

    ICampanhaRepositorio& campanhas_;
    const IUsuarioRepositorio& usuarios_;
    const PublicadorExclusoes& exclusoes_;
    ControleLogin::Relogio relogio_;
    std::vector<std::unique_ptr<IRegraCampanha>> regras_;
    std::unique_ptr<ChecagemCampanha> podeEntrar_;
    std::unique_ptr<ChecagemCampanha> podeEditar_;
    std::unique_ptr<ChecagemCampanha> podeExcluir_;
};
