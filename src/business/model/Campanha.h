#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "DadosCampanha.h"
#include "Participacao.h"
#include "Usuario.h"

// Campanha de RPG conduzida por um Mestre (Usuario 1 -> * Campanha), com os
// personagens dos jogadores que participam dela (Campanha 1 -> * Participacao).
// Imutavel: cada alteracao gera uma copia (comDados, comParticipacao, ...).
//
// A classe so guarda e consulta o estado. As regras (quem pode criar, limite
// de jogadores, dados validos) ficam em ControleCampanha e nas regras de
// validacao.
class Campanha {
public:
    Campanha() = default;

    // Campanha ainda sem ID: o repositorio atribui o ID ao guardar (ADR-0003).
    Campanha(int idMestre, DadosCampanha dados);

    Campanha(int id, int idMestre, DadosCampanha dados);

    Campanha comId(int id) const;
    Campanha comDados(DadosCampanha dados) const;
    Campanha comParticipacoes(std::vector<Participacao> participacoes) const;

    // Copia com uma participacao a mais (no fim da lista).
    Campanha comParticipacao(const Participacao& participacao) const;

    // Copia em que a participacao ativa do personagem passa a SAIU.
    Campanha comSaidaDoPersonagem(int idPersonagem) const;

    // Copia sem nenhuma participacao do personagem (ele foi excluido).
    Campanha semParticipacoesDoPersonagem(int idPersonagem) const;

    int getId() const;
    int getIdMestre() const;
    const DadosCampanha& getDados() const;
    const std::string& getNome() const;
    const std::string& getDescricao() const;
    int getLimiteJogadores() const;
    StatusCampanha getStatus() const;

    // Todas as participacoes, na ordem de entrada, inclusive as que sairam.
    const std::vector<Participacao>& getParticipacoes() const;

    // Participacoes com status ATIVA: cada uma ocupa uma vaga de jogador.
    std::size_t quantidadeJogadoresAtivos() const;
    bool jogadorParticipa(int idJogador) const;
    bool personagemParticipa(int idPersonagem) const;

    // Participacao ativa do jogador (ele ocupa uma vaga por campanha) ou do
    // personagem; std::nullopt se nao houver. E o que da ao jogador o direito de
    // rolar dados na campanha (RF22).
    std::optional<Participacao> participacaoAtivaDoJogador(int idJogador) const;
    std::optional<Participacao> participacaoAtivaDoPersonagem(int idPersonagem) const;

    // O mestre conduz a campanha.
    bool ehMestre(int idUsuario) const;
    bool estaCheia() const;

private:
    int id_ = SEM_ID;
    int idMestre_ = SEM_ID;
    DadosCampanha dados_;
    std::vector<Participacao> participacoes_;
};
