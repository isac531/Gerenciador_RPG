# ADR-0013: Chain of Responsibility nas checagens de campanha

- **Status:** aceito
- **Data:** 2026-12-09
- **Requisitos relacionados:** RF18, RF19, RF20, RF22, RF24, RF25, NF-MAN-02

## Contexto

Entrar em uma campanha (RF20) e usar as rolagens dela (RF22, RF24, RF25) começam pela mesma sequência de checagens, com variações: a campanha existe? o usuário existe? tem o papel certo? o personagem existe e é dele? a campanha está ativa? ele já participa? há vaga? ele é o mestre ou tem participação ativa? Até a S6.2 essas checagens eram `if`s em sequência dentro de `ControleCampanha::entrar` (oito `if`s), `ControleRolagem::rolar`, `listarDaCampanha` e `buscar` (com `exigirUsuario` e `exigirAcesso`) e `ControleCampanha::editar`/`excluir` (`exigirDoMestre`). "Campanha existe" e "usuário existe" estavam duplicados entre os dois controles, e acrescentar uma checagem (por exemplo, "campanha pausada não aceita rolagens") obrigaria a mexer no meio de métodos longos.

## Decisão

Usar o padrão **Chain of Responsibility**: cada checagem é um elo; o pedido percorre a cadeia até um elo recusar (lançando a exceção da regra violada) ou a cadeia terminar.

| Papel | Classe | O que faz |
|---|---|---|
| Handler | `ChecagemCampanha` (`business/checagem`) | Guarda o próximo elo; `encadear(proxima)` liga e devolve o elo ligado; `verificar(pedido)` (não virtual) chama `checar(pedido)` e, se passar, repassa ao próximo |
| Request | `PedidoCampanha` | IDs da campanha, do usuário e do personagem; os elos que buscam uma entidade a guardam no pedido (`campanha`, `usuario`, `personagem`, `participacao`), e o controle a usa sem buscar de novo |
| ConcreteHandler | `ChecagensCampanha.h`: `CampanhaExisteChecagem`, `UsuarioExisteChecagem`, `PapelExigidoChecagem`, `PersonagemExisteChecagem`, `PersonagemDoUsuarioChecagem`, `CampanhaAtivaChecagem`, `AindaNaoParticipaChecagem`, `CampanhaComVagaChecagem`, `MestreDaCampanhaChecagem`, `MestreOuParticipanteChecagem` | Uma condição cada, com a exceção e a mensagem que já existiam |
| Montagem | `CadeiasChecagem` (`entrarNaCampanha`, `usarRolagens`, `usuarioExiste`, `mestreDaCampanha`) | Define a ordem dos elos de cada caso de uso. A ordem é a das mensagens: a primeira regra violada é a que o usuário vê |
| Clientes | `ControleCampanha` (entrar, editar, excluir), `ControleRolagem` (rolar, listar, consultar) | Montam as cadeias no construtor e só chamam `verificar` |

Cadeias:

- **Entrar (UC09):** campanha existe → jogador existe → papel Jogador → personagem existe → personagem é dele → campanha ativa → ainda não participa → há vaga.
- **Usar rolagens (UC08, UC22, UC23):** campanha existe → usuário existe → mestre ou participação ativa.
- **Agir como mestre (UC19, UC20):** campanha existe → é o mestre dela.

As mensagens, as exceções e a ordem das checagens não mudaram: os testes de campanha e de rolagem passam sem alteração.

## Alternativas consideradas

| Alternativa | Por que não |
|---|---|
| Manter os `if`s em sequência | É o problema: duplicação entre os controles e métodos longos que mudam a cada regra nova |
| Extrair métodos privados (`exigirCampanha`, `exigirUsuario`...) num controle base | Reduz a duplicação, mas a ordem e a composição continuam escritas à mão em cada método, e a classe base acopla controles que não têm nada em comum além das checagens |
| Reaproveitar o Strategy das regras de validação (`IRegraCampanha`) | As regras de validação conferem **dados** (nome, limite) e são todas aplicadas; as checagens conferem **quem age** e dependem da ordem (uma lê o que a anterior buscou), e a cadeia para na primeira recusa |
| Cadeia em que cada elo decide se trata ou repassa (CoR "clássico", só um trata) | Aqui todos os elos precisam passar; o que importa é a ordem e a parada na primeira recusa. É a variante de cadeia de validação, descrita nos slides como "uma requisição passa por uma série de objetos até ser tratada" |

## Consequências

- Positivas: checagem nova = novo elo e uma linha na cadeia que precisa dela; "campanha existe" e "usuário existe" estão escritos uma vez; cada elo é testável isolado; os controles ficaram menores (`entrar` tem quatro linhas). O Proxy do Escudo do Mestre (S6.3c) pode reusar a cadeia `mestreDaCampanha`.
- Negativas / riscos: elos que leem o pedido (papel, dono, status) dependem de um elo anterior que o preencheu; a ordem certa fica em `CadeiasChecagem` e está documentada lá e aqui. As cadeias são objetos alocados uma vez por controle.
