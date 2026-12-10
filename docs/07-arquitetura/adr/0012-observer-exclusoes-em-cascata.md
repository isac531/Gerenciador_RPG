# ADR-0012: Observer nas exclusões em cascata

- **Status:** aceito
- **Data:** 2026-12-09
- **Requisitos relacionados:** RF06, RF11, RF19, NF-CON-01, NF-MAN-01

## Contexto

Excluir uma entidade apaga o que depende dela (NF-CON-01): o usuário leva os personagens, as campanhas que conduz, as rolagens que fez e as participações dos personagens dele; o personagem sai das campanhas; a campanha leva o histórico de rolagens. Até a S6.2 essa coordenação ficava nos comandos ([ADR-0008](0008-fachada-command.md), [ADR-0010](0010-campanha-participacoes-e-permissoes.md), [ADR-0011](0011-rolagem-participacao-e-sorteio.md)):

- `ExcluirUsuarioComando` recebia **quatro** controles e sabia a ordem certa de apagar cada coisa;
- `ExcluirPersonagemComando` recebia o `ControleCampanha`;
- `ExcluirCampanhaComando` recebia o `ControleRolagem`.

Cada entidade nova (campanha na S6.1, rolagem na S6.2) mexeu nesses três comandos, nos construtores deles, na fachada e nos testes. A próxima (NPCs, UC11) mexeria de novo. Isso fere o aberto/fechado (NF-MAN-01) e espalha a regra de cascata.

## Decisão

Usar o padrão **Observer**: quem exclui avisa; quem depende reage.

| Papel | Classe | O que faz |
|---|---|---|
| Observer | `IObservadorExclusao` (`business/observer`) | Um aviso por entidade que tem dependentes: `aoExcluirUsuario`, `aoExcluirPersonagem`, `aoExcluirCampanha`, todos com implementação vazia, para cada observador sobrescrever só o que lhe interessa (segregação de interfaces) |
| Subject | `PublicadorExclusoes` (`business/observer`) | Guarda os observadores e os avisa na ordem de inscrição; inscrever duas vezes não duplica o aviso |
| Quem publica | `ControleUsuarios`, `ControlePersonagem`, `ControleCampanha` | Conferem que a exclusão pode acontecer (ID existe, permissão do mestre), **avisam** e só então removem a entidade |
| ConcreteObserver | `ControlePersonagem` | Usuário excluído → exclui os personagens dele (cada um avisa de novo, e as campanhas tiram a participação) |
| ConcreteObserver | `ControleCampanha` | Usuário excluído → exclui as campanhas que ele conduz (cada uma avisa, e as rolagens apagam o histórico); personagem excluído → tira a participação dele |
| ConcreteObserver | `ControleRolagem` | Usuário excluído → apaga as rolagens que ele fez; campanha excluída → apaga o histórico dela |

- O aviso vem **antes** da remoção ("dependentes primeiro"): se um observador falhar (`FalhaArmazenamentoException`), a entidade continua existindo e nada fica sem dono. É a mesma garantia que o `ExcluirUsuarioComando` dava antes.
- Os comandos voltam a ter um único *Receiver*: `ExcluirUsuarioComando(ControleUsuarios&, id, logger)`, `ExcluirPersonagemComando(ControlePersonagem&, id, logger)`, `ExcluirCampanhaComando(ControleCampanha&, idUsuario, idCampanha, logger)`.
- A `FacadeSingletonController` cria o publicador em `inicializar()`, entrega-o aos três controles que publicam e inscreve os três observadores (`inscreverObservadoresDeExclusao()`). É o único lugar que liga quem publica a quem reage.
- Avisos encadeados são naturais: excluir o mestre avisa as campanhas, que excluem as campanhas dele, que avisam as rolagens.

## Alternativas consideradas

| Alternativa | Por que não |
|---|---|
| Manter a coordenação nos comandos | É o problema descrito: cada entidade nova muda três comandos, seus construtores e os testes |
| Cascata dentro dos repositórios (o repositório de usuários apagando personagens) | A `infra` passaria a conter regra de negócio e um repositório dependeria do outro; com arquivo binário, cada arquivo teria de conhecer os outros |
| Um único evento genérico `EventoExclusao{tipo, id}` com `switch` em cada observador | Cada observador teria um `switch` com casos que não usa; com um método por entidade e implementação vazia, o compilador ajuda e o observador só escreve o que interessa |
| Avisar depois de remover | Uma falha no meio deixaria personagens, campanhas ou rolagens sem dono (NF-CON-01) |

## Consequências

- Positivas: os comandos de exclusão não mudam quando surge uma entidade dependente nova; basta o controle dela implementar `IObservadorExclusao` e ser inscrito na fachada (testado em `nova_entidade_dependente_so_precisa_se_inscrever_para_ser_apagada_em_cascata`); a regra "o que acontece quando X some" fica no controle de quem depende de X.
- Negativas / riscos: a ordem da cascata não aparece mais num único método, e sim na ordem de inscrição e nos avisos encadeados (documentada aqui e no diagrama da S6.3 em `docs/08-projeto.md`). O publicador guarda ponteiros sem ser dono dos observadores: a fachada recria o publicador junto com os controles a cada `inicializar()`.
