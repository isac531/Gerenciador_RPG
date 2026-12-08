#pragma once

#include <string>

// Dados aceitos pelo sistema (glossario: Dado): D4, D6, D8, D10, D12, D20 e
// D100. O tipo e identificado pelo numero de faces.
inline bool ehTipoDadoValido(int faces) {
    switch (faces) {
    case 4:
    case 6:
    case 8:
    case 10:
    case 12:
    case 20:
    case 100:
        return true;
    default:
        return false;
    }
}

// "D20" para 20 faces.
inline std::string nomeDoDado(int faces) {
    return "D" + std::to_string(faces);
}
