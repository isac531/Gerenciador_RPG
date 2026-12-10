#include <string>
#include <vector>

#include "../src/business/control/ControleCampanha.h"
#include "../src/business/control/ControleCriarConta.h"
#include "../src/business/control/ControlePersonagem.h"
#include "../src/business/control/ControleRolagem.h"
#include "../src/business/control/ControleUsuarios.h"
#include "../src/business/exception/Excecoes.h"
#include "../src/business/observer/IObservadorExclusao.h"
#include "../src/business/observer/PublicadorExclusoes.h"
#include "../src/business/sorteio/SorteadorPadrao.h"
#include "../src/infra/RepositorioCampanhaMemoria.h"
#include "../src/infra/RepositorioMemoria.h"
#include "../src/infra/RepositorioPersonagemMemoria.h"
#include "../src/infra/RepositorioRolagemMemoria.h"
#include "TestRunner.h"

// Testes do padrao Observer nas exclusoes em cascata (ADR-0012): o
// publicador, a ordem dos avisos e o que cada controle faz ao ser avisado.

namespace {

const std::string kSenhaValida = "Senha@123";

// Observador de teste: anota cada aviso recebido ("usuario 1", "campanha 2"...).
class ObservadorEspiao : public IObservadorExclusao {
public:
    explicit ObservadorEspiao(std::vector<std::string>& avisos, std::string nome = "")
        : avisos_(avisos), prefixo_(nome.empty() ? "" : nome + ": ") {}

    void aoExcluirUsuario(int id) override { anotar("usuario", id); }
    void aoExcluirPersonagem(int id) override { anotar("personagem", id); }
    void aoExcluirCampanha(int id) override { anotar("campanha", id); }

private:
    void anotar(const std::string& entidade, int id) {
        avisos_.push_back(prefixo_ + entidade + " " + std::to_string(id));
    }

    std::vector<std::string>& avisos_;
    std::string prefixo_;
};

// Observador que so se interessa por usuarios (os outros avisos ficam no padrao).
class SoUsuarios : public IObservadorExclusao {
public:
    void aoExcluirUsuario(int) override { ++avisos; }
    int avisos = 0;
};

// Observador cuja gravacao falha (simula disco cheio ao apagar um dependente).
class ObservadorSemEspaco : public IObservadorExclusao {
public:
    void aoExcluirUsuario(int) override { throw FalhaArmazenamentoException("disco cheio"); }
};

// Repositorios e controles em memoria, ligados como a fachada liga.
struct CenarioExclusao {
    RepositorioMemoria usuarios;
    RepositorioPersonagemMemoria personagens;
    RepositorioCampanhaMemoria campanhas;
    RepositorioRolagemMemoria rolagens;
    PublicadorExclusoes exclusoes;
    SorteadorPadrao sorteador{7};
    ControleCriarConta criarConta{usuarios};
    ControleUsuarios controleUsuarios{usuarios, exclusoes};
    ControlePersonagem controlePersonagem{personagens, usuarios, exclusoes};
    ControleCampanha controleCampanha{campanhas, usuarios, personagens, exclusoes};
    ControleRolagem controleRolagem{rolagens, campanhas, usuarios, sorteador};

    CenarioExclusao() {
        exclusoes.inscrever(controlePersonagem);
        exclusoes.inscrever(controleCampanha);
        exclusoes.inscrever(controleRolagem);
    }

    int criarUsuario(const std::string& login, Papel papel) {
        return criarConta.criarConta(Usuario(login, kSenhaValida, papel));
    }

    int criarPersonagem(int dono, const std::string& nome) {
        return controlePersonagem.criar(Personagem(dono, Ficha{nome, 1, 10, Atributos{}}));
    }

    int criarCampanha(int mestre, const std::string& nome) {
        DadosCampanha dados;
        dados.nome = nome;
        dados.descricao = "Aventura";
        dados.limiteJogadores = 4;
        return controleCampanha.criar(Campanha(mestre, dados));
    }
};

}  // namespace

// ---------- Publicador (Subject) ----------

TESTE(publicador_deve_avisar_os_observadores_na_ordem_de_inscricao) {
    std::vector<std::string> avisos;
    ObservadorEspiao primeiro(avisos, "A");
    ObservadorEspiao segundo(avisos, "B");
    PublicadorExclusoes publicador;
    publicador.inscrever(primeiro);
    publicador.inscrever(segundo);

    publicador.avisarExclusaoCampanha(3);

    VERIFICAR(avisos == std::vector<std::string>({"A: campanha 3", "B: campanha 3"}));
}

TESTE(inscrever_o_mesmo_observador_duas_vezes_nao_deve_duplicar_o_aviso) {
    std::vector<std::string> avisos;
    ObservadorEspiao observador(avisos);
    PublicadorExclusoes publicador;
    publicador.inscrever(observador);
    publicador.inscrever(observador);

    publicador.avisarExclusaoUsuario(1);

    VERIFICAR(publicador.quantidadeObservadores() == 1);
    VERIFICAR(avisos.size() == 1);
}

TESTE(observador_com_inscricao_cancelada_nao_deve_ser_avisado) {
    std::vector<std::string> avisos;
    ObservadorEspiao observador(avisos);
    PublicadorExclusoes publicador;
    publicador.inscrever(observador);
    publicador.cancelarInscricao(observador);

    publicador.avisarExclusaoPersonagem(2);

    VERIFICAR(avisos.empty());
    VERIFICAR(publicador.quantidadeObservadores() == 0);
}

TESTE(observador_deve_receber_so_os_avisos_que_sobrescreve) {
    SoUsuarios observador;
    PublicadorExclusoes publicador;
    publicador.inscrever(observador);

    publicador.avisarExclusaoPersonagem(1);
    publicador.avisarExclusaoCampanha(1);
    publicador.avisarExclusaoUsuario(1);

    VERIFICAR(observador.avisos == 1);
}

// ---------- Controles como Subject: quando avisar ----------

TESTE(excluir_usuario_deve_avisar_antes_de_remover_e_em_cascata) {
    CenarioExclusao cenario;
    const int mestre = cenario.criarUsuario("mestre", Papel::MESTRE);
    const int jogador = cenario.criarUsuario("jogador", Papel::JOGADOR);
    const int campanha = cenario.criarCampanha(mestre, "Phandelver");
    const int personagem = cenario.criarPersonagem(jogador, "Thorin");
    std::vector<std::string> avisos;
    ObservadorEspiao espiao(avisos);
    cenario.exclusoes.inscrever(espiao);

    VERIFICAR(cenario.controleUsuarios.excluirConta(mestre));
    VERIFICAR(cenario.controleUsuarios.excluirConta(jogador));

    // O mestre leva a campanha dele; o jogador, o personagem dele.
    VERIFICAR(avisos == std::vector<std::string>({"campanha " + std::to_string(campanha),
                                                  "usuario " + std::to_string(mestre),
                                                  "personagem " + std::to_string(personagem),
                                                  "usuario " + std::to_string(jogador)}));
    VERIFICAR(cenario.controleCampanha.quantidade() == 0);
    VERIFICAR(cenario.controlePersonagem.quantidade() == 0);
}

TESTE(excluir_entidade_inexistente_nao_deve_avisar_ninguem) {
    CenarioExclusao cenario;
    std::vector<std::string> avisos;
    ObservadorEspiao espiao(avisos);
    cenario.exclusoes.inscrever(espiao);

    VERIFICAR(!cenario.controleUsuarios.excluirConta(9));
    VERIFICAR(!cenario.controlePersonagem.excluir(9));
    VERIFICAR(!cenario.controleCampanha.excluir(1, 9));

    VERIFICAR(avisos.empty());
}

TESTE(exclusao_de_campanha_recusada_nao_deve_avisar_ninguem) {
    CenarioExclusao cenario;
    const int mestre = cenario.criarUsuario("mestre", Papel::MESTRE);
    const int outro = cenario.criarUsuario("outro", Papel::MESTRE);
    const int campanha = cenario.criarCampanha(mestre, "Phandelver");
    std::vector<std::string> avisos;
    ObservadorEspiao espiao(avisos);
    cenario.exclusoes.inscrever(espiao);

    VERIFICAR_LANCA(cenario.controleCampanha.excluir(outro, campanha), PermissaoNegadaException);

    VERIFICAR(avisos.empty());
    VERIFICAR(cenario.controleCampanha.quantidade() == 1);
}

TESTE(falha_ao_apagar_dependente_deve_manter_o_usuario) {
    CenarioExclusao cenario;
    const int id = cenario.criarUsuario("isac", Papel::JOGADOR);
    ObservadorSemEspaco semEspaco;
    cenario.exclusoes.inscrever(semEspaco);

    VERIFICAR_LANCA(cenario.controleUsuarios.excluirConta(id), FalhaArmazenamentoException);

    VERIFICAR(cenario.controleUsuarios.quantidade() == 1);
}

// ---------- Controles como Observer: o que cada um faz ao ser avisado ----------

TESTE(controle_de_personagem_avisado_deve_excluir_os_personagens_do_usuario) {
    CenarioExclusao cenario;
    const int dono = cenario.criarUsuario("isac", Papel::JOGADOR);
    const int outro = cenario.criarUsuario("allejandro", Papel::JOGADOR);
    cenario.criarPersonagem(dono, "Thorin");
    const int mantido = cenario.criarPersonagem(outro, "Gimli");

    cenario.controlePersonagem.aoExcluirUsuario(dono);

    VERIFICAR(cenario.controlePersonagem.quantidade() == 1);
    VERIFICAR(cenario.controlePersonagem.buscar(mantido).has_value());
}

TESTE(controle_de_campanha_avisado_deve_tirar_o_personagem_das_campanhas) {
    CenarioExclusao cenario;
    const int mestre = cenario.criarUsuario("mestre", Papel::MESTRE);
    const int jogador = cenario.criarUsuario("jogador", Papel::JOGADOR);
    const int campanha = cenario.criarCampanha(mestre, "Phandelver");
    const int personagem = cenario.criarPersonagem(jogador, "Thorin");
    cenario.controleCampanha.entrar(campanha, jogador, personagem);

    cenario.controleCampanha.aoExcluirPersonagem(personagem);

    VERIFICAR(cenario.controleCampanha.buscar(campanha)->getParticipacoes().empty());
}

TESTE(controle_de_rolagem_avisado_deve_apagar_o_historico_da_campanha) {
    CenarioExclusao cenario;
    const int mestre = cenario.criarUsuario("mestre", Papel::MESTRE);
    const int excluida = cenario.criarCampanha(mestre, "Phandelver");
    const int mantida = cenario.criarCampanha(mestre, "Strahd");
    cenario.controleRolagem.rolar(excluida, mestre, "1d20", "");
    cenario.controleRolagem.rolar(mantida, mestre, "1d20", "");

    cenario.controleRolagem.aoExcluirCampanha(excluida);

    VERIFICAR(cenario.controleRolagem.quantidade() == 1);
    VERIFICAR(cenario.controleRolagem.listarDaCampanha(mantida, mestre).size() == 1);
}

TESTE(nova_entidade_dependente_so_precisa_se_inscrever_para_ser_apagada_em_cascata) {
    // Simula uma entidade futura (ex.: NPC do mestre): basta inscrever o
    // controle dela, sem mudar ExcluirUsuarioComando nem os outros controles.
    CenarioExclusao cenario;
    const int mestre = cenario.criarUsuario("mestre", Papel::MESTRE);
    SoUsuarios npcs;
    cenario.exclusoes.inscrever(npcs);

    cenario.controleUsuarios.excluirConta(mestre);

    VERIFICAR(npcs.avisos == 1);
}
