#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

#include "../model/Campanha.h"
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
class ControleCampanha {
public:
    ControleCampanha(ICampanhaRepositorio& campanhas, const IUsuarioRepositorio& usuarios,
                     const IPersonagemRepositorio& personagens,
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

    // Retorna false se a campanha nao existir. Lanca
    // PermissaoNegadaException se `idUsuario` nao for o mestre.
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

private:
    void validar(const Campanha& campanha) const;
    Campanha exigirDoMestre(int idUsuario, int idCampanha, const char* acao) const;

    ICampanhaRepositorio& campanhas_;
    const IUsuarioRepositorio& usuarios_;
    const IPersonagemRepositorio& personagens_;
    ControleLogin::Relogio relogio_;
    std::vector<std::unique_ptr<IRegraCampanha>> regras_;
};
