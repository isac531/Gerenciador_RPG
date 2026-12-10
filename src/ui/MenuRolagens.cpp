#include "MenuRolagens.h"

#include <ctime>
#include <iostream>
#include <map>
#include <string>

#include "../business/exception/Excecoes.h"
#include "Console.h"

using console::lerInteiro;
using console::lerLinha;

namespace {

std::string formatarDataHora(std::int64_t segundos) {
    const std::time_t instante = static_cast<std::time_t>(segundos);
    const std::tm* data = std::gmtime(&instante);
    if (data == nullptr) {
        return "-";
    }
    char texto[32];
    std::strftime(texto, sizeof(texto), "%d/%m/%Y %H:%M", data);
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

// "lia (Thorin)" para um jogador e "isac (mestre)" para o mestre; "?" quando o
// usuario ou o personagem nao existe mais.
std::string descreverAutor(const Rolagem& rolagem, const std::map<int, std::string>& logins,
                           const std::map<int, std::string>& nomes) {
    const auto usuario = logins.find(rolagem.getIdUsuario());
    std::string autor = usuario != logins.end() ? usuario->second : "?";
    if (rolagem.foiDoMestre()) {
        return autor + " (mestre)";
    }
    const auto personagem = nomes.find(rolagem.getIdPersonagem());
    return autor + " (" + (personagem != nomes.end() ? personagem->second : "?") + ")";
}

std::string listarResultados(const Rolagem& rolagem) {
    std::string texto = "[";
    for (std::size_t i = 0; i < rolagem.getResultados().size(); ++i) {
        if (i > 0) {
            texto += ", ";
        }
        texto += std::to_string(rolagem.getResultados()[i]);
    }
    return texto + "]";
}

void exibir(const Rolagem& rolagem, const std::map<int, std::string>& logins,
            const std::map<int, std::string>& nomes) {
    std::cout << "ID: " << rolagem.getId() << " | Campanha: " << rolagem.getIdCampanha()
              << " | Autor: " << descreverAutor(rolagem, logins, nomes) << " | "
              << rolagem.expressao() << " | Resultados: " << listarResultados(rolagem)
              << " | Total: " << rolagem.total()
              << " | " << formatarDataHora(rolagem.getDataHora()) << '\n';
    if (!rolagem.getDados().motivo.empty()) {
        std::cout << "    Motivo: " << rolagem.getDados().motivo << '\n';
    }
}

void exibir(const Rolagem& rolagem, const FacadeSingletonController& fachada) {
    std::map<int, std::string> logins;
    for (const Usuario& usuario : fachada.listarUsuarios()) {
        logins[usuario.getId()] = usuario.getLogin();
    }
    std::map<int, std::string> nomes;
    for (const Personagem& personagem : fachada.listarPersonagens()) {
        nomes[personagem.getId()] = personagem.getFicha().nome;
    }
    exibir(rolagem, logins, nomes);
}

}  // namespace

MenuRolagens::MenuRolagens(FacadeSingletonController& fachada) : fachada_(fachada) {}

bool MenuRolagens::executar() {
    while (true) {
        std::cout << "\nRolagens\n"
                     "1. Rolar dados\n"
                     "2. Historico da campanha\n"
                     "3. Consultar rolagem\n"
                     "0. Voltar\n";

        int opcao;
        if (!lerInteiro("Opcao: ", opcao)) {
            if (!avisarValorInvalido()) return false;
            continue;
        }

        switch (opcao) {
        case 1:
            if (!rolar()) return false;
            break;
        case 2:
            if (!historico()) return false;
            break;
        case 3:
            if (!consultar()) return false;
            break;
        case 0:
            return true;
        default:
            std::cout << "Opcao invalida.\n";
        }
    }
}

bool MenuRolagens::rolar() {
    int idCampanha;
    int idUsuario;
    std::string expressao;
    std::string motivo;
    if (!lerInteiro("ID da campanha: ", idCampanha) ||
        !lerInteiro("ID do usuario (mestre ou jogador): ", idUsuario)) {
        return avisarValorInvalido();
    }
    if (!lerLinha("Dados (ex.: 1d20, 3d6+2, 2d8-1): ", expressao) ||
        !lerLinha("Motivo (pode ficar vazio): ", motivo)) {
        return avisarValorInvalido();
    }

    try {
        const Rolagem rolagem = fachada_.realizarRolagem(idCampanha, idUsuario, expressao, motivo);
        std::cout << "Rolagem registrada. ID: " << rolagem.getId() << '\n';
        exibir(rolagem, fachada_);
    } catch (const IdInvalidoException& e) {
        std::cout << "Nao foi possivel rolar: " << e.what() << '\n';
    } catch (const PermissaoNegadaException& e) {
        std::cout << "Nao foi possivel rolar: " << e.what() << '\n';
    } catch (const RolagemInvalidaException& e) {
        std::cout << "Rolagem invalida: " << e.what() << '\n';
    } catch (const FalhaArmazenamentoException& e) {
        std::cout << "Falha no armazenamento: " << e.what() << '\n';
    }
    return true;
}

bool MenuRolagens::historico() {
    int idCampanha;
    int idUsuario;
    if (!lerInteiro("ID da campanha: ", idCampanha) ||
        !lerInteiro("ID do usuario (mestre ou jogador): ", idUsuario)) {
        return avisarValorInvalido();
    }

    try {
        const std::vector<Rolagem> rolagens = fachada_.listarRolagens(idCampanha, idUsuario);
        if (rolagens.empty()) {
            std::cout << "Nenhuma rolagem na campanha.\n";
            return true;
        }
        for (const Rolagem& rolagem : rolagens) {
            exibir(rolagem, fachada_);
        }
    } catch (const IdInvalidoException& e) {
        std::cout << "Nao foi possivel listar: " << e.what() << '\n';
    } catch (const PermissaoNegadaException& e) {
        std::cout << "Nao foi possivel listar: " << e.what() << '\n';
    }
    return true;
}

bool MenuRolagens::consultar() {
    int id;
    int idUsuario;
    if (!lerInteiro("ID da rolagem: ", id) ||
        !lerInteiro("ID do usuario (mestre ou jogador): ", idUsuario)) {
        return avisarValorInvalido();
    }

    try {
        const std::optional<Rolagem> rolagem = fachada_.buscarRolagem(id, idUsuario);
        if (!rolagem) {
            std::cout << "Rolagem nao encontrada.\n";
            return true;
        }
        exibir(*rolagem, fachada_);
    } catch (const IdInvalidoException& e) {
        std::cout << "Nao foi possivel consultar: " << e.what() << '\n';
    } catch (const PermissaoNegadaException& e) {
        std::cout << "Nao foi possivel consultar: " << e.what() << '\n';
    }
    return true;
}
