#include <cstdint>
#include <string>
#include <vector>

#include "../src/business/command/AbrirEscudoMestreComando.h"
#include "../src/business/command/InvocadorComandos.h"
#include "../src/business/control/FacadeSingletonController.h"
#include "../src/business/escudo/EscudoMestre.h"
#include "../src/business/escudo/EscudoMestreProtegido.h"
#include "../src/business/exception/Excecoes.h"
#include "../src/business/log/ILogger.h"
#include "../src/infra/RepositorioAcessoMemoria.h"
#include "../src/infra/RepositorioCampanhaMemoria.h"
#include "../src/infra/RepositorioMemoria.h"
#include "../src/infra/RepositorioPersonagemMemoria.h"
#include "../src/infra/RepositorioRolagemMemoria.h"
#include "TestRunner.h"

// Testes do Escudo do Mestre (UC06, RF26) e do padrao Proxy (ADR-0014): o
// proxy de protecao, o escudo real e a fachada.

namespace {

const std::string kSenhaValida = "Senha@123";
constexpr std::int64_t kInstante = 1700000000;

class LoggerEspiao : public ILogger {
public:
    void info(const std::string& mensagem) override { linhas.push_back("INFO " + mensagem); }
    void aviso(const std::string& mensagem) override { linhas.push_back("WARN " + mensagem); }
    void erro(const std::string& mensagem) override { linhas.push_back("ERROR " + mensagem); }

    bool registrou(const std::string& linha) const {
        for (const std::string& registrada : linhas) {
            if (registrada == linha) return true;
        }
        return false;
    }

    std::vector<std::string> linhas;
};

// Escudo real de teste: conta quantas vezes foi aberto.
class EscudoEspiao : public IEscudoMestre {
public:
    VisaoEscudo abrir(int, int) const override {
        ++aberturas;
        return VisaoEscudo{};
    }
    mutable int aberturas = 0;
};

DadosCampanha dadosCampanha(const std::string& nome = "A Mina Perdida") {
    DadosCampanha dados;
    dados.nome = nome;
    dados.descricao = "Aventura em Phandelver";
    dados.limiteJogadores = 3;
    return dados;
}

// Fachada com um mestre, dois jogadores com personagens na campanha do
// mestre, um jogador de fora e outro mestre.
struct CenarioEscudo {
    RepositorioMemoria usuarios;
    RepositorioPersonagemMemoria personagens;
    RepositorioAcessoMemoria acessos;
    RepositorioCampanhaMemoria campanhas;
    RepositorioRolagemMemoria rolagens;
    LoggerEspiao logger;
    FacadeSingletonController& fachada = FacadeSingletonController::getInstancia();
    int mestre = 0;
    int outroMestre = 0;
    int jogador = 0;
    int outroJogador = 0;
    int deFora = 0;
    int thorin = 0;
    int gimli = 0;
    int campanha = 0;

    CenarioEscudo() {
        fachada.inicializar(usuarios, personagens, acessos, campanhas, rolagens,
                            [] { return kInstante; });
        fachada.definirLogger(logger);
        mestre = fachada.criarConta(Usuario("isac", kSenhaValida, Papel::MESTRE));
        outroMestre = fachada.criarConta(Usuario("bia", kSenhaValida, Papel::MESTRE));
        jogador = fachada.criarConta(Usuario("lia", kSenhaValida, Papel::JOGADOR));
        outroJogador = fachada.criarConta(Usuario("tor", kSenhaValida, Papel::JOGADOR));
        deFora = fachada.criarConta(Usuario("mel", kSenhaValida, Papel::JOGADOR));
        Atributos fortes;
        fortes.forca = 16;
        thorin = fachada.criarPersonagem(Personagem(jogador, Ficha{"Thorin", 3, 27, fortes}));
        gimli = fachada.criarPersonagem(Personagem(outroJogador, Ficha{"Gimli", 2, 18, Atributos{}}));
        campanha = fachada.criarCampanha(Campanha(mestre, dadosCampanha()));
        fachada.entrarNaCampanha(campanha, jogador, thorin);
        fachada.entrarNaCampanha(campanha, outroJogador, gimli);
    }
};

}  // namespace

// ---------- Proxy de protecao ----------

TESTE(proxy_deve_repassar_ao_escudo_real_quando_quem_pede_e_o_mestre) {
    RepositorioCampanhaMemoria campanhas;
    const int id = campanhas.adicionar(Campanha(1, dadosCampanha()));
    EscudoEspiao real;
    EscudoMestreProtegido proxy(real, campanhas);

    proxy.abrir(id, 1);

    VERIFICAR(real.aberturas == 1);
}

TESTE(proxy_deve_recusar_quem_nao_e_o_mestre_sem_abrir_o_escudo_real) {
    RepositorioCampanhaMemoria campanhas;
    const int id = campanhas.adicionar(Campanha(1, dadosCampanha()));
    EscudoEspiao real;
    EscudoMestreProtegido proxy(real, campanhas);

    try {
        proxy.abrir(id, 2);
        VERIFICAR(false);
    } catch (const PermissaoNegadaException& e) {
        VERIFICAR(std::string(e.what()) == "Apenas o mestre da campanha pode abrir o escudo.");
    }
    VERIFICAR(real.aberturas == 0);
}

TESTE(proxy_com_campanha_inexistente_deve_lancar_id_invalido_sem_abrir_o_real) {
    RepositorioCampanhaMemoria campanhas;
    EscudoEspiao real;
    EscudoMestreProtegido proxy(real, campanhas);

    VERIFICAR_LANCA(proxy.abrir(9, 1), IdInvalidoException);
    VERIFICAR(real.aberturas == 0);
}

TESTE(comando_deve_usar_o_escudo_pela_interface) {
    // O comando nao sabe se recebeu o proxy ou o real: so conhece IEscudoMestre.
    EscudoEspiao escudo;
    LoggerEspiao logger;
    InvocadorComandos invocador;
    AbrirEscudoMestreComando comando(escudo, 1, 1, logger);

    invocador.executar(comando, logger);

    VERIFICAR(escudo.aberturas == 1);
    VERIFICAR(logger.registrou("INFO Escudo do mestre aberto: campanha 1"));
}

// ---------- Escudo real (o que o mestre ve) ----------

TESTE(escudo_deve_mostrar_a_ficha_completa_dos_participantes_ativos) {
    CenarioEscudo cenario;
    cenario.fachada.sairDaCampanha(cenario.outroJogador, cenario.campanha, cenario.gimli);

    const VisaoEscudo visao = cenario.fachada.abrirEscudoMestre(cenario.campanha, cenario.mestre);

    VERIFICAR(visao.campanha.getId() == cenario.campanha);
    VERIFICAR(visao.fichas.size() == 1);
    VERIFICAR(visao.fichas[0].loginJogador == "lia");
    VERIFICAR(visao.fichas[0].personagem.getFicha().nome == "Thorin");
    VERIFICAR(visao.fichas[0].personagem.getFicha().pontosDeVida == 27);
    VERIFICAR(visao.fichas[0].personagem.getFicha().atributos.forca == 16);
}

TESTE(escudo_deve_contar_as_rolagens_de_cada_jogador_e_o_total) {
    CenarioEscudo cenario;
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20", "Ataque");
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d6", "Dano");
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "");

    const VisaoEscudo visao = cenario.fachada.abrirEscudoMestre(cenario.campanha, cenario.mestre);

    VERIFICAR(visao.totalRolagens == 3);
    VERIFICAR(visao.fichas[0].rolagens == 2);  // lia
    VERIFICAR(visao.fichas[1].rolagens == 0);  // tor
}

TESTE(escudo_de_campanha_sem_jogadores_deve_vir_sem_fichas) {
    CenarioEscudo cenario;
    const int vazia = cenario.fachada.criarCampanha(Campanha(cenario.mestre, dadosCampanha("Strahd")));

    const VisaoEscudo visao = cenario.fachada.abrirEscudoMestre(vazia, cenario.mestre);

    VERIFICAR(visao.fichas.empty());
    VERIFICAR(visao.totalRolagens == 0);
}

// ---------- Fachada: o pedido passa pelo proxy ----------

TESTE(jogador_participante_nao_deve_abrir_o_escudo) {
    CenarioEscudo cenario;
    VERIFICAR_LANCA(cenario.fachada.abrirEscudoMestre(cenario.campanha, cenario.jogador),
                    PermissaoNegadaException);
}

TESTE(outro_mestre_e_jogador_de_fora_nao_devem_abrir_o_escudo) {
    CenarioEscudo cenario;
    VERIFICAR_LANCA(cenario.fachada.abrirEscudoMestre(cenario.campanha, cenario.outroMestre),
                    PermissaoNegadaException);
    VERIFICAR_LANCA(cenario.fachada.abrirEscudoMestre(cenario.campanha, cenario.deFora),
                    PermissaoNegadaException);
}

TESTE(escudo_de_campanha_inexistente_deve_lancar_id_invalido) {
    CenarioEscudo cenario;
    VERIFICAR_LANCA(cenario.fachada.abrirEscudoMestre(99, cenario.mestre), IdInvalidoException);
}

TESTE(fachada_deve_registrar_no_log_o_escudo_aberto_e_o_recusado) {
    CenarioEscudo cenario;
    cenario.fachada.abrirEscudoMestre(cenario.campanha, cenario.mestre);
    try {
        cenario.fachada.abrirEscudoMestre(cenario.campanha, cenario.jogador);
    } catch (const PermissaoNegadaException&) {
    }

    const std::string campanha = std::to_string(cenario.campanha);
    VERIFICAR(cenario.logger.registrou("INFO Escudo do mestre aberto: campanha " + campanha));
    VERIFICAR(cenario.logger.registrou(
        "WARN Escudo da campanha " + campanha + " recusado (usuario " +
        std::to_string(cenario.jogador) +
        "): Apenas o mestre da campanha pode abrir o escudo."));
}
