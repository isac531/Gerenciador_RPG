#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "DadosRolagem.h"
#include "Usuario.h"

// Rolagem de dados feita em uma campanha (glossario: Rolagem): os dados
// pedidos (NdX+M e o motivo), os valores sorteados, o autor e a data e hora.
// Imutavel, como Personagem e Campanha: o historico da campanha nunca e
// reescrito (so e apagado junto com a campanha ou o autor, ADR-0011).
//
// Quem rolou e identificado por IDs: o usuario autor, a campanha e, quando o
// autor e um jogador, o personagem da participacao ativa dele (Participacao).
// Quando o mestre rola, `idPersonagem` fica SEM_ID.
class Rolagem {
public:
    Rolagem() = default;

    // Rolagem ainda sem ID: o repositorio atribui o ID ao guardar (ADR-0003).
    Rolagem(int idCampanha, int idUsuario, int idPersonagem, DadosRolagem dados,
            std::vector<int> resultados, std::int64_t dataHora);

    Rolagem comId(int id) const;

    int getId() const;
    int getIdCampanha() const;
    int getIdUsuario() const;
    int getIdPersonagem() const;
    const DadosRolagem& getDados() const;
    const std::vector<int>& getResultados() const;
    // Segundos desde 01/01/1970 (UTC).
    std::int64_t getDataHora() const;

    // A rolagem foi do mestre da campanha (sem personagem).
    bool foiDoMestre() const;

    // Soma dos valores sorteados, sem o modificador.
    int soma() const;
    // Soma dos valores sorteados mais o modificador.
    int total() const;
    // "2d6+3".
    std::string expressao() const;

private:
    int id_ = SEM_ID;
    int idCampanha_ = SEM_ID;
    int idUsuario_ = SEM_ID;
    int idPersonagem_ = SEM_ID;
    DadosRolagem dados_;
    std::vector<int> resultados_;
    std::int64_t dataHora_ = 0;
};
