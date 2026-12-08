# Análise de casos de uso — diagrama de classes de análise

> Seção 7 do modelo. Classes **sem atributos e métodos**, mas com os relacionamentos já definidos.
> Estereótipos ICONIX: «boundary» (fronteira), «control» (controle), «entity» (entidade).
> Os nomes das entidades vêm do [glossário](02-glossario.md).

## 7.1 Gerenciamento de usuários (S1.2)

```mermaid
classDiagram
    direction LR

    class TelaArmazenamento { <<boundary>> }
    class TelaCriarConta { <<boundary>> }
    class TelaLogin { <<boundary>> }
    class TelaUsuarios { <<boundary>> }

    class ControleCriarConta { <<control>> }
    class ControleUsuarios { <<control>> }
    class ControleLogin { <<control>> }

    class Usuario { <<entity>> }
    class Papel { <<entity>> }
    class Armazenamento { <<entity>> }

    Usuario "*" --> "1" Papel
    Armazenamento "1" o-- "*" Usuario : guarda

    TelaArmazenamento ..> ControleCriarConta : escolhe armazenamento
    TelaCriarConta ..> ControleCriarConta
    TelaUsuarios ..> ControleUsuarios : listar, excluir
    TelaLogin ..> ControleLogin
    ControleCriarConta ..> Usuario
    ControleCriarConta ..> Armazenamento
    ControleUsuarios ..> Usuario
    ControleUsuarios ..> Armazenamento
    ControleLogin ..> Armazenamento
    ControleLogin ..> Usuario
```

### Rastreabilidade caso de uso → classes de controle

| Caso de uso | Controle | Fronteiras |
|---|---|---|
| UC01 Criar conta | ControleCriarConta | TelaArmazenamento, TelaCriarConta |
| UC02 Fazer login | ControleLogin | TelaLogin |
| UC03 Listar usuários | ControleUsuarios | TelaUsuarios |
| UC04 Excluir conta | ControleUsuarios | TelaUsuarios |

> Na implementação de console (Sprints 1 e 2), as fronteiras TelaArmazenamento, TelaCriarConta e TelaUsuarios são realizadas pela classe `MenuPrincipal` (ver [08-projeto.md](08-projeto.md)). ControleLogin e TelaLogin entram com a autenticação (RF07).

## 7.2 Personagens e fachada única (Sprint 3)

CRUD de duas entidades, **Usuário** e **Personagem** (Usuário 1 → * Personagem), com uma fachada única que reúne os controles (Facade + Singleton). As fronteiras da interface conversam só com a fachada.

```mermaid
classDiagram
    direction LR

    class TelaUsuarios { <<boundary>> }
    class TelaCriarConta { <<boundary>> }
    class TelaPersonagens { <<boundary>> }
    class TelaCriarPersonagem { <<boundary>> }
    class TelaEditarFicha { <<boundary>> }

    class FachadaControladores { <<control>> }
    class ControleCriarConta { <<control>> }
    class ControleUsuarios { <<control>> }
    class ControlePersonagem { <<control>> }

    class Usuario { <<entity>> }
    class Papel { <<entity>> }
    class Personagem { <<entity>> }
    class Ficha { <<entity>> }
    class Armazenamento { <<entity>> }

    TelaCriarConta ..> FachadaControladores
    TelaUsuarios ..> FachadaControladores : listar, excluir, contar
    TelaPersonagens ..> FachadaControladores : listar, excluir
    TelaCriarPersonagem ..> FachadaControladores
    TelaEditarFicha ..> FachadaControladores

    FachadaControladores --> ControleCriarConta
    FachadaControladores --> ControleUsuarios
    FachadaControladores --> ControlePersonagem

    ControleCriarConta ..> Usuario
    ControleUsuarios ..> Usuario
    ControlePersonagem ..> Personagem
    ControlePersonagem ..> Usuario : verifica o dono
    ControleCriarConta ..> Armazenamento
    ControleUsuarios ..> Armazenamento
    ControlePersonagem ..> Armazenamento

    Usuario "*" --> "1" Papel
    Usuario "1" --> "*" Personagem : dono de
    Personagem "1" *-- "1" Ficha
    Armazenamento "1" o-- "*" Usuario : guarda
    Armazenamento "1" o-- "*" Personagem : guarda
```

| Caso de uso | Controle | Fronteiras |
|---|---|---|
| UC07 Criar personagem | ControlePersonagem (via FachadaControladores) | TelaPersonagens, TelaCriarPersonagem |
| UC12 Editar ficha do personagem | ControlePersonagem | TelaPersonagens, TelaEditarFicha |
| UC13 Listar personagens | ControlePersonagem | TelaPersonagens |
| UC14 Excluir personagem | ControlePersonagem | TelaPersonagens |
| UC15 Consultar quantidade de entidades | FachadaControladores (soma usuários e personagens) | TelaUsuarios |

> `FachadaControladores` é o nome da classe no diagrama de análise do Gustavo (seção 7.3); no código ela se chama `FacadeSingletonController`, como pede o enunciado da Sprint 3 (ver [ADR-0004](07-arquitetura/adr/0004-fachada-singleton.md)). Na interface de console, TelaCriarConta e TelaUsuarios são realizadas por `MenuPrincipal`, e as telas de personagem por `MenuPersonagens`.

## 7.3 Sistema completo

O diagrama de análise do sistema inteiro (campanhas, personagens, rolagens e participações), atualizado na Sprint 3 com a `FachadaControladores` (Facade + Singleton) e o `ControlePersonagem` (as campanhas da Sprint 6 estão detalhadas na seção 7.4 abaixo), está em [`diagramas/DiagramaClasses-analise.pdf`](diagramas/DiagramaClasses-analise.pdf):

![Diagrama de classes de análise do sistema](diagramas/DiagramaClasses-analise.png)

> Na Sprint 4 o diagrama ganhou as interfaces de repositório de cada entidade (`<<repository>>`) entre os controles e as entidades, e uma caixa para a camada de persistência. Como é um diagrama de **análise**, ele mostra só os contratos. As classes concretas de cada camada (repositórios em memória e em arquivo, fábricas, `RegistroAcesso`, Adapter e Template Method) aparecem no diagrama de **projeto** da S4.1, em [`08-projeto.md`](08-projeto.md) §2.

Entidades principais e relacionamentos:

```mermaid
classDiagram
    direction LR
    class Usuario { <<entity>> }
    class Campanha { <<entity>> }
    class Personagem { <<entity>> }
    class Participacao { <<entity>> }
    class Rolagem { <<entity>> }
    class TipoDado { <<enumeration>> }

    Usuario "1" --> "*" Campanha : mestre de
    Usuario "1" --> "*" Personagem : jogador de
    Personagem "1" --> "*" Participacao
    Campanha "1" --> "*" Participacao
    Campanha "1" --> "*" Rolagem
    Personagem "1" --> "*" Rolagem
    Rolagem --> TipoDado
```

## 7.4 Campanhas e participações (Sprint 6)

A **Campanha** liga três coisas: o Mestre que a conduz (Usuário 1 → * Campanha), os personagens dos jogadores, por meio de **Participações**, e o limite de jogadores. As permissões por papel ficam no `ControleCampanha`, que consulta usuários e personagens. As fronteiras conversam só com a fachada.

```mermaid
classDiagram
    direction LR

    class TelaCampanhas { <<boundary>> }
    class TelaCriarEditarCampanha { <<boundary>> }
    class TelaEntrarSairCampanha { <<boundary>> }

    class FachadaControladores { <<control>> }
    class ControleCampanha { <<control>> }
    class ControleUsuarios { <<control>> }
    class ControlePersonagem { <<control>> }

    class Usuario { <<entity>> }
    class Personagem { <<entity>> }
    class Campanha { <<entity>> }
    class Participacao { <<entity>> }
    class Armazenamento { <<entity>> }

    TelaCampanhas ..> FachadaControladores : listar, excluir
    TelaCriarEditarCampanha ..> FachadaControladores
    TelaEntrarSairCampanha ..> FachadaControladores

    FachadaControladores --> ControleCampanha
    FachadaControladores --> ControleUsuarios : exclusão em cascata
    FachadaControladores --> ControlePersonagem : exclusão em cascata

    ControleCampanha ..> Campanha
    ControleCampanha ..> Usuario : confere o papel
    ControleCampanha ..> Personagem : confere o dono
    ControleCampanha ..> Armazenamento

    Usuario "1" --> "*" Campanha : mestre de
    Campanha "1" *-- "*" Participacao
    Personagem "1" --> "*" Participacao
    Armazenamento "1" o-- "*" Campanha : guarda
```

| Caso de uso | Controle | Fronteiras |
|---|---|---|
| UC05 Criar campanha | ControleCampanha (via FachadaControladores) | TelaCampanhas, TelaCriarEditarCampanha |
| UC18 Listar campanhas | ControleCampanha | TelaCampanhas |
| UC19 Editar campanha | ControleCampanha | TelaCampanhas, TelaCriarEditarCampanha |
| UC20 Excluir campanha | ControleCampanha | TelaCampanhas |
| UC09 Entrar em campanha (inclui UC10 Associar personagem) | ControleCampanha | TelaCampanhas, TelaEntrarSairCampanha |
| UC21 Sair da campanha | ControleCampanha | TelaCampanhas, TelaEntrarSairCampanha |
| UC04 Excluir conta e UC14 Excluir personagem (efeito em campanhas) | ControleUsuarios, ControlePersonagem e ControleCampanha, coordenados por comando | TelaUsuarios, TelaPersonagens |

> Na interface de console, as três telas de campanha são realizadas por `MenuCampanhas`. A participação fica dentro da campanha (agregado), decisão em [ADR-0010](07-arquitetura/adr/0010-campanha-participacoes-e-permissoes.md).

## 7.5 Rolagens e participação (Sprint 6)

A **Rolagem** registra os dados lançados em uma campanha. Quem rola é o Mestre da campanha ou um Jogador com **Participação** ativa nela; o personagem da rolagem é o da participação. O `ControleRolagem` consulta a campanha (participações), os usuários e o sorteio, e o histórico fica no armazenamento de rolagens, separado das campanhas.

```mermaid
classDiagram
    direction LR

    class TelaRolagens { <<boundary>> }
    class FachadaControladores { <<control>> }
    class ControleRolagem { <<control>> }
    class ControleCampanha { <<control>> }
    class Sorteador { <<control>> }

    class Usuario { <<entity>> }
    class Personagem { <<entity>> }
    class Campanha { <<entity>> }
    class Participacao { <<entity>> }
    class Rolagem { <<entity>> }
    class TipoDado { <<enumeration>> }
    class Armazenamento { <<entity>> }

    TelaRolagens ..> FachadaControladores : rolar, listar, consultar
    FachadaControladores --> ControleRolagem
    FachadaControladores --> ControleCampanha : excluir campanha ou usuário
    ControleRolagem ..> Sorteador : sorteia
    ControleRolagem ..> Campanha : confere a participação ativa
    ControleRolagem ..> Rolagem
    ControleRolagem ..> Armazenamento

    Campanha "1" *-- "*" Participacao
    Personagem "1" --> "*" Participacao
    Campanha "1" --> "*" Rolagem : histórico
    Usuario "1" --> "*" Rolagem : autor
    Personagem "0..1" --> "*" Rolagem : rolou com
    Rolagem --> TipoDado
    Armazenamento "1" o-- "*" Rolagem : guarda
```

| Caso de uso | Controle | Fronteiras |
|---|---|---|
| UC08 Fazer rolagem | ControleRolagem (via FachadaControladores) | TelaCampanhas, TelaRolagens |
| UC22 Listar rolagens da campanha | ControleRolagem | TelaRolagens |
| UC23 Consultar rolagem | ControleRolagem | TelaRolagens |
| UC09 Entrar em campanha e UC21 Sair da campanha (criam e encerram a participação que dá acesso) | ControleCampanha | TelaCampanhas |

> No console, as telas de rolagem são realizadas por `MenuRolagens`, aberto pelo `MenuCampanhas`. O mestre rola sem personagem. Decisões em [ADR-0011](07-arquitetura/adr/0011-rolagem-participacao-e-sorteio.md).

