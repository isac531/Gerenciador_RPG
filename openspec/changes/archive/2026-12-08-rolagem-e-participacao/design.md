# Design: Rolagem de dados e evolução da Participação

## Modelo

| Classe | Papel |
|---|---|
| `Rolagem` | Entidade imutável: ID, campanha, usuário autor, personagem (ou `SEM_ID` para o mestre), `DadosRolagem`, valores sorteados e data e hora. O total e a expressão (`2d6+3`) são calculados a partir dos dados, nunca guardados, para não ficarem fora de sincronia. |
| `DadosRolagem` | Quantidade, faces, modificador e motivo: o pedido, como a `Ficha` é para o personagem. É o que as regras de validação conferem **antes** do sorteio. |
| `ExpressaoRolagem` (`analisarExpressao`, `formatarExpressao`) | Lê e escreve o formato `NdX+M`. Só cuida do formato; os limites são das regras. Números gigantes são limitados a 1.000.000 para as regras os recusarem com a mensagem do limite certo, sem estouro de `int`. Espaços valem entre os elementos, nunca dentro de um número. |
| `TipoDado` | `ehTipoDadoValido(faces)` e `nomeDoDado(faces)`: D4, D6, D8, D10, D12, D20 e D100. |

## Participação

A `Participacao` continua **dentro** da `Campanha` (ADR-0010) e sem ID nem repositório próprio. Ganha o que faltava para sustentar as rolagens:

- classe imutável com `estaAtiva()`, `ehDoJogador()`, `ehDoPersonagem()` e `encerrada()` (cópia com status SAIU);
- na `Campanha`: `participacaoAtivaDoJogador()`, `participacaoAtivaDoPersonagem()` e `ehMestre()`. Um jogador tem no máximo uma participação ativa por campanha, então a consulta pelo jogador é inequívoca;
- o vínculo com a `Rolagem` é por IDs (campanha, usuário e personagem), sem chave estrangeira para a participação, porque a participação não tem identidade própria e a saída preserva o histórico.

O formato de `campanhas.dat` não muda.

## Regras de acesso

O mestre da campanha e os jogadores com participação ativa podem rolar, listar e consultar. A ordem das verificações em `ControleRolagem`: campanha existe, usuário existe, acesso (`SemParticipacaoAtivaException`, subclasse de `PermissaoNegadaException`), expressão e limites, sorteio, gravação. Permissão vem antes dos dados, como no `ControleCampanha`. Jogador que saiu perde o acesso, inclusive de leitura; se voltar, volta a ver o histórico inteiro.

## Validação (Strategy)

`IRegraRolagem` com `QuantidadeDadosRegra`, `TipoDadoRegra`, `ModificadorRolagemRegra` e `MotivoRolagemRegra`, registradas no `ControleRolagem` como as regras de campanha no `ControleCampanha`. Falha de formato é `ExpressaoRolagemInvalidaException`; as outras são subclasses de `RolagemInvalidaException`.

## Sorteio

`ISorteador` (`sortear(minimo, maximo)`) fica na `business`, em `business/sorteio/`, junto com o `SorteadorPadrao` (`std::mt19937` com semente de `std::random_device`, distribuição uniforme). O `ControleRolagem` recebe o sorteador por referência; a fachada usa o `SorteadorPadrao` quando `inicializar` não recebe outro. Os testes injetam um sorteador de valores combinados e conferem os totais e os limites pedidos a cada sorteio (ADR-0011).

## Persistência (ADR-0001 e ADR-0005)

`IRolagemRepositorio` (adicionar, buscar, listarPorCampanha, removerDaCampanha, removerDoUsuario, quantidade), com `RepositorioRolagemMemoria` e `RepositorioRolagemArquivoBinario` (`rolagens.dat`), no mesmo molde do de campanhas: grava o arquivo inteiro a cada alteração e desfaz a alteração em memória se a gravação falhar. Não há `atualizar`: a rolagem é imutável. Ao carregar, o repositório confere que a quantidade de resultados é igual à de dados e que cada resultado está entre 1 e as faces; arquivo incoerente lança `FalhaArmazenamentoException`.

## Comandos e fachada (ADR-0004, ADR-0006 e ADR-0008)

`RealizarRolagemComando`, `ListarRolagensComando` e `BuscarRolagemComando`, todos `ComandoComResultado<T>`, expostos por `realizarRolagem`, `listarRolagens`, `buscarRolagem` e `obterQuantidadeRolagens`. A UI só conversa com a fachada. Os comandos de gestão da participação (`EntrarNaCampanhaComando` e `SairDaCampanhaComando`) já existem e não mudaram.

## Integridade entre entidades

1. `ExcluirCampanhaComando`: depois de excluir a campanha (que confere a permissão), apaga o histórico dela.
2. `ExcluirUsuarioComando`: apaga as rolagens das campanhas do mestre, as rolagens feitas pelo usuário, as campanhas, as participações dos personagens e, por fim, os personagens e o usuário.
3. `ExcluirPersonagemComando`: **não** apaga rolagens. O histórico é registro; a interface mostra "?" quando o personagem não existe mais.
4. `ContarEntidadesComando`: `QuantidadeEntidades` ganha `rolagens`.

## Interface

Opção "7. Rolagens" no menu de campanhas abre o `MenuRolagens`: rolar dados, histórico da campanha e consultar rolagem.
