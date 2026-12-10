# Casos de uso

> Seção 6 do modelo. Os **requisitos** (RF) e seus **cenários de aceitação** estão em `openspec/specs/`.
> Aqui ficam o diagrama do gerenciamento de usuários, o diagrama completo do sistema e a descrição detalhada dos casos de uso mais relevantes: UC01 (usuários), UC07 e UC12 (personagem, a entidade da Sprint 3), UC05, UC09, UC19 e UC21 (campanha) e UC08 (rolagem), as entidades da Sprint 6.

## 6.1 Diagrama de casos de uso: gerenciamento de usuários (S1.1)

Dois tipos de usuário, **Mestre** e **Jogador**, especializam o ator **Usuário** (generalização de atores). O **Visitante** ainda não tem conta. Fonte do diagrama em PlantUML: [`casos-de-uso.puml`](casos-de-uso.puml).

![Diagrama de casos de uso do gerenciamento de usuários](img/casos-de-uso.png)

> As regras de login e senha (RF02, RF03) fazem parte do fluxo de UC01 e não são casos de uso separados, porque não são usadas por nenhum outro caso de uso nem entregam resultado próprio ao ator.
>
> O armazenamento (memória ou arquivo binário, RF05) é escolhido ao iniciar o sistema e vale para todos os casos de uso; por isso não aparece como caso de uso separado.

## 6.2 Diagrama de casos de uso completo

Todos os casos de uso do sistema, com os requisitos funcionais de cada um (RF01 a RF26). O caso de uso de campanhas ainda sem requisito (UC11) segue na visão §2.3 e no [cronograma](../00-entregas.md). Fonte: [`img/casos-de-uso-completo.svg`](img/casos-de-uso-completo.svg). Versão original da Sprint 1: [`../diagramas/CasosDeUso-geral.pdf`](../diagramas/CasosDeUso-geral.pdf).

![Diagrama de casos de uso completo](img/casos-de-uso-completo.png)

> Na Sprint 6 entrou a **Campanha** (RF16 a RF21). O antigo "UC05 Gerenciar campanha" foi dividido, como o UC07 na Sprint 3, em UC05 Criar campanha, UC18 Listar campanhas, UC19 Editar campanha e UC20 Excluir campanha; entrou também o UC21 Sair da campanha. O UC09 Entrar em campanha ganhou requisito (RF20) e inclui o UC10 Associar personagem, porque a entrada só acontece com um personagem do jogador. Descrições em [UC05](UC05-criar-campanha.md), [UC09](UC09-entrar-em-campanha.md), [UC19](UC19-editar-campanha.md) e [UC21](UC21-sair-da-campanha.md). A fonte PlantUML do diagrama de campanhas está em [`casos-de-uso.puml`](casos-de-uso.puml) (segundo diagrama do arquivo).

> No projeto final entrou o **Escudo do Mestre** (RF26): o UC06 Usar escudo do mestre ganhou requisito e descrição. Só o mestre da campanha abre o escudo, que mostra a ficha completa dos participantes ativos e as rolagens da campanha (padrão Proxy de proteção, ADR-0014). Descrição em [UC06](UC06-usar-escudo-do-mestre.md).

> Ainda na Sprint 6 entrou a **Rolagem** (RF22 a RF25). O UC08 Fazer rolagem ganhou requisitos (RF22 e RF23) e entraram o UC22 Listar rolagens da campanha e o UC23 Consultar rolagem. Quem rola, vê o histórico e consulta rolagens é o Mestre da campanha e quem tem participação ativa nela (UC09 e UC21 controlam essa participação). Descrição em [UC08](UC08-fazer-rolagem.md).

> Na Sprint 5 entrou o UC17 Desfazer edição da ficha (RF15), que estende o UC12 Editar ficha: volta o personagem à ficha anterior à última edição (padrão Memento). Descrição em [UC17](UC17-desfazer-edicao-ficha.md).

> Na Sprint 4 entrou o UC16 Gerar relatório de acessos (RF14). O UC02 Fazer login passou a registrar cada tentativa (RF13), que alimenta o relatório. Descrição em [UC16](UC16-gerar-relatorio-acessos.md).

> Na Sprint 3, o antigo "UC07 Gerenciar personagens" foi dividido em UC07 Criar personagem, UC12 Editar ficha, UC13 Listar personagens e UC14 Excluir personagem, um caso de uso por objetivo do ator. O ID UC07 foi mantido e os novos IDs continuam a numeração.

## Índice e rastreabilidade

| Caso de uso | Ator principal | Requisitos | Descrição detalhada |
|---|---|---|---|
| UC01 Criar conta | Visitante | RF01, RF02, RF03, RF05, NF-SEG-01, NF-USA-01, NF-CON-01, NF-MAN-01 | [UC01](UC01-criar-conta.md) |
| UC02 Fazer login | Usuário (Mestre, Jogador) | RF07, RF13, NF-SEG-02 | — |
| UC03 Listar usuários | Usuário | RF04, RF05, NF-SEG-01, NF-DES-01 | — |
| UC04 Excluir conta | Usuário | RF06, NF-CON-01, NF-CON-03 | — |
| UC05 Criar campanha | Mestre | RF16, RF05, NF-USA-01, NF-CON-01 | [UC05](UC05-criar-campanha.md) |
| UC06 Usar escudo do mestre | Mestre | RF26, RF05, NF-USA-03 | [UC06](UC06-usar-escudo-do-mestre.md) |
| UC07 Criar personagem | Usuário | RF08, RF05, NF-USA-01, NF-CON-01 | [UC07](UC07-criar-personagem.md) |
| UC08 Fazer rolagem | Usuário (Mestre ou Jogador) | RF22, RF23, RF05, NF-USA-01, NF-CON-01 | [UC08](UC08-fazer-rolagem.md) |
| UC09 Entrar em campanha (inclui UC10) | Jogador | RF20, RF05, NF-USA-01, NF-CON-01 | [UC09](UC09-entrar-em-campanha.md) |
| UC10 Associar personagem (incluído pelo UC09) | Jogador | RF20 | [UC09](UC09-entrar-em-campanha.md) |
| UC11 Gerenciar NPCs | Mestre | visão §2.3 | — |
| UC12 Editar ficha do personagem | Usuário | RF10, RF05, NF-USA-01, NF-CON-01 | [UC12](UC12-editar-ficha.md) |
| UC13 Listar personagens | Usuário | RF09 | — |
| UC14 Excluir personagem | Usuário | RF11, NF-CON-01 | — |
| UC15 Consultar quantidade de entidades | Usuário | RF12 | — |
| UC16 Gerar relatório de acessos | Usuário | RF14, RF13, RF05 | [UC16](UC16-gerar-relatorio-acessos.md) |
| UC17 Desfazer edição da ficha (estende UC12) | Usuário | RF15, RF10, RF05, NF-CON-01 | [UC17](UC17-desfazer-edicao-ficha.md) |
| UC18 Listar campanhas | Usuário | RF17 | — |
| UC19 Editar campanha | Mestre | RF18, RF05, NF-USA-01, NF-CON-01 | [UC19](UC19-editar-campanha.md) |
| UC20 Excluir campanha | Mestre | RF19, NF-CON-01 | — |
| UC21 Sair da campanha | Jogador, Mestre | RF21, RF05, NF-CON-01 | [UC21](UC21-sair-da-campanha.md) |
| UC22 Listar rolagens da campanha | Usuário (Mestre ou Jogador) | RF24 | — |
| UC23 Consultar rolagem | Usuário (Mestre ou Jogador) | RF25 | — |

**Regra:** depois da primeira entrega, IDs de casos de uso **não** são renumerados nem reaproveitados.
