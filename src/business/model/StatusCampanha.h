#pragma once

#include <cstdint>

// Situacao de uma campanha: ativa aceita novos jogadores; encerrada nao.
// Os valores numericos sao gravados no arquivo binario; nao os altere.
enum class StatusCampanha : std::uint8_t {
    ATIVA = 1,
    ENCERRADA = 2
};

inline const char* statusCampanhaParaTexto(StatusCampanha status) {
    switch (status) {
    case StatusCampanha::ATIVA:
        return "Ativa";
    case StatusCampanha::ENCERRADA:
        return "Encerrada";
    }
    return "Desconhecido";
}

// Converte o codigo numerico (1 = Ativa, 2 = Encerrada).
// Retorna false se o codigo nao corresponder a nenhum status.
inline bool statusCampanhaDeCodigo(int codigo, StatusCampanha& status) {
    switch (codigo) {
    case static_cast<int>(StatusCampanha::ATIVA):
        status = StatusCampanha::ATIVA;
        return true;
    case static_cast<int>(StatusCampanha::ENCERRADA):
        status = StatusCampanha::ENCERRADA;
        return true;
    default:
        return false;
    }
}
