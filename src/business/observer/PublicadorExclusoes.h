#pragma once

#include <cstddef>
#include <vector>

#include "IObservadorExclusao.h"

// Subject do padrao Observer (ADR-0012): mantem a lista de observadores e os
// avisa, na ordem de inscricao, de que uma entidade vai ser excluida. Os
// controles que excluem (ControleUsuarios, ControlePersonagem e
// ControleCampanha) chamam o aviso depois de conferir que a exclusao pode
// acontecer e antes de remover a entidade do repositorio.
//
// Nao e dono dos observadores: quem inscreve (a fachada) garante que eles
// vivem enquanto o publicador for usado. Um aviso pode gerar outros (excluir
// o mestre exclui as campanhas dele, que avisam as rolagens).
class PublicadorExclusoes {
public:
    // Inscrever o mesmo observador duas vezes nao duplica os avisos.
    void inscrever(IObservadorExclusao& observador);
    void cancelarInscricao(const IObservadorExclusao& observador);

    void avisarExclusaoUsuario(int idUsuario) const;
    void avisarExclusaoPersonagem(int idPersonagem) const;
    void avisarExclusaoCampanha(int idCampanha) const;

    std::size_t quantidadeObservadores() const;

private:
    std::vector<IObservadorExclusao*> observadores_;
};
