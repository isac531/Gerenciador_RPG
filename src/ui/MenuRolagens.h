#pragma once

#include "../business/control/FacadeSingletonController.h"

// Submenu de console das rolagens de dados de uma campanha (UC08, UC22,
// UC23). Fala so com a fachada. Aberto pelo menu de campanhas.
class MenuRolagens {
public:
    explicit MenuRolagens(FacadeSingletonController& fachada);

    // Laco do submenu; retorna false apenas quando a entrada padrao terminou.
    bool executar();

private:
    // Retornam false apenas quando a entrada padrao foi encerrada.
    bool rolar();
    bool historico();
    bool consultar();

    FacadeSingletonController& fachada_;
};
