#include <memory>
#include <string>
#include <vector>

#include "../src/business/checagem/CadeiasChecagem.h"
#include "../src/business/checagem/ChecagemCampanha.h"
#include "../src/business/checagem/ChecagensCampanha.h"
#include "../src/business/control/ControleCampanha.h"
#include "../src/business/exception/Excecoes.h"
#include "../src/business/observer/PublicadorExclusoes.h"
#include "../src/infra/RepositorioCampanhaMemoria.h"
#include "../src/infra/RepositorioMemoria.h"
#include "../src/infra/RepositorioPersonagemMemoria.h"
#include "TestRunner.h"

// Testes do padrao Chain of Responsibility nas checagens de campanha
// (ADR-0013): o encadeamento, a ordem dos elos e as cadeias montadas.

namespace {

const std::string kSenhaValida = "Senha@123";

// Elo de teste: anota o nome ao ser percorrido e, se pedido, recusa.
class EloEspiao : public ChecagemCampanha {
public:
    EloEspiao(std::vector<std::string>& visitados, std::string nome, bool recusa = false)
        : visitados_(visitados), nome_(std::move(nome)), recusa_(recusa) {}

protected:
    void checar(PedidoCampanha&) const override {
        visitados_.push_back(nome_);
        if (recusa_) {
            throw PermissaoNegadaException("recusado por " + nome_);
        }
    }

private:
    std::vector<std::string>& visitados_;
    std::string nome_;
    bool recusa_;
};

// Repositorios com um mestre, um jogador, um personagem do jogador e uma
// campanha do mestre com uma vaga.
struct CenarioCadeia {
    RepositorioMemoria usuarios;
    RepositorioPersonagemMemoria personagens;
    RepositorioCampanhaMemoria campanhas;
    PublicadorExclusoes exclusoes;
    ControleCampanha controle{campanhas, usuarios, personagens, exclusoes};
    int mestre = usuarios.adicionar(Usuario("mestre", kSenhaValida, Papel::MESTRE));
    int jogador = usuarios.adicionar(Usuario("jogador", kSenhaValida, Papel::JOGADOR));
    int personagem = personagens.adicionar(Personagem(jogador, Ficha{"Thorin", 1, 10, Atributos{}}));
    int campanha = controle.criar(Campanha(mestre, dados(1, StatusCampanha::ATIVA)));

    static DadosCampanha dados(int limite, StatusCampanha status) {
        DadosCampanha dados;
        dados.nome = "Phandelver";
        dados.descricao = "Aventura";
        dados.limiteJogadores = limite;
        dados.status = status;
        return dados;
    }

    PedidoCampanha pedido(int idUsuario, int idPersonagem = SEM_ID) const {
        PedidoCampanha pedido;
        pedido.idCampanha = campanha;
        pedido.idUsuario = idUsuario;
        pedido.idPersonagem = idPersonagem;
        return pedido;
    }
};

}  // namespace

// ---------- Handler: encadear e repassar ----------

TESTE(cadeia_deve_percorrer_todos_os_elos_na_ordem_quando_nenhum_recusa) {
    std::vector<std::string> visitados;
    EloEspiao primeiro(visitados, "A");
    primeiro.encadear(std::make_unique<EloEspiao>(visitados, "B"))
        .encadear(std::make_unique<EloEspiao>(visitados, "C"));
    PedidoCampanha pedido;

    primeiro.verificar(pedido);

    VERIFICAR(visitados == std::vector<std::string>({"A", "B", "C"}));
}

TESTE(cadeia_deve_parar_no_primeiro_elo_que_recusa) {
    std::vector<std::string> visitados;
    EloEspiao primeiro(visitados, "A");
    primeiro.encadear(std::make_unique<EloEspiao>(visitados, "B", true))
        .encadear(std::make_unique<EloEspiao>(visitados, "C"));
    PedidoCampanha pedido;

    VERIFICAR_LANCA(primeiro.verificar(pedido), PermissaoNegadaException);

    VERIFICAR(visitados == std::vector<std::string>({"A", "B"}));
}

TESTE(elo_sem_proximo_deve_encerrar_a_cadeia) {
    std::vector<std::string> visitados;
    EloEspiao unico(visitados, "A");
    PedidoCampanha pedido;
    unico.verificar(pedido);
    VERIFICAR(visitados.size() == 1);
}

// ---------- Elos concretos: preenchem o pedido ----------

TESTE(elos_de_busca_devem_guardar_as_entidades_no_pedido) {
    CenarioCadeia cenario;
    CampanhaExisteChecagem cadeia(cenario.campanhas);
    cadeia.encadear(std::make_unique<UsuarioExisteChecagem>(cenario.usuarios, "sem usuario"))
        .encadear(std::make_unique<PersonagemExisteChecagem>(cenario.personagens));
    PedidoCampanha pedido = cenario.pedido(cenario.jogador, cenario.personagem);

    cadeia.verificar(pedido);

    VERIFICAR(pedido.campanha && pedido.campanha->getId() == cenario.campanha);
    VERIFICAR(pedido.usuario && pedido.usuario->getLogin() == "jogador");
    VERIFICAR(pedido.personagem && pedido.personagem->getId() == cenario.personagem);
}

TESTE(elo_de_usuario_deve_usar_a_mensagem_recebida) {
    CenarioCadeia cenario;
    UsuarioExisteChecagem elo(cenario.usuarios, "Nao existe usuario com esse ID para ser o jogador.");
    PedidoCampanha pedido = cenario.pedido(99);
    try {
        elo.verificar(pedido);
        VERIFICAR(false);
    } catch (const IdInvalidoException& e) {
        VERIFICAR(std::string(e.what()) == "Nao existe usuario com esse ID para ser o jogador.");
    }
}

// ---------- Cadeias montadas ----------

TESTE(cadeia_de_entrar_deve_aceitar_o_jogador_com_o_seu_personagem) {
    CenarioCadeia cenario;
    auto cadeia = CadeiasChecagem::entrarNaCampanha(cenario.campanhas, cenario.usuarios,
                                                    cenario.personagens);
    PedidoCampanha pedido = cenario.pedido(cenario.jogador, cenario.personagem);
    cadeia->verificar(pedido);
    VERIFICAR(pedido.campanha.has_value() && pedido.personagem.has_value());
}

TESTE(cadeia_de_entrar_deve_mostrar_a_primeira_regra_violada) {
    // Campanha encerrada E cheia: o status vem antes da vaga.
    CenarioCadeia cenario;
    const int outro = cenario.usuarios.adicionar(Usuario("outro", kSenhaValida, Papel::JOGADOR));
    const int dele = cenario.personagens.adicionar(Personagem(outro, Ficha{"Gimli", 1, 10, Atributos{}}));
    cenario.controle.entrar(cenario.campanha, outro, dele);
    cenario.controle.editar(cenario.mestre, cenario.campanha,
                            CenarioCadeia::dados(1, StatusCampanha::ENCERRADA));
    auto cadeia = CadeiasChecagem::entrarNaCampanha(cenario.campanhas, cenario.usuarios,
                                                    cenario.personagens);
    PedidoCampanha pedido = cenario.pedido(cenario.jogador, cenario.personagem);

    VERIFICAR_LANCA(cadeia->verificar(pedido), CampanhaEncerradaException);
}

TESTE(cadeia_de_entrar_deve_conferir_o_papel_antes_do_personagem) {
    // O mestre com um personagem inexistente: a falta de papel aparece primeiro.
    CenarioCadeia cenario;
    auto cadeia = CadeiasChecagem::entrarNaCampanha(cenario.campanhas, cenario.usuarios,
                                                    cenario.personagens);
    PedidoCampanha pedido = cenario.pedido(cenario.mestre, 99);
    VERIFICAR_LANCA(cadeia->verificar(pedido), PermissaoNegadaException);
}

TESTE(cadeia_de_rolagens_deve_achar_a_participacao_do_jogador_e_nenhuma_do_mestre) {
    CenarioCadeia cenario;
    cenario.controle.entrar(cenario.campanha, cenario.jogador, cenario.personagem);
    auto cadeia = CadeiasChecagem::usarRolagens(cenario.campanhas, cenario.usuarios);

    PedidoCampanha doJogador = cenario.pedido(cenario.jogador);
    cadeia->verificar(doJogador);
    PedidoCampanha doMestre = cenario.pedido(cenario.mestre);
    cadeia->verificar(doMestre);

    VERIFICAR(doJogador.participacao &&
              doJogador.participacao->getIdPersonagem() == cenario.personagem);
    VERIFICAR(!doMestre.participacao.has_value());
}

TESTE(cadeia_de_rolagens_deve_recusar_quem_nao_participa) {
    CenarioCadeia cenario;
    auto cadeia = CadeiasChecagem::usarRolagens(cenario.campanhas, cenario.usuarios);
    PedidoCampanha pedido = cenario.pedido(cenario.jogador);
    VERIFICAR_LANCA(cadeia->verificar(pedido), SemParticipacaoAtivaException);
}

TESTE(cadeia_do_mestre_deve_dizer_a_acao_recusada) {
    CenarioCadeia cenario;
    auto cadeia = CadeiasChecagem::mestreDaCampanha(cenario.campanhas, "editar a campanha");
    PedidoCampanha pedido = cenario.pedido(cenario.jogador);
    try {
        cadeia->verificar(pedido);
        VERIFICAR(false);
    } catch (const PermissaoNegadaException& e) {
        VERIFICAR(std::string(e.what()) == "Apenas o mestre da campanha pode editar a campanha.");
    }
}

TESTE(cadeia_com_campanha_inexistente_deve_parar_no_primeiro_elo) {
    CenarioCadeia cenario;
    auto cadeia = CadeiasChecagem::usarRolagens(cenario.campanhas, cenario.usuarios);
    PedidoCampanha pedido = cenario.pedido(99);  // usuario tambem inexistente
    pedido.idCampanha = 99;
    try {
        cadeia->verificar(pedido);
        VERIFICAR(false);
    } catch (const IdInvalidoException& e) {
        VERIFICAR(std::string(e.what()) == "Nao existe campanha com esse ID.");
    }
    VERIFICAR(!pedido.usuario.has_value());
}
