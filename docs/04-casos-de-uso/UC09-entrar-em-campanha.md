# [UC09] Entrar em campanha

Este caso de uso é responsável por colocar um personagem de um Jogador em uma campanha, criando a participação (data de entrada e status ativa). Inclui o UC10 Associar personagem: a escolha do personagem que ocupa a vaga faz parte da mesma operação e a entrada só acontece com um personagem do próprio Jogador.

| Campo | Valor |
|---|---|
| **Ator** | Jogador |
| **Prioridade** | Essencial |
| **Requisitos** | RF20, RF05, NF-USA-01, NF-USA-03, NF-CON-01 |
| **Interfaces** | TL06, TL08 |

**Entradas e pré-condições**
- O armazenamento já foi escolhido ao iniciar o sistema (TL01).
- O Jogador já tem conta com papel Jogador (UC01) e já tem um personagem (UC07). A campanha já existe (UC05). Enquanto a autenticação (UC02) não guarda sessão, os IDs são informados no menu.
- Dados de entrada: ID da campanha, ID do usuário jogador e ID do personagem (UC10).

**Saídas e pós-condições**
- Sucesso: a campanha ganha uma participação ativa do personagem, com a data de entrada, e uma vaga a menos.
- Falha: nada é alterado e o Jogador vê o motivo da recusa.

## Fluxo principal

1. Este caso de uso se inicia quando o Jogador escolhe "Campanhas" no menu principal e depois "Entrar em campanha" (TL06).
2. O sistema pede o ID da campanha, o ID do usuário jogador e o ID do personagem (TL08).
3. O Jogador informa os três IDs [FA1].
4. O sistema verifica se a campanha, o usuário e o personagem existem [FE1].
5. O sistema verifica se o usuário tem papel Jogador [FE2] e se o personagem é dele [FE3] (UC10).
6. O sistema verifica se a campanha está ativa [FE4], se o jogador ainda não participa dela [FE5] e se há vaga [FE6].
7. O sistema registra a participação ativa com a data de agora e guarda a campanha no armazenamento escolhido [FE7].
8. O sistema exibe "Personagem entrou na campanha com sucesso." e volta ao menu de campanhas.

## Fluxos secundários

**FE1 — ID inexistente (passo 4)**
1. Caso a campanha, o usuário ou o personagem não exista, o sistema exibe "Nao foi possivel entrar:" seguido de "Nao existe campanha com esse ID.", "Nao existe usuario com esse ID para ser o jogador." ou "Nao existe personagem com esse ID.".
2. O caso de uso volta ao menu de campanhas sem alterar nada.

**FE2 — Usuário que não é Jogador (passo 5)**
1. O sistema exibe "Nao foi possivel entrar: Apenas usuarios com papel Jogador podem entrar em campanhas." (ADR-0002) e volta ao menu sem alterar nada.

**FE3 — Personagem de outro usuário (passo 5, UC10)**
1. O sistema exibe "Nao foi possivel entrar: O personagem nao pertence a esse jogador." e volta ao menu sem alterar nada.

**FE4 — Campanha encerrada (passo 6)**
1. O sistema exibe "Nao foi possivel entrar: A campanha esta encerrada e nao aceita jogadores." e volta ao menu sem alterar nada.

**FE5 — Jogador já participa (passo 6)**
1. O sistema exibe "Nao foi possivel entrar: Este jogador ja participa da campanha." e volta ao menu sem alterar nada. Um jogador controla um personagem por campanha; quem saiu (UC21) pode entrar de novo.

**FE6 — Campanha cheia (passo 6)**
1. O sistema exibe "Nao foi possivel entrar: A campanha ja atingiu o limite de jogadores." e volta ao menu sem alterar nada.

**FE7 — Falha ao gravar o arquivo binário (passo 7)**
1. Caso a gravação de `campanhas.dat` falhe, o sistema desfaz a alteração em memória e exibe uma mensagem iniciada por "Falha no armazenamento:" (NF-CON-01).
2. O sistema continua em execução e volta ao menu de campanhas.

**FA1 — Valor não numérico (passo 3)**
1. Caso o Jogador digite algo que não é número em algum ID, o sistema exibe "Valor invalido." e volta ao menu de campanhas (NF-USA-03).
