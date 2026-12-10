#include "EscudoMestre.h"

#include <optional>

#include "../exception/Excecoes.h"

EscudoMestre::EscudoMestre(const ICampanhaRepositorio& campanhas,
                           const IUsuarioRepositorio& usuarios,
                           const IPersonagemRepositorio& personagens,
                           const IRolagemRepositorio& rolagens)
    : campanhas_(campanhas), usuarios_(usuarios), personagens_(personagens),
      rolagens_(rolagens) {}

VisaoEscudo EscudoMestre::abrir(int idCampanha, int /*idUsuario*/) const {
    const std::optional<Campanha> campanha = campanhas_.buscar(idCampanha);
    if (!campanha) {
        throw IdInvalidoException("Nao existe campanha com esse ID.");
    }
    const std::vector<Rolagem> historico = rolagens_.listarPorCampanha(idCampanha);

    VisaoEscudo visao{*campanha, {}, historico.size()};
    for (const Participacao& participacao : campanha->getParticipacoes()) {
        const std::optional<Personagem> personagem =
            personagens_.buscar(participacao.getIdPersonagem());
        if (!participacao.estaAtiva() || !personagem) {
            continue;
        }
        const std::optional<Usuario> jogador = usuarios_.buscar(participacao.getIdJogador());
        FichaNoEscudo ficha{jogador ? jogador->getLogin() : "?", *personagem, 0};
        for (const Rolagem& rolagem : historico) {
            if (rolagem.getIdUsuario() == participacao.getIdJogador()) {
                ++ficha.rolagens;
            }
        }
        visao.fichas.push_back(std::move(ficha));
    }
    return visao;
}
