#include "EscudoMestreProtegido.h"

#include "../checagem/CadeiasChecagem.h"

EscudoMestreProtegido::EscudoMestreProtegido(const IEscudoMestre& real,
                                             const ICampanhaRepositorio& campanhas)
    : real_(real), soOMestre_(CadeiasChecagem::mestreDaCampanha(campanhas, "abrir o escudo")) {}

VisaoEscudo EscudoMestreProtegido::abrir(int idCampanha, int idUsuario) const {
    PedidoCampanha pedido;
    pedido.idCampanha = idCampanha;
    pedido.idUsuario = idUsuario;
    soOMestre_->verificar(pedido);
    return real_.abrir(idCampanha, idUsuario);
}
