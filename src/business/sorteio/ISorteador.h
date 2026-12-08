#pragma once

// Fonte de numeros aleatorios das rolagens (ADR-0011). A business so conhece
// esta interface: o sistema usa o SorteadorPadrao, e os testes usam um
// sorteador de valores combinados, para que os resultados sejam previsiveis.
class ISorteador {
public:
    virtual ~ISorteador() = default;

    // Sorteia um inteiro entre `minimo` e `maximo`, inclusive os dois.
    virtual int sortear(int minimo, int maximo) = 0;
};
