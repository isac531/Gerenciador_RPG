#include "RepositorioRolagemArquivoBinario.h"

#include <cstdint>
#include <utility>
#include <vector>

#include "../business/exception/Excecoes.h"
#include "ArquivoBinario.h"

using namespace arquivo_binario;

namespace {

void escreverRolagem(std::ostream& saida, const Rolagem& rolagem) {
    const DadosRolagem& dados = rolagem.getDados();
    escreverInt32(saida, rolagem.getId());
    escreverInt32(saida, rolagem.getIdCampanha());
    escreverInt32(saida, rolagem.getIdUsuario());
    escreverInt32(saida, rolagem.getIdPersonagem());
    escreverInt32(saida, dados.quantidade);
    escreverInt32(saida, dados.faces);
    escreverInt32(saida, dados.modificador);
    escreverUint32(saida, static_cast<std::uint32_t>(rolagem.getResultados().size()));
    for (int resultado : rolagem.getResultados()) {
        escreverInt32(saida, resultado);
    }
    escreverInt64(saida, rolagem.getDataHora());
    escreverString(saida, dados.motivo);
}

Rolagem lerRolagem(std::istream& entrada, const std::string& caminho) {
    const int id = lerInt32(entrada);
    const int idCampanha = lerInt32(entrada);
    const int idUsuario = lerInt32(entrada);
    const int idPersonagem = lerInt32(entrada);
    DadosRolagem dados;
    dados.quantidade = lerInt32(entrada);
    dados.faces = lerInt32(entrada);
    dados.modificador = lerInt32(entrada);

    const std::uint32_t quantidadeResultados = lerUint32(entrada);
    if (static_cast<std::int64_t>(quantidadeResultados) != dados.quantidade) {
        throw FalhaArmazenamentoException(
            "Arquivo " + caminho + " corrompido: quantidade de resultados invalida.");
    }
    std::vector<int> resultados;
    for (std::uint32_t i = 0; i < quantidadeResultados; ++i) {
        const int resultado = lerInt32(entrada);
        if (resultado < 1 || resultado > dados.faces) {
            throw FalhaArmazenamentoException(
                "Arquivo " + caminho + " corrompido: resultado fora das faces do dado.");
        }
        resultados.push_back(resultado);
    }

    const std::int64_t dataHora = lerInt64(entrada);
    dados.motivo = lerString(entrada, caminho);
    return Rolagem(idCampanha, idUsuario, idPersonagem, std::move(dados), std::move(resultados),
                   dataHora)
        .comId(id);
}

}  // namespace

RepositorioRolagemArquivoBinario::RepositorioRolagemArquivoBinario(std::string caminho)
    : caminho_(std::move(caminho)) {
    carregar();
}

void RepositorioRolagemArquivoBinario::carregar() {
    Estado carregado;
    const bool existia = arquivo_binario::carregar(caminho_, [&](std::istream& arquivo) {
        carregado.proximoId = lerInt32(arquivo);
        const std::uint32_t quantidade = lerUint32(arquivo);
        for (std::uint32_t i = 0; i < quantidade; ++i) {
            Rolagem rolagem = lerRolagem(arquivo, caminho_);
            const int id = rolagem.getId();
            if (id <= 0 || id >= carregado.proximoId ||
                !carregado.rolagens.emplace(id, std::move(rolagem)).second) {
                throw FalhaArmazenamentoException(
                    "Arquivo " + caminho_ + " corrompido: ID invalido ou duplicado.");
            }
        }
    });
    if (existia) {
        estado_ = std::move(carregado);
    }
}

void RepositorioRolagemArquivoBinario::gravar() const {
    arquivo_binario::gravar(caminho_, [this](std::ostream& arquivo) {
        escreverInt32(arquivo, estado_.proximoId);
        escreverUint32(arquivo, static_cast<std::uint32_t>(estado_.rolagens.size()));
        for (const auto& entrada : estado_.rolagens) {
            escreverRolagem(arquivo, entrada.second);
        }
    });
}

void RepositorioRolagemArquivoBinario::persistirOuDesfazer(const Estado& anterior) {
    try {
        gravar();
    } catch (...) {
        estado_ = anterior;
        throw;
    }
}

int RepositorioRolagemArquivoBinario::adicionar(const Rolagem& rolagem) {
    const Estado anterior = estado_;
    const int id = RepositorioRolagemMemoria::adicionar(rolagem);
    persistirOuDesfazer(anterior);
    return id;
}

std::size_t RepositorioRolagemArquivoBinario::removerDaCampanha(int idCampanha) {
    const Estado anterior = estado_;
    const std::size_t removidas = RepositorioRolagemMemoria::removerDaCampanha(idCampanha);
    if (removidas > 0) {
        persistirOuDesfazer(anterior);
    }
    return removidas;
}

std::size_t RepositorioRolagemArquivoBinario::removerDoUsuario(int idUsuario) {
    const Estado anterior = estado_;
    const std::size_t removidas = RepositorioRolagemMemoria::removerDoUsuario(idUsuario);
    if (removidas > 0) {
        persistirOuDesfazer(anterior);
    }
    return removidas;
}
