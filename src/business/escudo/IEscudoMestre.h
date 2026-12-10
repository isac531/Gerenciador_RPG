#pragma once

#include "VisaoEscudo.h"

// Subject do padrao Proxy (ADR-0014): abrir o escudo do mestre de uma
// campanha. Quem usa (o comando AbrirEscudoMestreComando) so conhece esta
// interface e nao sabe se fala com o objeto real ou com o proxy de protecao.
class IEscudoMestre {
public:
    virtual ~IEscudoMestre() = default;

    // Monta a visao do escudo da campanha para `idUsuario`. Lanca
    // IdInvalidoException (campanha inexistente) e, no proxy,
    // PermissaoNegadaException (quem pede nao e o mestre).
    virtual VisaoEscudo abrir(int idCampanha, int idUsuario) const = 0;
};
