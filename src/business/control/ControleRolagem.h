#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "../checagem/ChecagemCampanha.h"
#include "../model/Rolagem.h"
#include "../observer/IObservadorExclusao.h"
#include "../repository/ICampanhaRepositorio.h"
#include "../repository/IRolagemRepositorio.h"
#include "../repository/IUsuarioRepositorio.h"
#include "../sorteio/ISorteador.h"
#include "../validation/IRegraRolagem.h"
#include "ControleLogin.h"

// Controle das rolagens de dados de uma campanha (UC08, UC22, UC23).
//
// Quem pode usar as rolagens de uma campanha (rolar, ver o historico e
// consultar uma rolagem): o mestre da campanha e os jogadores com
// participacao ativa nela. Um jogador que saiu (status SAIU) perde o acesso.
// O historico e visivel ao grupo (visao, problema P4). Ainda nao ha sessao
// (RF07 parcial): quem age e informado pelo ID. O acesso e conferido por uma
// cadeia de checagens (Chain of Responsibility, ADR-0013): campanha existe ->
// usuario existe -> mestre ou participacao ativa.
//
// Observer (ADR-0012): ao ser avisado de que uma campanha vai ser excluida,
// apaga o historico dela; de que um usuario vai ser excluido, apaga as
// rolagens que ele fez. Sair da campanha ou excluir o personagem mantem o
// historico.
class ControleRolagem : public IObservadorExclusao {
public:
    ControleRolagem(IRolagemRepositorio& rolagens, const ICampanhaRepositorio& campanhas,
                    const IUsuarioRepositorio& usuarios, ISorteador& sorteador,
                    ControleLogin::Relogio relogio = ControleLogin::agora);

    // Le a expressao NdX+M, valida o pedido, sorteia os dados e guarda a
    // rolagem com a data e hora atuais; retorna a rolagem guardada (com ID).
    // O jogador rola com o personagem da participacao ativa dele; o mestre
    // rola sem personagem. Lanca IdInvalidoException (campanha ou usuario
    // inexistente), SemParticipacaoAtivaException, RolagemInvalidaException
    // (e subclasses) ou FalhaArmazenamentoException.
    Rolagem rolar(int idCampanha, int idUsuario, const std::string& expressao,
                  const std::string& motivo);

    // Historico da campanha, da rolagem mais antiga para a mais recente. Lanca
    // IdInvalidoException e SemParticipacaoAtivaException.
    std::vector<Rolagem> listarDaCampanha(int idCampanha, int idUsuario) const;

    // Retorna std::nullopt se a rolagem nao existir. Lanca IdInvalidoException
    // (usuario inexistente) e SemParticipacaoAtivaException.
    std::optional<Rolagem> buscar(int id, int idUsuario) const;

    // Apaga o historico da campanha excluida / as rolagens do usuario excluido.
    std::size_t excluirDaCampanha(int idCampanha);
    std::size_t excluirDoUsuario(int idUsuario);

    std::size_t quantidade() const;

    // IObservadorExclusao: a campanha ou o autor vai ser excluido.
    void aoExcluirUsuario(int idUsuario) override;
    void aoExcluirCampanha(int idCampanha) override;

private:
    void validar(const DadosRolagem& dados) const;
    // Percorre a cadeia de acesso e devolve o pedido com a campanha e a
    // participacao ativa (vazia se o usuario for o mestre).
    PedidoCampanha exigirAcesso(int idCampanha, int idUsuario) const;

    IRolagemRepositorio& rolagens_;
    const ICampanhaRepositorio& campanhas_;
    ISorteador& sorteador_;
    ControleLogin::Relogio relogio_;
    std::vector<std::unique_ptr<IRegraRolagem>> regras_;
    std::unique_ptr<ChecagemCampanha> podeUsarRolagens_;
    std::unique_ptr<ChecagemCampanha> usuarioExiste_;
};
