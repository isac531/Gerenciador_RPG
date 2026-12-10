#pragma once

#include <memory>

#include "PedidoCampanha.h"

// Handler do padrao Chain of Responsibility (ADR-0013): um elo da cadeia de
// checagens que decide se um usuario pode agir numa campanha (entrar, rolar,
// editar...). Cada elo confere uma unica condicao: se ela falhar, lanca a
// excecao da regra violada e a cadeia para; se passar, o pedido segue para o
// proximo elo. A cadeia e montada em CadeiasChecagem.
class ChecagemCampanha {
public:
    virtual ~ChecagemCampanha() = default;

    // Liga `proxima` depois deste elo e a devolve, para montar a cadeia em
    // sequencia: primeira.encadear(a).encadear(b).
    ChecagemCampanha& encadear(std::unique_ptr<ChecagemCampanha> proxima);

    // Confere este elo e repassa o pedido ao proximo. Nao e virtual: a ordem
    // "checar e depois repassar" vale para todos os elos.
    void verificar(PedidoCampanha& pedido) const;

protected:
    // A condicao deste elo. Lanca a excecao da regra violada.
    virtual void checar(PedidoCampanha& pedido) const = 0;

private:
    std::unique_ptr<ChecagemCampanha> proxima_;
};
