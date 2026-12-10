#include "MenuCampanhas.h"

#include <ctime>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "../business/exception/Excecoes.h"
#include "Console.h"
#include "MenuRolagens.h"

using console::lerInteiro;
using console::lerLinha;

namespace {

std::string formatarData(std::int64_t segundos) {
    const std::time_t instante = static_cast<std::time_t>(segundos);
    const std::tm* data = std::gmtime(&instante);
    if (data == nullptr) {
        return "-";
    }
    char texto[16];
    std::strftime(texto, sizeof(texto), "%d/%m/%Y", data);
    return texto;
}

// Mostra a mensagem da recusa; retorna false se a entrada terminou.
bool avisarValorInvalido() {
    if (!std::cin) {
        return false;
    }
    std::cout << "Valor invalido.\n";
    return true;
}

void exibir(const Campanha& campanha, const std::string& loginMestre,
            const std::map<int, std::string>& nomePersonagem,
            const std::map<int, std::string>& loginJogador) {
    std::cout << "ID: " << campanha.getId() << " | Mestre: " << loginMestre
              << " | Nome: " << campanha.getNome()
              << " | Status: " << statusCampanhaParaTexto(campanha.getStatus())
              << " | Jogadores: " << campanha.quantidadeJogadoresAtivos() << '/'
              << campanha.getLimiteJogadores() << '\n';
    if (!campanha.getDescricao().empty()) {
        std::cout << "    Descricao: " << campanha.getDescricao() << '\n';
    }
    for (const Participacao& participacao : campanha.getParticipacoes()) {
        const auto personagem = nomePersonagem.find(participacao.getIdPersonagem());
        const auto jogador = loginJogador.find(participacao.getIdJogador());
        std::cout << "    Personagem " << participacao.getIdPersonagem() << " ("
                  << (personagem != nomePersonagem.end() ? personagem->second : "?")
                  << ") | Jogador: " << (jogador != loginJogador.end() ? jogador->second : "?")
                  << " | Entrada: " << formatarData(participacao.getDataEntrada())
                  << " | " << statusParticipacaoParaTexto(participacao.getStatus()) << '\n';
    }
}

std::string comSinal(int valor) {
    return (valor >= 0 ? "+" : "") + std::to_string(valor);
}

std::string atributo(const char* sigla, int valor) {
    return std::string(sigla) + " " + std::to_string(valor) + " (" +
           comSinal(calcularModificador(valor)) + ")";
}

void exibir(const VisaoEscudo& visao) {
    const Campanha& campanha = visao.campanha;
    std::cout << "Escudo do mestre: " << campanha.getNome()
              << " | Status: " << statusCampanhaParaTexto(campanha.getStatus())
              << " | Jogadores: " << campanha.quantidadeJogadoresAtivos() << '/'
              << campanha.getLimiteJogadores() << " | Rolagens: " << visao.totalRolagens << '\n';
    if (visao.fichas.empty()) {
        std::cout << "    Nenhum jogador ativo na campanha.\n";
    }
    for (const FichaNoEscudo& ficha : visao.fichas) {
        const Ficha& dados = ficha.personagem.getFicha();
        const Atributos& a = dados.atributos;
        std::cout << "    " << dados.nome << " (jogador " << ficha.loginJogador << ") | Nivel "
                  << dados.nivel << " | PV " << dados.pontosDeVida
                  << " | Rolagens: " << ficha.rolagens << "\n      "
                  << atributo("FOR", a.forca) << " | " << atributo("DES", a.destreza) << " | "
                  << atributo("CON", a.constituicao) << " | " << atributo("INT", a.inteligencia)
                  << " | " << atributo("SAB", a.sabedoria) << " | " << atributo("CAR", a.carisma)
                  << '\n';
    }
}

}  // namespace

MenuCampanhas::MenuCampanhas(FacadeSingletonController& fachada) : fachada_(fachada) {}

bool MenuCampanhas::executar() {
    while (true) {
        std::cout << "\nCampanhas\n"
                     "1. Criar campanha\n"
                     "2. Listar campanhas\n"
                     "3. Editar campanha\n"
                     "4. Excluir campanha\n"
                     "5. Entrar em campanha\n"
                     "6. Sair de campanha\n"
                     "7. Rolagens\n"
                     "8. Escudo do mestre\n"
                     "0. Voltar\n";

        int opcao;
        if (!lerInteiro("Opcao: ", opcao)) {
            if (!avisarValorInvalido()) return false;
            continue;
        }

        switch (opcao) {
        case 1:
            if (!criar()) return false;
            break;
        case 2:
            listar();
            break;
        case 3:
            if (!editar()) return false;
            break;
        case 4:
            if (!excluir()) return false;
            break;
        case 5:
            if (!entrar()) return false;
            break;
        case 6:
            if (!sair()) return false;
            break;
        case 7:
            if (!MenuRolagens(fachada_).executar()) return false;
            break;
        case 8:
            if (!abrirEscudo()) return false;
            break;
        case 0:
            return true;
        default:
            std::cout << "Opcao invalida.\n";
        }
    }
}

std::optional<DadosCampanha> MenuCampanhas::lerDados(bool perguntarStatus) {
    DadosCampanha dados;
    if (!lerLinha("Nome: ", dados.nome) || !lerLinha("Descricao (pode ficar vazia): ", dados.descricao) ||
        !lerInteiro("Limite de jogadores (1 a 12): ", dados.limiteJogadores)) {
        return std::nullopt;
    }
    if (perguntarStatus) {
        int codigo;
        if (!lerInteiro("Status (1. Ativa  2. Encerrada): ", codigo) ||
            !statusCampanhaDeCodigo(codigo, dados.status)) {
            return std::nullopt;
        }
    }
    return dados;
}

bool MenuCampanhas::criar() {
    int idMestre;
    if (!lerInteiro("ID do usuario mestre: ", idMestre)) {
        return avisarValorInvalido();
    }
    const std::optional<DadosCampanha> dados = lerDados(false);
    if (!dados) {
        return avisarValorInvalido();
    }

    try {
        const int id = fachada_.criarCampanha(Campanha(idMestre, *dados));
        std::cout << "Campanha criada com sucesso. ID: " << id << '\n';
    } catch (const IdInvalidoException& e) {
        std::cout << "Nao foi possivel criar: " << e.what() << '\n';
    } catch (const PermissaoNegadaException& e) {
        std::cout << "Nao foi possivel criar: " << e.what() << '\n';
    } catch (const CampanhaInvalidaException& e) {
        std::cout << "Campanha invalida: " << e.what() << '\n';
    } catch (const FalhaArmazenamentoException& e) {
        std::cout << "Falha no armazenamento: " << e.what() << '\n';
    }
    return true;
}

bool MenuCampanhas::editar() {
    int idUsuario;
    int idCampanha;
    if (!lerInteiro("ID do usuario (mestre da campanha): ", idUsuario) ||
        !lerInteiro("ID da campanha: ", idCampanha)) {
        return avisarValorInvalido();
    }
    const std::optional<Campanha> atual = fachada_.buscarCampanha(idCampanha);
    if (!atual) {
        std::cout << "Campanha nao encontrada.\n";
        return true;
    }
    std::cout << "Dados atuais: " << atual->getNome() << " | "
              << statusCampanhaParaTexto(atual->getStatus()) << " | limite "
              << atual->getLimiteJogadores() << '\n';

    const std::optional<DadosCampanha> dados = lerDados(true);
    if (!dados) {
        return avisarValorInvalido();
    }

    try {
        fachada_.editarCampanha(idUsuario, idCampanha, *dados);
        std::cout << "Campanha atualizada com sucesso.\n";
    } catch (const IdInvalidoException& e) {
        std::cout << "Nao foi possivel editar: " << e.what() << '\n';
    } catch (const PermissaoNegadaException& e) {
        std::cout << "Nao foi possivel editar: " << e.what() << '\n';
    } catch (const CampanhaInvalidaException& e) {
        std::cout << "Campanha invalida: " << e.what() << '\n';
    } catch (const FalhaArmazenamentoException& e) {
        std::cout << "Falha no armazenamento: " << e.what() << '\n';
    }
    return true;
}

bool MenuCampanhas::excluir() {
    int idUsuario;
    int idCampanha;
    if (!lerInteiro("ID do usuario (mestre da campanha): ", idUsuario) ||
        !lerInteiro("ID da campanha: ", idCampanha)) {
        return avisarValorInvalido();
    }

    try {
        if (fachada_.excluirCampanha(idUsuario, idCampanha)) {
            std::cout << "Campanha excluida com sucesso.\n";
        } else {
            std::cout << "Campanha nao encontrada.\n";
        }
    } catch (const PermissaoNegadaException& e) {
        std::cout << "Nao foi possivel excluir: " << e.what() << '\n';
    } catch (const FalhaArmazenamentoException& e) {
        std::cout << "Falha no armazenamento: " << e.what() << '\n';
    }
    return true;
}

bool MenuCampanhas::entrar() {
    int idCampanha;
    int idJogador;
    int idPersonagem;
    if (!lerInteiro("ID da campanha: ", idCampanha) ||
        !lerInteiro("ID do usuario jogador: ", idJogador) ||
        !lerInteiro("ID do personagem: ", idPersonagem)) {
        return avisarValorInvalido();
    }

    try {
        fachada_.entrarNaCampanha(idCampanha, idJogador, idPersonagem);
        std::cout << "Personagem entrou na campanha com sucesso.\n";
    } catch (const IdInvalidoException& e) {
        std::cout << "Nao foi possivel entrar: " << e.what() << '\n';
    } catch (const PermissaoNegadaException& e) {
        std::cout << "Nao foi possivel entrar: " << e.what() << '\n';
    } catch (const ParticipacaoInvalidaException& e) {
        std::cout << "Nao foi possivel entrar: " << e.what() << '\n';
    } catch (const FalhaArmazenamentoException& e) {
        std::cout << "Falha no armazenamento: " << e.what() << '\n';
    }
    return true;
}

bool MenuCampanhas::sair() {
    int idUsuario;
    int idCampanha;
    int idPersonagem;
    if (!lerInteiro("ID do usuario (dono do personagem ou mestre): ", idUsuario) ||
        !lerInteiro("ID da campanha: ", idCampanha) ||
        !lerInteiro("ID do personagem: ", idPersonagem)) {
        return avisarValorInvalido();
    }

    try {
        fachada_.sairDaCampanha(idUsuario, idCampanha, idPersonagem);
        std::cout << "Personagem saiu da campanha com sucesso.\n";
    } catch (const IdInvalidoException& e) {
        std::cout << "Nao foi possivel sair: " << e.what() << '\n';
    } catch (const PermissaoNegadaException& e) {
        std::cout << "Nao foi possivel sair: " << e.what() << '\n';
    } catch (const FalhaArmazenamentoException& e) {
        std::cout << "Falha no armazenamento: " << e.what() << '\n';
    }
    return true;
}

void MenuCampanhas::listar() const {
    const std::vector<Campanha> campanhas = fachada_.listarCampanhas();
    if (campanhas.empty()) {
        std::cout << "Nenhuma campanha cadastrada.\n";
        return;
    }

    std::map<int, std::string> loginPorId;
    for (const Usuario& usuario : fachada_.listarUsuarios()) {
        loginPorId[usuario.getId()] = usuario.getLogin();
    }
    std::map<int, std::string> nomePorPersonagem;
    for (const Personagem& personagem : fachada_.listarPersonagens()) {
        nomePorPersonagem[personagem.getId()] = personagem.getFicha().nome;
    }
    for (const Campanha& campanha : campanhas) {
        const auto mestre = loginPorId.find(campanha.getIdMestre());
        exibir(campanha, mestre != loginPorId.end() ? mestre->second : "?", nomePorPersonagem,
               loginPorId);
    }
}

bool MenuCampanhas::abrirEscudo() {
    int idUsuario;
    int idCampanha;
    if (!lerInteiro("ID do usuario (mestre da campanha): ", idUsuario) ||
        !lerInteiro("ID da campanha: ", idCampanha)) {
        return avisarValorInvalido();
    }

    try {
        exibir(fachada_.abrirEscudoMestre(idCampanha, idUsuario));
    } catch (const IdInvalidoException& e) {
        std::cout << "Nao foi possivel abrir o escudo: " << e.what() << '\n';
    } catch (const PermissaoNegadaException& e) {
        std::cout << "Nao foi possivel abrir o escudo: " << e.what() << '\n';
    } catch (const FalhaArmazenamentoException& e) {
        std::cout << "Falha no armazenamento: " << e.what() << '\n';
    }
    return true;
}
