#pragma once

#include <string>

#include "DadosRolagem.h"

// Le uma expressao de dados no formato NdX+M (ou NdX-M): "1d20", "3d6+2",
// "2d8-1", "d20" (sem N, vale 1 dado) e "4D6" (d ou D). Espacos sao
// aceitos entre os elementos ("2d6 + 3"), mas nao dentro de um numero. O motivo da rolagem fica vazio.
//
// Lanca ExpressaoRolagemInvalidaException se o texto nao seguir o formato.
// Nao confere os limites (quantidade, tipo de dado e modificador): isso e das
// regras de validacao. Numeros muito grandes sao limitados a 1.000.000, para
// as regras os recusarem com a mensagem do limite violado.
DadosRolagem analisarExpressao(const std::string& texto);

// Escreve os dados como expressao: "2d6+3", "1d20", "2d8-1".
std::string formatarExpressao(const DadosRolagem& dados);
