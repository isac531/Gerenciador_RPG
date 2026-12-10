# ADR-0014: Proxy de proteção para o Escudo do Mestre

- **Status:** aceito
- **Data:** 2026-12-09
- **Requisitos relacionados:** RF26, UC06, NF-MAN-01

## Contexto

O projeto final pede um terceiro padrão ainda não usado, de acordo com o documento de requisitos. A visão (§2.3) promete o **Escudo do Mestre** (UC06): uma visão da campanha que só o mestre tem. O RF26 a define: a ficha completa dos participantes ativos e as rolagens da campanha, numa tela só. Montar essa visão lê a campanha, todas as fichas e todo o histórico de rolagens; mostrar isso a um jogador vazaria a ficha dos colegas. A regra de acesso ("só o mestre desta campanha") é diferente da regra de montagem, e as duas mudam por motivos diferentes.

## Decisão

Usar o padrão **Proxy**, na variante **de proteção**: um objeto com a mesma interface do escudo real controla o acesso a ele.

| Papel | Classe | O que faz |
|---|---|---|
| Subject | `IEscudoMestre` (`business/escudo`) | `abrir(idCampanha, idUsuario)` → `VisaoEscudo` |
| RealSubject | `EscudoMestre` | Monta a visão a partir dos repositórios de campanhas, usuários, personagens e rolagens. Não confere quem pede |
| Proxy | `EscudoMestreProtegido` | Guarda uma referência ao real; confere "campanha existe → é o mestre dela" com a cadeia `CadeiasChecagem::mestreDaCampanha` ([ADR-0013](0013-chain-of-responsibility-checagens.md)) e só então repassa. Quem não é o mestre é recusado antes de qualquer ficha ser lida |
| Client | `AbrirEscudoMestreComando` (Command, [ADR-0008](0008-fachada-command.md)) | Recebe `const IEscudoMestre&`; não sabe se é o proxy |

- A `FacadeSingletonController` cria o real e o proxy em `inicializar()` e entrega aos comandos **apenas o proxy**; nenhuma outra classe recebe o `EscudoMestre`. A `ui` chama `abrirEscudoMestre(idCampanha, idUsuario)` e mostra a visão (opção 8 do menu de campanhas, TL11).
- `VisaoEscudo` é um valor (cópia da campanha e das fichas): quem recebe não consegue alterar nada pelo escudo.
- O comando registra no log a abertura (informação) e a recusa (aviso), como os outros comandos de campanha.

## Alternativas consideradas

| Alternativa | Por que não |
|---|---|
| Conferir o mestre dentro do `EscudoMestre` | Mistura duas responsabilidades (montar e proteger); testar a montagem exigiria sempre montar um mestre válido, e trocar a regra de acesso (por exemplo, quando houver sessão autenticada, RF07) mexeria na classe que monta a visão |
| Conferir no comando | Cada cliente novo do escudo (outro comando, um relatório) teria de lembrar de conferir; com o proxy, quem tem o objeto já tem o acesso controlado |
| Decorator | A estrutura é parecida, mas o Decorator acrescenta comportamento ao resultado; aqui o objetivo é **controlar o acesso** ao objeto real, que é a intenção do Proxy |
| Rolagens ocultas no escudo | Exigiria mudar o formato de `rolagens.dat` e a regra "o histórico é visível ao grupo" (RF24); fica fora do escopo da change `escudo-do-mestre` |

## Consequências

- Positivas: a regra de acesso fica num único lugar e reusa a cadeia de checagens; o escudo real é simples e testável isolado; o cliente só conhece a interface (os testes trocam o real por um espião e conferem que ele nem é chamado quando o pedido é recusado). Quando houver sessão autenticada, basta outro proxy (ou um novo elo na cadeia).
- Negativas / riscos: duas classes para uma funcionalidade pequena; a proteção vale enquanto ninguém além da fachada tiver acesso ao `EscudoMestre` (garantido por ele ser membro privado da fachada).
