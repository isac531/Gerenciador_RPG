# Projeto detalhado — pacotes, classes de projeto e padrões

> O **diagrama de classes de projeto** evolui a cada sprint, diferente do diagrama de **análise** (`05-analise.md`), que é conceitual e muda pouco.
> Atualize este arquivo em **toda** sprint (ver [cronograma](00-entregas.md)).

## 1. Divisão de pacotes

```text
src/
├── main.cpp                  ← raiz de composição: cria o LogCAdapter e os repositórios escolhidos (`escolherFabrica(tipo)->criarRepositorios()`), inicializa a fachada e abre o menu
├── ui/                       ← fronteira: MenuPrincipal, MenuPersonagens, MenuCampanhas, MenuRolagens, Console (leitura do teclado)
├── business/
│   ├── model/                ← entidades: Usuario, Papel, Personagem, Ficha (com Atributos), RegistroAcesso, Campanha, DadosCampanha, Participacao (classe), StatusCampanha, Rolagem, DadosRolagem, ExpressaoRolagem, TipoDado
│   ├── control/              ← FacadeSingletonController (fachada única) e os controles ControleCriarConta (UC01), ControleLogin (UC02), ControleUsuarios (UC03, UC04), ControlePersonagem (UC07, UC12–UC14), ControleCampanha (UC05, UC09, UC18–UC21), ControleRolagem (UC08, UC22, UC23), ControleRelatorioAcessos (UC16)
│   ├── validation/           ← IRegraValidacao (login e senha), IRegraFicha (ficha do personagem) IRegraCampanha (dados da campanha) e IRegraRolagem (pedido de rolagem)
│   ├── exception/            ← exceções de negócio: Login/Senha/Ficha/CampanhaInvalida, ParticipacaoInvalida, RolagemInvalida, PermissaoNegada (SemParticipacaoAtiva), CredenciaisInvalidas, IdInvalidoException, FalhaArmazenamentoException
│   ├── repository/           ← interfaces IUsuarioRepositorio, IPersonagemRepositorio, IAcessoRepositorio, ICampanhaRepositorio e IRolagemRepositorio (Repository), FabricaRepositorio (AbstractFactory), enum TipoArmazenamento
│   ├── report/               ← Template Method: GeradorRelatorioAcessos, RelatorioHtml, RelatorioPdf, EstatisticasAcesso, FormatoRelatorio
│   ├── command/              ← Command: IComando, ComandoComResultado, InvocadorComandos e um comando por caso de uso (CriarContaComando, FazerLoginComando, ExcluirUsuarioComando, CriarPersonagemComando, CriarCampanhaComando, EntrarNaCampanhaComando, RealizarRolagemComando, DesfazerEdicaoPersonagemComando, ...)
│   ├── sorteio/              ← ISorteador (fonte de números aleatórios injetável) e SorteadorPadrao (std::mt19937)
│   ├── observer/             ← Observer: IObservadorExclusao (Observer) e PublicadorExclusoes (Subject) das exclusões em cascata
│   ├── checagem/             ← Chain of Responsibility: ChecagemCampanha (Handler), PedidoCampanha, os elos de ChecagensCampanha e a montagem das cadeias (CadeiasChecagem)
│   ├── escudo/               ← Proxy: IEscudoMestre (Subject), EscudoMestre (RealSubject), EscudoMestreProtegido (Proxy de proteção) e VisaoEscudo (UC06)
│   ├── memento/              ← Memento: MementoPersonagem (Memento) e HistoricoEdicaoPersonagem (Caretaker); o Originator é o Personagem, em model/
│   └── log/                  ← ILogger (Target do Adapter) e LoggerNulo
└── infra/                    ← repositórios em memória e em arquivo binário, ArquivoBinario, fábricas concretas (FabricaMemoria, FabricaArquivoBinario), EscolhaFabrica e LogCAdapter
    └── externo/logc/         ← biblioteca de terceiros rxi/log.c (Adaptee), sem alterações
test/                         ← um teste por cenário das regras (make test)
```

**Regra de dependência:** `ui` → `business` ← `infra`. A `ui` só conhece a `FacadeSingletonController` (ver [ADR-0004](07-arquitetura/adr/0004-fachada-singleton.md)), e a fachada executa cada caso de uso como um comando (ver [ADR-0008](07-arquitetura/adr/0008-fachada-command.md)). A camada `business` não inclui nada de `ui` nem de `infra`; ela conhece só as interfaces (`I...Repositorio`, `FabricaRepositorio`, `ILogger`), e `infra` as implementa. Só o `main.cpp` (raiz de composição) conhece as três camadas e liga a escolha da `ui` à fábrica da `infra` (`escolherFabrica`) (ver [ADR-0001](07-arquitetura/adr/0001-persistencia-substituivel.md)).

## 2. Diagrama de classes de projeto

### Estado atual: Sprint 6 (S6.3) — Padrões extras

O projeto final pede **mais três padrões de projeto** ainda não pedidos nas sprints anteriores, aplicados a problemas reais do sistema. Cada um tem um ADR e uma subseção abaixo. O diagrama de classes final no modelo C4, com uma cor por padrão, e o texto de cada padrão estão em [`09-padroes-c4.md`](09-padroes-c4.md).

#### a) Observer nas exclusões em cascata ([ADR-0012](07-arquitetura/adr/0012-observer-exclusoes-em-cascata.md))

**Problema:** `ExcluirUsuarioComando` conhecia quatro controles, `ExcluirPersonagemComando` conhecia o de campanhas e `ExcluirCampanhaComando` o de rolagens. Cada entidade nova mexeu nesses três comandos, nos construtores e nos testes.

**Solução:** quem exclui avisa o `PublicadorExclusoes` antes de remover; quem depende da entidade se inscreve e reage.

```mermaid
classDiagram
    direction LR

    class IObservadorExclusao {
        <<interface, Observer>>
        +aoExcluirUsuario(idUsuario)
        +aoExcluirPersonagem(idPersonagem)
        +aoExcluirCampanha(idCampanha)
    }
    class PublicadorExclusoes {
        <<Subject>>
        -observadores_ vector~IObservadorExclusao*~
        +inscrever(observador)
        +cancelarInscricao(observador)
        +avisarExclusaoUsuario(id)
        +avisarExclusaoPersonagem(id)
        +avisarExclusaoCampanha(id)
    }
    class ControleUsuarios {
        +excluirConta(id) bool
    }
    class ControlePersonagem {
        <<ConcreteObserver>>
        +excluir(id) bool
        +aoExcluirUsuario(idUsuario)
    }
    class ControleCampanha {
        <<ConcreteObserver>>
        +excluir(idUsuario, idCampanha) bool
        +aoExcluirUsuario(idUsuario)
        +aoExcluirPersonagem(idPersonagem)
    }
    class ControleRolagem {
        <<ConcreteObserver>>
        +aoExcluirUsuario(idUsuario)
        +aoExcluirCampanha(idCampanha)
    }
    class FacadeSingletonController {
        <<Facade + Singleton>>
        -inscreverObservadoresDeExclusao()
    }
    class ExcluirUsuarioComando
    class ExcluirPersonagemComando
    class ExcluirCampanhaComando

    PublicadorExclusoes o--> "*" IObservadorExclusao : avisa
    IObservadorExclusao <|.. ControlePersonagem
    IObservadorExclusao <|.. ControleCampanha
    IObservadorExclusao <|.. ControleRolagem
    ControleUsuarios --> PublicadorExclusoes : avisa antes de remover
    ControlePersonagem --> PublicadorExclusoes : avisa antes de remover
    ControleCampanha --> PublicadorExclusoes : avisa antes de remover
    FacadeSingletonController --> PublicadorExclusoes : cria e inscreve
    ExcluirUsuarioComando --> ControleUsuarios
    ExcluirPersonagemComando --> ControlePersonagem
    ExcluirCampanhaComando --> ControleCampanha
```

```mermaid
sequenceDiagram
    participant C as ExcluirUsuarioComando
    participant U as ControleUsuarios
    participant P as PublicadorExclusoes
    participant CP as ControlePersonagem
    participant CC as ControleCampanha
    participant CR as ControleRolagem

    C->>U: excluirConta(id)
    U->>U: o usuário existe?
    U->>P: avisarExclusaoUsuario(id)
    P->>CP: aoExcluirUsuario(id)
    loop cada personagem do usuário
        CP->>P: avisarExclusaoPersonagem(idPersonagem)
        P->>CC: aoExcluirPersonagem: tira a participação
        CP->>CP: remove o personagem
    end
    P->>CC: aoExcluirUsuario(id)
    loop cada campanha que ele conduz
        CC->>P: avisarExclusaoCampanha(idCampanha)
        P->>CR: aoExcluirCampanha: apaga o histórico
        CC->>CC: remove a campanha
    end
    P->>CR: aoExcluirUsuario(id): apaga as rolagens dele
    U->>U: remove o usuário
    C->>C: log "Usuario excluido"
```

**Mudança de contrato:** `ControleUsuarios`, `ControlePersonagem` e `ControleCampanha` recebem o `PublicadorExclusoes` no construtor; os três comandos de exclusão recebem só o próprio controle.

#### b) Chain of Responsibility nas checagens de campanha ([ADR-0013](07-arquitetura/adr/0013-chain-of-responsibility-checagens.md))

**Problema:** entrar e rolar repetiam a mesma sequência de checagens com variações (campanha existe, usuário existe, papel, personagem é dele, status, participação, vaga), com duplicação entre `ControleCampanha` e `ControleRolagem`.

**Solução:** cada checagem é um elo; o pedido percorre a cadeia até um elo recusar ou a cadeia acabar. `CadeiasChecagem` define a ordem de cada caso de uso.

```mermaid
classDiagram
    direction LR

    class ChecagemCampanha {
        <<abstract, Handler>>
        -proxima_ unique_ptr~ChecagemCampanha~
        +encadear(proxima) ChecagemCampanha&
        +verificar(pedido)
        #checar(pedido)*
    }
    class PedidoCampanha {
        <<Request>>
        +idCampanha
        +idUsuario
        +idPersonagem
        +campanha optional
        +usuario optional
        +personagem optional
        +participacao optional
    }
    class CampanhaExisteChecagem
    class UsuarioExisteChecagem
    class PapelExigidoChecagem
    class PersonagemExisteChecagem
    class PersonagemDoUsuarioChecagem
    class CampanhaAtivaChecagem
    class AindaNaoParticipaChecagem
    class CampanhaComVagaChecagem
    class MestreDaCampanhaChecagem
    class MestreOuParticipanteChecagem
    class CadeiasChecagem {
        <<namespace>>
        +entrarNaCampanha(campanhas, usuarios, personagens)
        +usarRolagens(campanhas, usuarios)
        +usuarioExiste(usuarios)
        +mestreDaCampanha(campanhas, acao)
    }
    class ControleCampanha { <<Client>> }
    class ControleRolagem { <<Client>> }

    ChecagemCampanha --> "0..1" ChecagemCampanha : próxima
    ChecagemCampanha ..> PedidoCampanha
    ChecagemCampanha <|-- CampanhaExisteChecagem
    ChecagemCampanha <|-- UsuarioExisteChecagem
    ChecagemCampanha <|-- PapelExigidoChecagem
    ChecagemCampanha <|-- PersonagemExisteChecagem
    ChecagemCampanha <|-- PersonagemDoUsuarioChecagem
    ChecagemCampanha <|-- CampanhaAtivaChecagem
    ChecagemCampanha <|-- AindaNaoParticipaChecagem
    ChecagemCampanha <|-- CampanhaComVagaChecagem
    ChecagemCampanha <|-- MestreDaCampanhaChecagem
    ChecagemCampanha <|-- MestreOuParticipanteChecagem
    CadeiasChecagem ..> ChecagemCampanha : monta
    ControleCampanha --> ChecagemCampanha : entrar, editar, excluir
    ControleRolagem --> ChecagemCampanha : rolar, listar, consultar
```

Cadeias montadas:

| Caso de uso | Elos, na ordem |
|---|---|
| UC09 Entrar em campanha | campanha existe → jogador existe → papel Jogador → personagem existe → personagem é dele → campanha ativa → ainda não participa → há vaga |
| UC08, UC22, UC23 Rolagens | campanha existe → usuário existe → mestre ou participação ativa |
| UC19, UC20 Editar e excluir campanha | campanha existe → é o mestre dela |

**Mudança de contrato:** nenhuma na fachada nem nos comandos. Saem os métodos privados `exigirDoMestre`, `exigirUsuario` e `exigirAcesso(Campanha)`; as mensagens e as exceções continuam as mesmas.

#### c) Proxy de proteção no Escudo do Mestre ([ADR-0014](07-arquitetura/adr/0014-proxy-escudo-do-mestre.md))

**Problema:** o Escudo do Mestre (UC06, RF26) reúne a ficha completa de todos os participantes e as rolagens da campanha. Só o mestre dela pode ver; montar a visão e controlar o acesso são responsabilidades diferentes.

**Solução:** o comando recebe o escudo pela interface `IEscudoMestre`; a fachada lhe entrega o `EscudoMestreProtegido`, que confere o mestre (reusando a cadeia `mestreDaCampanha` da S6.3b) e só então repassa ao `EscudoMestre` real.

```mermaid
classDiagram
    direction LR

    class IEscudoMestre {
        <<interface, Subject>>
        +abrir(idCampanha, idUsuario) VisaoEscudo
    }
    class EscudoMestre {
        <<RealSubject>>
        +abrir(idCampanha, idUsuario) VisaoEscudo
    }
    class EscudoMestreProtegido {
        <<Proxy>>
        -real_ IEscudoMestre&
        -soOMestre_ ChecagemCampanha
        +abrir(idCampanha, idUsuario) VisaoEscudo
    }
    class VisaoEscudo {
        +campanha Campanha
        +fichas vector~FichaNoEscudo~
        +totalRolagens
    }
    class FichaNoEscudo {
        +loginJogador
        +personagem Personagem
        +rolagens
    }
    class AbrirEscudoMestreComando { <<Client, ConcreteCommand>> }
    class FacadeSingletonController {
        <<Facade + Singleton>>
        +abrirEscudoMestre(idCampanha, idUsuario) VisaoEscudo
    }
    class ChecagemCampanha { <<Handler>> }
    class MenuCampanhas { <<ui>> }
    class ICampanhaRepositorio
    class IPersonagemRepositorio
    class IRolagemRepositorio
    class IUsuarioRepositorio

    IEscudoMestre <|.. EscudoMestre
    IEscudoMestre <|.. EscudoMestreProtegido
    EscudoMestreProtegido --> IEscudoMestre : repassa ao real
    EscudoMestreProtegido --> ChecagemCampanha : campanha existe → é o mestre
    EscudoMestre ..> VisaoEscudo : monta
    VisaoEscudo *-- FichaNoEscudo
    EscudoMestre --> ICampanhaRepositorio
    EscudoMestre --> IPersonagemRepositorio
    EscudoMestre --> IRolagemRepositorio
    EscudoMestre --> IUsuarioRepositorio
    AbrirEscudoMestreComando --> IEscudoMestre : só conhece a interface
    FacadeSingletonController --> EscudoMestreProtegido : cria e entrega ao comando
    FacadeSingletonController --> EscudoMestre : cria (privado)
    MenuCampanhas ..> FacadeSingletonController
```

```mermaid
sequenceDiagram
    actor U as Usuário
    participant F as FacadeSingletonController
    participant C as AbrirEscudoMestreComando
    participant P as EscudoMestreProtegido
    participant K as Cadeia mestreDaCampanha
    participant R as EscudoMestre

    U->>F: abrirEscudoMestre(idCampanha, idUsuario)
    F->>C: cria com o proxy e entrega ao InvocadorComandos
    C->>P: abrir(idCampanha, idUsuario)
    P->>K: verificar(pedido)
    alt não é o mestre
        K-->>P: PermissaoNegadaException
        P-->>C: relança (o real não é chamado)
        C->>C: log aviso "Escudo ... recusado"
    else é o mestre
        P->>R: abrir(idCampanha, idUsuario)
        R-->>P: VisaoEscudo (campanha, fichas, rolagens)
        P-->>C: VisaoEscudo
        C->>C: log "Escudo do mestre aberto"
    end
```

**Mudança de contrato:** a fachada ganha `abrirEscudoMestre(idCampanha, idUsuario)`; o menu de campanhas, a opção "8. Escudo do mestre".

### Sprint 6 (S6.2) — Rolagem e participação

A Sprint 6 continua com a **Rolagem** e a evolução da **Participação**, sem padrão novo: Repository, Abstract Factory, Strategy, Command e Facade já adotados. As decisões (histórico em repositório próprio, `Participacao` como classe dentro da `Campanha`, acesso por participação ativa e sorteio injetável) estão no [ADR-0011](07-arquitetura/adr/0011-rolagem-participacao-e-sorteio.md). O diagrama de classes da campanha está na seção S6.1, logo abaixo.

#### a) Domínio, regras, sorteio e persistência

```mermaid
classDiagram
    direction LR

    class Rolagem {
        <<entity>>
        -int id_
        -int idCampanha_
        -int idUsuario_
        -int idPersonagem_
        -DadosRolagem dados_
        -vector~int~ resultados_
        -int64 dataHora_
        +comId(id) Rolagem
        +soma() int
        +total() int
        +expressao() string
        +foiDoMestre() bool
    }
    class DadosRolagem {
        <<struct>>
        +int quantidade
        +int faces
        +int modificador
        +string motivo
    }
    class ExpressaoRolagem {
        <<funções>>
        +analisarExpressao(texto) DadosRolagem
        +formatarExpressao(dados) string
    }
    class TipoDado {
        <<funções>>
        +ehTipoDadoValido(faces) bool
        +nomeDoDado(faces) string
    }
    class Participacao {
        <<entity>>
        +estaAtiva() bool
        +encerrada() Participacao
    }
    class Campanha {
        <<entity>>
        +participacaoAtivaDoJogador(idJogador) optional~Participacao~
        +participacaoAtivaDoPersonagem(idPersonagem) optional~Participacao~
        +ehMestre(idUsuario) bool
    }

    class IRegraRolagem {
        <<interface Strategy>>
        +validar(dados)* void
    }
    class QuantidadeDadosRegra
    class TipoDadoRegra
    class ModificadorRolagemRegra
    class MotivoRolagemRegra

    class ISorteador {
        <<interface>>
        +sortear(minimo, maximo)* int
    }
    class SorteadorPadrao

    class IRolagemRepositorio {
        <<interface Repository>>
        +adicionar(rolagem)* int
        +buscar(id)* optional~Rolagem~
        +listarPorCampanha(idCampanha)* vector~Rolagem~
        +removerDaCampanha(idCampanha)* size_t
        +removerDoUsuario(idUsuario)* size_t
        +quantidade()* size_t
    }
    class RepositorioRolagemMemoria
    class RepositorioRolagemArquivoBinario

    Rolagem *-- DadosRolagem
    Campanha *-- "*" Participacao
    ExpressaoRolagem ..> DadosRolagem : produz
    TipoDado <.. TipoDadoRegra : consulta

    IRegraRolagem <|.. QuantidadeDadosRegra
    IRegraRolagem <|.. TipoDadoRegra
    IRegraRolagem <|.. ModificadorRolagemRegra
    IRegraRolagem <|.. MotivoRolagemRegra
    IRegraRolagem ..> DadosRolagem : valida

    ISorteador <|.. SorteadorPadrao

    IRolagemRepositorio <|.. RepositorioRolagemMemoria
    RepositorioRolagemMemoria <|-- RepositorioRolagemArquivoBinario
    IRolagemRepositorio ..> Rolagem
    RepositorioRolagemArquivoBinario ..> ArquivoBinario : lê e grava rolagens.dat
```

#### b) Controle, comandos e fachada

```mermaid
classDiagram
    direction LR

    class MenuRolagens { <<ui>> }
    class FacadeSingletonController {
        <<Facade + Singleton>>
        +realizarRolagem(idCampanha, idUsuario, expressao, motivo) Rolagem
        +listarRolagens(idCampanha, idUsuario) vector~Rolagem~
        +buscarRolagem(id, idUsuario) optional~Rolagem~
        +obterQuantidadeRolagens() size_t
    }
    class InvocadorComandos { <<Invoker>> }
    class ComandoComResultado~T~ { <<Command>> }
    class RealizarRolagemComando
    class ListarRolagensComando
    class BuscarRolagemComando
    class ControleRolagem {
        <<Receiver>>
        +rolar(idCampanha, idUsuario, expressao, motivo) Rolagem
        +listarDaCampanha(idCampanha, idUsuario) vector~Rolagem~
        +buscar(id, idUsuario) optional~Rolagem~
        +excluirDaCampanha(idCampanha) size_t
        +excluirDoUsuario(idUsuario) size_t
    }
    class ExcluirCampanhaComando
    class ExcluirUsuarioComando
    class ContarEntidadesComando
    class ILogger { <<Target>> }
    class ISorteador
    class IRolagemRepositorio
    class ICampanhaRepositorio
    class IUsuarioRepositorio

    MenuRolagens ..> FacadeSingletonController
    FacadeSingletonController --> InvocadorComandos
    ComandoComResultado~T~ <|-- RealizarRolagemComando
    ComandoComResultado~T~ <|-- ListarRolagensComando
    ComandoComResultado~T~ <|-- BuscarRolagemComando
    RealizarRolagemComando --> ControleRolagem
    ListarRolagensComando --> ControleRolagem
    BuscarRolagemComando --> ControleRolagem
    ExcluirCampanhaComando --> ControleRolagem : apaga o histórico
    ExcluirUsuarioComando --> ControleRolagem : apaga as rolagens
    ContarEntidadesComando --> ControleRolagem : conta rolagens
    RealizarRolagemComando ..> ILogger
    ControleRolagem --> IRolagemRepositorio
    ControleRolagem --> ICampanhaRepositorio : confere a participação
    ControleRolagem --> IUsuarioRepositorio
    ControleRolagem --> ISorteador : sorteia
    FacadeSingletonController ..> ISorteador : injeta, o padrão é o SorteadorPadrao
```

Os três comandos devolvem resultado (`ComandoComResultado<T>`) e registram em `rpg.log` a rolagem feita (informação) e as recusas por permissão ou regra (aviso); a falha de armazenamento é registrada pelo invocador (erro). Os comandos de gestão da participação (`EntrarNaCampanhaComando` e `SairDaCampanhaComando`) já existiam e não mudaram.

#### c) Fluxo: um jogador faz uma rolagem

```mermaid
sequenceDiagram
    actor J as Jogador
    participant M as MenuRolagens
    participant F as FacadeSingletonController
    participant C as RealizarRolagemComando
    participant K as ControleRolagem
    participant S as ISorteador
    participant R as IRolagemRepositorio

    J->>M: rolar (campanha, usuário, "2d6+3", motivo)
    M->>F: realizarRolagem(idCampanha, idUsuario, expressao, motivo)
    F->>C: cria e entrega ao InvocadorComandos
    C->>K: rolar(...)
    K->>K: campanha e usuário existem? mestre ou participação ativa?
    K->>K: analisarExpressao e regras de validação
    loop cada dado
        K->>S: sortear(1, faces)
        S-->>K: valor
    end
    K->>R: adicionar(rolagem)
    R-->>K: ID (ou FalhaArmazenamentoException, e o repositório desfaz)
    C->>C: log "Rolagem realizada"
    M-->>J: "Rolagem registrada." e a linha da rolagem
```

#### Mudança de contrato

`FacadeSingletonController::inicializar(usuarios, personagens, acessos, campanhas, rolagens, relogio, sorteador)`; `FabricaRepositorio::criarRepositorioRolagens()` e `Repositorios::rolagens`; `FabricaArquivoBinario` recebe também `rolagens.dat`; `ExcluirCampanhaComando`, `ExcluirUsuarioComando` e `ContarEntidadesComando` recebem o `ControleRolagem`; `QuantidadeEntidades::rolagens`; `Participacao` deixa de ser `struct` e passa a ter acessores (`getIdPersonagem()` etc.). Registrado no ADR-0011.

### Sprint 6 (S6.1) — Campanha

A Sprint 6 acrescenta a entidade **Campanha** de ponta a ponta, sem padrão novo: ela reaproveita Repository, Abstract Factory, Strategy, Command e Facade já adotados. As decisões (participações dentro da campanha, permissões no controle e exclusão em cascata) estão no [ADR-0010](07-arquitetura/adr/0010-campanha-participacoes-e-permissoes.md). O restante do sistema está nos diagramas das sprints anteriores abaixo.

#### a) Domínio, regras e persistência

```mermaid
classDiagram
    direction LR

    class Campanha {
        <<entity>>
        -int id_
        -int idMestre_
        -DadosCampanha dados_
        -vector~Participacao~ participacoes_
        +comId(id) Campanha
        +comDados(dados) Campanha
        +comParticipacao(p) Campanha
        +comSaidaDoPersonagem(idPersonagem) Campanha
        +semParticipacoesDoPersonagem(idPersonagem) Campanha
        +quantidadeJogadoresAtivos() size_t
        +jogadorParticipa(idJogador) bool
        +personagemParticipa(idPersonagem) bool
        +estaCheia() bool
    }
    class DadosCampanha {
        <<struct>>
        +string nome
        +string descricao
        +int limiteJogadores
        +StatusCampanha status
    }
    class Participacao {
        <<entity>>
        -int idPersonagem_
        -int idJogador_
        -int64 dataEntrada_
        -StatusParticipacao status_
        +estaAtiva() bool
        +ehDoJogador(idJogador) bool
        +ehDoPersonagem(idPersonagem) bool
        +encerrada() Participacao
    }
    class StatusCampanha { <<enumeration>> ATIVA ENCERRADA }
    class StatusParticipacao { <<enumeration>> ATIVA SAIU }

    class IRegraCampanha {
        <<interface Strategy>>
        +validar(campanha)* void
    }
    class NomeCampanhaRegra
    class DescricaoCampanhaRegra
    class LimiteJogadoresRegra
    class LimiteNaoMenorQueParticipantesRegra
    class NomeCampanhaUnicoRegra

    class ICampanhaRepositorio {
        <<interface Repository>>
        +adicionar(campanha)* int
        +atualizar(campanha)* bool
        +remover(id)* bool
        +buscar(id)* optional~Campanha~
        +listarTodos()* vector~Campanha~
        +listarPorMestre(idMestre)* vector~Campanha~
        +quantidade()* size_t
    }
    class RepositorioCampanhaMemoria
    class RepositorioCampanhaArquivoBinario

    Campanha *-- DadosCampanha
    Campanha *-- "*" Participacao
    DadosCampanha --> StatusCampanha
    Participacao --> StatusParticipacao

    IRegraCampanha <|.. NomeCampanhaRegra
    IRegraCampanha <|.. DescricaoCampanhaRegra
    IRegraCampanha <|.. LimiteJogadoresRegra
    IRegraCampanha <|.. LimiteNaoMenorQueParticipantesRegra
    IRegraCampanha <|.. NomeCampanhaUnicoRegra
    IRegraCampanha ..> Campanha : valida
    NomeCampanhaUnicoRegra ..> ICampanhaRepositorio : consulta

    ICampanhaRepositorio <|.. RepositorioCampanhaMemoria
    RepositorioCampanhaMemoria <|-- RepositorioCampanhaArquivoBinario
    ICampanhaRepositorio ..> Campanha
    RepositorioCampanhaArquivoBinario ..> ArquivoBinario : lê e grava campanhas.dat
```

#### b) Controle, comandos e fachada

```mermaid
classDiagram
    direction LR

    class MenuCampanhas { <<ui>> }
    class FacadeSingletonController {
        <<Facade + Singleton>>
        +criarCampanha(campanha) int
        +editarCampanha(idUsuario, idCampanha, dados) void
        +excluirCampanha(idUsuario, idCampanha) bool
        +buscarCampanha(id) optional~Campanha~
        +listarCampanhas() vector~Campanha~
        +entrarNaCampanha(idCampanha, idJogador, idPersonagem) void
        +sairDaCampanha(idUsuario, idCampanha, idPersonagem) void
        +obterQuantidadeCampanhas() size_t
    }
    class InvocadorComandos { <<Invoker>> }
    class IComando { <<Command>> }
    class ComandoComResultado~T~ { <<Command>> }
    class CriarCampanhaComando
    class EditarCampanhaComando
    class ExcluirCampanhaComando
    class BuscarCampanhaComando
    class ListarCampanhasComando
    class EntrarNaCampanhaComando
    class SairDaCampanhaComando
    class ControleCampanha {
        <<Receiver>>
        +criar(campanha) int
        +editar(idUsuario, idCampanha, dados) void
        +excluir(idUsuario, idCampanha) bool
        +excluirDoMestre(idMestre) size_t
        +entrar(idCampanha, idJogador, idPersonagem) void
        +sair(idUsuario, idCampanha, idPersonagem) void
        +removerPersonagem(idPersonagem) size_t
        +buscar(id) optional~Campanha~
        +listar() vector~Campanha~
    }
    class ExcluirUsuarioComando
    class ExcluirPersonagemComando
    class ContarEntidadesComando
    class ILogger { <<Target>> }
    class IUsuarioRepositorio
    class IPersonagemRepositorio
    class ICampanhaRepositorio

    MenuCampanhas ..> FacadeSingletonController
    FacadeSingletonController --> InvocadorComandos
    FacadeSingletonController ..> IComando : cria e entrega
    IComando <|.. EditarCampanhaComando
    IComando <|.. EntrarNaCampanhaComando
    IComando <|.. SairDaCampanhaComando
    ComandoComResultado~T~ ..|> IComando
    ComandoComResultado~T~ <|-- CriarCampanhaComando
    ComandoComResultado~T~ <|-- ExcluirCampanhaComando
    ComandoComResultado~T~ <|-- BuscarCampanhaComando
    ComandoComResultado~T~ <|-- ListarCampanhasComando
    CriarCampanhaComando --> ControleCampanha
    EditarCampanhaComando --> ControleCampanha
    ExcluirCampanhaComando --> ControleCampanha
    BuscarCampanhaComando --> ControleCampanha
    ListarCampanhasComando --> ControleCampanha
    EntrarNaCampanhaComando --> ControleCampanha
    SairDaCampanhaComando --> ControleCampanha
    ExcluirUsuarioComando --> ControleCampanha : exclui campanhas do mestre
    ExcluirPersonagemComando --> ControleCampanha : tira a participação
    ContarEntidadesComando --> ControleCampanha : conta campanhas
    CriarCampanhaComando ..> ILogger
    EntrarNaCampanhaComando ..> ILogger
    ControleCampanha --> ICampanhaRepositorio
    ControleCampanha --> IUsuarioRepositorio : confere o papel
    ControleCampanha --> IPersonagemRepositorio : confere o dono
```

Os comandos `EditarCampanhaComando`, `EntrarNaCampanhaComando` e `SairDaCampanhaComando` não têm valor de retorno e implementam `IComando`; os demais devolvem o resultado (`ComandoComResultado<T>`). Os comandos registram em `rpg.log` o que foi feito (informação) e as recusas por regra ou permissão (aviso); a falha de armazenamento é registrada pelo invocador (erro).

#### c) Fluxo: um jogador entra em uma campanha

```mermaid
sequenceDiagram
    actor J as Jogador
    participant M as MenuCampanhas
    participant F as FacadeSingletonController
    participant I as InvocadorComandos
    participant C as EntrarNaCampanhaComando
    participant K as ControleCampanha
    participant R as ICampanhaRepositorio

    J->>M: entrar (campanha, jogador, personagem)
    M->>F: entrarNaCampanha(idCampanha, idJogador, idPersonagem)
    F->>I: executar(comando)
    I->>C: executar()
    C->>K: entrar(...)
    K->>R: buscar(idCampanha)
    K->>K: confere papel Jogador, dono, status, vaga
    K->>R: atualizar(campanha com a nova participação)
    R-->>K: ok (ou FalhaArmazenamentoException, e o repositório desfaz)
    C->>C: log "Personagem entrou na campanha"
    M-->>J: "Personagem entrou na campanha com sucesso."
```

#### Mudança de contrato

`FacadeSingletonController::inicializar(usuarios, personagens, acessos, campanhas, relogio)`; `FabricaRepositorio::criarRepositorioCampanhas()` e `Repositorios::campanhas`; `FabricaArquivoBinario` recebe também `campanhas.dat`; `ExcluirUsuarioComando`, `ExcluirPersonagemComando` e `ContarEntidadesComando` recebem o `ControleCampanha`; `QuantidadeEntidades::campanhas`. Registrado no ADR-0010.

### Sprint 5 (S5.3)

A Sprint 5 muda **o interior da fachada**: cada caso de uso passa a ser um comando (padrão **Command**, [ADR-0008](07-arquitetura/adr/0008-fachada-command.md)), e a última edição da ficha do personagem pode ser desfeita com o padrão **Memento** ([ADR-0009](07-arquitetura/adr/0009-memento-desfazer-edicao.md)). O diagrama foi dividido em dois para continuar legível; os estereótipos indicam o papel de cada classe no padrão. O restante do sistema (repositórios, fábricas, relatórios e adaptador de log) está no diagrama da Sprint 4 abaixo e não mudou.

#### a) Fachada com Command (S5.1)

A `FacadeSingletonController` continua sendo Facade e Singleton, com os mesmos métodos públicos de antes e um novo, `desfazerUltimaEdicao()`. Agora ela também é o *Client* do Command: monta o comando com os controles e o entrega ao `InvocadorComandos` (*Invoker*), que o executa e trata a falha de armazenamento. Os controles são os *Receivers*. Versão em imagem: [`diagramas/DiagramaClasses-projeto-S5-command.png`](diagramas/DiagramaClasses-projeto-S5-command.png).

```mermaid
classDiagram
    direction LR

    namespace ui {
        class MenuPrincipal
        class MenuPersonagens
    }

    namespace business {
        class FacadeSingletonController {
            <<Facade · Singleton · Client>>
            -InvocadorComandos invocador_
            -ILogger* logger_
            +getInstancia()$ FacadeSingletonController&
            +inicializar(usuarios, personagens, acessos) void
            +definirLogger(logger) void
            +criarConta(usuario) int
            +listarUsuarios() vector~Usuario~
            +excluirUsuario(id) bool
            +fazerLogin(login, senha) Usuario
            +gerarRelatorioAcessos(formato) RelatorioGerado
            +criarPersonagem(personagem) int
            +editarPersonagem(id, ficha) void
            +excluirPersonagem(id) bool
            +buscarPersonagem(id) optional~Personagem~
            +listarPersonagens() vector~Personagem~
            +desfazerUltimaEdicao() optional~Personagem~
            +obterQuantidadeEntidades() size_t
        }
        class InvocadorComandos {
            <<Invoker>>
            +executar(comando, logger) void
        }
        class IComando {
            <<interface · Command>>
            +executar()* void
            +descricaoFalha()* string
        }
        class ComandoComResultado~Resultado~ {
            <<abstract>>
            -optional~Resultado~ resultado_
            +executar() void
            +resultado() Resultado&
            #executarComResultado()* Resultado
        }
        class CriarContaComando {
            <<ConcreteCommand · UC01>>
        }
        class FazerLoginComando {
            <<ConcreteCommand · UC02>>
        }
        class ListarUsuariosComando {
            <<ConcreteCommand · UC03>>
        }
        class ExcluirUsuarioComando {
            <<ConcreteCommand · UC04>>
        }
        class CriarPersonagemComando {
            <<ConcreteCommand · UC07>>
        }
        class EditarPersonagemComando {
            <<ConcreteCommand · UC12>>
        }
        class ListarPersonagensComando {
            <<ConcreteCommand · UC13>>
        }
        class ExcluirPersonagemComando {
            <<ConcreteCommand · UC14>>
        }
        class BuscarPersonagemComando {
            <<ConcreteCommand>>
        }
        class ContarEntidadesComando {
            <<ConcreteCommand · UC15>>
        }
        class DesfazerEdicaoPersonagemComando {
            <<ConcreteCommand · UC17>>
        }
        class HistoricoEdicaoPersonagem {
            <<Memento: Caretaker>>
        }
        class GerarRelatorioAcessosComando {
            <<ConcreteCommand · UC16>>
        }
        class ControleCriarConta {
            <<Receiver>>
        }
        class ControleLogin {
            <<Receiver>>
        }
        class ControleUsuarios {
            <<Receiver>>
        }
        class ControlePersonagem {
            <<Receiver>>
        }
        class ControleRelatorioAcessos {
            <<Receiver>>
        }
        class ILogger {
            <<interface>>
        }
    }

    MenuPrincipal --> FacadeSingletonController
    MenuPersonagens --> FacadeSingletonController
    FacadeSingletonController *-- InvocadorComandos
    FacadeSingletonController ..> IComando : monta
    FacadeSingletonController *-- ControleCriarConta
    FacadeSingletonController *-- ControleLogin
    FacadeSingletonController *-- ControleUsuarios
    FacadeSingletonController *-- ControlePersonagem
    FacadeSingletonController *-- ControleRelatorioAcessos
    FacadeSingletonController --> ILogger
    InvocadorComandos ..> IComando : executa
    InvocadorComandos ..> ILogger : registra a falha
    IComando <|.. ComandoComResultado
    IComando <|.. EditarPersonagemComando
    ComandoComResultado <|-- CriarContaComando
    ComandoComResultado <|-- FazerLoginComando
    ComandoComResultado <|-- ListarUsuariosComando
    ComandoComResultado <|-- ExcluirUsuarioComando
    ComandoComResultado <|-- CriarPersonagemComando
    ComandoComResultado <|-- ListarPersonagensComando
    ComandoComResultado <|-- ExcluirPersonagemComando
    ComandoComResultado <|-- BuscarPersonagemComando
    ComandoComResultado <|-- ContarEntidadesComando
    ComandoComResultado <|-- GerarRelatorioAcessosComando
    ComandoComResultado <|-- DesfazerEdicaoPersonagemComando
    CriarContaComando --> ControleCriarConta
    FazerLoginComando --> ControleLogin
    ListarUsuariosComando --> ControleUsuarios
    ExcluirUsuarioComando --> ControleUsuarios
    ExcluirUsuarioComando --> ControlePersonagem
    CriarPersonagemComando --> ControlePersonagem
    EditarPersonagemComando --> ControlePersonagem
    ListarPersonagensComando --> ControlePersonagem
    ExcluirPersonagemComando --> ControlePersonagem
    BuscarPersonagemComando --> ControlePersonagem
    ContarEntidadesComando --> ControleUsuarios
    ContarEntidadesComando --> ControlePersonagem
    GerarRelatorioAcessosComando --> ControleRelatorioAcessos
    DesfazerEdicaoPersonagemComando --> ControlePersonagem
    FacadeSingletonController *-- HistoricoEdicaoPersonagem
    EditarPersonagemComando --> HistoricoEdicaoPersonagem : guarda
    DesfazerEdicaoPersonagemComando --> HistoricoEdicaoPersonagem : lê e descarta
```

Os comandos também recebem o `ILogger` e registram o evento do caso de uso (conta criada, login aceito ou recusado, exclusão, ...); a senha nunca vai para o log (NF-SEG-01). A figura não repete essas setas para continuar legível.

Fluxo de um pedido (exemplo: UC01 Criar conta). O comando só é executado quando o invocador o chama, e a falha de armazenamento é registrada num único ponto:

```mermaid
sequenceDiagram
    participant Menu as MenuPrincipal
    participant F as FacadeSingletonController
    participant C as CriarContaComando
    participant I as InvocadorComandos
    participant R as ControleCriarConta
    participant L as ILogger

    Menu->>F: criarConta(usuario)
    F->>C: cria (controle, usuario, logger)
    F->>I: executar(comando, logger)
    I->>C: executar()
    C->>R: criarConta(usuario)
    alt cadastro aceito
        R-->>C: id
        C->>L: info("Conta criada: ID ...")
    else dados invalidos
        R-->>C: LoginInvalido ou SenhaInvalida
        C->>L: aviso("Cadastro recusado ...")
        C-->>Menu: relança a excecao
    else falha de armazenamento
        R-->>I: FalhaArmazenamentoException
        I->>L: erro("Falha ao criar conta: ...")
        I-->>Menu: relança a excecao
    end
    I-->>F: (volta)
    F->>C: resultado()
    F-->>Menu: id
```

#### b) Desfazer a última edição com Memento (S5.2)

O **Personagem** é o *Originator*: cria o memento com a ficha atual e se restaura a partir dele. O **MementoPersonagem** guarda o ID e a ficha anterior; a ficha só é lida pelo `Personagem` (`friend`), então para o resto do sistema o memento é opaco. O **HistoricoEdicaoPersonagem** é o *Caretaker*: guarda só o memento da última edição (RF15) e nunca lê o que há dentro dele. Os dois comandos que mexem no histórico ligam o Memento ao Command. Versão em imagem: [`diagramas/DiagramaClasses-projeto-S5-memento.png`](diagramas/DiagramaClasses-projeto-S5-memento.png).

```mermaid
classDiagram
    direction TB

    namespace ui {
        class MenuPersonagens {
            -editar() bool
            -desfazerEdicao() void
        }
    }

    namespace business {
        class FacadeSingletonController {
            <<Facade · Singleton · Client>>
            -HistoricoEdicaoPersonagem historicoEdicao_
            +editarPersonagem(id, ficha) void
            +desfazerUltimaEdicao() optional~Personagem~
        }
        class EditarPersonagemComando {
            <<ConcreteCommand · UC12>>
            -int id_
            -Ficha ficha_
            +executar() void
        }
        class DesfazerEdicaoPersonagemComando {
            <<ConcreteCommand · UC17>>
            #executarComResultado() optional~Personagem~
        }
        class ControlePersonagem {
            <<Receiver>>
            +editarFicha(id, ficha) MementoPersonagem
            +restaurar(memento) optional~Personagem~
        }
        class Personagem {
            <<entidade · Memento: Originator>>
            -int id_
            -int idDono_
            -Ficha ficha_
            +comFicha(ficha) Personagem
            +criarMemento() MementoPersonagem
            +restaurar(memento) Personagem
        }
        class MementoPersonagem {
            <<Memento>>
            -int idPersonagem_
            -Ficha ficha_
            -MementoPersonagem(idPersonagem, ficha)
            +getIdPersonagem() int
        }
        class HistoricoEdicaoPersonagem {
            <<Memento: Caretaker>>
            -optional~MementoPersonagem~ ultimo_
            +guardar(memento) void
            +ultimo() optional~MementoPersonagem~
            +vazio() bool
            +descartar() void
        }
        class Ficha {
            <<struct>>
        }
        class IPersonagemRepositorio {
            <<interface · Repository>>
            +buscar(id) optional~Personagem~
            +atualizar(personagem) bool
        }
    }

    MenuPersonagens --> FacadeSingletonController
    FacadeSingletonController *-- HistoricoEdicaoPersonagem
    FacadeSingletonController ..> EditarPersonagemComando : monta
    FacadeSingletonController ..> DesfazerEdicaoPersonagemComando : monta
    EditarPersonagemComando --> ControlePersonagem
    EditarPersonagemComando --> HistoricoEdicaoPersonagem : guarda o memento
    DesfazerEdicaoPersonagemComando --> ControlePersonagem
    DesfazerEdicaoPersonagemComando --> HistoricoEdicaoPersonagem : lê e descarta
    ControlePersonagem --> IPersonagemRepositorio
    ControlePersonagem ..> Personagem : pede memento e restauração
    Personagem ..> MementoPersonagem : cria e lê (friend)
    HistoricoEdicaoPersonagem o-- "0..1" MementoPersonagem
    Personagem *-- Ficha
    MementoPersonagem *-- Ficha : cópia anterior
```

Fluxo de uma edição seguida do desfazer (UC12 e UC17). O memento só entra no histórico depois de a edição ser aceita e gravada; se a gravação falhar ao desfazer, ele continua lá:

```mermaid
sequenceDiagram
    participant Menu as MenuPersonagens
    participant F as FacadeSingletonController
    participant E as EditarPersonagemComando
    participant D as DesfazerEdicaoPersonagemComando
    participant C as ControlePersonagem
    participant P as Personagem
    participant H as HistoricoEdicaoPersonagem

    Menu->>F: editarPersonagem(1, novaFicha)
    F->>E: executar() (pelo InvocadorComandos)
    E->>C: editarFicha(1, novaFicha)
    C->>P: criarMemento()
    P-->>C: memento (ficha anterior)
    C->>C: valida e grava comFicha(novaFicha)
    C-->>E: memento
    E->>H: guardar(memento)
    Note over H: substitui o memento anterior

    Menu->>F: desfazerUltimaEdicao()
    F->>D: executar() (pelo InvocadorComandos)
    D->>H: ultimo()
    alt há memento
        H-->>D: memento
        D->>C: restaurar(memento)
        C->>P: restaurar(memento)
        P-->>C: personagem com a ficha anterior
        C->>C: grava no repositório
        C-->>D: personagem restaurado
        D->>H: descartar()
        D-->>Menu: "Edicao desfeita. Ficha restaurada:"
    else histórico vazio
        H-->>D: nenhum
        D-->>Menu: "Nenhuma edicao para desfazer."
    end
```

### Sprint 4 (S4.1)

A Sprint 4 separa por completo a comunicação entre a camada **business** e a de persistência (**infra**) para as três entidades persistidas (Usuário, Personagem e o novo **RegistroAcesso**), e acrescenta o Adapter e o Template Method. O diagrama foi dividido em dois para continuar legível. Os estereótipos indicam o papel de cada classe no padrão. O diagrama de **análise** com a caixa de repositórios, desenhado pelo Gustavo, está em `05-analise.md` §7.3.

#### a) Separação business × infra: Repository e Abstract Factory

A business define as entidades, as interfaces de repositório (só com tipos do domínio) e a fábrica abstrata `FabricaRepositorio` (*AbstractFactory*). A infra implementa tudo isso: um repositório em memória e um em arquivo binário por entidade, e uma fábrica concreta (*ConcreteFactory*) por mecanismo. Nenhuma seta sai da business para a infra. Versão em imagem: [`diagramas/DiagramaClasses-projeto-S4-business-infra.png`](diagramas/DiagramaClasses-projeto-S4-business-infra.png). Decisão em [ADR-0005](07-arquitetura/adr/0005-repository-e-abstract-factory.md).

```mermaid
classDiagram
    direction LR

    namespace business {
        class ControleCriarConta {
            +criarConta(usuario) int
        }
        class ControleUsuarios {
            +listar() vector~Usuario~
            +excluirConta(id) bool
        }
        class ControlePersonagem {
            +criar(personagem) int
            +editarFicha(id, ficha) void
            +excluir(id) bool
        }
        class ControleLogin {
            +autenticar(login, senha) Usuario
        }
        class ControleRelatorioAcessos {
            +calcularEstatisticas() EstatisticasAcesso
            +gerar(formato) RelatorioGerado
        }
        class Usuario {
            <<entidade>>
            -int id_
            -string login_
            -string senha_
            -Papel papel_
            +fazerLogin(login, senha) bool
        }
        class Personagem {
            <<entidade>>
            -int id_
            -int idDono_
            -Ficha ficha_
        }
        class RegistroAcesso {
            <<entidade>>
            -int id_
            -string login_
            -int idUsuario_
            -int64 dataHora_
            -bool sucesso_
        }
        class IUsuarioRepositorio {
            <<interface · Repository>>
            +adicionar(usuario) int
            +remover(id) bool
            +existe(id) bool
            +buscar(id) optional~Usuario~
            +buscarPorLogin(login) optional~Usuario~
            +listarTodos() vector~Usuario~
            +quantidade() size_t
        }
        class IPersonagemRepositorio {
            <<interface · Repository>>
            +adicionar(personagem) int
            +atualizar(personagem) bool
            +remover(id) bool
            +buscar(id) optional~Personagem~
            +listarTodos() vector~Personagem~
            +quantidade() size_t
        }
        class IAcessoRepositorio {
            <<interface · Repository>>
            +adicionar(registro) int
            +listarTodos() vector~RegistroAcesso~
            +listarPorLogin(login) vector~RegistroAcesso~
            +quantidade() size_t
        }
        class FabricaRepositorio {
            <<abstract · Abstract Factory>>
            +criarRepositorioUsuarios()* unique_ptr~IUsuarioRepositorio~
            +criarRepositorioPersonagens()* unique_ptr~IPersonagemRepositorio~
            +criarRepositorioAcessos()* unique_ptr~IAcessoRepositorio~
            +tipo()* TipoArmazenamento
            +criarRepositorios() Repositorios
        }
    }

    namespace infra {
        class FabricaMemoria {
            <<Abstract Factory: ConcreteFactory>>
        }
        class FabricaArquivoBinario {
            <<Abstract Factory: ConcreteFactory>>
            -string caminhoUsuarios_
            -string caminhoPersonagens_
            -string caminhoAcessos_
        }
        class EscolhaFabrica {
            <<utility>>
            +escolherFabrica(tipo)$ unique_ptr~FabricaRepositorio~
        }
        class RepositorioMemoria
        class RepositorioArquivoBinario {
            usuarios.dat
        }
        class RepositorioPersonagemMemoria
        class RepositorioPersonagemArquivoBinario {
            personagens.dat
        }
        class RepositorioAcessoMemoria
        class RepositorioAcessoArquivoBinario {
            acessos.dat
        }
        class ArquivoBinario {
            <<utility>>
            +carregar(caminho, ler)$ bool
            +gravar(caminho, escrever)$ void
        }
    }

    ControleCriarConta --> IUsuarioRepositorio
    ControleUsuarios --> IUsuarioRepositorio
    ControlePersonagem --> IPersonagemRepositorio
    ControlePersonagem --> IUsuarioRepositorio : verifica o dono
    ControleLogin --> IUsuarioRepositorio
    ControleLogin --> IAcessoRepositorio : registra
    ControleRelatorioAcessos --> IUsuarioRepositorio
    ControleRelatorioAcessos --> IAcessoRepositorio
    IUsuarioRepositorio ..> Usuario
    IPersonagemRepositorio ..> Personagem
    IAcessoRepositorio ..> RegistroAcesso
    Usuario "1" <-- "*" Personagem : idDono
    Usuario "0..1" <-- "*" RegistroAcesso : idUsuario
    FabricaRepositorio ..> IUsuarioRepositorio : cria
    FabricaRepositorio ..> IPersonagemRepositorio : cria
    FabricaRepositorio ..> IAcessoRepositorio : cria

    IUsuarioRepositorio <|.. RepositorioMemoria
    IUsuarioRepositorio <|.. RepositorioArquivoBinario
    IPersonagemRepositorio <|.. RepositorioPersonagemMemoria
    RepositorioPersonagemMemoria <|-- RepositorioPersonagemArquivoBinario
    IAcessoRepositorio <|.. RepositorioAcessoMemoria
    RepositorioAcessoMemoria <|-- RepositorioAcessoArquivoBinario
    FabricaRepositorio <|-- FabricaMemoria
    FabricaRepositorio <|-- FabricaArquivoBinario
    FabricaMemoria ..> RepositorioMemoria : cria
    FabricaMemoria ..> RepositorioPersonagemMemoria : cria
    FabricaMemoria ..> RepositorioAcessoMemoria : cria
    FabricaArquivoBinario ..> RepositorioArquivoBinario : cria
    FabricaArquivoBinario ..> RepositorioPersonagemArquivoBinario : cria
    FabricaArquivoBinario ..> RepositorioAcessoArquivoBinario : cria
    EscolhaFabrica ..> FabricaRepositorio : devolve
    RepositorioArquivoBinario ..> ArquivoBinario
    RepositorioPersonagemArquivoBinario ..> ArquivoBinario
    RepositorioAcessoArquivoBinario ..> ArquivoBinario
```

#### b) Fachada, Template Method e Adapter

A `ui` continua falando só com a fachada. Os relatórios de acesso usam Template Method na business ([ADR-0007](07-arquitetura/adr/0007-relatorios-template-method.md)). O log usa o Adapter: a business conhece só `ILogger`, e a biblioteca C fica atrás do `LogCAdapter` na infra ([ADR-0006](07-arquitetura/adr/0006-adapter-log.md)). Versão em imagem: [`diagramas/DiagramaClasses-projeto-S4-padroes.png`](diagramas/DiagramaClasses-projeto-S4-padroes.png).

```mermaid
classDiagram
    direction LR

    namespace ui {
        class MenuPrincipal {
            +executar() void
            -fazerLogin() bool
            -gerarRelatorioAcessos() bool
        }
    }

    namespace business {
        class FacadeSingletonController {
            <<Facade · Singleton>>
            -ILogger* logger_
            +getInstancia()$ FacadeSingletonController&
            +inicializar(usuarios, personagens, acessos) void
            +definirLogger(logger) void
            +fazerLogin(login, senha) Usuario
            +gerarRelatorioAcessos(formato) RelatorioGerado
            +criarConta(usuario) int
            +obterQuantidadeEntidades() size_t
        }
        class ControleLogin {
            +autenticar(login, senha) Usuario
        }
        class ControleRelatorioAcessos {
            +calcularEstatisticas() EstatisticasAcesso
            +gerar(formato) RelatorioGerado
        }
        class EstatisticasAcesso {
            <<struct>>
            +totalTentativas
            +acessosAceitos
            +tentativasRecusadas
            +porUsuario vector~EstatisticaUsuario~
            +taxaDeSucesso() double
            +usuarioMaisAtivo() optional
        }
        class GeradorRelatorioAcessos {
            <<abstract · Template Method>>
            +gerar(estatisticas) string
            +extensao()* string
            #iniciarDocumento(titulo)*
            #escreverTitulo(texto)*
            #escreverSubtitulo(texto)*
            #escreverParagrafo(texto)*
            #escreverTabela(cabecalho, linhas)*
            #finalizarDocumento()* string
            #textoRodape() string
        }
        class RelatorioHtml {
            <<ConcreteClass>>
        }
        class RelatorioPdf {
            <<ConcreteClass>>
            -paginar() vector~string~
        }
        class FormatoRelatorio {
            <<enumeration>>
            HTML
            PDF
        }
        class ILogger {
            <<interface · Adapter: Target>>
            +info(mensagem)*
            +aviso(mensagem)*
            +erro(mensagem)*
        }
        class LoggerNulo {
            <<Null Object>>
        }
    }

    namespace infra {
        class LogCAdapter {
            <<Adapter>>
            -FILE* arquivo_
            +info(mensagem)
            +aviso(mensagem)
            +erro(mensagem)
        }
        class log_c {
            <<Adaptee · biblioteca C rxi/log.c>>
            +log_log(nivel, arquivo, linha, fmt, ...)
            +log_add_callback(fn, udata, nivel)
            +log_set_quiet(ativo)
        }
    }

    MenuPrincipal --> FacadeSingletonController
    FacadeSingletonController *-- ControleLogin
    FacadeSingletonController *-- ControleRelatorioAcessos
    FacadeSingletonController --> ILogger
    ControleRelatorioAcessos ..> EstatisticasAcesso : calcula
    ControleRelatorioAcessos ..> GeradorRelatorioAcessos : usa
    ControleRelatorioAcessos ..> FormatoRelatorio
    GeradorRelatorioAcessos <|-- RelatorioHtml
    GeradorRelatorioAcessos <|-- RelatorioPdf
    GeradorRelatorioAcessos ..> EstatisticasAcesso
    ILogger <|.. LoggerNulo
    ILogger <|.. LogCAdapter
    LogCAdapter ..> log_c : traduz chamadas
```

### Sprint 3 (S3.1)

Nova entidade **Personagem** (Usuário 1 → * Personagem) com CRUD completo e a fachada única **FacadeSingletonController** (Facade + Singleton) para os controles, com `obterQuantidadeEntidades()`. Os IDs de usuário e de personagem são gerados pelos repositórios ([ADR-0003](07-arquitetura/adr/0003-id-automatico.md)). Para não repetir o diagrama da Sprint 2, as regras de login e senha aparecem só pela interface `IRegraValidacao`.

```mermaid
classDiagram
    direction LR

    namespace ui {
        class MenuPrincipal {
            -FacadeSingletonController& fachada_
            +escolherArmazenamento()$ optional~TipoArmazenamento~
            +executar() void
        }
        class MenuPersonagens {
            -FacadeSingletonController& fachada_
            +executar() bool
            -lerFicha()$ optional~Ficha~
        }
    }

    namespace business {
        class FacadeSingletonController {
            <<singleton>>
            -unique_ptr~ControleCriarConta~ controleCriarConta_
            -unique_ptr~ControleUsuarios~ controleUsuarios_
            -unique_ptr~ControlePersonagem~ controlePersonagem_
            -FacadeSingletonController()
            +getInstancia()$ FacadeSingletonController&
            +inicializar(usuarios, personagens) void
            +criarConta(usuario) int
            +listarUsuarios() vector~Usuario~
            +excluirUsuario(id) bool
            +criarPersonagem(personagem) int
            +editarPersonagem(id, ficha) void
            +excluirPersonagem(id) bool
            +buscarPersonagem(id) optional~Personagem~
            +listarPersonagens() vector~Personagem~
            +obterQuantidadeUsuarios() size_t
            +obterQuantidadePersonagens() size_t
            +obterQuantidadeEntidades() size_t
        }
        class ControleCriarConta {
            +criarConta(usuario) int
        }
        class ControleUsuarios {
            +listar() vector~Usuario~
            +excluirConta(id) bool
            +quantidade() size_t
        }
        class ControlePersonagem {
            -vector~IRegraFicha~ regrasFicha_
            +criar(personagem) int
            +editarFicha(id, ficha) void
            +excluir(id) bool
            +excluirDoDono(idDono) size_t
            +buscar(id) optional~Personagem~
            +listar() vector~Personagem~
            +quantidade() size_t
        }
        class Usuario {
            -int id_
            -string login_
            -string senha_
            -Papel papel_
            +comId(id) Usuario
        }
        class Personagem {
            -int id_
            -int idDono_
            -Ficha ficha_
            +comId(id) Personagem
            +comFicha(ficha) Personagem
            +getFicha() Ficha
        }
        class Ficha {
            <<struct>>
            +string nome
            +int nivel
            +int pontosDeVida
            +Atributos atributos
        }
        class Atributos {
            <<struct>>
            +int forca, destreza, constituicao
            +int inteligencia, sabedoria, carisma
        }
        class IUsuarioRepositorio {
            <<interface>>
            +adicionar(usuario) int
            +remover(id) bool
            +existe(id) bool
            +buscar(id) optional~Usuario~
            +listarTodos() vector~Usuario~
            +quantidade() size_t
        }
        class IPersonagemRepositorio {
            <<interface>>
            +adicionar(personagem) int
            +atualizar(personagem) bool
            +remover(id) bool
            +buscar(id) optional~Personagem~
            +listarTodos() vector~Personagem~
            +quantidade() size_t
        }
        class FabricaRepositorio {
            <<abstract, Abstract Factory>>
            +criarRepositorioUsuarios()* unique_ptr~IUsuarioRepositorio~
            +criarRepositorioPersonagens()* unique_ptr~IPersonagemRepositorio~
            +tipo()* TipoArmazenamento
            +criarRepositorios() Repositorios
        }
        class IRegraValidacao {
            <<interface>>
            +validar(usuario) void
        }
        class IRegraFicha {
            <<interface>>
            +validar(ficha) void
        }
        class NomePersonagemRegra
        class NivelRegra
        class PontosDeVidaRegra
        class AtributosRegra
    }

    namespace infra {
        class RepositorioMemoria
        class RepositorioArquivoBinario
        class RepositorioPersonagemMemoria {
            #Estado estado_
        }
        class RepositorioPersonagemArquivoBinario {
            -string caminho_
            -persistirOuDesfazer(anterior) void
        }
        class ArquivoBinario {
            <<utility>>
            +carregar(caminho, ler)$ bool
            +gravar(caminho, escrever)$ void
        }
        class FabricaMemoria {
            +criarRepositorioUsuarios() unique_ptr~IUsuarioRepositorio~
            +criarRepositorioPersonagens() unique_ptr~IPersonagemRepositorio~
            +tipo() TipoArmazenamento
        }
        class FabricaArquivoBinario {
            -string caminhoUsuarios_
            -string caminhoPersonagens_
            +criarRepositorioUsuarios() unique_ptr~IUsuarioRepositorio~
            +criarRepositorioPersonagens() unique_ptr~IPersonagemRepositorio~
            +tipo() TipoArmazenamento
        }
        class EscolhaFabrica {
            <<utility>>
            +escolherFabrica(tipo)$ unique_ptr~FabricaRepositorio~
        }
    }

    MenuPrincipal --> FacadeSingletonController
    MenuPersonagens --> FacadeSingletonController
    MenuPrincipal ..> MenuPersonagens : abre
    FacadeSingletonController *-- ControleCriarConta
    FacadeSingletonController *-- ControleUsuarios
    FacadeSingletonController *-- ControlePersonagem
    ControleCriarConta --> IUsuarioRepositorio
    ControleCriarConta o-- IRegraValidacao
    ControleUsuarios --> IUsuarioRepositorio
    ControlePersonagem --> IPersonagemRepositorio
    ControlePersonagem --> IUsuarioRepositorio : verifica o dono
    ControlePersonagem o-- IRegraFicha
    IRegraFicha <|.. NomePersonagemRegra
    IRegraFicha <|.. NivelRegra
    IRegraFicha <|.. PontosDeVidaRegra
    IRegraFicha <|.. AtributosRegra
    Usuario "1" <-- "*" Personagem : idDono
    Personagem *-- Ficha
    Ficha *-- Atributos
    IUsuarioRepositorio <|.. RepositorioMemoria
    IUsuarioRepositorio <|.. RepositorioArquivoBinario
    IPersonagemRepositorio <|.. RepositorioPersonagemMemoria
    RepositorioPersonagemMemoria <|-- RepositorioPersonagemArquivoBinario
    RepositorioArquivoBinario ..> ArquivoBinario
    RepositorioPersonagemArquivoBinario ..> ArquivoBinario
    FabricaRepositorio <|-- FabricaMemoria
    FabricaRepositorio <|-- FabricaArquivoBinario
    FabricaRepositorio ..> IUsuarioRepositorio : cria
    FabricaRepositorio ..> IPersonagemRepositorio : cria
    FabricaMemoria ..> RepositorioMemoria : cria
    FabricaMemoria ..> RepositorioPersonagemMemoria : cria
    FabricaArquivoBinario ..> RepositorioArquivoBinario : cria
    FabricaArquivoBinario ..> RepositorioPersonagemArquivoBinario : cria
    EscolhaFabrica ..> FabricaRepositorio : devolve
```

> Na S4 a fábrica ganhou `criarRepositorioAcessos()` e as funções livres antigas da `infra` foram removidas (ver diagrama da S4.1).

### Sprints 1 e 2 (S2.1)

Validação dos campos com exceções e dois mecanismos de armazenamento (memória e arquivo binário).

```mermaid
classDiagram
    direction LR

    namespace ui {
        class MenuPrincipal {
            -ControleCriarConta& controleCriarConta_
            -ControleUsuarios& controleUsuarios_
            +escolherArmazenamento()$ optional~TipoArmazenamento~
            +executar() void
            -cadastrarUsuario() bool
            -excluirUsuario() bool
            -listarUsuarios() void
        }
    }

    namespace business {
        class Usuario {
            -int id_
            -string login_
            -string senha_
            -Papel papel_
            +comId(id) Usuario
            +getId() int
            +getLogin() string
            +getSenha() string
            +getPapel() Papel
            +fazerLogin(login, senha) bool
        }
        class Papel {
            <<enumeration>>
            MESTRE
            JOGADOR
        }
        class TipoArmazenamento {
            <<enumeration>>
            MEMORIA
            ARQUIVO_BINARIO
        }
        class ControleCriarConta {
            -IUsuarioRepositorio& repositorio_
            -vector~IRegraValidacao~ regrasLogin_
            -vector~IRegraValidacao~ regrasSenha_
            +criarConta(usuario) int
            +validaLogin(usuario) void
            +validaSenha(usuario) void
        }
        class ControleUsuarios {
            -IUsuarioRepositorio& repositorio_
            +listar() vector~Usuario~
            +excluirConta(id) bool
        }
        class IUsuarioRepositorio {
            <<interface>>
            +adicionar(usuario) int
            +remover(id) bool
            +existe(id) bool
            +buscar(id) optional~Usuario~
            +listarTodos() vector~Usuario~
            +quantidade() size_t
        }
        class IRegraValidacao {
            <<interface>>
            +validar(usuario) void
        }
        class LoginVazioRegra
        class LoginLongoRegra {
            -size_t maximo_ = 12
        }
        class LoginComNumeroRegra
        class LoginUnicoRegra
        class SenhaTamanhoRegra {
            -size_t minimo_ = 8
            -size_t maximo_ = 128
        }
        class SenhaCaracteresRegra {
            -int minimoTipos_ = 3
        }
        class SenhaIgualUsuarioRegra
        class LoginInvalidoException
        class SenhaInvalidaException
        class FalhaArmazenamentoException
        class IdInvalidoException
    }

    namespace infra {
        class RepositorioMemoria {
            -map~int,Usuario~ usuarios_
        }
        class RepositorioArquivoBinario {
            -string caminho_
            -map~int,Usuario~ usuarios_
            -carregar() void
            -gravar() void
        }
        class FabricaRepositorio {
            <<utility>>
            +criarRepositorio(tipo, caminho)$ unique_ptr~IUsuarioRepositorio~
        }
    }

    MenuPrincipal --> ControleCriarConta
    MenuPrincipal --> ControleUsuarios
    MenuPrincipal ..> TipoArmazenamento : devolve a escolha
    FabricaRepositorio ..> TipoArmazenamento
    MenuPrincipal ..> LoginInvalidoException : trata
    MenuPrincipal ..> SenhaInvalidaException : trata
    MenuPrincipal ..> FalhaArmazenamentoException : trata
    ControleCriarConta --> IUsuarioRepositorio
    ControleCriarConta o-- IRegraValidacao
    ControleCriarConta ..> Usuario
    ControleUsuarios --> IUsuarioRepositorio
    Usuario --> Papel

    IRegraValidacao <|.. LoginVazioRegra
    IRegraValidacao <|.. LoginLongoRegra
    IRegraValidacao <|.. LoginComNumeroRegra
    IRegraValidacao <|.. LoginUnicoRegra
    IRegraValidacao <|.. SenhaTamanhoRegra
    IRegraValidacao <|.. SenhaCaracteresRegra
    IRegraValidacao <|.. SenhaIgualUsuarioRegra
    LoginUnicoRegra --> IUsuarioRepositorio

    LoginVazioRegra ..> LoginInvalidoException : lança
    LoginLongoRegra ..> LoginInvalidoException : lança
    LoginComNumeroRegra ..> LoginInvalidoException : lança
    LoginUnicoRegra ..> LoginInvalidoException : lança
    SenhaTamanhoRegra ..> SenhaInvalidaException : lança
    SenhaCaracteresRegra ..> SenhaInvalidaException : lança
    SenhaIgualUsuarioRegra ..> SenhaInvalidaException : lança

    IUsuarioRepositorio <|.. RepositorioMemoria
    IUsuarioRepositorio <|.. RepositorioArquivoBinario
    FabricaRepositorio ..> RepositorioMemoria : cria
    FabricaRepositorio ..> RepositorioArquivoBinario : cria
    RepositorioArquivoBinario ..> FalhaArmazenamentoException : converte falhas de E/S
```

Versão em imagem: [`diagramas/DiagramaClasses-projeto.png`](diagramas/DiagramaClasses-projeto.png).

### Hierarquia de exceções

Cada regra lança uma subclasse específica, e a interface trata pelas classes-base. Todas as exceções de negócio derivam de `std::runtime_error` (condição do ambiente ou dado do usuário, que pode ser contornada em tempo de execução), e não de `std::logic_error`, reservada a erros de programação. C++ não tem `IOException`: os erros de E/S do arquivo (`std::ios_base::failure`, arquivo truncado ou corrompido) são convertidos em `FalhaArmazenamentoException`.

```mermaid
classDiagram
    direction TB
    class runtime_error { <<std>> }
    runtime_error <|-- LoginInvalidoException
    runtime_error <|-- SenhaInvalidaException
    runtime_error <|-- FalhaArmazenamentoException
    runtime_error <|-- IdInvalidoException
    runtime_error <|-- PermissaoNegadaException
    runtime_error <|-- CampanhaInvalidaException
    runtime_error <|-- ParticipacaoInvalidaException
    CampanhaInvalidaException <|-- NomeCampanhaInvalidoException
    CampanhaInvalidaException <|-- NomeCampanhaEmUsoException
    CampanhaInvalidaException <|-- DescricaoCampanhaInvalidaException
    CampanhaInvalidaException <|-- LimiteJogadoresInvalidoException
    CampanhaInvalidaException <|-- LimiteMenorQueParticipantesException
    ParticipacaoInvalidaException <|-- CampanhaEncerradaException
    ParticipacaoInvalidaException <|-- CampanhaCheiaException
    ParticipacaoInvalidaException <|-- JogadorJaParticipaException
    runtime_error <|-- RolagemInvalidaException
    PermissaoNegadaException <|-- SemParticipacaoAtivaException
    RolagemInvalidaException <|-- ExpressaoRolagemInvalidaException
    RolagemInvalidaException <|-- QuantidadeDadosInvalidaException
    RolagemInvalidaException <|-- TipoDadoInvalidoException
    RolagemInvalidaException <|-- ModificadorRolagemInvalidoException
    RolagemInvalidaException <|-- MotivoRolagemInvalidoException
    runtime_error <|-- FichaInvalidaException
    FichaInvalidaException <|-- NomePersonagemInvalidoException
    FichaInvalidaException <|-- NivelInvalidoException
    FichaInvalidaException <|-- PontosDeVidaInvalidosException
    FichaInvalidaException <|-- AtributoInvalidoException
    LoginInvalidoException <|-- LoginVazioException
    LoginInvalidoException <|-- LoginLongoException
    LoginInvalidoException <|-- LoginComNumeroException
    LoginInvalidoException <|-- LoginEmUsoException
    SenhaInvalidaException <|-- SenhaTamanhoInvalidoException
    SenhaInvalidaException <|-- SenhaCaracteresInsuficientesException
    SenhaInvalidaException <|-- SenhaIgualUsuarioException
```

| Exceção | Regra (requisito) | Mensagem |
|---|---|---|
| LoginVazioException | RF02 | O login nao pode ser vazio. |
| LoginLongoException | RF02 | O login deve ter no maximo 12 caracteres. |
| LoginComNumeroException | RF02 | O login nao pode conter numeros. |
| LoginEmUsoException | RF01 | Login ja esta em uso. |
| SenhaTamanhoInvalidoException | RF03 | A senha deve ter entre 8 e 128 caracteres. |
| SenhaCaracteresInsuficientesException | RF03 | A senha deve conter ao menos 3 dos 4 tipos: maiusculas, minusculas, numeros e especiais. |
| SenhaIgualUsuarioException | RF03 | A senha nao pode ser igual ao login. |
| IdInvalidoException | RF08, RF10, RF16, RF18, RF20, RF21, RF22, RF24, RF25 | Nao existe usuario com esse ID para ser o dono. / Nao existe personagem com esse ID. / Nao existe usuario com esse ID para ser o mestre. / Nao existe campanha com esse ID. / Esse personagem nao participa da campanha. |
| NomePersonagemInvalidoException | RF08, RF10 | O nome do personagem deve ter de 1 a 30 caracteres. |
| NivelInvalidoException | RF08, RF10 | O nivel deve estar entre 1 e 20. |
| PontosDeVidaInvalidosException | RF08, RF10 | Os pontos de vida devem ser maiores que zero. |
| AtributoInvalidoException | RF08, RF10 | O atributo &lt;nome&gt; deve estar entre 1 e 30. |
| PermissaoNegadaException | RF16, RF18, RF19, RF20, RF21 | Apenas usuarios com papel Mestre podem criar campanhas. / Apenas o mestre da campanha pode editar a campanha. / Apenas o mestre da campanha pode excluir a campanha. / Apenas usuarios com papel Jogador podem entrar em campanhas. / O personagem nao pertence a esse jogador. / Apenas o dono do personagem ou o mestre da campanha pode tirar o personagem dela. |
| NomeCampanhaInvalidoException | RF16, RF18 | O nome da campanha deve ter de 1 a 40 caracteres. |
| NomeCampanhaEmUsoException | RF16, RF18 | O mestre ja tem uma campanha com esse nome. |
| DescricaoCampanhaInvalidaException | RF16, RF18 | A descricao da campanha deve ter no maximo 200 caracteres. |
| LimiteJogadoresInvalidoException | RF16, RF18 | O limite de jogadores deve estar entre 1 e 12. |
| LimiteMenorQueParticipantesException | RF18 | O limite de jogadores nao pode ser menor que o numero de jogadores na campanha. |
| CampanhaEncerradaException | RF20 | A campanha esta encerrada e nao aceita jogadores. |
| CampanhaCheiaException | RF20 | A campanha ja atingiu o limite de jogadores. |
| JogadorJaParticipaException | RF20 | Este jogador ja participa da campanha. |
| SemParticipacaoAtivaException (é uma PermissaoNegadaException) | RF22, RF24, RF25 | Apenas o mestre da campanha ou um jogador com participacao ativa pode usar as rolagens dela. |
| ExpressaoRolagemInvalidaException | RF23 | Expressao invalida. Use NdX+M, por exemplo 2d6+3. |
| QuantidadeDadosInvalidaException | RF23 | A quantidade de dados deve estar entre 1 e 20. |
| TipoDadoInvalidoException | RF23 | O dado deve ser D4, D6, D8, D10, D12, D20 ou D100. |
| ModificadorRolagemInvalidoException | RF23 | O modificador deve estar entre -100 e +100. |
| MotivoRolagemInvalidoException | RF23 | O motivo da rolagem deve ter no maximo 100 caracteres. |
| FalhaArmazenamentoException | NF-CON-01, NF-CON-02 | Descreve a falha do arquivo, sem dados do usuário |

### Formato dos arquivos binários

Inteiros de tamanho fixo, little-endian (NF-POR-02): `int32` próximo ID a ser atribuído (ADR-0003), `uint32` quantidade de usuários; para cada usuário, `int32` ID, `uint32` tamanho + bytes do login, `uint32` tamanho + bytes da senha, `uint8` papel (1 = Mestre, 2 = Jogador). 

`personagens.dat`: `int32` próximo ID, `uint32` quantidade; para cada personagem, `int32` ID, `int32` ID do dono, `uint32` tamanho + bytes do nome, e oito `int32`: nível, pontos de vida, Força, Destreza, Constituição, Inteligência, Sabedoria e Carisma.

`acessos.dat` (S4): `int32` próximo ID, `uint32` quantidade; para cada registro, `int32` ID, `uint32` tamanho + bytes do login, `int32` ID do usuário (0 se o login não existe), `int64` data e hora em segundos desde 1970 (UTC) e `uint8` resultado (1 = aceito, 0 = recusado).

`campanhas.dat` (S6): `int32` próximo ID, `uint32` quantidade; para cada campanha, `int32` ID, `int32` ID do mestre, `uint32` tamanho + bytes do nome, `uint32` tamanho + bytes da descrição, `int32` limite de jogadores, `uint8` status (1 = ativa, 2 = encerrada) e `uint32` quantidade de participações; para cada participação, `int32` ID do personagem, `int32` ID do jogador, `int64` data de entrada em segundos desde 1970 (UTC) e `uint8` status (1 = ativa, 2 = saiu). Status desconhecido, ID repetido ou arquivo truncado lançam `FalhaArmazenamentoException`.

`rolagens.dat` (S6): `int32` próximo ID, `uint32` quantidade; para cada rolagem, `int32` ID, `int32` ID da campanha, `int32` ID do usuário autor, `int32` ID do personagem (0 se foi o mestre), `int32` quantidade de dados, `int32` faces, `int32` modificador, `uint32` quantidade de resultados seguida de um `int32` por resultado, `int64` data e hora em segundos desde 1970 (UTC) e `uint32` tamanho + bytes do motivo. Quantidade de resultados diferente da de dados, resultado fora de 1 a faces, ID repetido ou arquivo truncado lançam `FalhaArmazenamentoException`.

Nos cinco arquivos, a gravação é feita num arquivo temporário (`.tmp`) que depois substitui o original; se falhar, a alteração é desfeita também em memória. A leitura e a gravação ficam no módulo `infra/ArquivoBinario`, usado pelos cinco repositórios em arquivo.

## 3. Princípios SOLID aplicados

| Princípio | Onde aparece |
|---|---|
| **S** Responsabilidade única | Um controle por grupo de casos de uso (`ControleCriarConta` UC01, `ControleUsuarios` UC03/UC04, `ControlePersonagem` UC07/UC12–UC14, `ControleCampanha` UC05/UC09/UC18–UC21); a fachada só monta o comando do caso de uso e o entrega ao invocador, e cada caso de uso é um comando (a coordenação entre controles fica no comando); cada regra de validação é uma classe; a E/S binária fica em `ArquivoBinario`; a leitura do teclado fica em `ui/Console`; calcular estatísticas (`ControleRelatorioAcessos`) é separado de formatar o relatório (`GeradorRelatorioAcessos`); guardar a ficha anterior (`MementoPersonagem`) é separado de decidir quando guardá-la e descartá-la (`HistoricoEdicaoPersonagem`) |
| **O** Aberto/fechado | Nova regra = nova classe que implementa `IRegraValidacao`, `IRegraFicha` ou `IRegraCampanha`; novo armazenamento = nova subclasse de `FabricaRepositorio`; novo formato de relatório = nova subclasse de `GeradorRelatorioAcessos`; nova biblioteca de log = novo adaptador de `ILogger`; novo caso de uso = novo comando, sem alterar os existentes, como o desfazer da S5.2 (NF-MAN-01, NF-MAN-02); entidade nova que depende de outra = novo observador de `IObservadorExclusao` inscrito na fachada, sem alterar os comandos de exclusão (S6.3); checagem nova de campanha = novo elo de `ChecagemCampanha` e uma linha em `CadeiasChecagem`; outra regra de acesso ao escudo = outro proxy de `IEscudoMestre`, sem mexer no escudo real |
| **L** Substituição de Liskov | Os repositórios em memória e em arquivo cumprem o mesmo contrato; `RepositorioPersonagemArquivoBinario` e `RepositorioCampanhaArquivoBinario` estendem a versão em memória sem mudar o comportamento esperado, só acrescentando a gravação |
| **I** Segregação de interfaces | `IRegraValidacao`, `IRegraFicha` e `IRegraCampanha` têm um único método; a regra de ficha não depende de `Usuario`; um repositório por entidade (`ICampanhaRepositorio` guarda a campanha e suas participações), e `IAcessoRepositorio` só tem as operações que o histórico precisa (sem alterar nem remover) |
| **D** Inversão de dependência | Os controles dependem das interfaces de repositório, recebidas no construtor; a `ui` depende da fachada recebida no construtor; a fachada e os comandos dependem de `ILogger`, não da biblioteca de log, e os comandos recebem os controles por referência; só `main.cpp` conhece as classes concretas de `infra` |

## 4. Padrões de projeto utilizados

| Padrão | Sprint | Classes participantes (papel no padrão) | Problema que resolve no projeto | ADR |
|---|---|---|---|---|
| Strategy (regras de validação) | S2, S3, S6 | IRegraValidacao, IRegraFicha, IRegraCampanha e IRegraRolagem (estratégias), regras de login, senha, ficha, campanha e rolagem (estratégias concretas), ControleCriarConta, ControlePersonagem, ControleCampanha e ControleRolagem (contextos) | Acrescentar regras sem alterar as existentes (NF-MAN-02) | — |
| Injeção de dependência | S2 | ControleCriarConta recebe IUsuarioRepositorio no construtor | Trocar o armazenamento sem alterar o controle (NF-MAN-01) | [ADR-0001](07-arquitetura/adr/0001-persistencia-substituivel.md) |
| Singleton | S3 | FacadeSingletonController (construtor privado, `getInstancia()` com `static` local, cópia proibida) | Uma única fachada para toda a aplicação, inicializada uma vez em `main.cpp` | [ADR-0004](07-arquitetura/adr/0004-fachada-singleton.md) |
| Facade | S3 | FacadeSingletonController (fachada); ControleCriarConta, ControleUsuarios, ControlePersonagem, ControleCampanha, ControleRolagem (subsistema); MenuPrincipal, MenuPersonagens, MenuCampanhas, MenuRolagens (clientes) | A `ui` usa um único ponto de entrada; operações entre entidades (exclusão em cascata, contagem de entidades) ficam no negócio; desde a S5 a fachada delega cada caso de uso a um comando | [ADR-0004](07-arquitetura/adr/0004-fachada-singleton.md) |
| Repository | S4, S6 | Interfaces IUsuarioRepositorio, IPersonagemRepositorio, IAcessoRepositorio, ICampanhaRepositorio e IRolagemRepositorio na business (só tipos do domínio); implementações em memória e em arquivo binário na infra | A business trata os dados como uma coleção em memória, sem saber onde ficam; regras de negócio ficam nos controles; os testes usam a versão em memória | [ADR-0005](07-arquitetura/adr/0005-repository-e-abstract-factory.md) |
| Abstract Factory | S4, S6 | FabricaRepositorio (fábrica abstrata, na business; declara as operações de criação `criarRepositorioUsuarios()`, `criarRepositorioPersonagens()`, `criarRepositorioAcessos()` e `criarRepositorioCampanhas()` e `criarRepositorioRolagens()`), FabricaMemoria e FabricaArquivoBinario (fábricas concretas, na infra, criam a família completa de um mecanismo), IUsuarioRepositorio, IPersonagemRepositorio, IAcessoRepositorio e ICampanhaRepositorio e IRolagemRepositorio (produtos), `escolherFabrica()` (seleciona a fábrica concreta a partir de TipoArmazenamento) | Escolher o tipo de repositório (RF05) sem `if` espalhado e sem que a business conheça classes da infra; novo mecanismo = nova subclasse (NF-MAN-01) | [ADR-0005](07-arquitetura/adr/0005-repository-e-abstract-factory.md) |
| Adapter | S4 | ILogger (Target, na business), LogCAdapter (Adapter, na infra), biblioteca rxi/log.c em `infra/externo/logc` (Adaptee); LoggerNulo (Null Object) quando não há log | Registrar eventos em `rpg.log` com uma biblioteca C pronta sem que a business dependa dela; trocar de biblioteca = novo adaptador | [ADR-0006](07-arquitetura/adr/0006-adapter-log.md) |
| Template Method | S4 | GeradorRelatorioAcessos (classe abstrata; `gerar()` é o método-template, não virtual), RelatorioHtml e RelatorioPdf (subclasses concretas), `textoRodape()` (gancho) | Gerar o relatório de acessos em HTML e PDF com as mesmas seções, na mesma ordem; formato novo = nova subclasse | [ADR-0007](07-arquitetura/adr/0007-relatorios-template-method.md) |
| Null Object | S4 | LoggerNulo (implementa ILogger sem fazer nada) | A fachada funciona sem logger definido (testes) sem espalhar `if (logger != nullptr)` | [ADR-0006](07-arquitetura/adr/0006-adapter-log.md) |
| Command | S5, S6 | IComando (Command), ComandoComResultado e os 22 comandos de `business/command` (12 até a S5, 7 de campanha e 3 de rolagem na S6), como CriarContaComando, FazerLoginComando e EntrarNaCampanhaComando (ConcreteCommand), InvocadorComandos (Invoker), ControleCriarConta, ControleLogin, ControleUsuarios, ControlePersonagem, ControleCampanha, ControleRolagem e ControleRelatorioAcessos (Receiver), FacadeSingletonController (Client) | Tirar da fachada a lógica, o log e o tratamento de falha de cada caso de uso: ela só monta o comando e o invocador o executa; caso de uso novo = comando novo, como o `DesfazerEdicaoPersonagemComando` do desfazer (S5.2) | [ADR-0008](07-arquitetura/adr/0008-fachada-command.md) |
| Memento | S5 | Personagem (Originator: `criarMemento()` e `restaurar()`), MementoPersonagem (Memento, estado privado lido só pelo Personagem), HistoricoEdicaoPersonagem (Caretaker, guarda só a última edição); EditarPersonagemComando guarda o memento e DesfazerEdicaoPersonagemComando o usa | Desfazer a última edição da ficha (RF15) sem que a fachada, os comandos ou a `ui` conheçam o estado guardado, e sem mudar o repositório | [ADR-0009](07-arquitetura/adr/0009-memento-desfazer-edicao.md) |
| Observer | S6 | IObservadorExclusao (Observer), PublicadorExclusoes (Subject), ControlePersonagem, ControleCampanha e ControleRolagem (ConcreteObserver), ControleUsuarios, ControlePersonagem e ControleCampanha (avisam antes de remover), FacadeSingletonController (cria o publicador e inscreve os observadores) | Exclusões em cascata (usuário → personagens, campanhas, rolagens; personagem → participações; campanha → rolagens) sem que os comandos de exclusão conheçam os outros controles; entidade dependente nova = nova inscrição (NF-CON-01, NF-MAN-01) | [ADR-0012](07-arquitetura/adr/0012-observer-exclusoes-em-cascata.md) |
| Chain of Responsibility | S6 | ChecagemCampanha (Handler, `verificar()` não virtual repassa ao próximo), PedidoCampanha (Request), CampanhaExisteChecagem, UsuarioExisteChecagem, PapelExigidoChecagem, PersonagemExisteChecagem, PersonagemDoUsuarioChecagem, CampanhaAtivaChecagem, AindaNaoParticipaChecagem, CampanhaComVagaChecagem, MestreDaCampanhaChecagem e MestreOuParticipanteChecagem (ConcreteHandler), CadeiasChecagem (monta as cadeias), ControleCampanha e ControleRolagem (Client) | Tirar dos controles a sequência repetida de `if`s de entrar, rolar e agir como mestre; checagem nova = novo elo, sem mexer nos métodos dos controles (NF-MAN-02) | [ADR-0013](07-arquitetura/adr/0013-chain-of-responsibility-checagens.md) |
| Proxy (de proteção) | S6 | IEscudoMestre (Subject), EscudoMestre (RealSubject), EscudoMestreProtegido (Proxy; confere o mestre com a cadeia `mestreDaCampanha`), AbrirEscudoMestreComando (Client), FacadeSingletonController (cria os dois e entrega só o proxy) | Só o mestre da campanha abre o Escudo do Mestre (RF26), sem misturar a regra de acesso com a montagem da visão; quem não é o mestre é recusado antes de qualquer ficha ser lida | [ADR-0014](07-arquitetura/adr/0014-proxy-escudo-do-mestre.md) |

## 5. Rastreabilidade requisito → código → teste

Testes em `test/testes.cpp`, `test/testes_personagem.cpp`, `test/testes_fachada.cpp`, `test/testes_fabrica.cpp`, `test/testes_acesso.cpp`, `test/testes_login.cpp`, `test/testes_log.cpp`, `test/testes_relatorio.cpp`, `test/testes_comando.cpp`, `test/testes_memento.cpp`, `test/testes_desfazer.cpp`, `test/testes_campanha.cpp`, `test/testes_rolagem.cpp`, `test/testes_observer.cpp`, `test/testes_cadeia.cpp` e `test/testes_escudo.cpp` (`cd src && make test`).

| Requisito | Classes | Testes | Situação |
|---|---|---|---|
| RF01 Cadastrar usuário | ControleCriarConta, LoginUnicoRegra, IUsuarioRepositorio (ID automático) | deve_recusar_login_ja_existente, deve_gerar_ids_sequenciais_a_partir_de_1, deve_ignorar_id_informado_no_cadastro, nao_deve_reaproveitar_id_de_usuario_excluido, repositorio_binario_deve_persistir_entre_instancias | Implementado |
| RF02 Regras de login | LoginVazioRegra, LoginLongoRegra, LoginComNumeroRegra | deve_recusar_login_vazio, deve_recusar_login_so_com_espacos, deve_recusar_login_com_13_caracteres, deve_aceitar_login_com_12_caracteres, deve_recusar_login_com_numeros | Implementado |
| RF03 Regras de senha | SenhaTamanhoRegra, SenhaCaracteresRegra, SenhaIgualUsuarioRegra | deve_recusar_senha_com_menos_de_8_caracteres, deve_recusar_senha_com_mais_de_128_caracteres, deve_recusar_senha_com_apenas_2_tipos_de_caractere, deve_aceitar_senha_com_3_tipos_de_caractere, deve_recusar_senha_igual_ao_login | Implementado |
| RF04 Listar usuários | ControleUsuarios, MenuPrincipal | listar_deve_retornar_os_usuarios_cadastrados, listar_sem_usuarios_deve_retornar_vazio | Implementado |
| RF05 Escolher o armazenamento | MenuPrincipal, FabricaRepositorio, FabricaMemoria, FabricaArquivoBinario, EscolhaFabrica, repositórios em memória e em arquivo | escolher_fabrica_deve_devolver_a_fabrica_do_tipo_pedido, fabrica_memoria_deve_criar_repositorios_vazios, fabrica_memoria_deve_criar_repositorios_independentes, fabrica_arquivo_deve_criar_repositorios_que_persistem, fabrica_arquivo_deve_lancar_falha_com_arquivo_corrompido, repositorio_memoria_deve_comecar_vazio, repositorio_binario_deve_persistir_entre_instancias, repositorio_personagem_binario_deve_persistir_entre_instancias, repositorio_acesso_binario_deve_persistir_entre_instancias, fabrica_memoria_deve_criar_repositorio_de_campanhas_vazio_e_independente, fabrica_arquivo_deve_criar_repositorio_de_campanhas_que_persiste, repositorio_campanha_binario_deve_persistir_entre_instancias, campanhas_devem_sobreviver_ao_reinicio_com_arquivo_binario | Implementado |
| RF06 Excluir usuário | ControleUsuarios, ExcluirUsuarioComando, FacadeSingletonController | deve_excluir_usuario_existente, excluir_id_inexistente_deve_retornar_falso, excluir_usuario_deve_excluir_os_personagens_dele, comando_de_exclusao_deve_excluir_o_usuario_e_os_personagens_dele, excluir_usuario_mestre_deve_excluir_as_campanhas_dele, excluir_usuario_jogador_deve_tirar_os_personagens_dele_das_campanhas | Implementado |
| RF08 Criar personagem | ControlePersonagem, regras de ficha, IPersonagemRepositorio | deve_criar_personagem_com_id_automatico, deve_recusar_personagem_de_usuario_inexistente, deve_recusar_personagem_com_ficha_invalida, deve_recusar_nome_de_personagem_vazio, deve_recusar_nome_de_personagem_com_31_caracteres, deve_recusar_nivel_fora_de_1_a_20, deve_recusar_pontos_de_vida_zerados, deve_recusar_atributo_fora_de_1_a_30 | Implementado |
| RF09 Listar personagens | ControlePersonagem, MenuPersonagens, calcularModificador | modificador_deve_arredondar_para_baixo, repositorio_personagem_memoria_deve_fazer_crud | Implementado |
| RF10 Editar ficha | ControlePersonagem, Personagem::comFicha | deve_editar_ficha_mantendo_o_dono, deve_recusar_edicao_com_ficha_invalida_sem_alterar, editar_personagem_inexistente_deve_lancar_id_invalido, editar_ficha_deve_manter_id_e_dono | Implementado |
| RF11 Excluir personagem | ControlePersonagem, ExcluirPersonagemComando, ControleCampanha::removerPersonagem | deve_excluir_personagem, excluir_personagem_deve_tirar_a_participacao_dele_da_campanha, excluir_personagem_inexistente_nao_deve_alterar_campanhas, excluir_personagem_ou_sair_da_campanha_deve_manter_o_historico | Implementado |
| RF15 Desfazer a última edição da ficha | Personagem (Originator), MementoPersonagem, HistoricoEdicaoPersonagem, ControlePersonagem::restaurar, EditarPersonagemComando, DesfazerEdicaoPersonagemComando, FacadeSingletonController::desfazerUltimaEdicao, MenuPersonagens | restaurar_deve_voltar_a_ficha_do_memento_mantendo_id_e_dono, memento_nao_deve_mudar_quando_o_personagem_e_editado, restaurar_memento_de_outro_personagem_deve_lancar_id_invalido, historico_deve_guardar_apenas_a_ultima_edicao, editar_ficha_deve_devolver_o_memento_do_estado_anterior, restaurar_personagem_excluido_deve_retornar_vazio, restaurar_deve_persistir_no_arquivo_binario, comando_de_edicao_deve_guardar_o_memento_do_estado_anterior, edicao_recusada_nao_deve_guardar_memento, fachada_deve_desfazer_a_ultima_edicao_da_ficha, fachada_deve_desfazer_apenas_a_ultima_edicao, desfazer_sem_edicao_deve_retornar_vazio, edicao_recusada_nao_deve_substituir_a_ultima_edicao, desfazer_apos_excluir_o_personagem_nao_deve_recria_lo, falha_ao_desfazer_deve_manter_a_edicao_para_nova_tentativa, inicializar_deve_esquecer_a_ultima_edicao | Implementado |
| RF12 Quantidade de entidades | FacadeSingletonController::obterQuantidadeEntidades, ContarEntidadesComando | fachada_deve_contar_entidades_cadastradas, fachada_deve_ser_instancia_unica, fachada_deve_contar_campanhas_nas_entidades_cadastradas, fachada_deve_contar_rolagens_nas_entidades_cadastradas | Implementado |
| RF16 Criar campanha | Campanha, DadosCampanha, ControleCampanha::criar, regras de campanha, ICampanhaRepositorio, CriarCampanhaComando, MenuCampanhas | mestre_deve_criar_campanha_com_id_automatico, jogador_nao_deve_criar_campanha, deve_recusar_campanha_de_mestre_inexistente, deve_recusar_campanha_com_dados_invalidos_sem_guardar, mestres_diferentes_podem_ter_campanhas_com_o_mesmo_nome, campanha_nova_deve_ignorar_status_e_participacoes_informados, deve_recusar_nome_de_campanha_vazio, deve_recusar_nome_de_campanha_com_41_caracteres, deve_recusar_descricao_de_campanha_com_201_caracteres, deve_recusar_limite_de_jogadores_fora_de_1_a_12, deve_recusar_nome_repetido_do_mesmo_mestre, falha_ao_gravar_campanha_nova_deve_ser_registrada | Implementado |
| RF17 Listar campanhas | ControleCampanha::listar, ListarCampanhasComando, MenuCampanhas | deve_listar_campanhas_em_ordem_de_id, repositorio_campanha_deve_listar_em_ordem_de_id_e_por_mestre, buscar_campanha_inexistente_deve_retornar_vazio | Implementado |
| RF18 Editar campanha | ControleCampanha::editar, Campanha::comDados, LimiteNaoMenorQueParticipantesRegra, EditarCampanhaComando | mestre_deve_editar_campanha_mantendo_mestre_e_participantes, editar_campanha_deve_permitir_manter_o_proprio_nome, outro_mestre_nao_deve_editar_campanha, jogador_nao_deve_editar_nem_excluir_campanha, editar_campanha_inexistente_deve_lancar_id_invalido, editar_campanha_com_dados_invalidos_nao_deve_alterar, editar_nao_deve_baixar_o_limite_abaixo_dos_jogadores_ativos, deve_recusar_limite_menor_que_os_jogadores_ativos | Implementado |
| RF19 Excluir campanha | ControleCampanha::excluir, ExcluirCampanhaComando | mestre_deve_excluir_a_propria_campanha, excluir_campanha_inexistente_deve_retornar_falso, outro_mestre_nao_deve_excluir_campanha, excluir_campanha_deve_apagar_o_historico_dela_e_preservar_o_das_outras, excluir_campanha_recusada_ou_inexistente_nao_deve_apagar_rolagens | Implementado |
| RF20 Entrar em campanha com um personagem | ControleCampanha::entrar, Participacao, EntrarNaCampanhaComando | jogador_deve_entrar_na_campanha_com_o_seu_personagem, mestre_nao_deve_entrar_na_campanha_como_jogador, jogador_nao_deve_entrar_com_personagem_de_outro_jogador, entrar_com_ids_inexistentes_deve_lancar_id_invalido, campanha_encerrada_nao_deve_aceitar_jogadores, campanha_cheia_nao_deve_aceitar_outro_jogador, jogador_nao_deve_participar_duas_vezes_da_mesma_campanha, mesmo_personagem_pode_estar_em_campanhas_diferentes, comando_de_entrar_recusado_deve_propagar_a_excecao_e_registrar_aviso, falha_ao_gravar_entrada_deve_ser_registrada_e_nao_alterar_a_campanha, jogador_que_voltou_para_a_campanha_deve_voltar_a_rolar, participacao_deve_ficar_ativa_e_ser_encerrada_por_copia, campanha_deve_achar_a_participacao_ativa_do_jogador_e_do_personagem | Implementado |
| RF21 Sair da campanha | ControleCampanha::sair, Campanha::comSaidaDoPersonagem, SairDaCampanhaComando | jogador_deve_sair_da_campanha_liberando_a_vaga_e_mantendo_o_historico, jogador_que_saiu_deve_poder_entrar_de_novo, mestre_deve_poder_tirar_um_jogador_da_campanha, outro_usuario_nao_deve_tirar_um_jogador_da_campanha, sair_sem_participacao_ativa_deve_lancar_id_invalido, jogador_que_saiu_da_campanha_nao_deve_mais_rolar, jogador_expulso_pelo_mestre_nao_deve_mais_rolar, excluir_personagem_ou_sair_da_campanha_deve_manter_o_historico | Implementado |
| RF22 Fazer rolagem | Rolagem, ControleRolagem::rolar, ISorteador, IRolagemRepositorio, RealizarRolagemComando, MenuRolagens | mestre_deve_rolar_dados_na_propria_campanha_sem_personagem, jogador_participante_deve_rolar_com_o_personagem_dele, rolagem_deve_sortear_cada_dado_entre_1_e_as_faces, rolagem_com_modificador_negativo_deve_subtrair_do_total, rolagens_devem_receber_ids_automaticos_sem_reaproveitamento, usuario_sem_participacao_nao_deve_rolar_na_campanha, outro_mestre_nao_deve_rolar_na_campanha_alheia, rolagem_com_campanha_ou_usuario_inexistente_deve_lancar_id_invalido, falha_ao_gravar_rolagem_deve_ser_registrada_e_nao_guardar, rolagem_deve_somar_os_dados_e_o_modificador, rolagem_pode_ter_total_negativo_e_a_do_mestre_nao_tem_personagem, rolagem_com_id_deve_ser_uma_copia, sorteador_padrao_deve_ficar_dentro_dos_limites_e_usar_todas_as_faces, sorteador_padrao_com_a_mesma_semente_deve_repetir_a_sequencia, sorteador_padrao_sem_semente_deve_sortear_dentro_dos_limites, repositorio_rolagem_memoria_deve_atribuir_ids_e_listar_por_campanha, repositorio_rolagem_deve_remover_por_campanha_e_por_usuario_sem_reaproveitar_ids, repositorio_rolagem_binario_deve_persistir_entre_instancias, arquivo_de_rolagens_corrompido_deve_lancar_falha_armazenamento, arquivo_de_rolagens_com_resultado_fora_das_faces_deve_lancar_falha_armazenamento, repositorio_rolagem_binario_deve_desfazer_a_alteracao_quando_a_gravacao_falha, fabrica_memoria_deve_criar_repositorio_de_rolagens_vazio_e_independente, fabrica_arquivo_deve_criar_repositorio_de_rolagens_que_persiste, rolagens_devem_sobreviver_ao_reinicio_com_arquivo_binario, comando_de_rolagem_deve_guardar_o_resultado_depois_de_executado, fachada_deve_registrar_no_log_a_rolagem_realizada, fachada_deve_registrar_aviso_quando_a_rolagem_e_recusada, excluir_usuario_jogador_deve_apagar_as_rolagens_que_ele_fez, excluir_usuario_mestre_deve_apagar_as_rolagens_das_campanhas_dele | Implementado |
| RF23 Validar a expressão e os limites da rolagem | analisarExpressao, formatarExpressao, TipoDado, IRegraRolagem e as regras de rolagem | deve_ler_expressoes_de_dados_validas, deve_recusar_expressoes_de_dados_mal_formadas, expressao_com_numeros_gigantes_deve_ser_lida_e_recusada_pelas_regras, deve_escrever_os_dados_como_expressao, tipos_de_dado_validos_sao_d4_d6_d8_d10_d12_d20_e_d100, deve_aceitar_pedido_de_rolagem_valido, deve_recusar_quantidade_de_dados_fora_de_1_a_20, deve_recusar_dado_que_nao_e_do_sistema, deve_recusar_modificador_fora_de_menos_100_a_mais_100, deve_recusar_motivo_com_101_caracteres, mensagens_das_regras_de_rolagem_devem_dizer_a_regra_violada, rolagem_com_expressao_ou_limites_invalidos_nao_deve_sortear_nem_guardar | Implementado |
| RF24 Listar rolagens da campanha | ControleRolagem::listarDaCampanha, ListarRolagensComando, MenuRolagens | mestre_e_participante_devem_ver_o_historico_da_campanha_em_ordem, historico_deve_listar_so_as_rolagens_da_campanha_pedida, historico_de_campanha_sem_rolagens_deve_vir_vazio, quem_nao_participa_nao_deve_ver_o_historico, historico_com_campanha_ou_usuario_inexistente_deve_lancar_id_invalido, jogador_que_saiu_nao_deve_ver_o_historico_e_ao_voltar_ve_o_historico_antigo | Implementado |
| RF25 Consultar rolagem | ControleRolagem::buscar, BuscarRolagemComando, MenuRolagens | deve_consultar_uma_rolagem_por_id_com_visibilidade_para_o_grupo, consultar_rolagem_inexistente_deve_retornar_vazio, quem_nao_participa_nao_deve_consultar_rolagem_da_campanha | Implementado |
| RF26 Abrir o escudo do mestre | IEscudoMestre, EscudoMestre, EscudoMestreProtegido, VisaoEscudo, AbrirEscudoMestreComando, FacadeSingletonController::abrirEscudoMestre, MenuCampanhas (ADR-0014) | proxy_deve_repassar_ao_escudo_real_quando_quem_pede_e_o_mestre, proxy_deve_recusar_quem_nao_e_o_mestre_sem_abrir_o_escudo_real, proxy_com_campanha_inexistente_deve_lancar_id_invalido_sem_abrir_o_real, comando_deve_usar_o_escudo_pela_interface, escudo_deve_mostrar_a_ficha_completa_dos_participantes_ativos, escudo_deve_contar_as_rolagens_de_cada_jogador_e_o_total, escudo_de_campanha_sem_jogadores_deve_vir_sem_fichas, jogador_participante_nao_deve_abrir_o_escudo, outro_mestre_e_jogador_de_fora_nao_devem_abrir_o_escudo, escudo_de_campanha_inexistente_deve_lancar_id_invalido, fachada_deve_registrar_no_log_o_escudo_aberto_e_o_recusado | Implementado |
| RF07 Autenticar | ControleLogin, IUsuarioRepositorio::buscarPorLogin, Usuario::fazerLogin, MenuPrincipal | deve_autenticar_com_login_e_senha_corretos, deve_recusar_senha_incorreta_sem_indicar_o_campo, deve_recusar_login_inexistente_com_a_mesma_mensagem | Parcial: autentica e informa o papel; menus por papel ficam para quando houver funções exclusivas |
| RF13 Registrar acessos | RegistroAcesso, ControleLogin, IAcessoRepositorio e repositórios de acesso | login_aceito_deve_ser_registrado_como_sucesso, login_recusado_deve_ser_registrado_como_falha, fachada_deve_fazer_login_e_registrar_o_acesso, repositorio_acesso_memoria_deve_atribuir_ids_em_sequencia, repositorio_acesso_deve_listar_por_login, repositorio_acesso_binario_deve_persistir_entre_instancias, arquivo_de_acessos_corrompido_deve_lancar_falha_armazenamento | Implementado |
| RF14 Relatório de acessos | ControleRelatorioAcessos, EstatisticasAcesso, GeradorRelatorioAcessos, RelatorioHtml, RelatorioPdf, MenuPrincipal | estatisticas_devem_contar_tentativas_aceitas_e_recusadas, estatisticas_devem_listar_todos_os_usuarios_com_seus_acessos, estatisticas_sem_acessos_devem_ficar_zeradas, template_method_deve_chamar_os_passos_sempre_na_mesma_ordem, relatorio_html_deve_conter_resumo_e_tabela_por_usuario, relatorio_html_deve_escapar_caracteres_especiais, relatorio_pdf_deve_ser_um_pdf_valido_com_os_dados, relatorio_pdf_com_muitos_usuarios_deve_quebrar_em_paginas, fachada_deve_gerar_relatorio_no_formato_pedido | Implementado |
| NF-SEG-01 Senha nunca exibida | MenuPrincipal, Excecoes.h, CriarContaComando e FazerLoginComando (log) | mensagens_de_erro_nao_devem_conter_a_senha, fachada_deve_registrar_login_aceito_e_recusado_sem_a_senha | Implementado |
| NF-SEG-02 Falha de login sem pista | CredenciaisInvalidasException, ControleLogin | deve_recusar_senha_incorreta_sem_indicar_o_campo, deve_recusar_login_inexistente_com_a_mesma_mensagem | Implementado |
| NF-MAN-01, NF-MAN-02 | IUsuarioRepositorio, IRegraValidacao, ICampanhaRepositorio, IRegraCampanha, IRolagemRepositorio, IRegraRolagem, ISorteador | — (verificado por revisão do projeto) | Implementado |
| S5.1 Fachada com Command | IComando, ComandoComResultado, InvocadorComandos, os comandos de `business/command`, FacadeSingletonController | comando_nao_deve_executar_ao_ser_criado, comando_deve_guardar_o_resultado_depois_de_executado_pelo_invocador, comando_de_exclusao_deve_excluir_o_usuario_e_os_personagens_dele, comando_com_excecao_de_negocio_deve_propagar_e_nao_ter_resultado, invocador_deve_executar_qualquer_comando, invocador_deve_registrar_falha_de_armazenamento_e_relancar, invocador_nao_deve_registrar_como_falha_as_excecoes_de_negocio, fachada_deve_registrar_no_log_a_falha_de_armazenamento_ao_criar_conta (e todos os testes de `testes_fachada.cpp`, que passam sem alteração) | Implementado |
| S5.2 Memento | ver RF15 | ver RF15 | Implementado |
| S6.1 Campanha | Campanha, ControleCampanha, repositórios de campanha, 7 comandos, MenuCampanhas (ADR-0010) | ver RF16 a RF21; log: fachada_deve_registrar_no_log_os_eventos_de_campanha, fachada_deve_registrar_aviso_quando_a_campanha_e_recusada | Implementado |
| S6.2 Rolagem e participação | Rolagem, ControleRolagem, Participacao (classe), repositórios de rolagem, ISorteador, 3 comandos, MenuRolagens (ADR-0011) | ver RF22 a RF25 | Implementado |
| S6.3a Observer nas exclusões em cascata | IObservadorExclusao, PublicadorExclusoes, ControleUsuarios, ControlePersonagem, ControleCampanha, ControleRolagem, os comandos de exclusão (ADR-0012) | `test/testes_observer.cpp` (12 testes), como publicador_deve_avisar_os_observadores_na_ordem_de_inscricao, excluir_usuario_deve_avisar_antes_de_remover_e_em_cascata, falha_ao_apagar_dependente_deve_manter_o_usuario e nova_entidade_dependente_so_precisa_se_inscrever_para_ser_apagada_em_cascata; os testes de cascata de RF06, RF11 e RF19 passam sem alteração | Implementado |
| S6.3b Chain of Responsibility nas checagens | ChecagemCampanha, PedidoCampanha, ChecagensCampanha, CadeiasChecagem, ControleCampanha, ControleRolagem (ADR-0013) | `test/testes_cadeia.cpp` (12 testes), como cadeia_deve_parar_no_primeiro_elo_que_recusa, cadeia_de_entrar_deve_mostrar_a_primeira_regra_violada e cadeia_de_rolagens_deve_achar_a_participacao_do_jogador_e_nenhuma_do_mestre; os testes de RF18 a RF25 passam sem alteração | Implementado |
| S6.3c Proxy no Escudo do Mestre | ver RF26 | `test/testes_escudo.cpp` (11 testes) | Implementado |
| NF-MAN-03 Testes automatizados | test/ | 258 testes | Implementado |
| NF-CON-01, NF-CON-02, NF-CON-03 | ArquivoBinario, repositórios em arquivo, FalhaArmazenamentoException | arquivo_binario_truncado_deve_lancar_falha_armazenamento, arquivo_binario_corrompido_deve_lancar_falha_armazenamento, arquivo_de_personagens_corrompido_deve_lancar_falha_armazenamento | Implementado |
| NF-DES-01 Tempo de listagem e carga | RepositorioArquivoBinario | medição manual em 14/10/2026: carga de 10.000 usuários em ~11 ms e listagem em ~5 ms | Atendido |
| NF-USA-01, NF-USA-03 | MenuPrincipal, Excecoes.h | — (verificado executando o programa) | Implementado |
| NF-USA-02 Cadastro rápido de aprender | — | teste com usuários planejado | A medir |
| NF-POR-01, NF-POR-02 | Makefile, RepositorioArquivoBinario | compilado em Linux (g++, 0 avisos); Windows a verificar pela equipe | Parcial |
