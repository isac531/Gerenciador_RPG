#pragma once

#include <memory>
#include <string>

#include "../repository/ICampanhaRepositorio.h"
#include "../repository/IPersonagemRepositorio.h"
#include "../repository/IUsuarioRepositorio.h"
#include "ChecagemCampanha.h"

// Monta as cadeias de checagem usadas pelos controles (Chain of
// Responsibility, ADR-0013). A ordem dos elos e a ordem das mensagens que o
// usuario ve: a primeira regra violada e a que aparece. Checagem nova =
// novo elo em ChecagensCampanha e uma linha na cadeia que precisa dela.
namespace CadeiasChecagem {

// UC09 Entrar em campanha: campanha existe -> jogador existe -> papel
// Jogador -> personagem existe -> personagem e dele -> campanha ativa ->
// ainda nao participa -> ha vaga.
std::unique_ptr<ChecagemCampanha> entrarNaCampanha(const ICampanhaRepositorio& campanhas,
                                                   const IUsuarioRepositorio& usuarios,
                                                   const IPersonagemRepositorio& personagens);

// UC08, UC22 e UC23 (rolar, ver o historico e consultar rolagem): campanha
// existe -> usuario existe -> mestre ou participacao ativa.
std::unique_ptr<ChecagemCampanha> usarRolagens(const ICampanhaRepositorio& campanhas,
                                               const IUsuarioRepositorio& usuarios);

// UC23: so o usuario existe (antes de procurar a rolagem).
std::unique_ptr<ChecagemCampanha> usuarioExiste(const IUsuarioRepositorio& usuarios);

// UC19 e UC20 (editar e excluir campanha): campanha existe -> e o mestre
// dela. `acao` completa a mensagem "Apenas o mestre da campanha pode <acao>.".
std::unique_ptr<ChecagemCampanha> mestreDaCampanha(const ICampanhaRepositorio& campanhas,
                                                   const std::string& acao);

}  // namespace CadeiasChecagem
