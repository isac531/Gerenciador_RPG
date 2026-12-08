#pragma once

#include <string>

// Pedido de uma rolagem (glossario: Rolagem), escrito NdX+M: `quantidade`
// dados de `faces` faces somados a `modificador`, com um motivo opcional.
// Faz para a rolagem o que a Ficha faz para o personagem: e o que a tela le e
// o que as regras de validacao conferem, antes do sorteio.
struct DadosRolagem {
    int quantidade = 1;
    int faces = 20;
    int modificador = 0;
    std::string motivo;
};
