# Proposta: CRUD de campanha e entrada de jogadores (Sprint 6)

## Por quê

O sistema já gerencia usuários (Sprints 1 e 2), personagens (Sprints 3 e 5) e acessos (Sprint 4), mas a entidade que dá sentido ao jogo ainda não existe: a **Campanha**. Segundo a visão e o glossário, uma campanha é conduzida por um Mestre, tem um limite de jogadores e reúne os personagens dos jogadores por meio de **participações** (data de entrada e status ativa/saiu). Sem ela não há como o Mestre organizar a mesa nem como o Jogador usar o personagem que criou.

## O que muda

- **ADDED** RF16 Criar campanha, RF17 Listar campanhas, RF18 Editar campanha, RF19 Excluir campanha, RF20 Entrar em campanha com um personagem e RF21 Sair da campanha (capacidade nova `campanhas`).
- **Permissões por papel** (ADR-0002): só usuário com papel Mestre cria campanha; só o mestre da campanha a edita ou exclui; só usuário com papel Jogador entra, e só com um personagem dele; o dono do personagem ou o mestre da campanha tira o personagem da campanha.
- **Regras de dados**: nome de 1 a 40 caracteres e único por mestre; descrição de até 200 caracteres; limite de 1 a 12 jogadores, nunca abaixo dos jogadores ativos; status ativa ou encerrada. Um jogador ocupa uma vaga por campanha e a campanha cheia ou encerrada recusa novas entradas.
- **MODIFIED** (capacidade `usuarios`) RF05: o arquivo binário `campanhas.dat` entra na lista de arquivos; RF06: excluir um usuário também exclui as campanhas que ele conduz e tira os personagens dele das campanhas.
- **MODIFIED** (capacidade `personagens`) RF11: excluir um personagem também tira a participação dele das campanhas; RF12: a contagem de entidades passa a incluir as campanhas.
- Casos de uso: UC05 vira "Criar campanha" (como o UC07 virou "Criar personagem"); novos UC18 Listar campanhas, UC19 Editar campanha, UC20 Excluir campanha e UC21 Sair da campanha; UC09 e UC10 passam a ter requisito (RF20), com o UC10 incluído pelo UC09.
- Código: `Campanha`, `DadosCampanha`, `Participacao`, `ICampanhaRepositorio` (memória e arquivo binário, via Abstract Factory), `ControleCampanha`, regras de validação (`IRegraCampanha`), sete comandos (`CriarCampanhaComando`, `EditarCampanhaComando`, `ExcluirCampanhaComando`, `BuscarCampanhaComando`, `ListarCampanhasComando`, `EntrarNaCampanhaComando`, `SairDaCampanhaComando`), operações na fachada e o menu "8. Campanhas".
- Contratos alterados: `FacadeSingletonController::inicializar` recebe também o repositório de campanhas; `FabricaRepositorio` ganha `criarRepositorioCampanhas()`; os comandos `ExcluirUsuarioComando`, `ExcluirPersonagemComando` e `ContarEntidadesComando` passam a receber o `ControleCampanha`. Decisão registrada no ADR-0010.

## Fora do escopo

- Sessões de jogo, escudo do mestre (UC06), rolagens (UC08) e NPCs (UC11).
- Sessão de usuário autenticado: o sistema ainda não guarda quem está logado (RF07 parcial); por isso quem age é informado pelo ID, como já ocorre no cadastro de personagens.
- Desfazer a edição da campanha (Memento): nenhum requisito pede, o RF15 vale só para a ficha do personagem.
- Mais de um sistema de regras: o sistema é sempre D&D 5e (visão, escopo negativo), então a campanha não tem campo de sistema; o cenário e a história ficam na descrição.
- Convite por código, aprovação do Mestre para entrar e transferência de campanha entre mestres.

## Impacto

- Specs: capacidade nova `campanhas`; `usuarios` (RF05 e RF06) e `personagens` (RF11 e RF12) modificados.
- Documentos: casos de uso (UC05, UC09 e novos UC18 a UC21, README e diagramas), glossário, interface (TL06), análise, `07-arquitetura/` (README e ADR-0010), `08-projeto.md`, `00-entregas.md` e `README.md`.
