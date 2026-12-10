#include "FacadeSingletonController.h"

#include <stdexcept>
#include <string>
#include <utility>

#include "../command/AbrirEscudoMestreComando.h"
#include "../command/BuscarCampanhaComando.h"
#include "../command/BuscarPersonagemComando.h"
#include "../command/BuscarRolagemComando.h"
#include "../command/ContarEntidadesComando.h"
#include "../command/CriarCampanhaComando.h"
#include "../command/CriarContaComando.h"
#include "../command/CriarPersonagemComando.h"
#include "../command/DesfazerEdicaoPersonagemComando.h"
#include "../command/EditarCampanhaComando.h"
#include "../command/EditarPersonagemComando.h"
#include "../command/EntrarNaCampanhaComando.h"
#include "../command/ExcluirCampanhaComando.h"
#include "../command/ExcluirPersonagemComando.h"
#include "../command/ExcluirUsuarioComando.h"
#include "../command/FazerLoginComando.h"
#include "../command/GerarRelatorioAcessosComando.h"
#include "../command/ListarCampanhasComando.h"
#include "../command/ListarPersonagensComando.h"
#include "../command/ListarRolagensComando.h"
#include "../command/ListarUsuariosComando.h"
#include "../command/RealizarRolagemComando.h"
#include "../command/SairDaCampanhaComando.h"
#include "../sorteio/SorteadorPadrao.h"

namespace {

template <typename Controle>
Controle& exigirInicializado(const std::unique_ptr<Controle>& controle) {
    if (!controle) {
        throw std::logic_error("FacadeSingletonController usada antes de inicializar().");
    }
    return *controle;
}

}  // namespace

FacadeSingletonController& FacadeSingletonController::getInstancia() {
    // Inicializacao de static local e thread-safe desde o C++11.
    static FacadeSingletonController instancia;
    return instancia;
}

void FacadeSingletonController::inicializar(IUsuarioRepositorio& usuarios,
                                            IPersonagemRepositorio& personagens,
                                            IAcessoRepositorio& acessos,
                                            ICampanhaRepositorio& campanhas,
                                            IRolagemRepositorio& rolagens,
                                            ControleLogin::Relogio relogio,
                                            ISorteador* sorteador) {
    if (sorteador == nullptr) {
        sorteadorPadrao_ = std::make_unique<SorteadorPadrao>();
        sorteador = sorteadorPadrao_.get();
    }
    exclusoes_ = std::make_unique<PublicadorExclusoes>();
    controleCriarConta_ = std::make_unique<ControleCriarConta>(usuarios);
    controleUsuarios_ = std::make_unique<ControleUsuarios>(usuarios, *exclusoes_);
    controlePersonagem_ = std::make_unique<ControlePersonagem>(personagens, usuarios, *exclusoes_);
    controleCampanha_ = std::make_unique<ControleCampanha>(campanhas, usuarios, personagens,
                                                           *exclusoes_, relogio);
    controleRolagem_ = std::make_unique<ControleRolagem>(rolagens, campanhas, usuarios, *sorteador,
                                                         relogio);
    inscreverObservadoresDeExclusao();
    controleRelatorio_ = std::make_unique<ControleRelatorioAcessos>(usuarios, acessos, relogio);
    escudoReal_ = std::make_unique<EscudoMestre>(campanhas, usuarios, personagens, rolagens);
    escudo_ = std::make_unique<EscudoMestreProtegido>(*escudoReal_, campanhas);
    controleLogin_ = std::make_unique<ControleLogin>(usuarios, acessos, std::move(relogio));
    logger_ = nullptr;
    historicoEdicao_.descartar();
}

// Quem guarda dados que dependem de outra entidade se inscreve aqui (Observer,
// ADR-0012). Entidade nova com dependentes: inscrever o controle dela, sem
// mexer nos comandos de exclusao.
void FacadeSingletonController::inscreverObservadoresDeExclusao() {
    exclusoes_->inscrever(*controlePersonagem_);
    exclusoes_->inscrever(*controleCampanha_);
    exclusoes_->inscrever(*controleRolagem_);
}

ControleCriarConta& FacadeSingletonController::controleCriarConta() const {
    return exigirInicializado(controleCriarConta_);
}

ControleUsuarios& FacadeSingletonController::controleUsuarios() const {
    return exigirInicializado(controleUsuarios_);
}

ControlePersonagem& FacadeSingletonController::controlePersonagem() const {
    return exigirInicializado(controlePersonagem_);
}

ControleCampanha& FacadeSingletonController::controleCampanha() const {
    return exigirInicializado(controleCampanha_);
}

ControleRolagem& FacadeSingletonController::controleRolagem() const {
    return exigirInicializado(controleRolagem_);
}

ControleLogin& FacadeSingletonController::controleLogin() const {
    return exigirInicializado(controleLogin_);
}

ControleRelatorioAcessos& FacadeSingletonController::controleRelatorio() const {
    return exigirInicializado(controleRelatorio_);
}

const IEscudoMestre& FacadeSingletonController::escudo() const {
    return exigirInicializado(escudo_);
}

void FacadeSingletonController::definirLogger(ILogger& logger) {
    logger_ = &logger;
}

ILogger& FacadeSingletonController::logger() const {
    static LoggerNulo nulo;
    return logger_ != nullptr ? *logger_ : nulo;
}

// Em cada metodo abaixo a fachada monta o comando do caso de uso, o invocador
// o executa (e registra falhas de armazenamento) e a fachada devolve o
// resultado guardado no comando.

int FacadeSingletonController::criarConta(const Usuario& usuario) {
    CriarContaComando comando(controleCriarConta(), usuario, logger());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

std::vector<Usuario> FacadeSingletonController::listarUsuarios() const {
    ListarUsuariosComando comando(controleUsuarios());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

bool FacadeSingletonController::excluirUsuario(int id) {
    ExcluirUsuarioComando comando(controleUsuarios(), id, logger());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

Usuario FacadeSingletonController::fazerLogin(const std::string& login,
                                              const std::string& senha) {
    FazerLoginComando comando(controleLogin(), login, senha, logger());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

RelatorioGerado FacadeSingletonController::gerarRelatorioAcessos(FormatoRelatorio formato) const {
    GerarRelatorioAcessosComando comando(controleRelatorio(), formato, logger());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

int FacadeSingletonController::criarPersonagem(const Personagem& personagem) {
    CriarPersonagemComando comando(controlePersonagem(), personagem, logger());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

void FacadeSingletonController::editarPersonagem(int id, const Ficha& ficha) {
    EditarPersonagemComando comando(controlePersonagem(), historicoEdicao_, id, ficha, logger());
    invocador_.executar(comando, logger());
}

bool FacadeSingletonController::excluirPersonagem(int id) {
    ExcluirPersonagemComando comando(controlePersonagem(), id, logger());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

std::optional<Personagem> FacadeSingletonController::buscarPersonagem(int id) const {
    BuscarPersonagemComando comando(controlePersonagem(), id);
    invocador_.executar(comando, logger());
    return comando.resultado();
}

std::vector<Personagem> FacadeSingletonController::listarPersonagens() const {
    ListarPersonagensComando comando(controlePersonagem());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

int FacadeSingletonController::criarCampanha(const Campanha& campanha) {
    CriarCampanhaComando comando(controleCampanha(), campanha, logger());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

void FacadeSingletonController::editarCampanha(int idUsuario, int idCampanha,
                                               const DadosCampanha& dados) {
    EditarCampanhaComando comando(controleCampanha(), idUsuario, idCampanha, dados, logger());
    invocador_.executar(comando, logger());
}

bool FacadeSingletonController::excluirCampanha(int idUsuario, int idCampanha) {
    ExcluirCampanhaComando comando(controleCampanha(), idUsuario, idCampanha, logger());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

std::optional<Campanha> FacadeSingletonController::buscarCampanha(int id) const {
    BuscarCampanhaComando comando(controleCampanha(), id);
    invocador_.executar(comando, logger());
    return comando.resultado();
}

std::vector<Campanha> FacadeSingletonController::listarCampanhas() const {
    ListarCampanhasComando comando(controleCampanha());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

void FacadeSingletonController::entrarNaCampanha(int idCampanha, int idJogador,
                                                 int idPersonagem) {
    EntrarNaCampanhaComando comando(controleCampanha(), idCampanha, idJogador, idPersonagem,
                                    logger());
    invocador_.executar(comando, logger());
}

void FacadeSingletonController::sairDaCampanha(int idUsuario, int idCampanha, int idPersonagem) {
    SairDaCampanhaComando comando(controleCampanha(), idUsuario, idCampanha, idPersonagem,
                                  logger());
    invocador_.executar(comando, logger());
}

Rolagem FacadeSingletonController::realizarRolagem(int idCampanha, int idUsuario,
                                                   const std::string& expressao,
                                                   const std::string& motivo) {
    RealizarRolagemComando comando(controleRolagem(), idCampanha, idUsuario, expressao, motivo,
                                   logger());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

std::vector<Rolagem> FacadeSingletonController::listarRolagens(int idCampanha,
                                                               int idUsuario) const {
    ListarRolagensComando comando(controleRolagem(), idCampanha, idUsuario);
    invocador_.executar(comando, logger());
    return comando.resultado();
}

std::optional<Rolagem> FacadeSingletonController::buscarRolagem(int id, int idUsuario) const {
    BuscarRolagemComando comando(controleRolagem(), id, idUsuario);
    invocador_.executar(comando, logger());
    return comando.resultado();
}

VisaoEscudo FacadeSingletonController::abrirEscudoMestre(int idCampanha, int idUsuario) const {
    AbrirEscudoMestreComando comando(escudo(), idCampanha, idUsuario, logger());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

std::optional<Personagem> FacadeSingletonController::desfazerUltimaEdicao() {
    DesfazerEdicaoPersonagemComando comando(controlePersonagem(), historicoEdicao_, logger());
    invocador_.executar(comando, logger());
    return comando.resultado();
}

std::size_t FacadeSingletonController::obterQuantidadeUsuarios() const {
    return contarEntidades().usuarios;
}

std::size_t FacadeSingletonController::obterQuantidadePersonagens() const {
    return contarEntidades().personagens;
}

std::size_t FacadeSingletonController::obterQuantidadeCampanhas() const {
    return contarEntidades().campanhas;
}

std::size_t FacadeSingletonController::obterQuantidadeRolagens() const {
    return contarEntidades().rolagens;
}

std::size_t FacadeSingletonController::obterQuantidadeEntidades() const {
    return contarEntidades().total();
}

QuantidadeEntidades FacadeSingletonController::contarEntidades() const {
    ContarEntidadesComando comando(controleUsuarios(), controlePersonagem(), controleCampanha(),
                                   controleRolagem());
    invocador_.executar(comando, logger());
    return comando.resultado();
}
