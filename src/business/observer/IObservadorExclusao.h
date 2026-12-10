#pragma once

// Observer do padrao Observer (ADR-0012): quem guarda dados que dependem de
// um usuario, personagem ou campanha se inscreve no PublicadorExclusoes e e
// avisado ANTES de a entidade ser removida, para apagar ou desligar o que
// depende dela (exclusao em cascata, NF-CON-01). Se o aviso falhar, a
// entidade continua existindo e nada fica sem dono.
//
// Cada observador sobrescreve so os avisos que lhe interessam; os demais nao
// fazem nada. Entidade nova com dependentes = novo aviso aqui e uma
// inscricao na fachada; os comandos de exclusao nao mudam.
class IObservadorExclusao {
public:
    virtual ~IObservadorExclusao() = default;

    virtual void aoExcluirUsuario(int /*idUsuario*/) {}
    virtual void aoExcluirPersonagem(int /*idPersonagem*/) {}
    virtual void aoExcluirCampanha(int /*idCampanha*/) {}
};
