#pragma once

#include "../escudo/IEscudoMestre.h"
#include "../log/ILogger.h"
#include "ComandoComResultado.h"

// Comando do UC06 Usar escudo do mestre (RF26). Recebe o escudo pela
// interface: a fachada entrega o proxy de protecao (ADR-0014), e o comando
// nao sabe disso. Resultado: a visao do escudo.
class AbrirEscudoMestreComando : public ComandoComResultado<VisaoEscudo> {
public:
    AbrirEscudoMestreComando(const IEscudoMestre& escudo, int idCampanha, int idUsuario,
                             ILogger& logger);

    std::string descricaoFalha() const override;

protected:
    VisaoEscudo executarComResultado() override;

private:
    const IEscudoMestre& escudo_;
    int idCampanha_;
    int idUsuario_;
    ILogger& logger_;
};
