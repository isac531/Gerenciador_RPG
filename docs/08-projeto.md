# Projeto detalhado — pacotes, classes de projeto e padrões

> O **diagrama de classes de projeto** evolui a cada sprint, diferente do diagrama de **análise** (`05-analise.md`), que é conceitual e muda pouco.
> Atualize este arquivo em **toda** sprint (ver [cronograma](00-entregas.md)).

## 1. Divisão de pacotes

```text
src/
├── main.cpp                  ← raiz de composição: cria o LogCAdapter e os repositórios escolhidos (`escolherFabrica(tipo)->criarRepositorios()`), inicializa a fachada e abre o menu
├── ui/                       ← fronteira: MenuPrincipal, MenuPersonagens, MenuCampanhas, Console (leitura do teclado)
├── business/
│   ├── model/                ← entidades: Usuario, Papel, Personagem, Ficha (com Atributos), RegistroAcesso, Campanha, DadosCampanha, Participacao, StatusCampanha
│   ├── control/              ← FacadeSingletonController (fachada única) e os controles ControleCriarConta (UC01), ControleLogin (UC02), ControleUsuarios (UC03, UC04), ControlePersonagem (UC07, UC12–UC14), ControleCampanha (UC05, UC09, UC18–UC21), ControleRelatorioAcessos (UC16)
│   ├── validation/           ← IRegraValidacao (login e senha), IRegraFicha (ficha do personagem) e IRegraCampanha (dados da campanha)
│   ├── exception/            ← exceções de negócio: Login/Senha/Ficha/CampanhaInvalida, ParticipacaoInvalida, PermissaoNegada, CredenciaisInvalidas, IdInvalidoException, FalhaArmazenamentoException
│   ├── repository/           ← interfaces IUsuarioRepositorio, IPersonagemRepositorio, IAcessoRepositorio e ICampanhaRepositorio (Repository), FabricaRepositorio (AbstractFactory), enum TipoArmazenamento
│   ├── report/               ← Template Method: GeradorRelatorioAcessos, RelatorioHtml, RelatorioPdf, EstatisticasAcesso, FormatoRelatorio
│   ├── command/              ← Command: IComando, ComandoComResultado, InvocadorComandos e um comando por caso de uso (CriarContaComando, FazerLoginComando, ExcluirUsuarioComando, CriarPersonagemComando, CriarCampanhaComando, EntrarNaCampanhaComando, DesfazerEdicaoPersonagemComando, ...)
│   ├── memento/              ← Memento: MementoPersonagem (Memento) e HistoricoEdicaoPersonagem (Caretaker); o Originator é o Personagem, em model/
│   └── log/                  ← ILogger (Target do Adapter) e LoggerNulo
└── infra/                    ← repositórios em memória e em arquivo binário, ArquivoBinario, fábricas concretas (FabricaMemoria, FabricaArquivoBinario), EscolhaFabrica e LogCAdapter
    └── externo/logc/         ← biblioteca de terceiros rxi/log.c (Adaptee), sem alterações
test/                         ← um teste por cenário das regras (make test)
```

**Regra de dependência:** `ui` → `business` ← `infra`. A `ui` só conhece a `FacadeSingletonController` (ver [ADR-0004](07-arquitetura/adr/0004-fachada-singleton.md)), e a fachada executa cada caso de uso como um comando (ver [ADR-0008](07-arquitetura/adr/0008-fachada-command.md)). A camada `business` não inclui nada de `ui` nem de `infra`; ela conhece só as interfaces (`I...Repositorio`, `FabricaRepositorio`, `ILogger`), e `infra` as implementa. Só o `main.cpp` (raiz de composição) conhece as três camadas e liga a escolha da `ui` à fábrica da `infra` (`escolherFabrica`) (ver [ADR-0001](07-arquitetura/adr/0001-persistencia-substituivel.md)).

## 2. Diagrama de classes de projeto

### Estado atual: Sprint 6 (S6.1) — Campanha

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
        <<struct>>
        +int idPersonagem
        +int idJogador
        +int64 dataEntrada
        +StatusParticipacao status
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
| IdInvalidoException | RF08, RF10, RF16, RF18, RF20, RF21 | Nao existe usuario com esse ID para ser o dono. / Nao existe personagem com esse ID. / Nao existe usuario com esse ID para ser o mestre. / Nao existe campanha com esse ID. / Esse personagem nao participa da campanha. |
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
| FalhaArmazenamentoException | NF-CON-01, NF-CON-02 | Descreve a falha do arquivo, sem dados do usuário |

### Formato dos arquivos binários

Inteiros de tamanho fixo, little-endian (NF-POR-02): `int32` próximo ID a ser atribuído (ADR-0003), `uint32` quantidade de usuários; para cada usuário, `int32` ID, `uint32` tamanho + bytes do login, `uint32` tamanho + bytes da senha, `uint8` papel (1 = Mestre, 2 = Jogador). 

`personagens.dat`: `int32` próximo ID, `uint32` quantidade; para cada personagem, `int32` ID, `int32` ID do dono, `uint32` tamanho + bytes do nome, e oito `int32`: nível, pontos de vida, Força, Destreza, Constituição, Inteligência, Sabedoria e Carisma.

`acessos.dat` (S4): `int32` próximo ID, `uint32` quantidade; para cada registro, `int32` ID, `uint32` tamanho + bytes do login, `int32` ID do usuário (0 se o login não existe), `int64` data e hora em segundos desde 1970 (UTC) e `uint8` resultado (1 = aceito, 0 = recusado).

`campanhas.dat` (S6): `int32` próximo ID, `uint32` quantidade; para cada campanha, `int32` ID, `int32` ID do mestre, `uint32` tamanho + bytes do nome, `uint32` tamanho + bytes da descrição, `int32` limite de jogadores, `uint8` status (1 = ativa, 2 = encerrada) e `uint32` quantidade de participações; para cada participação, `int32` ID do personagem, `int32` ID do jogador, `int64` data de entrada em segundos desde 1970 (UTC) e `uint8` status (1 = ativa, 2 = saiu). Status desconhecido, ID repetido ou arquivo truncado lançam `FalhaArmazenamentoException`.

Nos quatro arquivos, a gravação é feita num arquivo temporário (`.tmp`) que depois substitui o original; se falhar, a alteração é desfeita também em memória. A leitura e a gravação ficam no módulo `infra/ArquivoBinario`, usado pelos quatro repositórios em arquivo.

## 3. Princípios SOLID aplicados

| Princípio | Onde aparece |
|---|---|
| **S** Responsabilidade única | Um controle por grupo de casos de uso (`ControleCriarConta` UC01, `ControleUsuarios` UC03/UC04, `ControlePersonagem` UC07/UC12–UC14, `ControleCampanha` UC05/UC09/UC18–UC21); a fachada só monta o comando do caso de uso e o entrega ao invocador, e cada caso de uso é um comando (a coordenação entre controles fica no comando); cada regra de validação é uma classe; a E/S binária fica em `ArquivoBinario`; a leitura do teclado fica em `ui/Console`; calcular estatísticas (`ControleRelatorioAcessos`) é separado de formatar o relatório (`GeradorRelatorioAcessos`); guardar a ficha anterior (`MementoPersonagem`) é separado de decidir quando guardá-la e descartá-la (`HistoricoEdicaoPersonagem`) |
| **O** Aberto/fechado | Nova regra = nova classe que implementa `IRegraValidacao`, `IRegraFicha` ou `IRegraCampanha`; novo armazenamento = nova subclasse de `FabricaRepositorio`; novo formato de relatório = nova subclasse de `GeradorRelatorioAcessos`; nova biblioteca de log = novo adaptador de `ILogger`; novo caso de uso = novo comando, sem alterar os existentes, como o desfazer da S5.2 (NF-MAN-01, NF-MAN-02) |
| **L** Substituição de Liskov | Os repositórios em memória e em arquivo cumprem o mesmo contrato; `RepositorioPersonagemArquivoBinario` e `RepositorioCampanhaArquivoBinario` estendem a versão em memória sem mudar o comportamento esperado, só acrescentando a gravação |
| **I** Segregação de interfaces | `IRegraValidacao`, `IRegraFicha` e `IRegraCampanha` têm um único método; a regra de ficha não depende de `Usuario`; um repositório por entidade (`ICampanhaRepositorio` guarda a campanha e suas participações), e `IAcessoRepositorio` só tem as operações que o histórico precisa (sem alterar nem remover) |
| **D** Inversão de dependência | Os controles dependem das interfaces de repositório, recebidas no construtor; a `ui` depende da fachada recebida no construtor; a fachada e os comandos dependem de `ILogger`, não da biblioteca de log, e os comandos recebem os controles por referência; só `main.cpp` conhece as classes concretas de `infra` |

## 4. Padrões de projeto utilizados

| Padrão | Sprint | Classes participantes (papel no padrão) | Problema que resolve no projeto | ADR |
|---|---|---|---|---|
| Strategy (regras de validação) | S2, S3, S6 | IRegraValidacao, IRegraFicha e IRegraCampanha (estratégias), regras de login, senha, ficha e campanha (estratégias concretas), ControleCriarConta, ControlePersonagem e ControleCampanha (contextos) | Acrescentar regras sem alterar as existentes (NF-MAN-02) | — |
| Injeção de dependência | S2 | ControleCriarConta recebe IUsuarioRepositorio no construtor | Trocar o armazenamento sem alterar o controle (NF-MAN-01) | [ADR-0001](07-arquitetura/adr/0001-persistencia-substituivel.md) |
| Singleton | S3 | FacadeSingletonController (construtor privado, `getInstancia()` com `static` local, cópia proibida) | Uma única fachada para toda a aplicação, inicializada uma vez em `main.cpp` | [ADR-0004](07-arquitetura/adr/0004-fachada-singleton.md) |
| Facade | S3 | FacadeSingletonController (fachada); ControleCriarConta, ControleUsuarios, ControlePersonagem, ControleCampanha (subsistema); MenuPrincipal, MenuPersonagens, MenuCampanhas (clientes) | A `ui` usa um único ponto de entrada; operações entre entidades (exclusão em cascata, contagem de entidades) ficam no negócio; desde a S5 a fachada delega cada caso de uso a um comando | [ADR-0004](07-arquitetura/adr/0004-fachada-singleton.md) |
| Repository | S4, S6 | Interfaces IUsuarioRepositorio, IPersonagemRepositorio, IAcessoRepositorio e ICampanhaRepositorio na business (só tipos do domínio); implementações em memória e em arquivo binário na infra | A business trata os dados como uma coleção em memória, sem saber onde ficam; regras de negócio ficam nos controles; os testes usam a versão em memória | [ADR-0005](07-arquitetura/adr/0005-repository-e-abstract-factory.md) |
| Abstract Factory | S4, S6 | FabricaRepositorio (fábrica abstrata, na business; declara as operações de criação `criarRepositorioUsuarios()`, `criarRepositorioPersonagens()`, `criarRepositorioAcessos()` e `criarRepositorioCampanhas()`), FabricaMemoria e FabricaArquivoBinario (fábricas concretas, na infra, criam a família completa de um mecanismo), IUsuarioRepositorio, IPersonagemRepositorio, IAcessoRepositorio e ICampanhaRepositorio (produtos), `escolherFabrica()` (seleciona a fábrica concreta a partir de TipoArmazenamento) | Escolher o tipo de repositório (RF05) sem `if` espalhado e sem que a business conheça classes da infra; novo mecanismo = nova subclasse (NF-MAN-01) | [ADR-0005](07-arquitetura/adr/0005-repository-e-abstract-factory.md) |
| Adapter | S4 | ILogger (Target, na business), LogCAdapter (Adapter, na infra), biblioteca rxi/log.c em `infra/externo/logc` (Adaptee); LoggerNulo (Null Object) quando não há log | Registrar eventos em `rpg.log` com uma biblioteca C pronta sem que a business dependa dela; trocar de biblioteca = novo adaptador | [ADR-0006](07-arquitetura/adr/0006-adapter-log.md) |
| Template Method | S4 | GeradorRelatorioAcessos (classe abstrata; `gerar()` é o método-template, não virtual), RelatorioHtml e RelatorioPdf (subclasses concretas), `textoRodape()` (gancho) | Gerar o relatório de acessos em HTML e PDF com as mesmas seções, na mesma ordem; formato novo = nova subclasse | [ADR-0007](07-arquitetura/adr/0007-relatorios-template-method.md) |
| Null Object | S4 | LoggerNulo (implementa ILogger sem fazer nada) | A fachada funciona sem logger definido (testes) sem espalhar `if (logger != nullptr)` | [ADR-0006](07-arquitetura/adr/0006-adapter-log.md) |
| Command | S5, S6 | IComando (Command), ComandoComResultado e os 19 comandos de `business/command` (12 até a S5 e 7 de campanha na S6), como CriarContaComando, FazerLoginComando e EntrarNaCampanhaComando (ConcreteCommand), InvocadorComandos (Invoker), ControleCriarConta, ControleLogin, ControleUsuarios, ControlePersonagem, ControleCampanha e ControleRelatorioAcessos (Receiver), FacadeSingletonController (Client) | Tirar da fachada a lógica, o log e o tratamento de falha de cada caso de uso: ela só monta o comando e o invocador o executa; caso de uso novo = comando novo, como o `DesfazerEdicaoPersonagemComando` do desfazer (S5.2) | [ADR-0008](07-arquitetura/adr/0008-fachada-command.md) |
| Memento | S5 | Personagem (Originator: `criarMemento()` e `restaurar()`), MementoPersonagem (Memento, estado privado lido só pelo Personagem), HistoricoEdicaoPersonagem (Caretaker, guarda só a última edição); EditarPersonagemComando guarda o memento e DesfazerEdicaoPersonagemComando o usa | Desfazer a última edição da ficha (RF15) sem que a fachada, os comandos ou a `ui` conheçam o estado guardado, e sem mudar o repositório | [ADR-0009](07-arquitetura/adr/0009-memento-desfazer-edicao.md) |

## 5. Rastreabilidade requisito → código → teste

Testes em `test/testes.cpp`, `test/testes_personagem.cpp`, `test/testes_fachada.cpp`, `test/testes_fabrica.cpp`, `test/testes_acesso.cpp`, `test/testes_login.cpp`, `test/testes_log.cpp`, `test/testes_relatorio.cpp`, `test/testes_comando.cpp`, `test/testes_memento.cpp`, `test/testes_desfazer.cpp` e `test/testes_campanha.cpp` (`cd src && make test`).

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
| RF11 Excluir personagem | ControlePersonagem, ExcluirPersonagemComando, ControleCampanha::removerPersonagem | deve_excluir_personagem, excluir_personagem_deve_tirar_a_participacao_dele_da_campanha, excluir_personagem_inexistente_nao_deve_alterar_campanhas | Implementado |
| RF15 Desfazer a última edição da ficha | Personagem (Originator), MementoPersonagem, HistoricoEdicaoPersonagem, ControlePersonagem::restaurar, EditarPersonagemComando, DesfazerEdicaoPersonagemComando, FacadeSingletonController::desfazerUltimaEdicao, MenuPersonagens | restaurar_deve_voltar_a_ficha_do_memento_mantendo_id_e_dono, memento_nao_deve_mudar_quando_o_personagem_e_editado, restaurar_memento_de_outro_personagem_deve_lancar_id_invalido, historico_deve_guardar_apenas_a_ultima_edicao, editar_ficha_deve_devolver_o_memento_do_estado_anterior, restaurar_personagem_excluido_deve_retornar_vazio, restaurar_deve_persistir_no_arquivo_binario, comando_de_edicao_deve_guardar_o_memento_do_estado_anterior, edicao_recusada_nao_deve_guardar_memento, fachada_deve_desfazer_a_ultima_edicao_da_ficha, fachada_deve_desfazer_apenas_a_ultima_edicao, desfazer_sem_edicao_deve_retornar_vazio, edicao_recusada_nao_deve_substituir_a_ultima_edicao, desfazer_apos_excluir_o_personagem_nao_deve_recria_lo, falha_ao_desfazer_deve_manter_a_edicao_para_nova_tentativa, inicializar_deve_esquecer_a_ultima_edicao | Implementado |
| RF12 Quantidade de entidades | FacadeSingletonController::obterQuantidadeEntidades, ContarEntidadesComando | fachada_deve_contar_entidades_cadastradas, fachada_deve_ser_instancia_unica, fachada_deve_contar_campanhas_nas_entidades_cadastradas | Implementado |
| RF16 Criar campanha | Campanha, DadosCampanha, ControleCampanha::criar, regras de campanha, ICampanhaRepositorio, CriarCampanhaComando, MenuCampanhas | mestre_deve_criar_campanha_com_id_automatico, jogador_nao_deve_criar_campanha, deve_recusar_campanha_de_mestre_inexistente, deve_recusar_campanha_com_dados_invalidos_sem_guardar, mestres_diferentes_podem_ter_campanhas_com_o_mesmo_nome, campanha_nova_deve_ignorar_status_e_participacoes_informados, deve_recusar_nome_de_campanha_vazio, deve_recusar_nome_de_campanha_com_41_caracteres, deve_recusar_descricao_de_campanha_com_201_caracteres, deve_recusar_limite_de_jogadores_fora_de_1_a_12, deve_recusar_nome_repetido_do_mesmo_mestre, falha_ao_gravar_campanha_nova_deve_ser_registrada | Implementado |
| RF17 Listar campanhas | ControleCampanha::listar, ListarCampanhasComando, MenuCampanhas | deve_listar_campanhas_em_ordem_de_id, repositorio_campanha_deve_listar_em_ordem_de_id_e_por_mestre, buscar_campanha_inexistente_deve_retornar_vazio | Implementado |
| RF18 Editar campanha | ControleCampanha::editar, Campanha::comDados, LimiteNaoMenorQueParticipantesRegra, EditarCampanhaComando | mestre_deve_editar_campanha_mantendo_mestre_e_participantes, editar_campanha_deve_permitir_manter_o_proprio_nome, outro_mestre_nao_deve_editar_campanha, jogador_nao_deve_editar_nem_excluir_campanha, editar_campanha_inexistente_deve_lancar_id_invalido, editar_campanha_com_dados_invalidos_nao_deve_alterar, editar_nao_deve_baixar_o_limite_abaixo_dos_jogadores_ativos, deve_recusar_limite_menor_que_os_jogadores_ativos | Implementado |
| RF19 Excluir campanha | ControleCampanha::excluir, ExcluirCampanhaComando | mestre_deve_excluir_a_propria_campanha, excluir_campanha_inexistente_deve_retornar_falso, outro_mestre_nao_deve_excluir_campanha | Implementado |
| RF20 Entrar em campanha com um personagem | ControleCampanha::entrar, Participacao, EntrarNaCampanhaComando | jogador_deve_entrar_na_campanha_com_o_seu_personagem, mestre_nao_deve_entrar_na_campanha_como_jogador, jogador_nao_deve_entrar_com_personagem_de_outro_jogador, entrar_com_ids_inexistentes_deve_lancar_id_invalido, campanha_encerrada_nao_deve_aceitar_jogadores, campanha_cheia_nao_deve_aceitar_outro_jogador, jogador_nao_deve_participar_duas_vezes_da_mesma_campanha, mesmo_personagem_pode_estar_em_campanhas_diferentes, comando_de_entrar_recusado_deve_propagar_a_excecao_e_registrar_aviso, falha_ao_gravar_entrada_deve_ser_registrada_e_nao_alterar_a_campanha | Implementado |
| RF21 Sair da campanha | ControleCampanha::sair, Campanha::comSaidaDoPersonagem, SairDaCampanhaComando | jogador_deve_sair_da_campanha_liberando_a_vaga_e_mantendo_o_historico, jogador_que_saiu_deve_poder_entrar_de_novo, mestre_deve_poder_tirar_um_jogador_da_campanha, outro_usuario_nao_deve_tirar_um_jogador_da_campanha, sair_sem_participacao_ativa_deve_lancar_id_invalido | Implementado |
| RF07 Autenticar | ControleLogin, IUsuarioRepositorio::buscarPorLogin, Usuario::fazerLogin, MenuPrincipal | deve_autenticar_com_login_e_senha_corretos, deve_recusar_senha_incorreta_sem_indicar_o_campo, deve_recusar_login_inexistente_com_a_mesma_mensagem | Parcial: autentica e informa o papel; menus por papel ficam para quando houver funções exclusivas |
| RF13 Registrar acessos | RegistroAcesso, ControleLogin, IAcessoRepositorio e repositórios de acesso | login_aceito_deve_ser_registrado_como_sucesso, login_recusado_deve_ser_registrado_como_falha, fachada_deve_fazer_login_e_registrar_o_acesso, repositorio_acesso_memoria_deve_atribuir_ids_em_sequencia, repositorio_acesso_deve_listar_por_login, repositorio_acesso_binario_deve_persistir_entre_instancias, arquivo_de_acessos_corrompido_deve_lancar_falha_armazenamento | Implementado |
| RF14 Relatório de acessos | ControleRelatorioAcessos, EstatisticasAcesso, GeradorRelatorioAcessos, RelatorioHtml, RelatorioPdf, MenuPrincipal | estatisticas_devem_contar_tentativas_aceitas_e_recusadas, estatisticas_devem_listar_todos_os_usuarios_com_seus_acessos, estatisticas_sem_acessos_devem_ficar_zeradas, template_method_deve_chamar_os_passos_sempre_na_mesma_ordem, relatorio_html_deve_conter_resumo_e_tabela_por_usuario, relatorio_html_deve_escapar_caracteres_especiais, relatorio_pdf_deve_ser_um_pdf_valido_com_os_dados, relatorio_pdf_com_muitos_usuarios_deve_quebrar_em_paginas, fachada_deve_gerar_relatorio_no_formato_pedido | Implementado |
| NF-SEG-01 Senha nunca exibida | MenuPrincipal, Excecoes.h, CriarContaComando e FazerLoginComando (log) | mensagens_de_erro_nao_devem_conter_a_senha, fachada_deve_registrar_login_aceito_e_recusado_sem_a_senha | Implementado |
| NF-SEG-02 Falha de login sem pista | CredenciaisInvalidasException, ControleLogin | deve_recusar_senha_incorreta_sem_indicar_o_campo, deve_recusar_login_inexistente_com_a_mesma_mensagem | Implementado |
| NF-MAN-01, NF-MAN-02 | IUsuarioRepositorio, IRegraValidacao, ICampanhaRepositorio, IRegraCampanha | — (verificado por revisão do projeto) | Implementado |
| S5.1 Fachada com Command | IComando, ComandoComResultado, InvocadorComandos, os comandos de `business/command`, FacadeSingletonController | comando_nao_deve_executar_ao_ser_criado, comando_deve_guardar_o_resultado_depois_de_executado_pelo_invocador, comando_de_exclusao_deve_excluir_o_usuario_e_os_personagens_dele, comando_com_excecao_de_negocio_deve_propagar_e_nao_ter_resultado, invocador_deve_executar_qualquer_comando, invocador_deve_registrar_falha_de_armazenamento_e_relancar, invocador_nao_deve_registrar_como_falha_as_excecoes_de_negocio, fachada_deve_registrar_no_log_a_falha_de_armazenamento_ao_criar_conta (e todos os testes de `testes_fachada.cpp`, que passam sem alteração) | Implementado |
| S5.2 Memento | ver RF15 | ver RF15 | Implementado |
| S6.1 Campanha | Campanha, ControleCampanha, repositórios de campanha, 7 comandos, MenuCampanhas (ADR-0010) | ver RF16 a RF21; log: fachada_deve_registrar_no_log_os_eventos_de_campanha, fachada_deve_registrar_aviso_quando_a_campanha_e_recusada | Implementado |
| NF-MAN-03 Testes automatizados | test/ | 164 testes | Implementado |
| NF-CON-01, NF-CON-02, NF-CON-03 | ArquivoBinario, repositórios em arquivo, FalhaArmazenamentoException | arquivo_binario_truncado_deve_lancar_falha_armazenamento, arquivo_binario_corrompido_deve_lancar_falha_armazenamento, arquivo_de_personagens_corrompido_deve_lancar_falha_armazenamento | Implementado |
| NF-DES-01 Tempo de listagem e carga | RepositorioArquivoBinario | medição manual em 14/10/2026: carga de 10.000 usuários em ~11 ms e listagem em ~5 ms | Atendido |
| NF-USA-01, NF-USA-03 | MenuPrincipal, Excecoes.h | — (verificado executando o programa) | Implementado |
| NF-USA-02 Cadastro rápido de aprender | — | teste com usuários planejado | A medir |
| NF-POR-01, NF-POR-02 | Makefile, RepositorioArquivoBinario | compilado em Linux (g++, 0 avisos); Windows a verificar pela equipe | Parcial |
