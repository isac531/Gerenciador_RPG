#pragma once

#include <optional>

#include "../business/control/FacadeSingletonController.h"

// Submenu de console do CRUD de campanhas (UC05) e da entrada e saida de
// jogadores (UC09, UC10), com acesso as rolagens (UC08) e ao escudo do
// mestre (UC06). Fala so com a fachada.
class MenuCampanhas {
public:
    explicit MenuCampanhas(FacadeSingletonController& fachada);

    // Laco do submenu; retorna false apenas quando a entrada padrao terminou.
    bool executar();

private:
    // Retornam false apenas quando a entrada padrao foi encerrada.
    bool criar();
    bool editar();
    bool excluir();
    bool entrar();
    bool sair();
    bool abrirEscudo();
    void listar() const;

    // Le nome, descricao, limite de jogadores e status. std::nullopt se
    // algum numero for invalido ou a entrada terminar.
    static std::optional<DadosCampanha> lerDados(bool perguntarStatus);

    FacadeSingletonController& fachada_;
};
