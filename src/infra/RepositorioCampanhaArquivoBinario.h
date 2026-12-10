#pragma once

#include <string>

#include "RepositorioCampanhaMemoria.h"

// Persiste as campanhas em um arquivo binario (padrao: campanhas.dat).
// Reaproveita as operacoes da versao em memoria e grava o arquivo inteiro a
// cada alteracao; se a gravacao falhar, a alteracao e desfeita na memoria.
//
// Formato (inteiros em little-endian):
//   int32 proximo ID, uint32 quantidade
//   para cada campanha:
//     int32 id, int32 id do mestre, uint32 tamanho + bytes do nome,
//     uint32 tamanho + bytes da descricao, int32 limite de jogadores,
//     uint8 status (1 = ativa, 2 = encerrada), uint32 quantidade de participacoes
//     para cada participacao:
//       int32 id do personagem, int32 id do jogador,
//       int64 data de entrada (segundos desde 1970, UTC),
//       uint8 status (1 = ativa, 2 = saiu)
class RepositorioCampanhaArquivoBinario : public RepositorioCampanhaMemoria {
public:
    explicit RepositorioCampanhaArquivoBinario(std::string caminho = "campanhas.dat");

    int adicionar(const Campanha& campanha) override;
    bool atualizar(const Campanha& campanha) override;
    bool remover(int id) override;

private:
    void carregar();
    void gravar() const;

    // Grava o arquivo; se falhar, volta ao estado `anterior` e relanca.
    void persistirOuDesfazer(const Estado& anterior);

    std::string caminho_;
};
