# Diagrama de classes final (modelo C4) e padrões de projeto

> Entrega final (projeto final, item 4). Este arquivo reúne, separado do resto do projeto, o **diagrama de classes final no modelo C4**, com **uma cor para cada padrão de projeto**, e, para cada padrão, **o nome, a lista de classes e o objetivo de uso** no Gerenciador de RPG. O detalhamento de cada sprint continua em [`08-projeto.md`](08-projeto.md) e as decisões nos ADRs de [`07-arquitetura/`](07-arquitetura/README.md).
>
> Versão para impressão: [`diagramas/c4/padroes-de-projeto-c4.pdf`](diagramas/c4/padroes-de-projeto-c4.pdf). As imagens estão em [`diagramas/c4/`](diagramas/c4/), junto com as fontes Mermaid (`.mmd`). Para regerar: `npx -p @mermaid-js/mermaid-cli mmdc -i <arquivo>.mmd -o <arquivo>.png`.

## Legenda de cores

| Cor | Padrão | Onde |
|---|---|---|
| ![](diagramas/c4/cores/FFD966.png) amarelo, **borda vermelha grossa** | **Facade** (preenchimento) + **Singleton** (borda) | `FacadeSingletonController` |
| ![](diagramas/c4/cores/F4A6A6.png) salmão | **Command** | `business/command` |
| ![](diagramas/c4/cores/C9A7EB.png) lilás | **Memento** | `business/memento`, `Personagem` |
| ![](diagramas/c4/cores/8FD694.png) verde | **Observer** | `business/observer`, controles observadores |
| ![](diagramas/c4/cores/7EC8E3.png) azul-claro | **Chain of Responsibility** | `business/checagem` |
| ![](diagramas/c4/cores/F7B267.png) laranja | **Proxy** (de proteção) | `business/escudo` |
| ![](diagramas/c4/cores/D9E68C.png) verde-limão | **Strategy** | `business/validation` |
| ![](diagramas/c4/cores/B0BEC5.png) cinza-azulado | **Repository** | `business/repository` (interfaces), `infra` |
| ![](diagramas/c4/cores/F2A7D8.png) rosa | **Abstract Factory** | `FabricaRepositorio`, `infra/Fabrica*` |
| ![](diagramas/c4/cores/9AA8F2.png) azul-lavanda | **Adapter** | `ILogger`, `LogCAdapter`, `rxi/log.c` |
| ![](diagramas/c4/cores/D4A373.png) marrom-claro | **Template Method** | `business/report` |
| ![](diagramas/c4/cores/E0E0E0.png) cinza, borda tracejada | **Null Object** | `LoggerNulo` |
| ![](diagramas/c4/cores/FFFFFF.png) branco | sem padrão (entidades, telas, controles que só são *Receiver*) | `model`, `ui` |

Quando uma classe tem papel em mais de um padrão, a cor é a do padrão em que ela é a peça central e os outros papéis aparecem no estereótipo (por exemplo, `ControleCampanha` é verde por ser *ConcreteObserver* e traz «Receiver, CoR Client»).

## Nível 1 — Contexto

![C4 nível 1: contexto](diagramas/c4/c4-1-contexto.png)

## Nível 2 — Contêineres

![C4 nível 2: contêineres](diagramas/c4/c4-2-conteineres.png)

## Nível 3 — Componentes (cor = padrão)

![C4 nível 3: componentes](diagramas/c4/c4-3-componentes.png)

## Nível 4 — Código: diagrama de classes final

Diagrama completo, com as classes de todos os padrões ([PNG em tamanho real](diagramas/c4/c4-codigo-completo.png), [fonte](diagramas/c4/c4-codigo-completo.mmd)):

![C4 nível 4: diagrama de classes final](diagramas/c4/c4-codigo-completo.png)

Para facilitar a leitura, o mesmo diagrama em três recortes, com as mesmas cores:

**a) Fachada, Command, Memento e Proxy**

![Recorte a](diagramas/c4/c4-codigo-a-fachada-command-memento-proxy.png)

**b) Controles, Observer, Chain of Responsibility e Strategy**

![Recorte b](diagramas/c4/c4-codigo-b-controles-observer-cor-strategy.png)

**c) Persistência, log e relatórios: Repository, Abstract Factory, Adapter, Null Object e Template Method**

![Recorte c](diagramas/c4/c4-codigo-c-persistencia-log-relatorios.png)

Simplificações: `OutrosComandos`, `OutrasChecagens`, `RegrasLoginESenha`, `RegrasFicha`, `RegrasCampanha`, `RegrasRolagem`, `RepositoriosMemoria` e `RepositoriosArquivoBinario` agrupam classes do mesmo papel (os nomes estão dentro de cada caixa). Exceções e o `ISorteador` estão em `08-projeto.md`.

## Padrões de projeto: nome, classes e objetivo

### 1. Facade (S3) — amarelo

- **Classes:** `FacadeSingletonController` (fachada); `ControleCriarConta`, `ControleLogin`, `ControleUsuarios`, `ControlePersonagem`, `ControleCampanha`, `ControleRolagem`, `ControleRelatorioAcessos`, `EscudoMestreProtegido` (subsistema); `MenuPrincipal`, `MenuPersonagens`, `MenuCampanhas`, `MenuRolagens` (clientes).
- **Objetivo:** dar à `ui` um único ponto de entrada para a camada de negócio, escondendo os controles, os comandos e os repositórios. A interface de console conversa só com a fachada. [ADR-0004](07-arquitetura/adr/0004-fachada-singleton.md)

### 2. Singleton (S3) — borda vermelha grossa

- **Classes:** `FacadeSingletonController` (construtor privado, `getInstancia()` com `static` local, cópia proibida).
- **Objetivo:** garantir uma única fachada para toda a aplicação, inicializada uma vez na raiz de composição (`main.cpp`) e compartilhada pelos menus, junto com o estado único que ela guarda (histórico do desfazer, publicador de exclusões). [ADR-0004](07-arquitetura/adr/0004-fachada-singleton.md)

### 3. Strategy (S2, S3, S6) — verde-limão

- **Classes:** `IRegraValidacao`, `IRegraFicha`, `IRegraCampanha`, `IRegraRolagem` (estratégias); `LoginVazioRegra`, `LoginLongoRegra`, `LoginComNumeroRegra`, `LoginUnicoRegra`, `SenhaTamanhoRegra`, `SenhaCaracteresRegra`, `SenhaIgualUsuarioRegra`, `NomePersonagemRegra`, `NivelRegra`, `PontosDeVidaRegra`, `AtributosRegra`, `NomeCampanhaRegra`, `DescricaoCampanhaRegra`, `LimiteJogadoresRegra`, `LimiteNaoMenorQueParticipantesRegra`, `NomeCampanhaUnicoRegra`, `QuantidadeDadosRegra`, `TipoDadoRegra`, `ModificadorRolagemRegra`, `MotivoRolagemRegra` (estratégias concretas); `ControleCriarConta`, `ControlePersonagem`, `ControleCampanha`, `ControleRolagem` (contextos).
- **Objetivo:** cada regra de validação (login, senha, ficha, campanha, rolagem) é uma classe; acrescentar uma regra é criar uma classe nova e registrá-la, sem alterar as existentes (NF-MAN-02).

### 4. Repository (S4, S6) — cinza-azulado

- **Classes:** `IUsuarioRepositorio`, `IPersonagemRepositorio`, `IAcessoRepositorio`, `ICampanhaRepositorio`, `IRolagemRepositorio` (na business); `RepositorioMemoria`, `RepositorioPersonagemMemoria`, `RepositorioAcessoMemoria`, `RepositorioCampanhaMemoria`, `RepositorioRolagemMemoria`, `RepositorioArquivoBinario`, `RepositorioPersonagemArquivoBinario`, `RepositorioAcessoArquivoBinario`, `RepositorioCampanhaArquivoBinario`, `RepositorioRolagemArquivoBinario` (na infra).
- **Objetivo:** a business trata os dados como coleções, sem saber se estão em memória ou em arquivo binário; trocar o armazenamento não muda nenhum controle (RF05, NF-MAN-01). [ADR-0005](07-arquitetura/adr/0005-repository-e-abstract-factory.md)

### 5. Abstract Factory (S4, S6) — rosa

- **Classes:** `FabricaRepositorio` (fábrica abstrata, na business), `FabricaMemoria` e `FabricaArquivoBinario` (fábricas concretas, na infra), os cinco repositórios (produtos) e `escolherFabrica()`.
- **Objetivo:** criar de uma vez a família completa de repositórios de um mesmo mecanismo (memória ou arquivo), escolhida no início da execução, sem `if` espalhado e sem a business conhecer a infra. [ADR-0005](07-arquitetura/adr/0005-repository-e-abstract-factory.md)

### 6. Adapter (S4) — azul-lavanda

- **Classes:** `ILogger` (Target, na business), `LogCAdapter` (Adapter, na infra), biblioteca C `rxi/log.c` (Adaptee).
- **Objetivo:** registrar eventos em `rpg.log` com uma biblioteca C pronta, sem que a business dependa dela; trocar de biblioteca é escrever outro adaptador. [ADR-0006](07-arquitetura/adr/0006-adapter-log.md)

### 7. Null Object (S4) — cinza tracejado

- **Classes:** `LoggerNulo` (implementa `ILogger` sem fazer nada).
- **Objetivo:** a fachada e os comandos funcionam sem logger definido (por exemplo, nos testes), sem espalhar `if (logger != nullptr)`. [ADR-0006](07-arquitetura/adr/0006-adapter-log.md)

### 8. Template Method (S4) — marrom-claro

- **Classes:** `GeradorRelatorioAcessos` (classe abstrata; `gerar()` é o método-template, não virtual), `RelatorioHtml` e `RelatorioPdf` (subclasses concretas).
- **Objetivo:** gerar o relatório de estatísticas de acesso em HTML e em PDF com as mesmas seções, na mesma ordem; um formato novo é uma subclasse nova (RF14). [ADR-0007](07-arquitetura/adr/0007-relatorios-template-method.md)

### 9. Command (S5, S6) — salmão

- **Classes:** `IComando` (Command), `ComandoComResultado<T>`, os 23 comandos de `business/command` (como `CriarContaComando`, `FazerLoginComando`, `ExcluirUsuarioComando`, `EditarPersonagemComando`, `DesfazerEdicaoPersonagemComando`, `EntrarNaCampanhaComando`, `RealizarRolagemComando`, `AbrirEscudoMestreComando`) (ConcreteCommand), `InvocadorComandos` (Invoker), os controles e o escudo (Receiver), `FacadeSingletonController` (Client).
- **Objetivo:** cada caso de uso vira um objeto; a fachada só monta o comando e o invocador o executa e trata a falha de armazenamento no log. Caso de uso novo = comando novo. [ADR-0008](07-arquitetura/adr/0008-fachada-command.md)

### 10. Memento (S5) — lilás

- **Classes:** `Personagem` (Originator: `criarMemento()` e `restaurar()`), `MementoPersonagem` (Memento, estado privado), `HistoricoEdicaoPersonagem` (Caretaker); `EditarPersonagemComando` guarda e `DesfazerEdicaoPersonagemComando` usa.
- **Objetivo:** desfazer a última edição da ficha do personagem (RF15) sem que a fachada, os comandos ou a `ui` conheçam o estado guardado. [ADR-0009](07-arquitetura/adr/0009-memento-desfazer-edicao.md)

### 11. Observer (projeto final) — verde

- **Classes:** `IObservadorExclusao` (Observer), `PublicadorExclusoes` (Subject), `ControlePersonagem`, `ControleCampanha` e `ControleRolagem` (ConcreteObserver), `ControleUsuarios`, `ControlePersonagem` e `ControleCampanha` (avisam antes de remover), `FacadeSingletonController` (cria o publicador e inscreve os observadores).
- **Objetivo:** fazer as exclusões em cascata (usuário → personagens, campanhas e rolagens; personagem → participações; campanha → histórico de rolagens) sem que os comandos de exclusão conheçam os outros controles. Antes, `ExcluirUsuarioComando` recebia quatro controles e cada entidade nova mexia em três comandos; agora uma entidade dependente nova só precisa se inscrever. [ADR-0012](07-arquitetura/adr/0012-observer-exclusoes-em-cascata.md)

### 12. Chain of Responsibility (projeto final) — azul-claro

- **Classes:** `ChecagemCampanha` (Handler), `PedidoCampanha` (Request), `CampanhaExisteChecagem`, `UsuarioExisteChecagem`, `PapelExigidoChecagem`, `PersonagemExisteChecagem`, `PersonagemDoUsuarioChecagem`, `CampanhaAtivaChecagem`, `AindaNaoParticipaChecagem`, `CampanhaComVagaChecagem`, `MestreDaCampanhaChecagem`, `MestreOuParticipanteChecagem` (ConcreteHandler), `CadeiasChecagem` (monta as cadeias), `ControleCampanha`, `ControleRolagem` e `EscudoMestreProtegido` (clientes).
- **Objetivo:** tirar dos controles a sequência repetida de checagens de entrar na campanha, rolar dados e agir como mestre (campanha existe, usuário existe, papel, personagem é dele, status, participação, vaga). Cada checagem é um elo; o pedido para no primeiro que recusa, e checagem nova é um elo novo. [ADR-0013](07-arquitetura/adr/0013-chain-of-responsibility-checagens.md)

### 13. Proxy de proteção (projeto final) — laranja

- **Classes:** `IEscudoMestre` (Subject), `EscudoMestre` (RealSubject), `EscudoMestreProtegido` (Proxy), `VisaoEscudo` e `FichaNoEscudo` (resultado), `AbrirEscudoMestreComando` (Client), `FacadeSingletonController` (cria os dois e entrega só o proxy).
- **Objetivo:** implementar o Escudo do Mestre (UC06, RF26), em que o mestre vê a ficha completa dos participantes e as rolagens da campanha, garantindo que **só o mestre da campanha** abra o escudo. O proxy confere o acesso (reusando a cadeia `mestreDaCampanha`) e só então repassa ao escudo real; a regra de acesso fica separada da montagem da visão. [ADR-0014](07-arquitetura/adr/0014-proxy-escudo-do-mestre.md)

## Resumo

| # | Padrão | Sprint | Categoria (GoF) | ADR |
|---|---|---|---|---|
| 1 | Facade | S3 | Estrutural | 0004 |
| 2 | Singleton | S3 | Criacional | 0004 |
| 3 | Strategy | S2, S3, S6 | Comportamental | — |
| 4 | Repository | S4 | (padrão de arquitetura, Fowler/DDD) | 0005 |
| 5 | Abstract Factory | S4 | Criacional | 0005 |
| 6 | Adapter | S4 | Estrutural | 0006 |
| 7 | Null Object | S4 | (comportamental, fora do GoF) | 0006 |
| 8 | Template Method | S4 | Comportamental | 0007 |
| 9 | Command | S5 | Comportamental | 0008 |
| 10 | Memento | S5 | Comportamental | 0009 |
| 11 | Observer | final | Comportamental | 0012 |
| 12 | Chain of Responsibility | final | Comportamental | 0013 |
| 13 | Proxy | final | Estrutural | 0014 |
