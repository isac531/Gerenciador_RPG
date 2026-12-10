#include "ChecagemCampanha.h"

#include <utility>

ChecagemCampanha& ChecagemCampanha::encadear(std::unique_ptr<ChecagemCampanha> proxima) {
    proxima_ = std::move(proxima);
    return *proxima_;
}

void ChecagemCampanha::verificar(PedidoCampanha& pedido) const {
    checar(pedido);
    if (proxima_) {
        proxima_->verificar(pedido);
    }
}
