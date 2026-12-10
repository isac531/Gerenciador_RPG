# Proposta: Escudo do Mestre (projeto final)

## Por quê

A visão (§2.3) promete o **Escudo do Mestre**: "visão do Mestre com informações da campanha que os Jogadores não veem". O UC06 "Usar escudo do mestre" está no diagrama de casos de uso desde a Sprint 1, mas ainda não tinha requisito. Hoje o mestre que quer acompanhar a mesa precisa listar personagens um a um e cruzar com a campanha; a visão aponta essa dificuldade ("acompanhar a ficha de vários jogadores ao mesmo tempo"). Ao mesmo tempo, o projeto final pede mais um padrão de projeto: o acesso exclusivo do mestre é o cenário clássico de um **Proxy de proteção**.

## O que muda

- **ADDED** (capacidade `campanhas`) RF26 Abrir o escudo do mestre: o mestre da campanha vê, numa única tela, a campanha (nome, status, vagas e total de rolagens) e a ficha completa de cada personagem com participação ativa (jogador, nível, pontos de vida, os seis atributos com o modificador e quantas rolagens o jogador fez na campanha). Jogadores, inclusive os participantes, e outros mestres são recusados.
- Caso de uso: UC06 "Usar escudo do mestre" ganha requisito (RF26) e descrição detalhada.
- Código: `IEscudoMestre` (Subject), `EscudoMestre` (RealSubject, monta a visão), `EscudoMestreProtegido` (Proxy de proteção, reusa a cadeia `mestreDaCampanha` do ADR-0013), `VisaoEscudo`, `AbrirEscudoMestreComando`, `FacadeSingletonController::abrirEscudoMestre` e a opção "8. Escudo do mestre" no menu de campanhas. Decisão registrada no ADR-0014.

## Fora do escopo

- Rolagens ocultas (feitas atrás do escudo, sem aparecer para o grupo) e anotações secretas do mestre: exigiriam mudar o formato de `rolagens.dat` e o histórico visível ao grupo (RF24).
- Editar fichas pelo escudo: a edição continua no UC12, pelo dono.
- NPCs (UC11) no escudo.
- Sessão de usuário autenticado: quem age continua informado pelo ID.

## Impacto

- Specs: `campanhas` (RF26 novo).
- Documentos: casos de uso (UC06, README), glossário, `07-arquitetura/` (README e ADR-0014), `08-projeto.md`, `00-entregas.md`.
