# Proposta: Rolagem de dados e evolução da Participação (Sprint 6)

## Por quê

A campanha (RF16 a RF21) já reúne o Mestre e os personagens dos jogadores por meio de participações, mas ninguém ainda joga: a visão (problema P4) e o glossário descrevem a **Rolagem** como o registro dos dados lançados na campanha, com o resultado, o autor e a data e hora, visível ao grupo. O UC08 "Fazer rolagem" é o caso de uso que faltava para a mesa funcionar. Ao mesmo tempo, a `Participacao` era só uma `struct` de dados; para sustentar a regra "só rola quem participa" ela precisa de comportamento próprio e de uma consulta clara na `Campanha`.

## O que muda

- **ADDED** (capacidade nova `rolagens`) RF22 Fazer rolagem, RF23 Validar a expressão e os limites da rolagem, RF24 Listar rolagens da campanha e RF25 Consultar rolagem.
- **Expressão `NdX+M`**: de 1 a 20 dados dos tipos D4, D6, D8, D10, D12, D20 e D100, modificador de -100 a +100 e motivo opcional de até 100 caracteres. O sorteio é uniforme, entre 1 e o número de faces, e o total é a soma dos dados mais o modificador.
- **Permissões** (ADR-0002 e ADR-0010): rolam, veem o histórico e consultam rolagens o mestre da campanha e os jogadores com **participação ativa** nela. Quem nunca entrou, saiu ou foi tirado da campanha é recusado. O jogador rola com o personagem da participação ativa; a rolagem do mestre não tem personagem.
- **MODIFIED** (capacidade `campanhas`) RF19: excluir a campanha apaga o histórico de rolagens dela; RF20: a participação ativa dá direito a rolar; RF21: sair tira o acesso às rolagens, mas as rolagens feitas ficam no histórico.
- **MODIFIED** (capacidade `usuarios`) RF05: o arquivo `rolagens.dat` entra na lista; RF06: excluir um usuário apaga as rolagens dele e o histórico das campanhas que ele conduz.
- **MODIFIED** (capacidade `personagens`) RF11: excluir um personagem mantém as rolagens dele no histórico; RF12: a contagem de entidades inclui as rolagens.
- **Participação evoluída**: `Participacao` deixa de ser `struct` e vira classe imutável (`estaAtiva`, `ehDoJogador`, `ehDoPersonagem`, `encerrada`); `Campanha` ganha `participacaoAtivaDoJogador`, `participacaoAtivaDoPersonagem` e `ehMestre`. O formato de `campanhas.dat` não muda.
- Casos de uso: UC08 "Fazer rolagem" ganha requisitos (RF22 e RF23); novos UC22 Listar rolagens da campanha e UC23 Consultar rolagem.
- Código: `Rolagem`, `DadosRolagem`, `ExpressaoRolagem`, `TipoDado`, `ISorteador` e `SorteadorPadrao`, `IRolagemRepositorio` (memória e arquivo binário, via Abstract Factory), `ControleRolagem`, regras de validação (`IRegraRolagem`), três comandos (`RealizarRolagemComando`, `ListarRolagensComando`, `BuscarRolagemComando`), operações na fachada e o submenu "Rolagens" dentro do menu de campanhas.
- Contratos alterados: `FacadeSingletonController::inicializar` recebe também o repositório de rolagens e, opcionalmente, um `ISorteador`; `FabricaRepositorio` ganha `criarRepositorioRolagens()`; `ExcluirCampanhaComando`, `ExcluirUsuarioComando` e `ContarEntidadesComando` passam a receber o `ControleRolagem`. Decisão registrada no ADR-0011.

## Fora do escopo

- Escudo do mestre (UC06): rolagens ocultas, visíveis só ao mestre. Todas as rolagens deste pedido são visíveis ao grupo.
- Rolagens com tipos de dado mistos (como `1d20+1d6`), vantagem e desvantagem, e dados de atributo ou de perícia calculados a partir da ficha.
- Editar ou apagar uma rolagem avulsa: o histórico só some junto com a campanha ou com o autor.
- Sessões de jogo (agrupar rolagens por sessão) e bloquear rolagens em campanha encerrada.
- Sessão de usuário autenticado: quem age é informado pelo ID, como nas campanhas.

## Impacto

- Specs: capacidade nova `rolagens`; `campanhas` (RF19, RF20 e RF21), `usuarios` (RF05 e RF06) e `personagens` (RF11 e RF12) modificados.
- Documentos: casos de uso (UC08, UC22 e UC23, README e diagrama), interface (TL09 e TL10), análise, `07-arquitetura/` (README e ADR-0011), `08-projeto.md`, `00-entregas.md` e `README.md`.
