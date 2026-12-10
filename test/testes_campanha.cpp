#include <fstream>
#include <string>
#include <vector>

#include "../src/business/command/CriarCampanhaComando.h"
#include "../src/business/command/EntrarNaCampanhaComando.h"
#include "../src/business/command/InvocadorComandos.h"
#include "../src/business/control/ControleCampanha.h"
#include "../src/business/control/FacadeSingletonController.h"
#include "../src/business/exception/Excecoes.h"
#include "../src/business/log/ILogger.h"
#include "../src/business/validation/RegrasCampanha.h"
#include "../src/infra/FabricaArquivoBinario.h"
#include "../src/infra/FabricaMemoria.h"
#include "../src/infra/RepositorioAcessoMemoria.h"
#include "../src/infra/RepositorioCampanhaArquivoBinario.h"
#include "../src/infra/RepositorioCampanhaMemoria.h"
#include "../src/infra/RepositorioRolagemMemoria.h"
#include "../src/infra/RepositorioMemoria.h"
#include "../src/infra/RepositorioPersonagemMemoria.h"
#include "ArquivoTemporario.h"
#include "TestRunner.h"

// Testes das campanhas (UC05, UC09, UC10): modelo, regras de validacao,
// repositorios, permissoes por papel, comandos e fachada.

namespace {

const std::string kSenhaValida = "Senha@123";
constexpr std::int64_t kInstante = 1700000000;

// Repositorio de campanhas cuja gravacao pode passar a falhar (simula disco cheio).
class RepositorioCampanhaInstavel : public RepositorioCampanhaMemoria {
public:
    int adicionar(const Campanha& campanha) override {
        if (falhar) throw FalhaArmazenamentoException("disco cheio");
        return RepositorioCampanhaMemoria::adicionar(campanha);
    }
    bool atualizar(const Campanha& campanha) override {
        if (falhar) throw FalhaArmazenamentoException("disco cheio");
        return RepositorioCampanhaMemoria::atualizar(campanha);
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

DadosCampanha dadosCampanha(const std::string& nome = "A Mina Perdida", int limite = 2) {
    DadosCampanha dados;
    dados.nome = nome;
    dados.descricao = "Aventura em Phandelver";
    dados.limiteJogadores = limite;
    return dados;
}

Participacao participacao(int idPersonagem, int idJogador,
                          StatusParticipacao status = StatusParticipacao::ATIVA) {
    return Participacao(idPersonagem, idJogador, kInstante, status);
}

// Fachada ligada a repositorios novos em memoria, com dois mestres (isac e
// bia) e dois jogadores (lia e tor), cada jogador com um personagem.
struct CenarioCampanha {
    RepositorioMemoria usuarios;
    RepositorioPersonagemMemoria personagens;
    RepositorioAcessoMemoria acessos;
    RepositorioCampanhaInstavel campanhas;
    RepositorioRolagemMemoria rolagens;
    LoggerEspiao logger;
    FacadeSingletonController& fachada = FacadeSingletonController::getInstancia();
    int mestre = 0;
    int outroMestre = 0;
    int jogador = 0;
    int outroJogador = 0;
    int personagemDoJogador = 0;
    int personagemDoOutroJogador = 0;

    CenarioCampanha() {
        fachada.inicializar(usuarios, personagens, acessos, campanhas, rolagens, [] { return kInstante; });
        fachada.definirLogger(logger);
        mestre = fachada.criarConta(Usuario("isac", kSenhaValida, Papel::MESTRE));
        outroMestre = fachada.criarConta(Usuario("bia", kSenhaValida, Papel::MESTRE));
        jogador = fachada.criarConta(Usuario("lia", kSenhaValida, Papel::JOGADOR));
        outroJogador = fachada.criarConta(Usuario("tor", kSenhaValida, Papel::JOGADOR));
        personagemDoJogador = criarPersonagem(jogador, "Thorin");
        personagemDoOutroJogador = criarPersonagem(outroJogador, "Gimli");
    }

    int criarPersonagem(int dono, const std::string& nome) {
        return fachada.criarPersonagem(Personagem(dono, Ficha{nome, 3, 27, Atributos{}}));
    }

    int criarCampanha(const std::string& nome = "A Mina Perdida", int limite = 2) {
        return fachada.criarCampanha(Campanha(mestre, dadosCampanha(nome, limite)));
    }

    // Campanha ativa, de isac, com o personagem de lia dentro.
    int campanhaComJogador(int limite = 2) {
        const int id = criarCampanha("A Mina Perdida", limite);
        fachada.entrarNaCampanha(id, jogador, personagemDoJogador);
        return id;
    }
};

}  // namespace

// ---------- Modelo ----------

TESTE(campanha_deve_guardar_os_dados_e_comecar_sem_participacoes) {
    const Campanha campanha(7, 2, dadosCampanha("Tormenta", 5));
    VERIFICAR(campanha.getId() == 7 && campanha.getIdMestre() == 2);
    VERIFICAR(campanha.getNome() == "Tormenta" && campanha.getLimiteJogadores() == 5);
    VERIFICAR(campanha.getStatus() == StatusCampanha::ATIVA);
    VERIFICAR(campanha.getParticipacoes().empty());
    VERIFICAR(campanha.quantidadeJogadoresAtivos() == 0 && !campanha.estaCheia());
}

TESTE(editar_dados_da_campanha_deve_manter_id_mestre_e_participacoes) {
    const Campanha original = Campanha(7, 2, dadosCampanha("Tormenta", 5)).comParticipacao(participacao(1, 3));
    const Campanha editada = original.comDados(dadosCampanha("Tormenta II", 4));
    VERIFICAR(editada.getId() == 7 && editada.getIdMestre() == 2);
    VERIFICAR(editada.getNome() == "Tormenta II" && editada.getLimiteJogadores() == 4);
    VERIFICAR(editada.getParticipacoes().size() == 1);
    VERIFICAR(original.getNome() == "Tormenta");
}

TESTE(campanha_deve_contar_so_as_participacoes_ativas) {
    const Campanha campanha = Campanha(1, 1, dadosCampanha("X", 3))
                                  .comParticipacao(participacao(10, 100))
                                  .comParticipacao(participacao(11, 101, StatusParticipacao::SAIU));
    VERIFICAR(campanha.quantidadeJogadoresAtivos() == 1);
    VERIFICAR(campanha.jogadorParticipa(100) && !campanha.jogadorParticipa(101));
    VERIFICAR(campanha.personagemParticipa(10) && !campanha.personagemParticipa(11));
    VERIFICAR(campanha.getParticipacoes().size() == 2);
}

TESTE(campanha_deve_estar_cheia_ao_atingir_o_limite) {
    const Campanha campanha = Campanha(1, 1, dadosCampanha("X", 2))
                                  .comParticipacao(participacao(10, 100))
                                  .comParticipacao(participacao(11, 101));
    VERIFICAR(campanha.estaCheia());
    VERIFICAR(!campanha.comSaidaDoPersonagem(10).estaCheia());
}

TESTE(saida_deve_manter_o_historico_e_exclusao_deve_remove_lo) {
    const Campanha campanha = Campanha(1, 1, dadosCampanha("X", 2)).comParticipacao(participacao(10, 100));
    const Campanha saiu = campanha.comSaidaDoPersonagem(10);
    VERIFICAR(saiu.getParticipacoes().size() == 1);
    VERIFICAR(saiu.getParticipacoes()[0].getStatus() == StatusParticipacao::SAIU);
    VERIFICAR(campanha.semParticipacoesDoPersonagem(10).getParticipacoes().empty());
    VERIFICAR(campanha.getParticipacoes()[0].getStatus() == StatusParticipacao::ATIVA);
}

// ---------- Regras de validacao ----------

TESTE(deve_aceitar_campanha_valida) {
    RepositorioCampanhaMemoria repositorio;
    const Campanha campanha(1, dadosCampanha());
    VERIFICAR_NAO_LANCA(NomeCampanhaRegra().validar(campanha));
    VERIFICAR_NAO_LANCA(DescricaoCampanhaRegra().validar(campanha));
    VERIFICAR_NAO_LANCA(LimiteJogadoresRegra().validar(campanha));
    VERIFICAR_NAO_LANCA(LimiteNaoMenorQueParticipantesRegra().validar(campanha));
    VERIFICAR_NAO_LANCA(NomeCampanhaUnicoRegra(repositorio).validar(campanha));
}

TESTE(deve_recusar_nome_de_campanha_vazio) {
    VERIFICAR_LANCA(NomeCampanhaRegra().validar(Campanha(1, dadosCampanha(""))),
                    NomeCampanhaInvalidoException);
    VERIFICAR_LANCA(NomeCampanhaRegra().validar(Campanha(1, dadosCampanha("   "))),
                    NomeCampanhaInvalidoException);
}

TESTE(deve_recusar_nome_de_campanha_com_41_caracteres) {
    VERIFICAR_NAO_LANCA(NomeCampanhaRegra().validar(Campanha(1, dadosCampanha(std::string(40, 'a')))));
    VERIFICAR_LANCA(NomeCampanhaRegra().validar(Campanha(1, dadosCampanha(std::string(41, 'a')))),
                    NomeCampanhaInvalidoException);
}

TESTE(deve_recusar_descricao_de_campanha_com_201_caracteres) {
    DadosCampanha dados = dadosCampanha();
    dados.descricao = "";
    VERIFICAR_NAO_LANCA(DescricaoCampanhaRegra().validar(Campanha(1, dados)));
    dados.descricao = std::string(200, 'a');
    VERIFICAR_NAO_LANCA(DescricaoCampanhaRegra().validar(Campanha(1, dados)));
    dados.descricao = std::string(201, 'a');
    VERIFICAR_LANCA(DescricaoCampanhaRegra().validar(Campanha(1, dados)),
                    DescricaoCampanhaInvalidaException);
}

TESTE(deve_recusar_limite_de_jogadores_fora_de_1_a_12) {
    VERIFICAR_NAO_LANCA(LimiteJogadoresRegra().validar(Campanha(1, dadosCampanha("X", 1))));
    VERIFICAR_NAO_LANCA(LimiteJogadoresRegra().validar(Campanha(1, dadosCampanha("X", 12))));
    VERIFICAR_LANCA(LimiteJogadoresRegra().validar(Campanha(1, dadosCampanha("X", 0))),
                    LimiteJogadoresInvalidoException);
    VERIFICAR_LANCA(LimiteJogadoresRegra().validar(Campanha(1, dadosCampanha("X", 13))),
                    LimiteJogadoresInvalidoException);
}

TESTE(deve_recusar_limite_menor_que_os_jogadores_ativos) {
    const Campanha campanha = Campanha(1, 1, dadosCampanha("X", 1))
                                  .comParticipacao(participacao(10, 100))
                                  .comParticipacao(participacao(11, 101));
    VERIFICAR_LANCA(LimiteNaoMenorQueParticipantesRegra().validar(campanha),
                    LimiteMenorQueParticipantesException);
}

TESTE(deve_recusar_nome_repetido_do_mesmo_mestre) {
    RepositorioCampanhaMemoria repositorio;
    const int id = repositorio.adicionar(Campanha(1, dadosCampanha("Tormenta")));
    const NomeCampanhaUnicoRegra regra(repositorio);

    VERIFICAR_LANCA(regra.validar(Campanha(1, dadosCampanha("Tormenta"))), NomeCampanhaEmUsoException);
    VERIFICAR_NAO_LANCA(regra.validar(Campanha(2, dadosCampanha("Tormenta"))));
    VERIFICAR_NAO_LANCA(regra.validar(Campanha(id, 1, dadosCampanha("Tormenta"))));
}

TESTE(mensagens_das_regras_de_campanha_devem_dizer_a_regra_violada) {
    VERIFICAR(std::string(NomeCampanhaInvalidoException().what()) ==
              "O nome da campanha deve ter de 1 a 40 caracteres.");
    VERIFICAR(std::string(DescricaoCampanhaInvalidaException().what()) ==
              "A descricao da campanha deve ter no maximo 200 caracteres.");
    VERIFICAR(std::string(LimiteJogadoresInvalidoException().what()) ==
              "O limite de jogadores deve estar entre 1 e 12.");
    VERIFICAR(std::string(NomeCampanhaEmUsoException().what()) ==
              "O mestre ja tem uma campanha com esse nome.");
}

// ---------- Repositorios de campanha ----------

TESTE(repositorio_campanha_memoria_deve_fazer_crud) {
    RepositorioCampanhaMemoria repositorio;
    const int id = repositorio.adicionar(Campanha(1, dadosCampanha("Tormenta")));
    VERIFICAR(id == 1 && repositorio.quantidade() == 1);
    VERIFICAR(repositorio.adicionar(Campanha(2, dadosCampanha("Eberron"))) == 2);

    VERIFICAR(repositorio.atualizar(repositorio.buscar(id)->comDados(dadosCampanha("Tormenta II"))));
    VERIFICAR(repositorio.buscar(id)->getNome() == "Tormenta II");

    VERIFICAR(repositorio.remover(id));
    VERIFICAR(!repositorio.buscar(id).has_value());
    VERIFICAR(!repositorio.remover(id));
    VERIFICAR(!repositorio.atualizar(Campanha(id, 1, dadosCampanha())));
    VERIFICAR(repositorio.adicionar(Campanha(1, dadosCampanha("Nova"))) == 3);
}

TESTE(repositorio_campanha_deve_listar_em_ordem_de_id_e_por_mestre) {
    RepositorioCampanhaMemoria repositorio;
    repositorio.adicionar(Campanha(1, dadosCampanha("A")));
    repositorio.adicionar(Campanha(2, dadosCampanha("B")));
    repositorio.adicionar(Campanha(1, dadosCampanha("C")));

    const auto todas = repositorio.listarTodos();
    VERIFICAR(todas.size() == 3 && todas[0].getId() == 1 && todas[2].getId() == 3);
    const auto doMestre = repositorio.listarPorMestre(1);
    VERIFICAR(doMestre.size() == 2 && doMestre[0].getNome() == "A" && doMestre[1].getNome() == "C");
    VERIFICAR(repositorio.listarPorMestre(9).empty());
}

TESTE(repositorio_campanha_binario_deve_persistir_entre_instancias) {
    ArquivoTemporario arquivo("rpg_teste_campanhas.dat");
    {
        RepositorioCampanhaArquivoBinario repositorio(arquivo.caminho());
        const int id = repositorio.adicionar(Campanha(1, dadosCampanha("Tormenta", 4)));
        repositorio.atualizar(repositorio.buscar(id)
                                  ->comParticipacao(Participacao(5, 3, kInstante, StatusParticipacao::ATIVA))
                                  .comParticipacao(Participacao(6, 4, kInstante + 60, StatusParticipacao::SAIU)));
        const int idExcluido = repositorio.adicionar(Campanha(2, dadosCampanha("Eberron")));
        repositorio.remover(idExcluido);
    }

    RepositorioCampanhaArquivoBinario reaberto(arquivo.caminho());
    const auto campanhas = reaberto.listarTodos();
    VERIFICAR(campanhas.size() == 1);
    const Campanha& tormenta = campanhas[0];
    VERIFICAR(tormenta.getId() == 1 && tormenta.getIdMestre() == 1);
    VERIFICAR(tormenta.getNome() == "Tormenta" && tormenta.getDescricao() == "Aventura em Phandelver");
    VERIFICAR(tormenta.getLimiteJogadores() == 4 && tormenta.getStatus() == StatusCampanha::ATIVA);
    VERIFICAR(tormenta.getParticipacoes().size() == 2);
    VERIFICAR(tormenta.getParticipacoes()[0].getIdPersonagem() == 5 && tormenta.getParticipacoes()[0].getIdJogador() == 3);
    VERIFICAR(tormenta.getParticipacoes()[1].getDataEntrada() == kInstante + 60);
    VERIFICAR(tormenta.getParticipacoes()[1].getStatus() == StatusParticipacao::SAIU);
    VERIFICAR(reaberto.adicionar(Campanha(1, dadosCampanha("Nova"))) == 3);
}

TESTE(arquivo_de_campanhas_corrompido_deve_lancar_falha_armazenamento) {
    ArquivoTemporario arquivo("rpg_teste_campanhas_corrompido.dat");
    {
        std::ofstream saida(arquivo.caminho(), std::ios::binary);
        saida << "lixo";
    }
    VERIFICAR_LANCA(RepositorioCampanhaArquivoBinario{arquivo.caminho()}, FalhaArmazenamentoException);
}

TESTE(arquivo_de_campanhas_com_status_invalido_deve_lancar_falha_armazenamento) {
    ArquivoTemporario arquivo("rpg_teste_campanhas_status.dat");
    {
        RepositorioCampanhaArquivoBinario repositorio(arquivo.caminho());
        DadosCampanha dados;
        dados.nome = "A";
        repositorio.adicionar(Campanha(1, dados));
    }
    {
        // Byte do status da campanha: depois de proximo ID, quantidade, ID,
        // mestre, nome (4 + 1), descricao (4 + 0) e limite (4).
        std::fstream arquivoBinario(arquivo.caminho(), std::ios::in | std::ios::out | std::ios::binary);
        arquivoBinario.seekp(29);
        arquivoBinario.put(static_cast<char>(9));
    }
    VERIFICAR_LANCA(RepositorioCampanhaArquivoBinario{arquivo.caminho()}, FalhaArmazenamentoException);
}

TESTE(repositorio_campanha_binario_deve_desfazer_a_alteracao_quando_a_gravacao_falha) {
    RepositorioCampanhaArquivoBinario repositorio("pasta_que_nao_existe_rpg/campanhas.dat");
    VERIFICAR_LANCA(repositorio.adicionar(Campanha(1, dadosCampanha())), FalhaArmazenamentoException);
    VERIFICAR(repositorio.quantidade() == 0);
}

TESTE(fabrica_memoria_deve_criar_repositorio_de_campanhas_vazio_e_independente) {
    FabricaMemoria fabrica;
    auto primeiro = fabrica.criarRepositorioCampanhas();
    auto segundo = fabrica.criarRepositorioCampanhas();
    VERIFICAR(primeiro != nullptr && primeiro->quantidade() == 0);
    primeiro->adicionar(Campanha(1, dadosCampanha()));
    VERIFICAR(primeiro->quantidade() == 1 && segundo->quantidade() == 0);
    VERIFICAR(fabrica.criarRepositorios().campanhas != nullptr);
}

TESTE(fabrica_arquivo_deve_criar_repositorio_de_campanhas_que_persiste) {
    ArquivoTemporario usuarios("rpg_teste_fabrica_c_usuarios.dat");
    ArquivoTemporario personagens("rpg_teste_fabrica_c_personagens.dat");
    ArquivoTemporario acessos("rpg_teste_fabrica_c_acessos.dat");
    ArquivoTemporario campanhas("rpg_teste_fabrica_c_campanhas.dat");
    FabricaArquivoBinario fabrica(usuarios.caminho(), personagens.caminho(), acessos.caminho(),
                                  campanhas.caminho());
    {
        Repositorios repositorios = fabrica.criarRepositorios();
        repositorios.campanhas->adicionar(Campanha(1, dadosCampanha("Tormenta")));
    }
    Repositorios reaberto = fabrica.criarRepositorios();
    VERIFICAR(reaberto.campanhas->quantidade() == 1);
    VERIFICAR(reaberto.campanhas->buscar(1)->getNome() == "Tormenta");
}

// ---------- Criar campanha (UC05, permissao por papel) ----------

TESTE(mestre_deve_criar_campanha_com_id_automatico) {
    CenarioCampanha cenario;
    VERIFICAR(cenario.criarCampanha("A Mina Perdida") == 1);
    VERIFICAR(cenario.criarCampanha("Tormenta") == 2);

    const auto campanha = cenario.fachada.buscarCampanha(1);
    VERIFICAR(campanha.has_value());
    VERIFICAR(campanha->getIdMestre() == cenario.mestre);
    VERIFICAR(campanha->getStatus() == StatusCampanha::ATIVA);
    VERIFICAR(campanha->getParticipacoes().empty());
}

TESTE(jogador_nao_deve_criar_campanha) {
    CenarioCampanha cenario;
    VERIFICAR_LANCA(cenario.fachada.criarCampanha(Campanha(cenario.jogador, dadosCampanha())),
                    PermissaoNegadaException);
    VERIFICAR(cenario.fachada.obterQuantidadeCampanhas() == 0);
}

TESTE(deve_recusar_campanha_de_mestre_inexistente) {
    CenarioCampanha cenario;
    VERIFICAR_LANCA(cenario.fachada.criarCampanha(Campanha(99, dadosCampanha())), IdInvalidoException);
    VERIFICAR(cenario.fachada.obterQuantidadeCampanhas() == 0);
}

TESTE(deve_recusar_campanha_com_dados_invalidos_sem_guardar) {
    CenarioCampanha cenario;
    VERIFICAR_LANCA(cenario.criarCampanha("   "), NomeCampanhaInvalidoException);
    VERIFICAR_LANCA(cenario.criarCampanha("X", 13), LimiteJogadoresInvalidoException);
    cenario.criarCampanha("Tormenta");
    VERIFICAR_LANCA(cenario.criarCampanha("Tormenta"), NomeCampanhaEmUsoException);
    VERIFICAR(cenario.fachada.obterQuantidadeCampanhas() == 1);
}

TESTE(mestres_diferentes_podem_ter_campanhas_com_o_mesmo_nome) {
    CenarioCampanha cenario;
    cenario.criarCampanha("Tormenta");
    VERIFICAR_NAO_LANCA(cenario.fachada.criarCampanha(Campanha(cenario.outroMestre, dadosCampanha("Tormenta"))));
    VERIFICAR(cenario.fachada.obterQuantidadeCampanhas() == 2);
}

TESTE(campanha_nova_deve_ignorar_status_e_participacoes_informados) {
    CenarioCampanha cenario;
    DadosCampanha dados = dadosCampanha();
    dados.status = StatusCampanha::ENCERRADA;
    const Campanha pedida = Campanha(cenario.mestre, dados).comParticipacao(participacao(1, cenario.jogador));
    const int id = cenario.fachada.criarCampanha(pedida);

    const auto guardada = cenario.fachada.buscarCampanha(id);
    VERIFICAR(guardada->getStatus() == StatusCampanha::ATIVA);
    VERIFICAR(guardada->getParticipacoes().empty());
}

// ---------- Buscar e listar ----------

TESTE(deve_listar_campanhas_em_ordem_de_id) {
    CenarioCampanha cenario;
    VERIFICAR(cenario.fachada.listarCampanhas().empty());
    cenario.criarCampanha("A");
    cenario.criarCampanha("B");
    const auto campanhas = cenario.fachada.listarCampanhas();
    VERIFICAR(campanhas.size() == 2 && campanhas[0].getNome() == "A" && campanhas[1].getId() == 2);
}

TESTE(buscar_campanha_inexistente_deve_retornar_vazio) {
    CenarioCampanha cenario;
    VERIFICAR(!cenario.fachada.buscarCampanha(9).has_value());
}

// ---------- Editar campanha ----------

TESTE(mestre_deve_editar_campanha_mantendo_mestre_e_participantes) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador(3);

    DadosCampanha novos = dadosCampanha("A Mina Perdida II", 4);
    novos.status = StatusCampanha::ENCERRADA;
    cenario.fachada.editarCampanha(cenario.mestre, id, novos);

    const auto campanha = cenario.fachada.buscarCampanha(id);
    VERIFICAR(campanha->getNome() == "A Mina Perdida II" && campanha->getLimiteJogadores() == 4);
    VERIFICAR(campanha->getStatus() == StatusCampanha::ENCERRADA);
    VERIFICAR(campanha->getIdMestre() == cenario.mestre && campanha->getId() == id);
    VERIFICAR(campanha->quantidadeJogadoresAtivos() == 1);
}

TESTE(editar_campanha_deve_permitir_manter_o_proprio_nome) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha("Tormenta");
    VERIFICAR_NAO_LANCA(cenario.fachada.editarCampanha(cenario.mestre, id, dadosCampanha("Tormenta", 6)));
    VERIFICAR(cenario.fachada.buscarCampanha(id)->getLimiteJogadores() == 6);
}

TESTE(outro_mestre_nao_deve_editar_campanha) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha("Tormenta");
    VERIFICAR_LANCA(cenario.fachada.editarCampanha(cenario.outroMestre, id, dadosCampanha("Roubada")),
                    PermissaoNegadaException);
    VERIFICAR(cenario.fachada.buscarCampanha(id)->getNome() == "Tormenta");
}

TESTE(jogador_nao_deve_editar_nem_excluir_campanha) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha("Tormenta");
    VERIFICAR_LANCA(cenario.fachada.editarCampanha(cenario.jogador, id, dadosCampanha("Roubada")),
                    PermissaoNegadaException);
    VERIFICAR_LANCA(cenario.fachada.excluirCampanha(cenario.jogador, id), PermissaoNegadaException);
    VERIFICAR(cenario.fachada.obterQuantidadeCampanhas() == 1);
}

TESTE(editar_campanha_inexistente_deve_lancar_id_invalido) {
    CenarioCampanha cenario;
    VERIFICAR_LANCA(cenario.fachada.editarCampanha(cenario.mestre, 9, dadosCampanha()), IdInvalidoException);
}

TESTE(editar_campanha_com_dados_invalidos_nao_deve_alterar) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha("Tormenta");
    VERIFICAR_LANCA(cenario.fachada.editarCampanha(cenario.mestre, id, dadosCampanha("", 3)),
                    NomeCampanhaInvalidoException);
    VERIFICAR(cenario.fachada.buscarCampanha(id)->getNome() == "Tormenta");
}

TESTE(editar_nao_deve_baixar_o_limite_abaixo_dos_jogadores_ativos) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha("Tormenta", 2);
    cenario.fachada.entrarNaCampanha(id, cenario.jogador, cenario.personagemDoJogador);
    cenario.fachada.entrarNaCampanha(id, cenario.outroJogador, cenario.personagemDoOutroJogador);

    VERIFICAR_LANCA(cenario.fachada.editarCampanha(cenario.mestre, id, dadosCampanha("Tormenta", 1)),
                    LimiteMenorQueParticipantesException);
    VERIFICAR(cenario.fachada.buscarCampanha(id)->getLimiteJogadores() == 2);
}

// ---------- Excluir campanha ----------

TESTE(mestre_deve_excluir_a_propria_campanha) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha("Tormenta");
    VERIFICAR(cenario.fachada.excluirCampanha(cenario.mestre, id));
    VERIFICAR(!cenario.fachada.buscarCampanha(id).has_value());
    VERIFICAR(cenario.criarCampanha("Nova") == 2);  // ID nao reaproveitado
}

TESTE(excluir_campanha_inexistente_deve_retornar_falso) {
    CenarioCampanha cenario;
    VERIFICAR(!cenario.fachada.excluirCampanha(cenario.mestre, 9));
}

TESTE(outro_mestre_nao_deve_excluir_campanha) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha("Tormenta");
    VERIFICAR_LANCA(cenario.fachada.excluirCampanha(cenario.outroMestre, id), PermissaoNegadaException);
    VERIFICAR(cenario.fachada.buscarCampanha(id).has_value());
}

// ---------- Entrar na campanha (UC09, UC10) ----------

TESTE(jogador_deve_entrar_na_campanha_com_o_seu_personagem) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador();

    const auto campanha = cenario.fachada.buscarCampanha(id);
    VERIFICAR(campanha->quantidadeJogadoresAtivos() == 1);
    const Participacao& entrada = campanha->getParticipacoes()[0];
    VERIFICAR(entrada.getIdPersonagem() == cenario.personagemDoJogador);
    VERIFICAR(entrada.getIdJogador() == cenario.jogador);
    VERIFICAR(entrada.getDataEntrada() == kInstante);
    VERIFICAR(entrada.getStatus() == StatusParticipacao::ATIVA);
}

TESTE(mestre_nao_deve_entrar_na_campanha_como_jogador) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha();
    const int personagemDoMestre = cenario.criarPersonagem(cenario.outroMestre, "Npc");
    VERIFICAR_LANCA(cenario.fachada.entrarNaCampanha(id, cenario.outroMestre, personagemDoMestre),
                    PermissaoNegadaException);
    VERIFICAR(cenario.fachada.buscarCampanha(id)->getParticipacoes().empty());
}

TESTE(jogador_nao_deve_entrar_com_personagem_de_outro_jogador) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha();
    VERIFICAR_LANCA(cenario.fachada.entrarNaCampanha(id, cenario.jogador, cenario.personagemDoOutroJogador),
                    PermissaoNegadaException);
    VERIFICAR(cenario.fachada.buscarCampanha(id)->getParticipacoes().empty());
}

TESTE(entrar_com_ids_inexistentes_deve_lancar_id_invalido) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha();
    VERIFICAR_LANCA(cenario.fachada.entrarNaCampanha(99, cenario.jogador, cenario.personagemDoJogador),
                    IdInvalidoException);
    VERIFICAR_LANCA(cenario.fachada.entrarNaCampanha(id, 99, cenario.personagemDoJogador), IdInvalidoException);
    VERIFICAR_LANCA(cenario.fachada.entrarNaCampanha(id, cenario.jogador, 99), IdInvalidoException);
}

TESTE(campanha_encerrada_nao_deve_aceitar_jogadores) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha();
    DadosCampanha encerrada = dadosCampanha();
    encerrada.status = StatusCampanha::ENCERRADA;
    cenario.fachada.editarCampanha(cenario.mestre, id, encerrada);

    VERIFICAR_LANCA(cenario.fachada.entrarNaCampanha(id, cenario.jogador, cenario.personagemDoJogador),
                    CampanhaEncerradaException);
}

TESTE(campanha_cheia_nao_deve_aceitar_outro_jogador) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador(1);
    VERIFICAR_LANCA(cenario.fachada.entrarNaCampanha(id, cenario.outroJogador, cenario.personagemDoOutroJogador),
                    CampanhaCheiaException);
    VERIFICAR(cenario.fachada.buscarCampanha(id)->quantidadeJogadoresAtivos() == 1);
}

TESTE(jogador_nao_deve_participar_duas_vezes_da_mesma_campanha) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador(3);
    const int segundoPersonagem = cenario.criarPersonagem(cenario.jogador, "Lia II");
    VERIFICAR_LANCA(cenario.fachada.entrarNaCampanha(id, cenario.jogador, cenario.personagemDoJogador),
                    JogadorJaParticipaException);
    VERIFICAR_LANCA(cenario.fachada.entrarNaCampanha(id, cenario.jogador, segundoPersonagem),
                    JogadorJaParticipaException);
}

TESTE(mesmo_personagem_pode_estar_em_campanhas_diferentes) {
    CenarioCampanha cenario;
    const int primeira = cenario.campanhaComJogador();
    const int segunda = cenario.criarCampanha("Tormenta");
    VERIFICAR_NAO_LANCA(cenario.fachada.entrarNaCampanha(segunda, cenario.jogador, cenario.personagemDoJogador));
    VERIFICAR(cenario.fachada.buscarCampanha(primeira)->quantidadeJogadoresAtivos() == 1);
    VERIFICAR(cenario.fachada.buscarCampanha(segunda)->quantidadeJogadoresAtivos() == 1);
}

// ---------- Sair da campanha ----------

TESTE(jogador_deve_sair_da_campanha_liberando_a_vaga_e_mantendo_o_historico) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador(1);
    cenario.fachada.sairDaCampanha(cenario.jogador, id, cenario.personagemDoJogador);

    const auto campanha = cenario.fachada.buscarCampanha(id);
    VERIFICAR(campanha->quantidadeJogadoresAtivos() == 0);
    VERIFICAR(campanha->getParticipacoes().size() == 1);
    VERIFICAR(campanha->getParticipacoes()[0].getStatus() == StatusParticipacao::SAIU);
    VERIFICAR_NAO_LANCA(cenario.fachada.entrarNaCampanha(id, cenario.outroJogador, cenario.personagemDoOutroJogador));
}

TESTE(jogador_que_saiu_deve_poder_entrar_de_novo) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador();
    cenario.fachada.sairDaCampanha(cenario.jogador, id, cenario.personagemDoJogador);
    cenario.fachada.entrarNaCampanha(id, cenario.jogador, cenario.personagemDoJogador);

    const auto campanha = cenario.fachada.buscarCampanha(id);
    VERIFICAR(campanha->quantidadeJogadoresAtivos() == 1);
    VERIFICAR(campanha->getParticipacoes().size() == 2);
}

TESTE(mestre_deve_poder_tirar_um_jogador_da_campanha) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador();
    VERIFICAR_NAO_LANCA(cenario.fachada.sairDaCampanha(cenario.mestre, id, cenario.personagemDoJogador));
    VERIFICAR(cenario.fachada.buscarCampanha(id)->quantidadeJogadoresAtivos() == 0);
}

TESTE(outro_usuario_nao_deve_tirar_um_jogador_da_campanha) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador();
    VERIFICAR_LANCA(cenario.fachada.sairDaCampanha(cenario.outroJogador, id, cenario.personagemDoJogador),
                    PermissaoNegadaException);
    VERIFICAR_LANCA(cenario.fachada.sairDaCampanha(cenario.outroMestre, id, cenario.personagemDoJogador),
                    PermissaoNegadaException);
    VERIFICAR(cenario.fachada.buscarCampanha(id)->quantidadeJogadoresAtivos() == 1);
}

TESTE(sair_sem_participacao_ativa_deve_lancar_id_invalido) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha();
    VERIFICAR_LANCA(cenario.fachada.sairDaCampanha(cenario.jogador, id, cenario.personagemDoJogador),
                    IdInvalidoException);
    VERIFICAR_LANCA(cenario.fachada.sairDaCampanha(cenario.jogador, 99, cenario.personagemDoJogador),
                    IdInvalidoException);
}

// ---------- Exclusao em cascata ----------

TESTE(excluir_usuario_mestre_deve_excluir_as_campanhas_dele) {
    CenarioCampanha cenario;
    cenario.criarCampanha("A");
    cenario.criarCampanha("B");
    const int deOutroMestre =
        cenario.fachada.criarCampanha(Campanha(cenario.outroMestre, dadosCampanha("C")));

    VERIFICAR(cenario.fachada.excluirUsuario(cenario.mestre));
    const auto restantes = cenario.fachada.listarCampanhas();
    VERIFICAR(restantes.size() == 1 && restantes[0].getId() == deOutroMestre);
}

TESTE(excluir_usuario_jogador_deve_tirar_os_personagens_dele_das_campanhas) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador(3);
    cenario.fachada.entrarNaCampanha(id, cenario.outroJogador, cenario.personagemDoOutroJogador);

    VERIFICAR(cenario.fachada.excluirUsuario(cenario.jogador));
    const auto campanha = cenario.fachada.buscarCampanha(id);
    VERIFICAR(campanha->getParticipacoes().size() == 1);
    VERIFICAR(campanha->getParticipacoes()[0].getIdPersonagem() == cenario.personagemDoOutroJogador);
}

TESTE(excluir_personagem_deve_tirar_a_participacao_dele_da_campanha) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador();
    VERIFICAR(cenario.fachada.excluirPersonagem(cenario.personagemDoJogador));
    VERIFICAR(cenario.fachada.buscarCampanha(id)->getParticipacoes().empty());
}

TESTE(excluir_personagem_inexistente_nao_deve_alterar_campanhas) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador();
    VERIFICAR(!cenario.fachada.excluirPersonagem(99));
    VERIFICAR(cenario.fachada.buscarCampanha(id)->quantidadeJogadoresAtivos() == 1);
}

TESTE(fachada_deve_contar_campanhas_nas_entidades_cadastradas) {
    CenarioCampanha cenario;
    VERIFICAR(cenario.fachada.obterQuantidadeCampanhas() == 0);
    // 4 usuarios e 2 personagens.
    VERIFICAR(cenario.fachada.obterQuantidadeEntidades() == 6);

    cenario.criarCampanha("A");
    cenario.criarCampanha("B");
    VERIFICAR(cenario.fachada.obterQuantidadeCampanhas() == 2);
    VERIFICAR(cenario.fachada.obterQuantidadeUsuarios() == 4);
    VERIFICAR(cenario.fachada.obterQuantidadePersonagens() == 2);
    VERIFICAR(cenario.fachada.obterQuantidadeEntidades() == 8);
}

// ---------- Persistencia pela fachada ----------

TESTE(campanhas_devem_sobreviver_ao_reinicio_com_arquivo_binario) {
    ArquivoTemporario arquivo("rpg_teste_campanhas_fachada.dat");
    RepositorioMemoria usuarios;
    RepositorioPersonagemMemoria personagens;
    RepositorioAcessoMemoria acessos;
    RepositorioRolagemMemoria rolagens;
    FacadeSingletonController& fachada = FacadeSingletonController::getInstancia();

    int idCampanha = 0;
    {
        RepositorioCampanhaArquivoBinario campanhas(arquivo.caminho());
        fachada.inicializar(usuarios, personagens, acessos, campanhas, rolagens, [] { return kInstante; });
        const int mestre = fachada.criarConta(Usuario("isac", kSenhaValida, Papel::MESTRE));
        const int jogador = fachada.criarConta(Usuario("lia", kSenhaValida, Papel::JOGADOR));
        const int personagem = fachada.criarPersonagem(Personagem(jogador, Ficha{"Thorin", 3, 27, Atributos{}}));
        idCampanha = fachada.criarCampanha(Campanha(mestre, dadosCampanha("Tormenta", 3)));
        fachada.entrarNaCampanha(idCampanha, jogador, personagem);
    }

    RepositorioCampanhaArquivoBinario reaberto(arquivo.caminho());
    fachada.inicializar(usuarios, personagens, acessos, reaberto, rolagens);
    const auto campanha = fachada.buscarCampanha(idCampanha);
    VERIFICAR(campanha.has_value() && campanha->getNome() == "Tormenta");
    VERIFICAR(campanha->quantidadeJogadoresAtivos() == 1);
    VERIFICAR(campanha->getParticipacoes()[0].getDataEntrada() == kInstante);
}

// ---------- Comandos e log ----------

TESTE(comando_de_criar_campanha_deve_guardar_o_resultado_depois_de_executado) {
    RepositorioMemoria usuarios;
    RepositorioPersonagemMemoria personagens;
    RepositorioCampanhaMemoria campanhas;
    PublicadorExclusoes exclusoes;
    ControleCampanha controle(campanhas, usuarios, personagens, exclusoes);
    const int mestre = usuarios.adicionar(Usuario("isac", kSenhaValida, Papel::MESTRE));
    LoggerEspiao logger;
    InvocadorComandos invocador;

    CriarCampanhaComando comando(controle, Campanha(mestre, dadosCampanha()), logger);
    VERIFICAR_LANCA(comando.resultado(), std::logic_error);
    VERIFICAR(controle.quantidade() == 0);

    invocador.executar(comando, logger);
    VERIFICAR(comando.resultado() == 1 && controle.quantidade() == 1);
    VERIFICAR(logger.registrou("INFO Campanha criada: ID 1, mestre 1"));
}

TESTE(comando_de_entrar_recusado_deve_propagar_a_excecao_e_registrar_aviso) {
    RepositorioMemoria usuarios;
    RepositorioPersonagemMemoria personagens;
    RepositorioCampanhaMemoria campanhas;
    PublicadorExclusoes exclusoes;
    ControleCampanha controle(campanhas, usuarios, personagens, exclusoes);
    const int mestre = usuarios.adicionar(Usuario("isac", kSenhaValida, Papel::MESTRE));
    const int id = controle.criar(Campanha(mestre, dadosCampanha()));
    const int personagem = personagens.adicionar(Personagem(mestre, Ficha{"Npc", 1, 10, Atributos{}}));
    LoggerEspiao logger;
    InvocadorComandos invocador;

    EntrarNaCampanhaComando comando(controle, id, mestre, personagem, logger);
    VERIFICAR_LANCA(invocador.executar(comando, logger), PermissaoNegadaException);
    VERIFICAR(controle.buscar(id)->getParticipacoes().empty());
    VERIFICAR(logger.registrou(
        "WARN Entrada na campanha 1 recusada: Apenas usuarios com papel Jogador podem entrar em campanhas."));
}

TESTE(fachada_deve_registrar_no_log_os_eventos_de_campanha) {
    CenarioCampanha cenario;
    const int id = cenario.campanhaComJogador();
    cenario.fachada.editarCampanha(cenario.mestre, id, dadosCampanha("A Mina Perdida", 3));
    cenario.fachada.sairDaCampanha(cenario.jogador, id, cenario.personagemDoJogador);
    cenario.fachada.excluirCampanha(cenario.mestre, id);

    VERIFICAR(cenario.logger.registrou("INFO Campanha criada: ID 1, mestre 1"));
    VERIFICAR(cenario.logger.registrou("INFO Personagem 1 entrou na campanha 1 (jogador 3)"));
    VERIFICAR(cenario.logger.registrou("INFO Campanha editada: ID 1"));
    VERIFICAR(cenario.logger.registrou("INFO Personagem 1 saiu da campanha 1"));
    VERIFICAR(cenario.logger.registrou("INFO Campanha excluida: ID 1"));
}

TESTE(fachada_deve_registrar_aviso_quando_a_campanha_e_recusada) {
    CenarioCampanha cenario;
    VERIFICAR_LANCA(cenario.fachada.criarCampanha(Campanha(cenario.jogador, dadosCampanha())),
                    PermissaoNegadaException);
    VERIFICAR_LANCA(cenario.criarCampanha("", 2), NomeCampanhaInvalidoException);
    VERIFICAR(cenario.logger.registrou(
        "WARN Criacao de campanha recusada (usuario 3): Apenas usuarios com papel Mestre podem criar campanhas."));
    VERIFICAR(cenario.logger.registrou(
        "WARN Criacao de campanha recusada (usuario 1): O nome da campanha deve ter de 1 a 40 caracteres."));
}

TESTE(falha_ao_gravar_entrada_deve_ser_registrada_e_nao_alterar_a_campanha) {
    CenarioCampanha cenario;
    const int id = cenario.criarCampanha();
    cenario.campanhas.falhar = true;

    VERIFICAR_LANCA(cenario.fachada.entrarNaCampanha(id, cenario.jogador, cenario.personagemDoJogador),
                    FalhaArmazenamentoException);
    VERIFICAR(cenario.logger.registrou("ERROR Falha ao entrar na campanha: disco cheio"));
    cenario.campanhas.falhar = false;
    VERIFICAR(cenario.fachada.buscarCampanha(id)->getParticipacoes().empty());
}

TESTE(falha_ao_gravar_campanha_nova_deve_ser_registrada) {
    CenarioCampanha cenario;
    cenario.campanhas.falhar = true;
    VERIFICAR_LANCA(cenario.criarCampanha(), FalhaArmazenamentoException);
    VERIFICAR(cenario.logger.registrou("ERROR Falha ao criar campanha: disco cheio"));
    cenario.campanhas.falhar = false;
    VERIFICAR(cenario.fachada.obterQuantidadeCampanhas() == 0);
}
