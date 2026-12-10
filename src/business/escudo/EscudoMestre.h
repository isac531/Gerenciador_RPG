#pragma once

#include "../repository/ICampanhaRepositorio.h"
#include "../repository/IPersonagemRepositorio.h"
#include "../repository/IRolagemRepositorio.h"
#include "../repository/IUsuarioRepositorio.h"
#include "IEscudoMestre.h"

// RealSubject do padrao Proxy (ADR-0014): monta a visao do escudo lendo a
// campanha, as fichas dos participantes ativos e as rolagens. Nao confere
// quem pede: essa responsabilidade e do EscudoMestreProtegido, e so a
// fachada cria este objeto.
class EscudoMestre : public IEscudoMestre {
public:
    EscudoMestre(const ICampanhaRepositorio& campanhas, const IUsuarioRepositorio& usuarios,
                 const IPersonagemRepositorio& personagens, const IRolagemRepositorio& rolagens);

    // Lanca IdInvalidoException se a campanha nao existir.
    VisaoEscudo abrir(int idCampanha, int idUsuario) const override;

private:
    const ICampanhaRepositorio& campanhas_;
    const IUsuarioRepositorio& usuarios_;
    const IPersonagemRepositorio& personagens_;
    const IRolagemRepositorio& rolagens_;
};
