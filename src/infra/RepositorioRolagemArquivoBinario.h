#pragma once

#include <string>

#include "RepositorioRolagemMemoria.h"

// Persiste o historico de rolagens em um arquivo binario (padrao:
// rolagens.dat). Reaproveita as operacoes da versao em memoria e grava o
// arquivo inteiro a cada alteracao; se a gravacao falhar, a alteracao e
// desfeita na memoria.
//
// Formato (inteiros em little-endian):
//   int32 proximo ID, uint32 quantidade
//   para cada rolagem:
//     int32 id, int32 id da campanha, int32 id do usuario autor,
//     int32 id do personagem (0 se foi o mestre), int32 quantidade de dados,
//     int32 faces, int32 modificador, uint32 quantidade de resultados +
//     int32 por resultado, int64 data e hora (segundos desde 1970, UTC),
//     uint32 tamanho + bytes do motivo
class RepositorioRolagemArquivoBinario : public RepositorioRolagemMemoria {
public:
    explicit RepositorioRolagemArquivoBinario(std::string caminho = "rolagens.dat");

    int adicionar(const Rolagem& rolagem) override;
    std::size_t removerDaCampanha(int idCampanha) override;
    std::size_t removerDoUsuario(int idUsuario) override;

private:
    void carregar();
    void gravar() const;

    // Grava o arquivo; se falhar, volta ao estado `anterior` e relanca.
    void persistirOuDesfazer(const Estado& anterior);

    std::string caminho_;
};
