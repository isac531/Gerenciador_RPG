#include "ChecagensCampanha.h"

#include <utility>

#include "../exception/Excecoes.h"

CampanhaExisteChecagem::CampanhaExisteChecagem(const ICampanhaRepositorio& campanhas)
    : campanhas_(campanhas) {}

void CampanhaExisteChecagem::checar(PedidoCampanha& pedido) const {
    pedido.campanha = campanhas_.buscar(pedido.idCampanha);
    if (!pedido.campanha) {
        throw IdInvalidoException("Nao existe campanha com esse ID.");
    }
}

UsuarioExisteChecagem::UsuarioExisteChecagem(const IUsuarioRepositorio& usuarios,
                                             std::string mensagem)
    : usuarios_(usuarios), mensagem_(std::move(mensagem)) {}

void UsuarioExisteChecagem::checar(PedidoCampanha& pedido) const {
    pedido.usuario = usuarios_.buscar(pedido.idUsuario);
    if (!pedido.usuario) {
        throw IdInvalidoException(mensagem_);
    }
}

PapelExigidoChecagem::PapelExigidoChecagem(Papel papel, std::string mensagem)
    : papel_(papel), mensagem_(std::move(mensagem)) {}

void PapelExigidoChecagem::checar(PedidoCampanha& pedido) const {
    if (pedido.usuario->getPapel() != papel_) {
        throw PermissaoNegadaException(mensagem_);
    }
}

PersonagemExisteChecagem::PersonagemExisteChecagem(const IPersonagemRepositorio& personagens)
    : personagens_(personagens) {}

void PersonagemExisteChecagem::checar(PedidoCampanha& pedido) const {
    pedido.personagem = personagens_.buscar(pedido.idPersonagem);
    if (!pedido.personagem) {
        throw IdInvalidoException("Nao existe personagem com esse ID.");
    }
}

void PersonagemDoUsuarioChecagem::checar(PedidoCampanha& pedido) const {
    if (pedido.personagem->getIdDono() != pedido.idUsuario) {
        throw PermissaoNegadaException("O personagem nao pertence a esse jogador.");
    }
}

void CampanhaAtivaChecagem::checar(PedidoCampanha& pedido) const {
    if (pedido.campanha->getStatus() == StatusCampanha::ENCERRADA) {
        throw CampanhaEncerradaException();
    }
}

void AindaNaoParticipaChecagem::checar(PedidoCampanha& pedido) const {
    if (pedido.campanha->jogadorParticipa(pedido.idUsuario)) {
        throw JogadorJaParticipaException();
    }
}

void CampanhaComVagaChecagem::checar(PedidoCampanha& pedido) const {
    if (pedido.campanha->estaCheia()) {
        throw CampanhaCheiaException();
    }
}

MestreDaCampanhaChecagem::MestreDaCampanhaChecagem(std::string acao) : acao_(std::move(acao)) {}

void MestreDaCampanhaChecagem::checar(PedidoCampanha& pedido) const {
    if (!pedido.campanha->ehMestre(pedido.idUsuario)) {
        throw PermissaoNegadaException("Apenas o mestre da campanha pode " + acao_ + ".");
    }
}

void MestreOuParticipanteChecagem::checar(PedidoCampanha& pedido) const {
    if (pedido.campanha->ehMestre(pedido.idUsuario)) {
        pedido.participacao.reset();
        return;
    }
    pedido.participacao = pedido.campanha->participacaoAtivaDoJogador(pedido.idUsuario);
    if (!pedido.participacao) {
        throw SemParticipacaoAtivaException();
    }
}
