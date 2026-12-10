# Design: CRUD de campanha e entrada de jogadores

## Modelo

| Classe | Papel |
|---|---|
| `Campanha` | Entidade imutável (como `Personagem`): ID, ID do mestre, `DadosCampanha` e a lista de `Participacao`. Alterações geram cópias (`comDados`, `comParticipacao`, `comSaidaDoPersonagem`, `semParticipacoesDoPersonagem`). |
| `DadosCampanha` | Nome, descrição, limite de jogadores e `StatusCampanha`. Faz para a campanha o que a `Ficha` faz para o personagem: é o que a tela lê e a edição substitui. |
| `Participacao` | Objeto de valor da campanha: ID do personagem, ID do jogador (dono do personagem), data de entrada e `StatusParticipacao` (ativa ou saiu). |

A participação é guardada **dentro** da campanha (agregado), e não em um repositório próprio. Assim a regra "campanha cheia" lê um único objeto e a gravação do vínculo é uma só atualização, atômica (NF-CON-01). A saída apenas marca a participação como `SAIU`, mantendo o histórico do glossário.

## Regras e permissões

- **Validação de dados** (Strategy, como `RegrasFicha`): `NomeCampanhaRegra`, `DescricaoCampanhaRegra`, `LimiteJogadoresRegra`, `LimiteNaoMenorQueParticipantesRegra` e `NomeCampanhaUnicoRegra` (esta consulta o repositório, como `LoginUnicoRegra`). `ControleCampanha` valida a campanha **como ela ficaria** depois da operação.
- **Permissões** ficam em `ControleCampanha`, porque dependem de ler usuários, personagens e a própria campanha: `PermissaoNegadaException` quando o usuário existe mas o papel ou a posse não permite; `IdInvalidoException` quando um ID não existe.
- **Entrada**: ordem das verificações = campanha existe → jogador existe → papel Jogador → personagem existe → personagem é dele → campanha ativa → jogador ainda não participa → campanha com vaga. Um jogador tem no máximo um personagem ativo por campanha (visão: "controla um personagem por campanha"); o mesmo personagem pode estar em campanhas diferentes.
- **Criar** ignora o status e as participações da campanha recebida: nasce ativa e vazia.
- **Quem age**: como ainda não há sessão, `editar`, `excluir` e `sair` recebem o ID do usuário que age.

## Persistência (ADR-0001 e ADR-0005)

`ICampanhaRepositorio` (adicionar, atualizar, remover, buscar, listarTodos, listarPorMestre, quantidade), com `RepositorioCampanhaMemoria` e `RepositorioCampanhaArquivoBinario`, que herda da versão em memória e grava `campanhas.dat` inteiro a cada alteração, desfazendo a alteração se a gravação falhar (mesmo molde do repositório de personagens). Formato documentado no cabeçalho da classe e em `docs/08-projeto.md`. O arquivo corrompido, incluindo código de status inválido, lança `FalhaArmazenamentoException`.

## Comandos e fachada (ADR-0004, ADR-0006 e ADR-0008)

Sete comandos novos; a UI só chama `FacadeSingletonController`, que cria o comando e o entrega ao `InvocadorComandos`. `Criar`, `Excluir`, `Buscar` e `Listar` usam `ComandoComResultado<T>`; `Editar`, `Entrar` e `Sair` implementam `IComando`.

## Integridade entre entidades

Para não deixar referência solta, a exclusão em cascata passa a envolver três controles:

1. `ExcluirUsuarioComando`: exclui as campanhas do usuário, tira os personagens dele das campanhas e só então exclui os personagens e o usuário.
2. `ExcluirPersonagemComando`: depois de excluir o personagem, remove a participação dele (inclusive o histórico de saídas) das campanhas.
3. `ContarEntidadesComando`: `QuantidadeEntidades` ganha `campanhas` e o total as soma.

Se uma etapa falhar no meio, o usuário continua existindo, como já era com os personagens (o repositório desfaz a gravação que falhou).

## Memento

Não aplicado: nenhum requisito de campanha pede desfazer. O padrão continua restrito à ficha do personagem (ADR-0009).

Decisões registradas em [ADR-0010](../../../../docs/07-arquitetura/adr/0010-campanha-participacoes-e-permissoes.md).
