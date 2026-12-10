# [UC08] Fazer rolagem

Este caso de uso é responsável por lançar dados em uma campanha: o sistema lê a expressão `NdX+M`, sorteia cada dado, calcula o total e registra a rolagem no histórico da campanha, com o autor e a data e hora. Só o Mestre da campanha e os Jogadores com participação ativa (UC09) podem rolar. Os casos de uso UC22 Listar rolagens da campanha e UC23 Consultar rolagem mostram o histórico a quem tem acesso.

| Campo | Valor |
|---|---|
| **Ator** | Mestre (da campanha) ou Jogador (com participação ativa) |
| **Prioridade** | Essencial |
| **Requisitos** | RF22, RF23, RF05, NF-USA-01, NF-USA-03, NF-CON-01 |
| **Interfaces** | TL06, TL09 |

**Entradas e pré-condições**
- O armazenamento já foi escolhido ao iniciar o sistema (TL01).
- A campanha já existe (UC05). Se quem rola é um Jogador, ele já entrou na campanha com um personagem (UC09) e não saiu dela (UC21). Enquanto a autenticação (UC02) não guarda sessão, os IDs são informados no menu.
- Dados de entrada: ID da campanha, ID do usuário, expressão dos dados e motivo (opcional).
- Expressão: `NdX+M` ou `NdX-M`, com 1 a 20 dados (N vale 1 se omitido), dado D4, D6, D8, D10, D12, D20 ou D100, e modificador de -100 a +100. Exemplos: `1d20`, `3d6+2`, `2d8-1`, `d20`. O motivo tem até 100 caracteres.

**Saídas e pós-condições**
- Sucesso: a rolagem está guardada com um ID gerado pelo sistema, com os valores sorteados, o total, o autor e a data e hora. O jogador rola com o personagem da participação ativa dele; a rolagem do Mestre não tem personagem.
- Falha: nada é sorteado nem registrado e o usuário vê o motivo da recusa.

## Fluxo principal

1. Este caso de uso se inicia quando o usuário escolhe "Campanhas" no menu principal, depois "Rolagens" e "Rolar dados" (TL06, TL09).
2. O sistema pede o ID da campanha e o ID do usuário.
3. O usuário informa os IDs [FA1].
4. O sistema pede a expressão dos dados e o motivo.
5. O usuário informa a expressão e, se quiser, o motivo [FA1].
6. O sistema verifica se a campanha e o usuário existem [FE1] e se o usuário é o Mestre da campanha ou tem participação ativa nela [FE2].
7. O sistema lê a expressão e valida a quantidade, o dado, o modificador e o motivo [FE3].
8. O sistema sorteia cada dado, entre 1 e o número de faces, e calcula o total (soma dos dados mais o modificador).
9. O sistema guarda a rolagem, com a data e hora de agora, no armazenamento escolhido [FE4].
10. O sistema exibe "Rolagem registrada. ID: " seguido do ID, e a linha da rolagem com o autor, a expressão, os resultados, o total e a data e hora, e volta ao menu de rolagens.

## Fluxos secundários

**FE1 — Campanha ou usuário inexistente (passo 6)**
1. O sistema exibe "Nao foi possivel rolar:" seguido de "Nao existe campanha com esse ID." ou "Nao existe usuario com esse ID." e volta ao menu de rolagens sem alterar nada.

**FE2 — Usuário sem participação ativa (passo 6)**
1. Caso o usuário não seja o Mestre da campanha e não tenha participação ativa nela (nunca entrou, saiu ou foi tirado, ou é Mestre de outra campanha), o sistema exibe "Nao foi possivel rolar: Apenas o mestre da campanha ou um jogador com participacao ativa pode usar as rolagens dela." (ADR-0002, ADR-0010).
2. O caso de uso volta ao menu de rolagens sem alterar nada.

**FE3 — Expressão ou limites inválidos (passo 7)**
1. Caso a expressão não siga o formato, o sistema exibe "Rolagem invalida: Expressao invalida. Use NdX+M, por exemplo 2d6+3.".
2. Caso um limite seja violado, o sistema exibe "Rolagem invalida:" seguido da regra, por exemplo "A quantidade de dados deve estar entre 1 e 20.", "O dado deve ser D4, D6, D8, D10, D12, D20 ou D100.", "O modificador deve estar entre -100 e +100." ou "O motivo da rolagem deve ter no maximo 100 caracteres." (NF-USA-01).
3. O caso de uso volta ao menu de rolagens sem alterar nada.

**FE4 — Falha ao gravar o arquivo binário (passo 9)**
1. Caso a gravação de `rolagens.dat` falhe, o sistema desfaz o registro em memória e exibe uma mensagem iniciada por "Falha no armazenamento:" (NF-CON-01).
2. O sistema continua em execução e volta ao menu de rolagens.

**FA1 — Valor não numérico (passos 3 e 5)**
1. Caso o usuário digite algo que não é número no ID da campanha ou do usuário, o sistema exibe "Valor invalido." e volta ao menu de rolagens (NF-USA-03).
