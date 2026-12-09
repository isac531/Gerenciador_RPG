#include "PublicadorExclusoes.h"

#include <algorithm>

void PublicadorExclusoes::inscrever(IObservadorExclusao& observador) {
    if (std::find(observadores_.begin(), observadores_.end(), &observador) ==
        observadores_.end()) {
        observadores_.push_back(&observador);
    }
}

void PublicadorExclusoes::cancelarInscricao(const IObservadorExclusao& observador) {
    observadores_.erase(std::remove(observadores_.begin(), observadores_.end(), &observador),
                        observadores_.end());
}

void PublicadorExclusoes::avisarExclusaoUsuario(int idUsuario) const {
    for (IObservadorExclusao* observador : observadores_) {
        observador->aoExcluirUsuario(idUsuario);
    }
}

void PublicadorExclusoes::avisarExclusaoPersonagem(int idPersonagem) const {
    for (IObservadorExclusao* observador : observadores_) {
        observador->aoExcluirPersonagem(idPersonagem);
    }
}

void PublicadorExclusoes::avisarExclusaoCampanha(int idCampanha) const {
    for (IObservadorExclusao* observador : observadores_) {
        observador->aoExcluirCampanha(idCampanha);
    }
}

std::size_t PublicadorExclusoes::quantidadeObservadores() const {
    return observadores_.size();
}
