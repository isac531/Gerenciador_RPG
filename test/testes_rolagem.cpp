#include <fstream>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "../src/business/command/RealizarRolagemComando.h"
#include "../src/business/command/InvocadorComandos.h"
#include "../src/business/control/ControleRolagem.h"
#include "../src/business/control/FacadeSingletonController.h"
#include "../src/business/exception/Excecoes.h"
#include "../src/business/log/ILogger.h"
#include "../src/business/model/ExpressaoRolagem.h"
#include "../src/business/model/TipoDado.h"
#include "../src/business/sorteio/ISorteador.h"
#include "../src/business/sorteio/SorteadorPadrao.h"
#include "../src/business/validation/RegrasRolagem.h"
#include "../src/infra/FabricaArquivoBinario.h"
#include "../src/infra/FabricaMemoria.h"
#include "../src/infra/RepositorioAcessoMemoria.h"
#include "../src/infra/RepositorioCampanhaMemoria.h"
#include "../src/infra/RepositorioMemoria.h"
#include "../src/infra/RepositorioPersonagemMemoria.h"
#include "../src/infra/RepositorioRolagemArquivoBinario.h"
#include "../src/infra/RepositorioRolagemMemoria.h"
#include "ArquivoTemporario.h"
#include "TestRunner.h"

// Testes das rolagens (UC08, UC22, UC23) e da Participacao ligada a elas:
// expressao NdX+M, regras de validacao, sorteio controlado, repositorios,
// permissoes (mestre x jogador com participacao ativa), comandos e fachada.

namespace {

const std::string kSenhaValida = "Senha@123";
constexpr std::int64_t kInstante = 1700000000;

// Sorteador de valores combinados: devolve a sequencia na ordem (e volta ao
// inicio quando acaba) e guarda os limites pedidos em cada sorteio.
class SorteadorSequencia : public ISorteador {
public:
    explicit SorteadorSequencia(std::vector<int> valores = {}) : valores(std::move(valores)) {}

    int sortear(int minimo, int maximo) override {
        chamadas.emplace_back(minimo, maximo);
        if (valores.empty()) return minimo;
        return valores[indice++ % valores.size()];
    }

    std::vector<int> valores;
    std::size_t indice = 0;
    std::vector<std::pair<int, int>> chamadas;
};

// Repositorio de rolagens cuja gravacao pode passar a falhar (simula disco cheio).
class RepositorioRolagemInstavel : public RepositorioRolagemMemoria {
public:
    int adicionar(const Rolagem& rolagem) override {
        if (falhar) throw FalhaArmazenamentoException("disco cheio");
        return RepositorioRolagemMemoria::adicionar(rolagem);
    }

    bool falhar = false;
};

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

DadosRolagem dadosRolagem(int quantidade, int faces, int modificador = 0,
                          const std::string& motivo = "") {
    DadosRolagem dados;
    dados.quantidade = quantidade;
    dados.faces = faces;
    dados.modificador = modificador;
    dados.motivo = motivo;
    return dados;
}

Rolagem rolagemPronta(int idCampanha, int idUsuario, int idPersonagem, DadosRolagem dados,
                      std::vector<int> resultados, std::int64_t dataHora = kInstante) {
    return Rolagem(idCampanha, idUsuario, idPersonagem, std::move(dados), std::move(resultados),
                   dataHora);
}

DadosCampanha dadosCampanha(const std::string& nome = "A Mina Perdida", int limite = 3) {
    DadosCampanha dados;
    dados.nome = nome;
    dados.descricao = "Aventura em Phandelver";
    dados.limiteJogadores = limite;
    return dados;
}

// Fachada com sorteador combinado, dois mestres (isac e bia) e tres jogadores
// (lia, tor e mel). Campanha 1, de isac, com lia participando (personagem
// Thorin); tor e mel nao participam.
struct CenarioRolagem {
    RepositorioMemoria usuarios;
    RepositorioPersonagemMemoria personagens;
    RepositorioAcessoMemoria acessos;
    RepositorioCampanhaMemoria campanhas;
    RepositorioRolagemInstavel rolagens;
    SorteadorSequencia sorteador;
    LoggerEspiao logger;
    FacadeSingletonController& fachada = FacadeSingletonController::getInstancia();
    int mestre = 0;
    int outroMestre = 0;
    int jogador = 0;
    int outroJogador = 0;
    int terceiroJogador = 0;
    int personagemDoJogador = 0;
    int personagemDoOutroJogador = 0;
    int campanha = 0;

    CenarioRolagem() {
        fachada.inicializar(usuarios, personagens, acessos, campanhas, rolagens,
                            [] { return kInstante; }, &sorteador);
        fachada.definirLogger(logger);
        mestre = fachada.criarConta(Usuario("isac", kSenhaValida, Papel::MESTRE));
        outroMestre = fachada.criarConta(Usuario("bia", kSenhaValida, Papel::MESTRE));
        jogador = fachada.criarConta(Usuario("lia", kSenhaValida, Papel::JOGADOR));
        outroJogador = fachada.criarConta(Usuario("tor", kSenhaValida, Papel::JOGADOR));
        terceiroJogador = fachada.criarConta(Usuario("mel", kSenhaValida, Papel::JOGADOR));
        personagemDoJogador = criarPersonagem(jogador, "Thorin");
        personagemDoOutroJogador = criarPersonagem(outroJogador, "Gimli");
        campanha = fachada.criarCampanha(Campanha(mestre, dadosCampanha()));
        fachada.entrarNaCampanha(campanha, jogador, personagemDoJogador);
    }

    int criarPersonagem(int dono, const std::string& nome) {
        return fachada.criarPersonagem(Personagem(dono, Ficha{nome, 3, 27, Atributos{}}));
    }

    int outraCampanha(const std::string& nome = "Tormenta") {
        return fachada.criarCampanha(Campanha(mestre, dadosCampanha(nome)));
    }
};

}  // namespace

// ---------- Expressao NdX+M ----------

TESTE(deve_ler_expressoes_de_dados_validas) {
    DadosRolagem d = analisarExpressao("1d20");
    VERIFICAR(d.quantidade == 1 && d.faces == 20 && d.modificador == 0 && d.motivo.empty());
    d = analisarExpressao("3d6+2");
    VERIFICAR(d.quantidade == 3 && d.faces == 6 && d.modificador == 2);
    d = analisarExpressao("2d8-1");
    VERIFICAR(d.quantidade == 2 && d.faces == 8 && d.modificador == -1);
    d = analisarExpressao("d20");
    VERIFICAR(d.quantidade == 1 && d.faces == 20);
    d = analisarExpressao("4D6");
    VERIFICAR(d.quantidade == 4 && d.faces == 6);
    d = analisarExpressao("  2 d 6 + 3 ");
    VERIFICAR(d.quantidade == 2 && d.faces == 6 && d.modificador == 3);
    d = analisarExpressao("1d100+0");
    VERIFICAR(d.faces == 100 && d.modificador == 0);
}

TESTE(deve_recusar_expressoes_de_dados_mal_formadas) {
    const std::vector<std::string> invalidas = {"",     "abc",   "d",     "2d",   "2x6",    "2d6+",
                                                "2d6*3", "2d6+3+1", "2d-6", "-1d6", "1.5d6", "20",
                                                "2d6 3", "1 0d6", "2d6 + 3 4", "d+3",  "++",    "2dd6"};
    for (const std::string& texto : invalidas) {
        VERIFICAR_LANCA(analisarExpressao(texto), ExpressaoRolagemInvalidaException);
    }
}

TESTE(expressao_com_numeros_gigantes_deve_ser_lida_e_recusada_pelas_regras) {
    const DadosRolagem muitos = analisarExpressao("99999999999d6");
    VERIFICAR(muitos.quantidade > QUANTIDADE_DADOS_MAXIMA);
    VERIFICAR_LANCA(QuantidadeDadosRegra().validar(muitos), QuantidadeDadosInvalidaException);
    const DadosRolagem modificador = analisarExpressao("1d20+99999999999");
    VERIFICAR_LANCA(ModificadorRolagemRegra().validar(modificador),
                    ModificadorRolagemInvalidoException);
}

TESTE(deve_escrever_os_dados_como_expressao) {
    VERIFICAR(formatarExpressao(dadosRolagem(2, 6, 3)) == "2d6+3");
    VERIFICAR(formatarExpressao(dadosRolagem(1, 20)) == "1d20");
    VERIFICAR(formatarExpressao(dadosRolagem(2, 8, -1)) == "2d8-1");
}

TESTE(tipos_de_dado_validos_sao_d4_d6_d8_d10_d12_d20_e_d100) {
    for (int faces : {4, 6, 8, 10, 12, 20, 100}) VERIFICAR(ehTipoDadoValido(faces));
    for (int faces : {-6, 0, 1, 2, 3, 7, 11, 21, 101}) VERIFICAR(!ehTipoDadoValido(faces));
    VERIFICAR(nomeDoDado(20) == "D20" && nomeDoDado(100) == "D100");
}

// ---------- Regras de validacao ----------

TESTE(deve_aceitar_pedido_de_rolagem_valido) {
    const DadosRolagem dados = dadosRolagem(2, 6, 3, "Ataque com a espada");
    VERIFICAR_NAO_LANCA(QuantidadeDadosRegra().validar(dados));
    VERIFICAR_NAO_LANCA(TipoDadoRegra().validar(dados));
    VERIFICAR_NAO_LANCA(ModificadorRolagemRegra().validar(dados));
    VERIFICAR_NAO_LANCA(MotivoRolagemRegra().validar(dados));
}

TESTE(deve_recusar_quantidade_de_dados_fora_de_1_a_20) {
    VERIFICAR_NAO_LANCA(QuantidadeDadosRegra().validar(dadosRolagem(1, 6)));
    VERIFICAR_NAO_LANCA(QuantidadeDadosRegra().validar(dadosRolagem(20, 6)));
    VERIFICAR_LANCA(QuantidadeDadosRegra().validar(dadosRolagem(0, 6)), QuantidadeDadosInvalidaException);
    VERIFICAR_LANCA(QuantidadeDadosRegra().validar(dadosRolagem(21, 6)), QuantidadeDadosInvalidaException);
}

TESTE(deve_recusar_dado_que_nao_e_do_sistema) {
    VERIFICAR_NAO_LANCA(TipoDadoRegra().validar(dadosRolagem(1, 100)));
    VERIFICAR_LANCA(TipoDadoRegra().validar(dadosRolagem(1, 7)), TipoDadoInvalidoException);
    VERIFICAR_LANCA(TipoDadoRegra().validar(dadosRolagem(1, 0)), TipoDadoInvalidoException);
}

TESTE(deve_recusar_modificador_fora_de_menos_100_a_mais_100) {
    VERIFICAR_NAO_LANCA(ModificadorRolagemRegra().validar(dadosRolagem(1, 20, -100)));
    VERIFICAR_NAO_LANCA(ModificadorRolagemRegra().validar(dadosRolagem(1, 20, 100)));
    VERIFICAR_LANCA(ModificadorRolagemRegra().validar(dadosRolagem(1, 20, 101)),
                    ModificadorRolagemInvalidoException);
    VERIFICAR_LANCA(ModificadorRolagemRegra().validar(dadosRolagem(1, 20, -101)),
                    ModificadorRolagemInvalidoException);
}

TESTE(deve_recusar_motivo_com_101_caracteres) {
    VERIFICAR_NAO_LANCA(MotivoRolagemRegra().validar(dadosRolagem(1, 20, 0, "")));
    VERIFICAR_NAO_LANCA(MotivoRolagemRegra().validar(dadosRolagem(1, 20, 0, std::string(100, 'a'))));
    VERIFICAR_LANCA(MotivoRolagemRegra().validar(dadosRolagem(1, 20, 0, std::string(101, 'a'))),
                    MotivoRolagemInvalidoException);
}

TESTE(mensagens_das_regras_de_rolagem_devem_dizer_a_regra_violada) {
    VERIFICAR(std::string(ExpressaoRolagemInvalidaException().what()) ==
              "Expressao invalida. Use NdX+M, por exemplo 2d6+3.");
    VERIFICAR(std::string(QuantidadeDadosInvalidaException().what()) ==
              "A quantidade de dados deve estar entre 1 e 20.");
    VERIFICAR(std::string(TipoDadoInvalidoException().what()) ==
              "O dado deve ser D4, D6, D8, D10, D12, D20 ou D100.");
    VERIFICAR(std::string(ModificadorRolagemInvalidoException().what()) ==
              "O modificador deve estar entre -100 e +100.");
    VERIFICAR(std::string(MotivoRolagemInvalidoException().what()) ==
              "O motivo da rolagem deve ter no maximo 100 caracteres.");
}

// ---------- Modelo da Rolagem ----------

TESTE(rolagem_deve_somar_os_dados_e_o_modificador) {
    const Rolagem rolagem = rolagemPronta(1, 3, 5, dadosRolagem(3, 6, 2, "Bola de fogo"), {4, 5, 6});
    VERIFICAR(rolagem.soma() == 15 && rolagem.total() == 17);
    VERIFICAR(rolagem.expressao() == "3d6+2");
    VERIFICAR(rolagem.getIdCampanha() == 1 && rolagem.getIdUsuario() == 3 && rolagem.getIdPersonagem() == 5);
    VERIFICAR(rolagem.getDados().motivo == "Bola de fogo" && rolagem.getDataHora() == kInstante);
    VERIFICAR(!rolagem.foiDoMestre());
}

TESTE(rolagem_pode_ter_total_negativo_e_a_do_mestre_nao_tem_personagem) {
    const Rolagem rolagem = rolagemPronta(1, 1, SEM_ID, dadosRolagem(1, 4, -10), {2});
    VERIFICAR(rolagem.total() == -8);
    VERIFICAR(rolagem.foiDoMestre());
}

TESTE(rolagem_com_id_deve_ser_uma_copia) {
    const Rolagem original = rolagemPronta(1, 3, 5, dadosRolagem(1, 20), {7});
    const Rolagem comId = original.comId(9);
    VERIFICAR(comId.getId() == 9 && original.getId() == SEM_ID);
    VERIFICAR(comId.getResultados() == original.getResultados());
}

// ---------- Sorteio ----------

TESTE(sorteador_padrao_deve_ficar_dentro_dos_limites_e_usar_todas_as_faces) {
    SorteadorPadrao sorteador(42);
    std::set<int> vistos;
    for (int i = 0; i < 600; ++i) {
        const int valor = sorteador.sortear(1, 6);
        VERIFICAR(valor >= 1 && valor <= 6);
        vistos.insert(valor);
    }
    VERIFICAR(vistos.size() == 6);
}

TESTE(sorteador_padrao_com_a_mesma_semente_deve_repetir_a_sequencia) {
    SorteadorPadrao a(7);
    SorteadorPadrao b(7);
    for (int i = 0; i < 50; ++i) VERIFICAR(a.sortear(1, 100) == b.sortear(1, 100));
}

TESTE(sorteador_padrao_sem_semente_deve_sortear_dentro_dos_limites) {
    SorteadorPadrao sorteador;
    for (int i = 0; i < 100; ++i) {
        const int valor = sorteador.sortear(1, 20);
        VERIFICAR(valor >= 1 && valor <= 20);
    }
}

// ---------- Participacao ----------

TESTE(participacao_deve_ficar_ativa_e_ser_encerrada_por_copia) {
    const Participacao ativa(5, 3, kInstante);
    VERIFICAR(ativa.estaAtiva() && ativa.getStatus() == StatusParticipacao::ATIVA);
    VERIFICAR(ativa.ehDoJogador(3) && !ativa.ehDoJogador(4));
    VERIFICAR(ativa.ehDoPersonagem(5) && !ativa.ehDoPersonagem(6));

    const Participacao saiu = ativa.encerrada();
    VERIFICAR(!saiu.estaAtiva() && saiu.getStatus() == StatusParticipacao::SAIU);
    VERIFICAR(saiu.getIdPersonagem() == 5 && saiu.getIdJogador() == 3 && saiu.getDataEntrada() == kInstante);
    VERIFICAR(ativa.estaAtiva());
}

TESTE(campanha_deve_achar_a_participacao_ativa_do_jogador_e_do_personagem) {
    const Campanha campanha = Campanha(1, 1, dadosCampanha())
                                  .comParticipacao(Participacao(10, 100, kInstante))
                                  .comParticipacao(Participacao(11, 101, kInstante, StatusParticipacao::SAIU));
    VERIFICAR(campanha.participacaoAtivaDoJogador(100)->getIdPersonagem() == 10);
    VERIFICAR(campanha.participacaoAtivaDoPersonagem(10)->getIdJogador() == 100);
    VERIFICAR(!campanha.participacaoAtivaDoJogador(101).has_value());
    VERIFICAR(!campanha.participacaoAtivaDoPersonagem(11).has_value());
    VERIFICAR(!campanha.participacaoAtivaDoJogador(999).has_value());
    VERIFICAR(campanha.ehMestre(1) && !campanha.ehMestre(100));
}

// ---------- Repositorios de rolagem ----------

TESTE(repositorio_rolagem_memoria_deve_atribuir_ids_e_listar_por_campanha) {
    RepositorioRolagemMemoria repositorio;
    VERIFICAR(repositorio.adicionar(rolagemPronta(1, 3, 5, dadosRolagem(1, 20), {10})) == 1);
    VERIFICAR(repositorio.adicionar(rolagemPronta(2, 3, 5, dadosRolagem(1, 20), {11})) == 2);
    VERIFICAR(repositorio.adicionar(rolagemPronta(1, 4, 6, dadosRolagem(2, 6, 1), {3, 4})) == 3);
    VERIFICAR(repositorio.quantidade() == 3);

    VERIFICAR(repositorio.buscar(3)->getId() == 3 && !repositorio.buscar(9).has_value());
    const auto daPrimeira = repositorio.listarPorCampanha(1);
    VERIFICAR(daPrimeira.size() == 2 && daPrimeira[0].getId() == 1 && daPrimeira[1].getId() == 3);
    VERIFICAR(repositorio.listarPorCampanha(9).empty());
}

TESTE(repositorio_rolagem_deve_remover_por_campanha_e_por_usuario_sem_reaproveitar_ids) {
    RepositorioRolagemMemoria repositorio;
    repositorio.adicionar(rolagemPronta(1, 3, 5, dadosRolagem(1, 20), {10}));
    repositorio.adicionar(rolagemPronta(2, 3, 5, dadosRolagem(1, 20), {11}));
    repositorio.adicionar(rolagemPronta(1, 4, 6, dadosRolagem(1, 20), {12}));

    VERIFICAR(repositorio.removerDaCampanha(1) == 2 && repositorio.quantidade() == 1);
    VERIFICAR(repositorio.removerDaCampanha(1) == 0);
    VERIFICAR(repositorio.removerDoUsuario(3) == 1 && repositorio.quantidade() == 0);
    VERIFICAR(repositorio.adicionar(rolagemPronta(1, 3, 5, dadosRolagem(1, 20), {1})) == 4);
}

TESTE(repositorio_rolagem_binario_deve_persistir_entre_instancias) {
    ArquivoTemporario arquivo("rpg_teste_rolagens.dat");
    {
        RepositorioRolagemArquivoBinario repositorio(arquivo.caminho());
        repositorio.adicionar(rolagemPronta(1, 3, 5, dadosRolagem(3, 6, 2, "Bola de fogo"), {4, 5, 6}, kInstante));
        repositorio.adicionar(rolagemPronta(1, 1, SEM_ID, dadosRolagem(1, 100, -5), {88}, kInstante + 60));
        const int excluida = repositorio.adicionar(rolagemPronta(2, 4, 6, dadosRolagem(1, 20), {3}));
        repositorio.removerDaCampanha(2);
        VERIFICAR(!repositorio.buscar(excluida).has_value());
    }

    RepositorioRolagemArquivoBinario reaberto(arquivo.caminho());
    VERIFICAR(reaberto.quantidade() == 2);
    const Rolagem fogo = *reaberto.buscar(1);
    VERIFICAR(fogo.getIdCampanha() == 1 && fogo.getIdUsuario() == 3 && fogo.getIdPersonagem() == 5);
    VERIFICAR(fogo.getDados().quantidade == 3 && fogo.getDados().faces == 6 && fogo.getDados().modificador == 2);
    VERIFICAR((fogo.getResultados() == std::vector<int>{4, 5, 6}) && fogo.getDataHora() == kInstante);
    VERIFICAR(fogo.getDados().motivo == "Bola de fogo" && fogo.total() == 17);
    const Rolagem doMestre = *reaberto.buscar(2);
    VERIFICAR(doMestre.foiDoMestre() && doMestre.total() == 83 && doMestre.getDataHora() == kInstante + 60);
    VERIFICAR(reaberto.adicionar(rolagemPronta(1, 3, 5, dadosRolagem(1, 20), {1})) == 4);
}

TESTE(arquivo_de_rolagens_corrompido_deve_lancar_falha_armazenamento) {
    ArquivoTemporario arquivo("rpg_teste_rolagens_corrompido.dat");
    {
        std::ofstream saida(arquivo.caminho(), std::ios::binary);
        saida << "lixo";
    }
    VERIFICAR_LANCA(RepositorioRolagemArquivoBinario{arquivo.caminho()}, FalhaArmazenamentoException);
}

TESTE(arquivo_de_rolagens_com_resultado_fora_das_faces_deve_lancar_falha_armazenamento) {
    ArquivoTemporario arquivo("rpg_teste_rolagens_resultado.dat");
    {
        RepositorioRolagemArquivoBinario repositorio(arquivo.caminho());
        repositorio.adicionar(rolagemPronta(1, 3, 5, dadosRolagem(1, 6), {4}));
    }
    {
        // Primeiro resultado: depois de proximo ID, quantidade, id, campanha,
        // usuario, personagem, quantidade de dados, faces, modificador e
        // quantidade de resultados (10 inteiros de 4 bytes).
        std::fstream arquivoBinario(arquivo.caminho(), std::ios::in | std::ios::out | std::ios::binary);
        arquivoBinario.seekp(40);
        arquivoBinario.put(static_cast<char>(99));
    }
    VERIFICAR_LANCA(RepositorioRolagemArquivoBinario{arquivo.caminho()}, FalhaArmazenamentoException);
}

TESTE(repositorio_rolagem_binario_deve_desfazer_a_alteracao_quando_a_gravacao_falha) {
    RepositorioRolagemArquivoBinario repositorio("pasta_que_nao_existe_rpg/rolagens.dat");
    VERIFICAR_LANCA(repositorio.adicionar(rolagemPronta(1, 3, 5, dadosRolagem(1, 20), {5})),
                    FalhaArmazenamentoException);
    VERIFICAR(repositorio.quantidade() == 0);
}

TESTE(fabrica_memoria_deve_criar_repositorio_de_rolagens_vazio_e_independente) {
    FabricaMemoria fabrica;
    auto primeiro = fabrica.criarRepositorioRolagens();
    auto segundo = fabrica.criarRepositorioRolagens();
    VERIFICAR(primeiro != nullptr && primeiro->quantidade() == 0);
    primeiro->adicionar(rolagemPronta(1, 3, 5, dadosRolagem(1, 20), {5}));
    VERIFICAR(primeiro->quantidade() == 1 && segundo->quantidade() == 0);
    VERIFICAR(fabrica.criarRepositorios().rolagens != nullptr);
}

TESTE(fabrica_arquivo_deve_criar_repositorio_de_rolagens_que_persiste) {
    ArquivoTemporario usuarios("rpg_teste_fabrica_r_usuarios.dat");
    ArquivoTemporario personagens("rpg_teste_fabrica_r_personagens.dat");
    ArquivoTemporario acessos("rpg_teste_fabrica_r_acessos.dat");
    ArquivoTemporario campanhas("rpg_teste_fabrica_r_campanhas.dat");
    ArquivoTemporario rolagens("rpg_teste_fabrica_r_rolagens.dat");
    FabricaArquivoBinario fabrica(usuarios.caminho(), personagens.caminho(), acessos.caminho(),
                                  campanhas.caminho(), rolagens.caminho());
    {
        Repositorios repositorios = fabrica.criarRepositorios();
        repositorios.rolagens->adicionar(rolagemPronta(1, 3, 5, dadosRolagem(2, 6, 1, "Dano"), {2, 3}));
    }
    Repositorios reaberto = fabrica.criarRepositorios();
    VERIFICAR(reaberto.rolagens->quantidade() == 1);
    VERIFICAR(reaberto.rolagens->buscar(1)->total() == 6);
}

// ---------- Fazer rolagem (UC08) ----------

TESTE(mestre_deve_rolar_dados_na_propria_campanha_sem_personagem) {
    CenarioRolagem cenario;
    cenario.sorteador.valores = {4, 5, 6};
    const Rolagem rolagem = cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "3d6+2", "Bola de fogo");

    VERIFICAR(rolagem.getId() == 1 && rolagem.getIdCampanha() == cenario.campanha);
    VERIFICAR(rolagem.getIdUsuario() == cenario.mestre && rolagem.foiDoMestre());
    VERIFICAR((rolagem.getResultados() == std::vector<int>{4, 5, 6}));
    VERIFICAR(rolagem.soma() == 15 && rolagem.total() == 17);
    VERIFICAR(rolagem.getDataHora() == kInstante && rolagem.getDados().motivo == "Bola de fogo");
    VERIFICAR(cenario.fachada.buscarRolagem(1, cenario.mestre).has_value());
}

TESTE(jogador_participante_deve_rolar_com_o_personagem_dele) {
    CenarioRolagem cenario;
    cenario.sorteador.valores = {17};
    const Rolagem rolagem = cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20+3", "");
    VERIFICAR(rolagem.getIdUsuario() == cenario.jogador);
    VERIFICAR(rolagem.getIdPersonagem() == cenario.personagemDoJogador && !rolagem.foiDoMestre());
    VERIFICAR(rolagem.total() == 20 && rolagem.getDados().motivo.empty());
}

TESTE(rolagem_deve_sortear_cada_dado_entre_1_e_as_faces) {
    CenarioRolagem cenario;
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "3d8", "");
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "d100", "");
    VERIFICAR(cenario.sorteador.chamadas.size() == 4);
    VERIFICAR((cenario.sorteador.chamadas[0] == std::pair<int, int>(1, 8)));
    VERIFICAR((cenario.sorteador.chamadas[2] == std::pair<int, int>(1, 8)));
    VERIFICAR((cenario.sorteador.chamadas[3] == std::pair<int, int>(1, 100)));
}

TESTE(rolagem_com_modificador_negativo_deve_subtrair_do_total) {
    CenarioRolagem cenario;
    cenario.sorteador.valores = {6, 3};
    const Rolagem rolagem = cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "2d8-1", "");
    VERIFICAR(rolagem.soma() == 9 && rolagem.total() == 8);
}

TESTE(rolagens_devem_receber_ids_automaticos_sem_reaproveitamento) {
    CenarioRolagem cenario;
    VERIFICAR(cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "").getId() == 1);
    VERIFICAR(cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "").getId() == 2);
    cenario.fachada.excluirCampanha(cenario.mestre, cenario.campanha);
    const int nova = cenario.outraCampanha();
    VERIFICAR(cenario.fachada.realizarRolagem(nova, cenario.mestre, "1d20", "").getId() == 3);
}

TESTE(usuario_sem_participacao_nao_deve_rolar_na_campanha) {
    CenarioRolagem cenario;
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.outroJogador, "1d20", ""),
                    SemParticipacaoAtivaException);
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.outroJogador, "1d20", ""),
                    PermissaoNegadaException);
    VERIFICAR(cenario.fachada.obterQuantidadeRolagens() == 0);
    VERIFICAR(cenario.sorteador.chamadas.empty());
}

TESTE(outro_mestre_nao_deve_rolar_na_campanha_alheia) {
    CenarioRolagem cenario;
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.outroMestre, "1d20", ""),
                    SemParticipacaoAtivaException);
    VERIFICAR(cenario.fachada.obterQuantidadeRolagens() == 0);
}

TESTE(jogador_que_saiu_da_campanha_nao_deve_mais_rolar) {
    CenarioRolagem cenario;
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20", "");
    cenario.fachada.sairDaCampanha(cenario.jogador, cenario.campanha, cenario.personagemDoJogador);
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20", ""),
                    SemParticipacaoAtivaException);
    VERIFICAR(cenario.fachada.obterQuantidadeRolagens() == 1);
}

TESTE(jogador_expulso_pelo_mestre_nao_deve_mais_rolar) {
    CenarioRolagem cenario;
    cenario.fachada.sairDaCampanha(cenario.mestre, cenario.campanha, cenario.personagemDoJogador);
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20", ""),
                    SemParticipacaoAtivaException);
}

TESTE(jogador_que_voltou_para_a_campanha_deve_voltar_a_rolar) {
    CenarioRolagem cenario;
    cenario.fachada.sairDaCampanha(cenario.jogador, cenario.campanha, cenario.personagemDoJogador);
    cenario.fachada.entrarNaCampanha(cenario.campanha, cenario.jogador, cenario.personagemDoJogador);
    VERIFICAR_NAO_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20", ""));
}

TESTE(rolagem_com_campanha_ou_usuario_inexistente_deve_lancar_id_invalido) {
    CenarioRolagem cenario;
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(99, cenario.mestre, "1d20", ""), IdInvalidoException);
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, 99, "1d20", ""), IdInvalidoException);
}

TESTE(rolagem_com_expressao_ou_limites_invalidos_nao_deve_sortear_nem_guardar) {
    CenarioRolagem cenario;
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "dois dados", ""),
                    ExpressaoRolagemInvalidaException);
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "21d6", ""),
                    QuantidadeDadosInvalidaException);
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d7", ""),
                    TipoDadoInvalidoException);
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20+101", ""),
                    ModificadorRolagemInvalidoException);
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", std::string(101, 'x')),
                    MotivoRolagemInvalidoException);
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d7", ""),
                    RolagemInvalidaException);
    VERIFICAR(cenario.fachada.obterQuantidadeRolagens() == 0);
    VERIFICAR(cenario.sorteador.chamadas.empty());
}

TESTE(falha_ao_gravar_rolagem_deve_ser_registrada_e_nao_guardar) {
    CenarioRolagem cenario;
    cenario.rolagens.falhar = true;
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", ""),
                    FalhaArmazenamentoException);
    VERIFICAR(cenario.logger.registrou("ERROR Falha ao realizar rolagem: disco cheio"));
    cenario.rolagens.falhar = false;
    VERIFICAR(cenario.fachada.obterQuantidadeRolagens() == 0);
}

// ---------- Historico e consulta (UC22, UC23) ----------

TESTE(mestre_e_participante_devem_ver_o_historico_da_campanha_em_ordem) {
    CenarioRolagem cenario;
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "Percepcao do goblin");
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20+3", "Ataque");
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "2d6", "");

    for (int usuario : {cenario.mestre, cenario.jogador}) {
        const auto historico = cenario.fachada.listarRolagens(cenario.campanha, usuario);
        VERIFICAR(historico.size() == 3);
        VERIFICAR(historico[0].getId() == 1 && historico[1].getId() == 2 && historico[2].getId() == 3);
        VERIFICAR(historico[1].getIdPersonagem() == cenario.personagemDoJogador);
        VERIFICAR(historico[0].getDados().motivo == "Percepcao do goblin");
    }
}

TESTE(historico_deve_listar_so_as_rolagens_da_campanha_pedida) {
    CenarioRolagem cenario;
    const int segunda = cenario.outraCampanha();
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "");
    cenario.fachada.realizarRolagem(segunda, cenario.mestre, "1d20", "");
    cenario.fachada.realizarRolagem(segunda, cenario.mestre, "1d20", "");
    VERIFICAR(cenario.fachada.listarRolagens(cenario.campanha, cenario.mestre).size() == 1);
    VERIFICAR(cenario.fachada.listarRolagens(segunda, cenario.mestre).size() == 2);
}

TESTE(historico_de_campanha_sem_rolagens_deve_vir_vazio) {
    CenarioRolagem cenario;
    VERIFICAR(cenario.fachada.listarRolagens(cenario.campanha, cenario.mestre).empty());
}

TESTE(quem_nao_participa_nao_deve_ver_o_historico) {
    CenarioRolagem cenario;
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "");
    VERIFICAR_LANCA(cenario.fachada.listarRolagens(cenario.campanha, cenario.outroJogador),
                    SemParticipacaoAtivaException);
    VERIFICAR_LANCA(cenario.fachada.listarRolagens(cenario.campanha, cenario.outroMestre),
                    SemParticipacaoAtivaException);
}

TESTE(historico_com_campanha_ou_usuario_inexistente_deve_lancar_id_invalido) {
    CenarioRolagem cenario;
    VERIFICAR_LANCA(cenario.fachada.listarRolagens(99, cenario.mestre), IdInvalidoException);
    VERIFICAR_LANCA(cenario.fachada.listarRolagens(cenario.campanha, 99), IdInvalidoException);
}

TESTE(jogador_que_saiu_nao_deve_ver_o_historico_e_ao_voltar_ve_o_historico_antigo) {
    CenarioRolagem cenario;
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20", "");
    cenario.fachada.sairDaCampanha(cenario.jogador, cenario.campanha, cenario.personagemDoJogador);
    VERIFICAR_LANCA(cenario.fachada.listarRolagens(cenario.campanha, cenario.jogador),
                    SemParticipacaoAtivaException);
    cenario.fachada.entrarNaCampanha(cenario.campanha, cenario.jogador, cenario.personagemDoJogador);
    VERIFICAR(cenario.fachada.listarRolagens(cenario.campanha, cenario.jogador).size() == 1);
}

TESTE(deve_consultar_uma_rolagem_por_id_com_visibilidade_para_o_grupo) {
    CenarioRolagem cenario;
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "2d6+1", "Dano da armadilha");
    const auto vistaPeloJogador = cenario.fachada.buscarRolagem(1, cenario.jogador);
    VERIFICAR(vistaPeloJogador.has_value() && vistaPeloJogador->expressao() == "2d6+1");
    VERIFICAR(vistaPeloJogador->getDados().motivo == "Dano da armadilha");
    VERIFICAR(cenario.fachada.buscarRolagem(1, cenario.mestre).has_value());
}

TESTE(consultar_rolagem_inexistente_deve_retornar_vazio) {
    CenarioRolagem cenario;
    VERIFICAR(!cenario.fachada.buscarRolagem(9, cenario.mestre).has_value());
}

TESTE(quem_nao_participa_nao_deve_consultar_rolagem_da_campanha) {
    CenarioRolagem cenario;
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "");
    VERIFICAR_LANCA(cenario.fachada.buscarRolagem(1, cenario.outroJogador), SemParticipacaoAtivaException);
    VERIFICAR_LANCA(cenario.fachada.buscarRolagem(1, 99), IdInvalidoException);
}

// ---------- Exclusao em cascata e historico ----------

TESTE(excluir_campanha_deve_apagar_o_historico_dela_e_preservar_o_das_outras) {
    CenarioRolagem cenario;
    const int segunda = cenario.outraCampanha();
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "");
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20", "");
    cenario.fachada.realizarRolagem(segunda, cenario.mestre, "1d20", "");

    VERIFICAR(cenario.fachada.excluirCampanha(cenario.mestre, cenario.campanha));
    VERIFICAR(cenario.fachada.obterQuantidadeRolagens() == 1);
    VERIFICAR(cenario.fachada.listarRolagens(segunda, cenario.mestre).size() == 1);
}

TESTE(excluir_campanha_recusada_ou_inexistente_nao_deve_apagar_rolagens) {
    CenarioRolagem cenario;
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "");
    VERIFICAR_LANCA(cenario.fachada.excluirCampanha(cenario.outroMestre, cenario.campanha), PermissaoNegadaException);
    VERIFICAR(!cenario.fachada.excluirCampanha(cenario.mestre, 99));
    VERIFICAR(cenario.fachada.obterQuantidadeRolagens() == 1);
}

TESTE(excluir_usuario_jogador_deve_apagar_as_rolagens_que_ele_fez) {
    CenarioRolagem cenario;
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20", "");
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "");
    VERIFICAR(cenario.fachada.excluirUsuario(cenario.jogador));
    const auto restantes = cenario.fachada.listarRolagens(cenario.campanha, cenario.mestre);
    VERIFICAR(restantes.size() == 1 && restantes[0].getIdUsuario() == cenario.mestre);
}

TESTE(excluir_usuario_mestre_deve_apagar_as_rolagens_das_campanhas_dele) {
    CenarioRolagem cenario;
    const int deOutroMestre = cenario.fachada.criarCampanha(Campanha(cenario.outroMestre, dadosCampanha("Eberron")));
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "");
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20", "");
    cenario.fachada.realizarRolagem(deOutroMestre, cenario.outroMestre, "1d20", "");

    VERIFICAR(cenario.fachada.excluirUsuario(cenario.mestre));
    VERIFICAR(cenario.fachada.obterQuantidadeRolagens() == 1);
    VERIFICAR(cenario.fachada.listarRolagens(deOutroMestre, cenario.outroMestre).size() == 1);
}

TESTE(excluir_personagem_ou_sair_da_campanha_deve_manter_o_historico) {
    CenarioRolagem cenario;
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20", "");
    cenario.fachada.sairDaCampanha(cenario.jogador, cenario.campanha, cenario.personagemDoJogador);
    VERIFICAR(cenario.fachada.listarRolagens(cenario.campanha, cenario.mestre).size() == 1);

    VERIFICAR(cenario.fachada.excluirPersonagem(cenario.personagemDoJogador));
    const auto historico = cenario.fachada.listarRolagens(cenario.campanha, cenario.mestre);
    VERIFICAR(historico.size() == 1 && historico[0].getIdPersonagem() == cenario.personagemDoJogador);
}

TESTE(fachada_deve_contar_rolagens_nas_entidades_cadastradas) {
    CenarioRolagem cenario;
    VERIFICAR(cenario.fachada.obterQuantidadeRolagens() == 0);
    // 5 usuarios, 2 personagens e 1 campanha.
    VERIFICAR(cenario.fachada.obterQuantidadeEntidades() == 8);
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d20", "");
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.jogador, "1d20", "");
    VERIFICAR(cenario.fachada.obterQuantidadeRolagens() == 2);
    VERIFICAR(cenario.fachada.obterQuantidadeCampanhas() == 1);
    VERIFICAR(cenario.fachada.obterQuantidadeEntidades() == 10);
}

// ---------- Persistencia pela fachada ----------

TESTE(rolagens_devem_sobreviver_ao_reinicio_com_arquivo_binario) {
    ArquivoTemporario arquivo("rpg_teste_rolagens_fachada.dat");
    RepositorioMemoria usuarios;
    RepositorioPersonagemMemoria personagens;
    RepositorioAcessoMemoria acessos;
    RepositorioCampanhaMemoria campanhas;
    SorteadorSequencia sorteador({4, 5});
    FacadeSingletonController& fachada = FacadeSingletonController::getInstancia();

    int idCampanha = 0;
    int mestre = 0;
    {
        RepositorioRolagemArquivoBinario rolagens(arquivo.caminho());
        fachada.inicializar(usuarios, personagens, acessos, campanhas, rolagens,
                            [] { return kInstante; }, &sorteador);
        mestre = fachada.criarConta(Usuario("isac", kSenhaValida, Papel::MESTRE));
        idCampanha = fachada.criarCampanha(Campanha(mestre, dadosCampanha("Tormenta")));
        fachada.realizarRolagem(idCampanha, mestre, "2d6+1", "Iniciativa");
    }

    RepositorioRolagemArquivoBinario reaberto(arquivo.caminho());
    fachada.inicializar(usuarios, personagens, acessos, campanhas, reaberto);
    const auto historico = fachada.listarRolagens(idCampanha, mestre);
    VERIFICAR(historico.size() == 1);
    VERIFICAR(historico[0].total() == 10 && historico[0].getDados().motivo == "Iniciativa");
    VERIFICAR(historico[0].getDataHora() == kInstante);
}

// ---------- Comandos e log ----------

TESTE(comando_de_rolagem_deve_guardar_o_resultado_depois_de_executado) {
    RepositorioMemoria usuarios;
    RepositorioPersonagemMemoria personagens;
    RepositorioCampanhaMemoria campanhas;
    RepositorioRolagemMemoria rolagens;
    SorteadorSequencia sorteador({15});
    ControleRolagem controle(rolagens, campanhas, usuarios, sorteador, [] { return kInstante; });
    const int mestre = usuarios.adicionar(Usuario("isac", kSenhaValida, Papel::MESTRE));
    const int campanha = campanhas.adicionar(Campanha(mestre, dadosCampanha()));
    LoggerEspiao logger;
    InvocadorComandos invocador;

    RealizarRolagemComando comando(controle, campanha, mestre, "1d20+2", "Teste", logger);
    VERIFICAR_LANCA(comando.resultado(), std::logic_error);
    VERIFICAR(controle.quantidade() == 0);

    invocador.executar(comando, logger);
    VERIFICAR(comando.resultado().getId() == 1 && comando.resultado().total() == 17);
    VERIFICAR(logger.registrou("INFO Rolagem realizada: ID 1, campanha 1, usuario 1, 1d20+2 = 17"));
}

TESTE(fachada_deve_registrar_aviso_quando_a_rolagem_e_recusada) {
    CenarioRolagem cenario;
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.outroJogador, "1d20", ""),
                    SemParticipacaoAtivaException);
    VERIFICAR_LANCA(cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "1d7", ""),
                    TipoDadoInvalidoException);
    VERIFICAR(cenario.logger.registrou(
        "WARN Rolagem na campanha 1 recusada (usuario 4): Apenas o mestre da campanha ou um jogador com "
        "participacao ativa pode usar as rolagens dela."));
    VERIFICAR(cenario.logger.registrou(
        "WARN Rolagem na campanha 1 recusada: O dado deve ser D4, D6, D8, D10, D12, D20 ou D100."));
}

TESTE(fachada_deve_registrar_no_log_a_rolagem_realizada) {
    CenarioRolagem cenario;
    cenario.sorteador.valores = {4, 5, 6};
    cenario.fachada.realizarRolagem(cenario.campanha, cenario.mestre, "3d6+2", "");
    VERIFICAR(cenario.logger.registrou("INFO Rolagem realizada: ID 1, campanha 1, usuario 1, 3d6+2 = 17"));
}
