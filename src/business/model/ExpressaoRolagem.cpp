#include "ExpressaoRolagem.h"

#include <cctype>

#include "../exception/Excecoes.h"

namespace {

constexpr int LIMITE_DO_NUMERO = 1000000;

// Le uma sequencia de digitos a partir de `posicao`; retorna false se nao
// houver nenhum digito. Valores acima do limite ficam no limite.
bool lerNumero(const std::string& texto, std::size_t& posicao, int& valor) {
    const std::size_t inicio = posicao;
    valor = 0;
    while (posicao < texto.size() && std::isdigit(static_cast<unsigned char>(texto[posicao]))) {
        valor = valor * 10 + (texto[posicao] - '0');
        if (valor > LIMITE_DO_NUMERO) {
            valor = LIMITE_DO_NUMERO;
        }
        ++posicao;
    }
    return posicao > inicio;
}

}  // namespace

DadosRolagem analisarExpressao(const std::string& texto) {
    std::size_t posicao = 0;
    // Espacos so valem entre os elementos (NdX +M), nunca dentro de um numero.
    const auto pularEspacos = [&]() {
        while (posicao < texto.size() && std::isspace(static_cast<unsigned char>(texto[posicao]))) {
            ++posicao;
        }
    };

    DadosRolagem dados;
    pularEspacos();
    if (!lerNumero(texto, posicao, dados.quantidade)) {
        dados.quantidade = 1;  // "d20" vale 1d20
    }

    pularEspacos();
    if (posicao >= texto.size() || (texto[posicao] != 'd' && texto[posicao] != 'D')) {
        throw ExpressaoRolagemInvalidaException();
    }
    ++posicao;

    pularEspacos();
    if (!lerNumero(texto, posicao, dados.faces)) {
        throw ExpressaoRolagemInvalidaException();
    }

    dados.modificador = 0;
    pularEspacos();
    if (posicao < texto.size()) {
        const char sinal = texto[posicao];
        if (sinal != '+' && sinal != '-') {
            throw ExpressaoRolagemInvalidaException();
        }
        ++posicao;
        pularEspacos();
        int modulo = 0;
        if (!lerNumero(texto, posicao, modulo)) {
            throw ExpressaoRolagemInvalidaException();
        }
        pularEspacos();
        if (posicao != texto.size()) {
            throw ExpressaoRolagemInvalidaException();
        }
        dados.modificador = (sinal == '-') ? -modulo : modulo;
    }
    return dados;
}

std::string formatarExpressao(const DadosRolagem& dados) {
    std::string texto = std::to_string(dados.quantidade) + "d" + std::to_string(dados.faces);
    if (dados.modificador > 0) {
        texto += "+" + std::to_string(dados.modificador);
    } else if (dados.modificador < 0) {
        texto += std::to_string(dados.modificador);
    }
    return texto;
}
