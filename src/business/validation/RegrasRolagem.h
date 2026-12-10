#pragma once

#include <cstddef>

#include "IRegraRolagem.h"

// Limites das rolagens.
constexpr int QUANTIDADE_DADOS_MINIMA = 1;
constexpr int QUANTIDADE_DADOS_MAXIMA = 20;
constexpr int MODIFICADOR_ROLAGEM_MINIMO = -100;
constexpr int MODIFICADOR_ROLAGEM_MAXIMO = 100;
constexpr std::size_t TAMANHO_MAXIMO_MOTIVO_ROLAGEM = 100;

// De 1 a 20 dados por rolagem.
class QuantidadeDadosRegra : public IRegraRolagem {
public:
    void validar(const DadosRolagem& dados) const override;
};

// Dado D4, D6, D8, D10, D12, D20 ou D100.
class TipoDadoRegra : public IRegraRolagem {
public:
    void validar(const DadosRolagem& dados) const override;
};

// Modificador de -100 a +100.
class ModificadorRolagemRegra : public IRegraRolagem {
public:
    void validar(const DadosRolagem& dados) const override;
};

// Motivo com no maximo 100 caracteres (pode ser vazio).
class MotivoRolagemRegra : public IRegraRolagem {
public:
    void validar(const DadosRolagem& dados) const override;
};
