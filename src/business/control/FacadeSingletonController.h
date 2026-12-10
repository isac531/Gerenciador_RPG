#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

#include "../command/ContarEntidadesComando.h"
#include "../command/InvocadorComandos.h"
#include "../escudo/EscudoMestre.h"
#include "../escudo/EscudoMestreProtegido.h"
#include "../log/ILogger.h"
#include "../memento/HistoricoEdicaoPersonagem.h"
#include "../model/Campanha.h"
#include "../model/Rolagem.h"
#include "../model/Personagem.h"
#include "../model/Usuario.h"
#include "../observer/PublicadorExclusoes.h"
#include "../repository/IAcessoRepositorio.h"
#include "../repository/ICampanhaRepositorio.h"
#include "../repository/IRolagemRepositorio.h"
#include "../sorteio/ISorteador.h"
#include "../repository/IPersonagemRepositorio.h"
#include "../repository/IUsuarioRepositorio.h"
#include "ControleCampanha.h"
#include "ControleCriarConta.h"
#include "ControleLogin.h"
#include "ControleRolagem.h"
#include "ControlePersonagem.h"
#include "ControleRelatorioAcessos.h"
#include "ControleUsuarios.h"

// Fachada unica da camada de negocio (padroes Facade e Singleton, ADR-0004).
// A interface conversa so com esta classe. Cada metodo publico monta o
// comando do caso de uso (padrao Command, ADR-0008) e o entrega ao
// InvocadorComandos; os comandos chamam os controles. As exclusoes em
// cascata (usuario -> personagens, campanhas e rolagens; personagem ->
// participacoes; campanha -> rolagens) seguem o padrao Observer (ADR-0012):
// a fachada inscreve os controles no PublicadorExclusoes ao inicializar.
//
// Uso: FacadeSingletonController::getInstancia().inicializar(usuarios, personagens, acessos,
// campanhas, rolagens)
// uma vez, na raiz de composicao (main.cpp); depois, so getInstancia().
class FacadeSingletonController {
public:
    static FacadeSingletonController& getInstancia();

    FacadeSingletonController(const FacadeSingletonController&) = delete;
    FacadeSingletonController& operator=(const FacadeSingletonController&) = delete;

    // Liga os controles aos repositorios escolhidos. Chamar de novo troca
    // os repositorios (usado pelos testes), volta ao logger nulo e esquece
    // a ultima edicao de ficha.
    // O relogio do registro de acessos pode ser trocado nos testes.
    void inicializar(IUsuarioRepositorio& usuarios, IPersonagemRepositorio& personagens,
                     IAcessoRepositorio& acessos, ICampanhaRepositorio& campanhas,
                     IRolagemRepositorio& rolagens,
                     ControleLogin::Relogio relogio = ControleLogin::agora,
                     ISorteador* sorteador = nullptr);

    // Define onde a fachada registra os eventos (cadastros, logins,
    // exclusoes, falhas de armazenamento). Chamar depois de inicializar();
    // sem chamar, nada e registrado.
    // O logger deve viver enquanto a fachada for usada.
    void definirLogger(ILogger& logger);

    // ----- Usuarios (UC01, UC03, UC04) -----
    int criarConta(const Usuario& usuario);
    std::vector<Usuario> listarUsuarios() const;
    // Exclui o usuario e tudo o que depende dele (Observer, ADR-0012).
    // Retorna false se o ID nao existir.
    bool excluirUsuario(int id);

    // ----- Login (UC02) e registro de acessos (RF13) -----
    // Registra a tentativa e retorna o usuario; lanca
    // CredenciaisInvalidasException se login ou senha estiverem errados.
    Usuario fazerLogin(const std::string& login, const std::string& senha);

    // ----- Relatorio de acessos (UC16, RF14) -----
    // Gera o relatorio no formato pedido (Template Method, ADR-0007).
    RelatorioGerado gerarRelatorioAcessos(FormatoRelatorio formato) const;

    // ----- Personagens (UC07, UC12, UC13, UC14) -----
    // editarPersonagem() guarda o estado anterior para desfazerUltimaEdicao().
    int criarPersonagem(const Personagem& personagem);
    void editarPersonagem(int id, const Ficha& ficha);
    bool excluirPersonagem(int id);
    std::optional<Personagem> buscarPersonagem(int id) const;
    std::vector<Personagem> listarPersonagens() const;

    // ----- Campanhas (UC05, UC09, UC10) -----
    // Quem age e informado pelo ID, porque ainda nao ha sessao (RF07
    // parcial). Papeis: so o Mestre cria; so o mestre da campanha edita e
    // exclui; so o Jogador entra, com um personagem dele.
    // Lancam PermissaoNegadaException, IdInvalidoException,
    // CampanhaInvalidaException ou ParticipacaoInvalidaException conforme a
    // regra violada.
    int criarCampanha(const Campanha& campanha);
    void editarCampanha(int idUsuario, int idCampanha, const DadosCampanha& dados);
    // Retorna false se o ID nao existir.
    bool excluirCampanha(int idUsuario, int idCampanha);
    std::optional<Campanha> buscarCampanha(int id) const;
    std::vector<Campanha> listarCampanhas() const;
    void entrarNaCampanha(int idCampanha, int idJogador, int idPersonagem);
    void sairDaCampanha(int idUsuario, int idCampanha, int idPersonagem);

    // ----- Rolagens (UC08, UC22, UC23) -----
    // Quem usa as rolagens de uma campanha: o mestre dela e os jogadores com
    // participacao ativa. Lancam IdInvalidoException, PermissaoNegadaException
    // (SemParticipacaoAtivaException) ou RolagemInvalidaException (formato NdX+M,
    // tipo de dado, quantidade, modificador ou motivo) conforme a regra violada.
    // Retorna a rolagem guardada, com o ID, os valores sorteados e o total.
    Rolagem realizarRolagem(int idCampanha, int idUsuario, const std::string& expressao,
                            const std::string& motivo);
    std::vector<Rolagem> listarRolagens(int idCampanha, int idUsuario) const;
    // Retorna std::nullopt se o ID nao existir.
    std::optional<Rolagem> buscarRolagem(int id, int idUsuario) const;

    // ----- Escudo do mestre (UC06, RF26, Proxy) -----
    // Ficha completa dos participantes ativos e total de rolagens da
    // campanha. So o mestre dela abre: o pedido passa pelo proxy de protecao
    // (ADR-0014). Lanca IdInvalidoException ou PermissaoNegadaException.
    VisaoEscudo abrirEscudoMestre(int idCampanha, int idUsuario) const;

    // ----- Desfazer a ultima edicao de ficha (UC17, RF15, Memento) -----
    // Volta o personagem da ultima edicao a ficha anterior e retorna o
    // personagem restaurado; std::nullopt se nao ha edicao para desfazer.
    // So a ultima edicao pode ser desfeita.
    std::optional<Personagem> desfazerUltimaEdicao();

    // ----- Quantidade de entidades cadastradas (RF12) -----
    std::size_t obterQuantidadeUsuarios() const;
    std::size_t obterQuantidadePersonagens() const;
    std::size_t obterQuantidadeCampanhas() const;
    std::size_t obterQuantidadeRolagens() const;
    // Usuarios + personagens + campanhas + rolagens.
    std::size_t obterQuantidadeEntidades() const;

private:
    FacadeSingletonController() = default;

    // Lancam std::logic_error se inicializar() ainda nao foi chamado.
    ControleCriarConta& controleCriarConta() const;
    ControleUsuarios& controleUsuarios() const;
    ControlePersonagem& controlePersonagem() const;
    ControleCampanha& controleCampanha() const;
    ControleRolagem& controleRolagem() const;
    ControleLogin& controleLogin() const;
    ControleRelatorioAcessos& controleRelatorio() const;
    const IEscudoMestre& escudo() const;
    ILogger& logger() const;

    void inscreverObservadoresDeExclusao();

    // Executa o comando de contagem; as cinco consultas de quantidade usam o mesmo.
    QuantidadeEntidades contarEntidades() const;

    // Subject do Observer (ADR-0012): avisa os controles inscritos antes de
    // cada exclusao. Recriado a cada inicializar(), junto com os controles.
    std::unique_ptr<PublicadorExclusoes> exclusoes_;
    std::unique_ptr<ControleCriarConta> controleCriarConta_;
    std::unique_ptr<ControleUsuarios> controleUsuarios_;
    std::unique_ptr<ControlePersonagem> controlePersonagem_;
    std::unique_ptr<ControleCampanha> controleCampanha_;
    std::unique_ptr<ControleRolagem> controleRolagem_;
    // Sorteador do sistema, usado quando inicializar() nao recebe outro.
    std::unique_ptr<ISorteador> sorteadorPadrao_;
    std::unique_ptr<ControleLogin> controleLogin_;
    std::unique_ptr<ControleRelatorioAcessos> controleRelatorio_;
    // Proxy (ADR-0014): o escudo real e o proxy de protecao que o guarda; os
    // comandos so recebem o proxy.
    std::unique_ptr<EscudoMestre> escudoReal_;
    std::unique_ptr<EscudoMestreProtegido> escudo_;
    InvocadorComandos invocador_;
    // Caretaker do Memento (ADR-0009): a ultima edicao de ficha, para desfazer.
    HistoricoEdicaoPersonagem historicoEdicao_;
    ILogger* logger_ = nullptr;
};
