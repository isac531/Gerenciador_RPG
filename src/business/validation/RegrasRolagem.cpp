#include "RegrasRolagem.h"

#include "../exception/Excecoes.h"
#include "../model/TipoDado.h"

void QuantidadeDadosRegra::validar(const DadosRolagem& dados) const {
    if (dados.quantidade < QUANTIDADE_DADOS_MINIMA || dados.quantidade > QUANTIDADE_DADOS_MAXIMA) {
        throw QuantidadeDadosInvalidaException();
    }
}

void TipoDadoRegra::validar(const DadosRolagem& dados) const {
    if (!ehTipoDadoValido(dados.faces)) {
        throw TipoDadoInvalidoException();
    }
}

void ModificadorRolagemRegra::validar(const DadosRolagem& dados) const {
    if (dados.modificador < MODIFICADOR_ROLAGEM_MINIMO ||
        dados.modificador > MODIFICADOR_ROLAGEM_MAXIMO) {
        throw ModificadorRolagemInvalidoException();
    }
}

void MotivoRolagemRegra::validar(const DadosRolagem& dados) const {
    if (dados.motivo.size() > TAMANHO_MAXIMO_MOTIVO_ROLAGEM) {
        throw MotivoRolagemInvalidoException();
    }
}
