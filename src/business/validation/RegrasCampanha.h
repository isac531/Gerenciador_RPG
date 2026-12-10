#pragma once

#include <cstddef>

#include "../repository/ICampanhaRepositorio.h"
#include "IRegraCampanha.h"

// Limites das campanhas. O maximo de 12 jogadores vem do benchmarking
// (docs/03-elicitacao.md, D&D Beyond).
constexpr std::size_t TAMANHO_MAXIMO_NOME_CAMPANHA = 40;
constexpr std::size_t TAMANHO_MAXIMO_DESCRICAO_CAMPANHA = 200;
constexpr int LIMITE_JOGADORES_MINIMO = 1;
constexpr int LIMITE_JOGADORES_MAXIMO = 12;

// Nome nao vazio (nem so com espacos) e com no maximo 40 caracteres.
class NomeCampanhaRegra : public IRegraCampanha {
public:
    void validar(const Campanha& campanha) const override;
};

// Descricao com no maximo 200 caracteres (pode ser vazia).
class DescricaoCampanhaRegra : public IRegraCampanha {
public:
    void validar(const Campanha& campanha) const override;
};

// Limite de jogadores entre 1 e 12.
class LimiteJogadoresRegra : public IRegraCampanha {
public:
    void validar(const Campanha& campanha) const override;
};

// O limite nao pode ficar abaixo do numero de jogadores ativos.
class LimiteNaoMenorQueParticipantesRegra : public IRegraCampanha {
public:
    void validar(const Campanha& campanha) const override;
};

// Um mesmo mestre nao pode ter duas campanhas com o mesmo nome
// (comparacao sensivel a maiusculas). A propria campanha, ao ser editada,
// nao conta como repetida.
class NomeCampanhaUnicoRegra : public IRegraCampanha {
public:
    explicit NomeCampanhaUnicoRegra(const ICampanhaRepositorio& repositorio);
    void validar(const Campanha& campanha) const override;

private:
    const ICampanhaRepositorio& repositorio_;
};
