# ADR-0010: Campanha com participações dentro do agregado e permissões por papel

- **Status:** aceito
- **Data:** 2026-12-07
- **Requisitos relacionados:** RF16–RF21, RF05, RF06, RF11, RF12, NF-CON-01, NF-MAN-01

## Contexto

A Sprint 6 acrescenta a **Campanha** (RF16 a RF21). Ela se liga a três outras coisas: o Mestre que a conduz (Usuário 1 → * Campanha), os personagens dos jogadores, por meio de **participações** com data de entrada e status (glossário), e o limite de jogadores. Antes de escrever o código, quatro perguntas precisavam de resposta: onde guardar as participações, quem confere as permissões por papel (ADR-0002), como o novo repositório entra sem quebrar o que já existe (ADR-0004, ADR-0005 e ADR-0008) e o que acontece com as campanhas quando um usuário ou um personagem é excluído.

## Decisão

1. **Participações dentro da campanha (agregado).** `Campanha` guarda a lista de `Participacao` (ID do personagem, ID do jogador, data de entrada e status ativa/saiu) e é imutável, como `Personagem`. Existe **um** repositório, `ICampanhaRepositorio`, e `campanhas.dat` grava a campanha com as participações. A regra "campanha cheia" lê um só objeto e entrar ou sair é uma única atualização, que o repositório desfaz inteira se a gravação falhar (NF-CON-01). Sair só muda o status para `SAIU`, preservando o histórico.
2. **Dados editáveis em `DadosCampanha`**, no mesmo molde da `Ficha`: nome, descrição, limite de jogadores e status. A validação é uma Strategy (`IRegraCampanha`, uma classe por regra, em `RegrasCampanha`), aplicada pelo `ControleCampanha` sobre a campanha **como ela ficaria** depois da operação. `NomeCampanhaUnicoRegra` consulta o repositório, como `LoginUnicoRegra`.
3. **Permissões no `ControleCampanha`**, porque dependem de ler usuários, personagens e a campanha: só o papel Mestre cria; só o mestre da campanha edita e exclui; só o papel Jogador entra, com um personagem dele; o dono do personagem ou o mestre tira o personagem. A recusa por papel ou posse é a nova `PermissaoNegadaException`; ID que não existe continua sendo `IdInvalidoException`. Enquanto não há sessão (RF07 parcial), quem age é informado pelo ID nas operações que precisam dele.
4. **Mesmo caminho de ponta a ponta**: `MenuCampanhas` → `FacadeSingletonController` → comando (`CriarCampanhaComando`, `EditarCampanhaComando`, `ExcluirCampanhaComando`, `BuscarCampanhaComando`, `ListarCampanhasComando`, `EntrarNaCampanhaComando`, `SairDaCampanhaComando`) → `InvocadorComandos` → `ControleCampanha` → repositório, com log em cada comando.
5. **Integridade em cascata**, para não deixar referência solta: excluir usuário exclui as campanhas dele e tira os personagens dele das campanhas; excluir personagem tira a participação dele (inclusive o histórico de saídas); a contagem de entidades (RF12) passa a incluir as campanhas.
6. **Contratos alterados** (cada um tem o teste correspondente ajustado): `FacadeSingletonController::inicializar` recebe o `ICampanhaRepositorio` (antes do relógio opcional); `FabricaRepositorio` ganha `criarRepositorioCampanhas()` e `Repositorios` ganha `campanhas`; `FabricaArquivoBinario` ganha o caminho `campanhas.dat`; `ExcluirUsuarioComando`, `ExcluirPersonagemComando` e `ContarEntidadesComando` passam a receber o `ControleCampanha`; `QuantidadeEntidades` ganha `campanhas`.
7. **Sem Memento para a campanha**: nenhum requisito pede desfazer; o padrão continua restrito à ficha (ADR-0009).

## Alternativas consideradas

| Alternativa | Por que não |
|---|---|
| Repositório próprio de `Participacao` (tabela de ligação) | Dois repositórios e dois arquivos para manter coerentes: "entrar" viraria duas gravações que podem falhar no meio, e a regra "campanha cheia" cruzaria dois repositórios. O agregado mantém a gravação atômica |
| Guardar `idCampanha` no `Personagem` | Um personagem só estaria em uma campanha, e o histórico de saídas e a data de entrada não teriam onde ficar. Também mudaria o formato de `personagens.dat` e o contrato de `Personagem` |
| Conferir permissões na UI ou nos comandos | A regra ficaria espalhada e escapável: outra interface (ou um teste) a contornaria. No controle ela vale para qualquer chamador |
| Manter a assinatura antiga de `inicializar` e criar o repositório de campanhas por dentro da fachada | A `business` não pode conhecer a `infra` (ADR-0001); ficaria um repositório escondido, fora da fábrica |
| Deixar os IDs de personagens excluídos nas campanhas | Ocupariam vaga para sempre e a listagem mostraria referências inexistentes |
| Campo "sistema de regras" na campanha | O sistema é sempre D&D 5e (visão, escopo negativo); o cenário e a história cabem na descrição |

## Consequências

- Positivas: um repositório e um arquivo a mais, no mesmo molde dos existentes; a fábrica garante que memória e arquivo evoluem juntos; permissões e regras de dados testáveis sem interface; excluir usuário ou personagem nunca deixa campanha com vaga fantasma; novas regras de campanha são uma classe nova registrada no `ControleCampanha` (NF-MAN-02).
- Negativas / riscos: a assinatura de `inicializar` mudou (os testes de fachada foram ajustados e o `main.cpp` também); a exclusão em cascata coordena três controles e, se falhar no meio, parte das campanhas pode já ter sido excluída, enquanto o usuário continua existindo; sem sessão, qualquer um que informe o ID do mestre age como ele, o que só se resolve quando o RF07 ganhar sessão.
