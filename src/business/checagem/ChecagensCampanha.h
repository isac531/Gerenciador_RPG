#pragma once

#include <string>

#include "../model/Papel.h"
#include "../repository/ICampanhaRepositorio.h"
#include "../repository/IPersonagemRepositorio.h"
#include "../repository/IUsuarioRepositorio.h"
#include "ChecagemCampanha.h"

// Elos concretos (ConcreteHandler) da Chain of Responsibility, ADR-0013.
// Cada um confere uma condicao; os que buscam uma entidade a guardam no
// pedido. Elos que leem o pedido (papel, dono, status...) devem vir depois
// do elo que o preenche.

// A campanha existe. Preenche pedido.campanha. Lanca IdInvalidoException.
class CampanhaExisteChecagem : public ChecagemCampanha {
public:
    explicit CampanhaExisteChecagem(const ICampanhaRepositorio& campanhas);

protected:
    void checar(PedidoCampanha& pedido) const override;

private:
    const ICampanhaRepositorio& campanhas_;
};

// O usuario existe. Preenche pedido.usuario. Lanca IdInvalidoException com a
// mensagem informada (ex.: "... para ser o jogador").
class UsuarioExisteChecagem : public ChecagemCampanha {
public:
    UsuarioExisteChecagem(const IUsuarioRepositorio& usuarios, std::string mensagem);

protected:
    void checar(PedidoCampanha& pedido) const override;

private:
    const IUsuarioRepositorio& usuarios_;
    std::string mensagem_;
};

// O usuario tem o papel exigido. Lanca PermissaoNegadaException.
class PapelExigidoChecagem : public ChecagemCampanha {
public:
    PapelExigidoChecagem(Papel papel, std::string mensagem);

protected:
    void checar(PedidoCampanha& pedido) const override;

private:
    Papel papel_;
    std::string mensagem_;
};

// O personagem existe. Preenche pedido.personagem. Lanca IdInvalidoException.
class PersonagemExisteChecagem : public ChecagemCampanha {
public:
    explicit PersonagemExisteChecagem(const IPersonagemRepositorio& personagens);

protected:
    void checar(PedidoCampanha& pedido) const override;

private:
    const IPersonagemRepositorio& personagens_;
};

// O personagem e do usuario. Lanca PermissaoNegadaException.
class PersonagemDoUsuarioChecagem : public ChecagemCampanha {
protected:
    void checar(PedidoCampanha& pedido) const override;
};

// A campanha nao esta encerrada. Lanca CampanhaEncerradaException.
class CampanhaAtivaChecagem : public ChecagemCampanha {
protected:
    void checar(PedidoCampanha& pedido) const override;
};

// O usuario ainda nao participa da campanha. Lanca JogadorJaParticipaException.
class AindaNaoParticipaChecagem : public ChecagemCampanha {
protected:
    void checar(PedidoCampanha& pedido) const override;
};

// A campanha tem vaga. Lanca CampanhaCheiaException.
class CampanhaComVagaChecagem : public ChecagemCampanha {
protected:
    void checar(PedidoCampanha& pedido) const override;
};

// O usuario e o mestre da campanha. Lanca PermissaoNegadaException com
// "Apenas o mestre da campanha pode <acao>.".
class MestreDaCampanhaChecagem : public ChecagemCampanha {
public:
    explicit MestreDaCampanhaChecagem(std::string acao);

protected:
    void checar(PedidoCampanha& pedido) const override;

private:
    std::string acao_;
};

// O usuario e o mestre ou tem participacao ativa na campanha. Preenche
// pedido.participacao (vazia para o mestre). Lanca SemParticipacaoAtivaException.
class MestreOuParticipanteChecagem : public ChecagemCampanha {
protected:
    void checar(PedidoCampanha& pedido) const override;
};
