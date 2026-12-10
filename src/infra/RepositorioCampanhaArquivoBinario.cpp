#include "RepositorioCampanhaArquivoBinario.h"

#include <cstdint>
#include <utility>
#include <vector>

#include "../business/exception/Excecoes.h"
#include "ArquivoBinario.h"

using namespace arquivo_binario;

namespace {

void escreverParticipacao(std::ostream& saida, const Participacao& participacao) {
    escreverInt32(saida, participacao.getIdPersonagem());
    escreverInt32(saida, participacao.getIdJogador());
    escreverInt64(saida, participacao.getDataEntrada());
    escreverUint8(saida, static_cast<std::uint8_t>(participacao.getStatus()));
}

void escreverCampanha(std::ostream& saida, const Campanha& campanha) {
    const DadosCampanha& dados = campanha.getDados();
    escreverInt32(saida, campanha.getId());
    escreverInt32(saida, campanha.getIdMestre());
    escreverString(saida, dados.nome);
    escreverString(saida, dados.descricao);
    escreverInt32(saida, dados.limiteJogadores);
    escreverUint8(saida, static_cast<std::uint8_t>(dados.status));
    escreverUint32(saida, static_cast<std::uint32_t>(campanha.getParticipacoes().size()));
    for (const Participacao& participacao : campanha.getParticipacoes()) {
        escreverParticipacao(saida, participacao);
    }
}

Participacao lerParticipacao(std::istream& entrada, const std::string& caminho) {
    const int idPersonagem = lerInt32(entrada);
    const int idJogador = lerInt32(entrada);
    const std::int64_t dataEntrada = lerInt64(entrada);
    StatusParticipacao status;
    if (!statusParticipacaoDeCodigo(lerUint8(entrada), status)) {
        throw FalhaArmazenamentoException(
            "Arquivo " + caminho + " corrompido: status de participacao invalido.");
    }
    return Participacao(idPersonagem, idJogador, dataEntrada, status);
}

Campanha lerCampanha(std::istream& entrada, const std::string& caminho) {
    const int id = lerInt32(entrada);
    const int idMestre = lerInt32(entrada);
    DadosCampanha dados;
    dados.nome = lerString(entrada, caminho);
    dados.descricao = lerString(entrada, caminho);
    dados.limiteJogadores = lerInt32(entrada);
    if (!statusCampanhaDeCodigo(lerUint8(entrada), dados.status)) {
        throw FalhaArmazenamentoException(
            "Arquivo " + caminho + " corrompido: status de campanha invalido.");
    }

    const std::uint32_t quantidade = lerUint32(entrada);
    std::vector<Participacao> participacoes;
    for (std::uint32_t i = 0; i < quantidade; ++i) {
        participacoes.push_back(lerParticipacao(entrada, caminho));
    }
    return Campanha(id, idMestre, std::move(dados)).comParticipacoes(std::move(participacoes));
}

}  // namespace

RepositorioCampanhaArquivoBinario::RepositorioCampanhaArquivoBinario(std::string caminho)
    : caminho_(std::move(caminho)) {
    carregar();
}

void RepositorioCampanhaArquivoBinario::carregar() {
    Estado carregado;
    const bool existia = arquivo_binario::carregar(caminho_, [&](std::istream& arquivo) {
        carregado.proximoId = lerInt32(arquivo);
        const std::uint32_t quantidade = lerUint32(arquivo);
        for (std::uint32_t i = 0; i < quantidade; ++i) {
            Campanha campanha = lerCampanha(arquivo, caminho_);
            const int id = campanha.getId();
            if (id <= 0 || id >= carregado.proximoId ||
                !carregado.campanhas.emplace(id, std::move(campanha)).second) {
                throw FalhaArmazenamentoException(
                    "Arquivo " + caminho_ + " corrompido: ID invalido ou duplicado.");
            }
        }
    });
    if (existia) {
        estado_ = std::move(carregado);
    }
}

void RepositorioCampanhaArquivoBinario::gravar() const {
    arquivo_binario::gravar(caminho_, [this](std::ostream& arquivo) {
        escreverInt32(arquivo, estado_.proximoId);
        escreverUint32(arquivo, static_cast<std::uint32_t>(estado_.campanhas.size()));
        for (const auto& entrada : estado_.campanhas) {
            escreverCampanha(arquivo, entrada.second);
        }
    });
}

void RepositorioCampanhaArquivoBinario::persistirOuDesfazer(const Estado& anterior) {
    try {
        gravar();
    } catch (...) {
        estado_ = anterior;
        throw;
    }
}

int RepositorioCampanhaArquivoBinario::adicionar(const Campanha& campanha) {
    const Estado anterior = estado_;
    const int id = RepositorioCampanhaMemoria::adicionar(campanha);
    persistirOuDesfazer(anterior);
    return id;
}

bool RepositorioCampanhaArquivoBinario::atualizar(const Campanha& campanha) {
    const Estado anterior = estado_;
    if (!RepositorioCampanhaMemoria::atualizar(campanha)) {
        return false;
    }
    persistirOuDesfazer(anterior);
    return true;
}

bool RepositorioCampanhaArquivoBinario::remover(int id) {
    const Estado anterior = estado_;
    if (!RepositorioCampanhaMemoria::remover(id)) {
        return false;
    }
    persistirOuDesfazer(anterior);
    return true;
}
