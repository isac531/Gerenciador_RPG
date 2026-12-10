# ADR-0011: Rolagem com histórico próprio, Participação como classe e sorteio injetável

- **Status:** aceito
- **Data:** 2026-12-08
- **Requisitos relacionados:** RF22–RF25, RF19–RF21, RF05, RF06, RF11, RF12, NF-CON-01, NF-MAN-01, NF-MAN-03

## Contexto

Com a campanha pronta ([ADR-0010](0010-campanha-participacoes-e-permissoes.md)), a Sprint 6 acrescenta a **Rolagem** (RF22 a RF25) e precisa decidir: onde guardar o histórico, como a rolagem se liga à participação que dá direito a rolar, como sortear os dados sem tornar os testes dependentes do acaso e o que acontece com as rolagens quando uma campanha, um usuário ou um personagem é excluído. O ADR-0010 deixou a `Participacao` como `struct` dentro da `Campanha`, sem ID nem repositório.

## Decisão

1. **Repositório próprio para o histórico.** `IRolagemRepositorio` (memória e `rolagens.dat`) guarda as rolagens fora da `Campanha`. O histórico só cresce e é lido por campanha; dentro do agregado, cada rolagem reescreveria o registro inteiro da campanha e a listagem de campanhas carregaria todo o histórico. Como a rolagem é imutável, o repositório não tem `atualizar`.
2. **`Participacao` continua no agregado, agora como classe.** Ela segue sem ID e sem repositório (ADR-0010: a regra "campanha cheia" e a gravação atômica dependem disso) e o formato de `campanhas.dat` não muda. O que faltava era comportamento: `estaAtiva()`, `ehDoJogador()`, `ehDoPersonagem()`, `encerrada()`, e na `Campanha` `participacaoAtivaDoJogador()`, `participacaoAtivaDoPersonagem()` e `ehMestre()`. Um jogador só tem uma participação ativa por campanha, então a consulta pelo jogador não é ambígua.
3. **A `Rolagem` referencia por IDs** (campanha, usuário autor e personagem, ou `SEM_ID` quando o autor é o mestre), não por um ID de participação. A participação não tem identidade própria e a saída preserva o histórico: uma chave para ela amarraria a rolagem a um registro que muda de status. O jogador rola com o personagem da participação ativa dele; ele não informa o personagem.
4. **Acesso** em `ControleRolagem`: rolam, veem o histórico e consultam o mestre da campanha e os jogadores com participação ativa. Quem saiu perde o acesso, inclusive de leitura, e o recupera ao voltar. A recusa é a `SemParticipacaoAtivaException`, subclasse de `PermissaoNegadaException`; ID inexistente continua `IdInvalidoException`. A permissão é conferida antes da validação dos dados.
5. **Expressão e validação.** `analisarExpressao` só lê o formato `NdX+M`; os limites (1 a 20 dados, D4 a D100, modificador de -100 a +100, motivo de até 100 caracteres) ficam em regras Strategy (`IRegraRolagem`), aplicadas ao `DadosRolagem` **antes** de qualquer sorteio ou gravação. Números gigantes são limitados a 1.000.000 na leitura, para a regra recusar com a mensagem certa sem estouro.
6. **Sorteio injetável.** `ISorteador` (`sortear(minimo, maximo)`) fica na `business/sorteio`, junto com o `SorteadorPadrao` (`std::mt19937` com semente de `std::random_device` e `std::uniform_int_distribution`). O `ControleRolagem` recebe o sorteador por referência e `FacadeSingletonController::inicializar` aceita um `ISorteador*` opcional (se não vier, a fachada cria o padrão). Os testes usam um sorteador de valores combinados e conferem os limites pedidos; o `SorteadorPadrao` com semente fixa é determinístico.
7. **Total e expressão calculados.** A `Rolagem` guarda os dados e os valores sorteados; `total()` e `expressao()` são derivados, para nunca divergirem do que foi sorteado. O repositório em arquivo confere ao carregar que a quantidade de resultados é igual à de dados e que cada resultado está entre 1 e as faces.
8. **Exclusão em cascata e histórico.** Excluir a campanha apaga o histórico dela; excluir o usuário apaga as rolagens que ele fez e as das campanhas que ele conduzia; excluir um personagem ou sair da campanha **mantém** as rolagens (o histórico é registro, e a interface mostra "?" quando o personagem não existe mais).
9. **Contratos alterados** (os testes foram ajustados): `FacadeSingletonController::inicializar` recebe o `IRolagemRepositorio` e o `ISorteador*` opcional; `FabricaRepositorio` ganha `criarRepositorioRolagens()` e `Repositorios::rolagens`; `FabricaArquivoBinario` recebe também `rolagens.dat`; `ExcluirCampanhaComando`, `ExcluirUsuarioComando` e `ContarEntidadesComando` passam a receber o `ControleRolagem`; `QuantidadeEntidades` ganha `rolagens`; o `Makefile` ganha `business/sorteio`.

## Alternativas consideradas

| Alternativa | Por que não |
|---|---|
| Guardar as rolagens dentro da `Campanha` | Cada rolagem regravaria o registro inteiro da campanha e a listagem de campanhas carregaria todo o histórico; o arquivo de campanhas cresceria sem limite |
| Dar ID e repositório próprios à `Participacao` | Dois repositórios para manter coerentes, "entrar" viraria duas gravações e o formato de `campanhas.dat` mudaria sem necessidade. Os IDs da campanha, do usuário e do personagem já identificam a rolagem |
| O jogador informar o personagem na rolagem | Abriria a porta para rolar com o personagem de outro jogador ou de outra campanha; a participação ativa já diz qual é |
| `std::rand()` ou gerador global dentro do controle | Não dá para controlar nos testes e a semente fica escondida. A interface isola o acaso |
| `std::function<int(int, int)>` no lugar de `ISorteador` | Funcionaria, mas o projeto já usa interfaces para as dependências (`ILogger`, repositórios), e a interface permite registrar as chamadas nos testes |
| Guardar o total na rolagem | Pode divergir dos valores sorteados (arquivo editado ou corrompido); calculado, não diverge |
| Apagar as rolagens do personagem ao excluí-lo | Reescreve o histórico da mesa por causa de uma exclusão da ficha. As do usuário saem porque o autor deixa de existir |
| Só jogadores rolarem | O mestre rola o tempo todo (monstros, armadilhas, testes ocultos no futuro escudo do mestre) |

## Consequências

- Positivas: o sorteio é testável com valores exatos; as regras de acesso e de dados são testadas sem interface; a `Participacao` ganha comportamento sem mudar o arquivo de campanhas; o histórico não pesa nas campanhas; uma nova regra de rolagem é uma classe nova registrada no `ControleRolagem` (NF-MAN-02).
- Negativas / riscos: a assinatura de `inicializar` mudou de novo (testes e `main.cpp` ajustados); a rolagem pode citar personagens ou usuários que já não existem (a interface mostra "?"); se a exclusão da campanha falhar depois de apagar a campanha, o histórico fica órfão em `rolagens.dat` (inalcançável, pois os IDs de campanha não são reaproveitados); sem sessão, qualquer um que informe o ID do mestre ou do jogador age como ele (o RF07 ainda não guarda sessão); o `std::uniform_int_distribution` não garante a mesma sequência entre bibliotecas padrão, então a semente fixa vale só dentro de um mesmo compilador.
