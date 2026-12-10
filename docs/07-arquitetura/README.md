# Arquitetura

> Seção 9 do modelo. Arquitetura lógica e física do sistema até a Sprint 6 e como cada requisito não funcional é atendido.
> Decisões importantes ficam registradas como ADRs em [`adr/`](adr/).

## Decisões registradas

| ADR | Decisão | Requisitos |
|---|---|---|
| [ADR-0001](adr/0001-persistencia-substituivel.md) | Tornar o mecanismo de armazenamento substituível | RF05, NF-MAN-01, NF-CON-01 |
| [ADR-0002](adr/0002-login-e-papel-no-usuario.md) | Renomear `nome` para `login` e acrescentar o papel ao usuário | RF01, RF02, RF04 |
| [ADR-0003](adr/0003-id-automatico.md) | Gerar o ID do usuário no repositório | RF01, NF-CON-02 |
| [ADR-0004](adr/0004-fachada-singleton.md) | Fachada única com Singleton para os controles | RF08–RF12, NF-MAN-01 |
| [ADR-0005](adr/0005-repository-e-abstract-factory.md) | Repository por entidade e Abstract Factory para escolher o armazenamento | RF05, NF-MAN-01 |
| [ADR-0006](adr/0006-adapter-log.md) | Adapter para a biblioteca de log rxi/log.c | RF07, RF13, NF-SEG-01, NF-MAN-01 |
| [ADR-0007](adr/0007-relatorios-template-method.md) | Template Method para os relatórios de acesso em HTML e PDF | RF13, RF14, NF-MAN-01 |
| [ADR-0008](adr/0008-fachada-command.md) | Fachada que executa os casos de uso como comandos (Command) | RF01, RF04, RF06–RF14, NF-MAN-01, NF-SEG-01 |
| [ADR-0009](adr/0009-memento-desfazer-edicao.md) | Memento para desfazer a última edição da ficha | RF15, RF10, NF-CON-01, NF-MAN-01 |
| [ADR-0010](adr/0010-campanha-participacoes-e-permissoes.md) | Campanha com participações no agregado, permissões por papel e exclusão em cascata | RF16–RF21, RF05, RF06, RF11, RF12, NF-CON-01, NF-MAN-01 |
| [ADR-0011](adr/0011-rolagem-participacao-e-sorteio.md) | Rolagem com histórico próprio, Participação como classe e sorteio injetável | RF22–RF25, RF19–RF21, RF05, RF06, RF11, RF12, NF-CON-01, NF-MAN-03 |
| [ADR-0012](adr/0012-observer-exclusoes-em-cascata.md) | Observer nas exclusões em cascata | RF06, RF11, RF19, NF-CON-01, NF-MAN-01 |
| [ADR-0013](adr/0013-chain-of-responsibility-checagens.md) | Chain of Responsibility nas checagens de campanha | RF18, RF19, RF20, RF22, RF24, RF25, NF-MAN-02 |
| [ADR-0014](adr/0014-proxy-escudo-do-mestre.md) | Proxy de proteção para o Escudo do Mestre | RF26, UC06, NF-MAN-01 |

## Arquitetura lógica (Sprint 6)

Aplicação de console monolítica em C++17, em três camadas. A `ui` fala só com a fachada, e a fachada executa cada caso de uso como um comando (Command, [ADR-0008](adr/0008-fachada-command.md)). A última edição da ficha pode ser desfeita com o Memento ([ADR-0009](adr/0009-memento-desfazer-edicao.md)). As campanhas, com as participações dos personagens, seguem o mesmo caminho dos demais casos de uso ([ADR-0010](adr/0010-campanha-participacoes-e-permissoes.md)); as rolagens também, com o sorteio isolado atrás de uma interface injetável para os testes ([ADR-0011](adr/0011-rolagem-participacao-e-sorteio.md)). As exclusões em cascata seguem o Observer: quem exclui avisa, e os controles que dependem da entidade reagem ([ADR-0012](adr/0012-observer-exclusoes-em-cascata.md)). Quem pode entrar, rolar ou agir como mestre numa campanha é conferido por cadeias de checagens (Chain of Responsibility, [ADR-0013](adr/0013-chain-of-responsibility-checagens.md)), e o Escudo do Mestre só é aberto através de um proxy de proteção ([ADR-0014](adr/0014-proxy-escudo-do-mestre.md)). A `business` define as interfaces (repositórios, fábrica abstrata e `ILogger`), e a `infra` as implementa, inclusive o adaptador da biblioteca de log de terceiros. Só `main.cpp` (raiz de composição) conhece as três camadas.

```mermaid
flowchart TB
    subgraph ui["ui (fronteira)"]
        menu["MenuPrincipal<br/>MenuPersonagens<br/>MenuCampanhas<br/>MenuRolagens<br/>Console"]
    end
    subgraph business["business"]
        fachada["FacadeSingletonController<br/>(Facade + Singleton)"]
        comandos["command: IComando, ComandoComResultado, InvocadorComandos<br/>(Command) → um comando por caso de uso"]
        memento["memento: MementoPersonagem, HistoricoEdicaoPersonagem<br/>(Memento; Originator: Personagem)"]
        controles["ControleCriarConta · ControleLogin · ControleUsuarios<br/>ControlePersonagem · ControleCampanha · ControleRolagem · ControleRelatorioAcessos"]
        relatorios["report: GeradorRelatorioAcessos<br/>(Template Method) → RelatorioHtml, RelatorioPdf"]
        regras["validation: regras de login, senha, ficha, campanha e rolagem"]
        modelo["model: Usuario, Papel, Personagem, Ficha, RegistroAcesso,<br/>Campanha, DadosCampanha, Participacao,<br/>Rolagem, DadosRolagem"]
        contratos["repository: IUsuarioRepositorio, IPersonagemRepositorio,<br/>IAcessoRepositorio, ICampanhaRepositorio,<br/>IRolagemRepositorio, FabricaRepositorio (Abstract Factory)"]
        log["log: ILogger, LoggerNulo"]
        excecoes["exception"]
    end
    subgraph infra["infra"]
        repos["Repositorio*Memoria · Repositorio*ArquivoBinario<br/>(usuários, personagens, acessos, campanhas, rolagens)"]
        fabrica["FabricaMemoria · FabricaArquivoBinario · EscolhaFabrica · ArquivoBinario"]
        adaptador["LogCAdapter (Adapter)"]
        logc["externo/logc: rxi/log.c (biblioteca C)"]
    end
    main["main.cpp<br/>raiz de composição"]

    menu --> fachada
    fachada --> comandos
    fachada --> controles
    fachada --> log
    comandos --> controles
    comandos --> log
    comandos --> memento
    fachada --> memento
    controles --> regras
    controles --> modelo
    controles --> contratos
    controles --> relatorios
    repos -. implementa .-> contratos
    fabrica -. estende .-> contratos
    fabrica --> repos
    adaptador -. implementa .-> log
    adaptador --> logc
    main --> menu
    main --> fachada
    main --> fabrica
    main --> adaptador
```

## Arquitetura física

Um único executável, sem rede nem serviços externos (visão §2.3). Os dados ficam em memória ou em cinco arquivos binários na pasta de onde o programa é executado. Na mesma pasta ficam o log (`rpg.log`) e os relatórios gerados.

```mermaid
flowchart LR
    pessoa(["Mestre / Jogador"]) -- teclado e terminal --> rpg
    subgraph computador["Computador do usuário (Linux ou Windows)"]
        rpg["rpg / rpg.exe<br/>C++17, compilado com g++"]
        ram[("Memória (RAM)")]
        usuarios[("usuarios.dat")]
        personagens[("personagens.dat")]
        acessos[("acessos.dat")]
        campanhas[("campanhas.dat")]
        rolagens[("rolagens.dat")]
        log[("rpg.log")]
        relatorios[("relatorio-acessos.html / .pdf")]
    end
    rpg -- opção 1 --> ram
    rpg -- opção 2 --> usuarios
    rpg -- opção 2 --> personagens
    rpg -- opção 2 --> acessos
    rpg -- opção 2 --> campanhas
    rpg -- opção 2 --> rolagens
    rpg -- sempre --> log
    rpg -- menu 7 --> relatorios
```

## Como cada RNF é atendido

| RNF | Como é atendido | Onde |
|---|---|---|
| NF-SEG-01 Senha nunca exibida | A listagem não imprime a senha, as mensagens de erro de senha não a repetem e o log nunca a registra | `MenuPrincipal::listarUsuarios`, `Excecoes.h`, comandos de `business/command` (`CriarContaComando`, `FazerLoginComando`); testes `mensagens_de_erro_nao_devem_conter_a_senha` e `fachada_deve_registrar_login_aceito_e_recusado_sem_a_senha` |
| NF-SEG-02 Falha de login sem pista | Login inexistente e senha errada lançam a mesma `CredenciaisInvalidasException` ("Login ou senha invalidos.") | `ControleLogin`; testes `deve_recusar_senha_incorreta_sem_indicar_o_campo` e `deve_recusar_login_inexistente_com_a_mesma_mensagem` |
| NF-CON-01 Falha de armazenamento tratada | Toda falha de E/S vira `FalhaArmazenamentoException`, tratada no menu sem encerrar o programa; a alteração é desfeita na memória | `ArquivoBinario`, repositórios em arquivo, menus |
| NF-CON-02 Arquivo corrompido detectado | A carga confere tamanhos, IDs, papel e dados extras e lança `FalhaArmazenamentoException`; `main.cpp` passa a usar a memória | `ArquivoBinario::carregar`, `main.cpp` |
| NF-CON-03 Durabilidade dos cadastros | Cada alteração regrava o arquivo inteiro num `.tmp` que depois substitui o original | `ArquivoBinario::gravar` |
| NF-DES-01 Tempo de listagem e carga | Coleções em `std::map` carregadas uma vez ao iniciar; listagem sem acesso a disco | repositórios |
| NF-MAN-01 Armazenamento substituível | Controles dependem só das interfaces de repositório; os repositórios de um mecanismo são criados juntos por uma subclasse de `FabricaRepositorio`; a `ui` depende só da fachada, que executa cada caso de uso como um comando | ADR-0001, ADR-0004, ADR-0005, ADR-0008 |
| NF-MAN-02 Nova regra sem alterar as existentes | Strategy: `IRegraValidacao` (usuário), `IRegraFicha` (personagem), `IRegraCampanha` (campanha) e `IRegraRolagem` (rolagem), uma classe por regra | `business/validation` |
| NF-MAN-03 Regras cobertas por testes | 223 testes automatizados (`make test`) | `test/` |
| NF-USA-01 Mensagem específica para cada recusa | Uma exceção por regra, com a mensagem da regra violada | `Excecoes.h` |
| NF-USA-02 Cadastro rápido de aprender | Menus numerados e pedidos campo a campo | `ui/` |
| NF-USA-03 Entrada inválida não encerra | Leitura linha a linha com conversão verificada (`console::lerInteiro`) | `ui/Console` |
| NF-POR-01 Linux e Windows sem dependências | Biblioteca padrão do C++17, `make` e a biblioteca de log rxi/log.c, copiada no repositório (C99, compilada com o `gcc` que acompanha o `g++` no MinGW); o PDF é escrito sem biblioteca | `src/Makefile`, `infra/externo/logc` |
| NF-POR-02 Arquivo binário portável | Inteiros de tamanho fixo em little-endian, escritos byte a byte | `ArquivoBinario` |
