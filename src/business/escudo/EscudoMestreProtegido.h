#pragma once

#include <memory>

#include "../checagem/ChecagemCampanha.h"
#include "../repository/ICampanhaRepositorio.h"
#include "IEscudoMestre.h"

// Proxy de protecao (padrao Proxy, ADR-0014): tem a mesma interface do
// escudo real e so repassa o pedido a ele depois de conferir que quem pede e
// o mestre da campanha. A conferencia reusa a cadeia "campanha existe -> e o
// mestre dela" (Chain of Responsibility, ADR-0013). Jogadores e outros
// mestres sao recusados antes de qualquer ficha ser lida.
class EscudoMestreProtegido : public IEscudoMestre {
public:
    // `real` deve viver enquanto o proxy for usado.
    EscudoMestreProtegido(const IEscudoMestre& real, const ICampanhaRepositorio& campanhas);

    // Lanca IdInvalidoException (campanha inexistente) ou
    // PermissaoNegadaException ("Apenas o mestre da campanha pode abrir o
    // escudo.") sem chamar o escudo real.
    VisaoEscudo abrir(int idCampanha, int idUsuario) const override;

private:
    const IEscudoMestre& real_;
    std::unique_ptr<ChecagemCampanha> soOMestre_;
};
