# [UC19] Editar campanha

Este caso de uso é responsável por trocar o nome, a descrição, o limite de jogadores e o status (ativa ou encerrada) de uma campanha. O ID, o mestre e as participações não mudam. Encerrar a campanha é feito por aqui: uma campanha encerrada deixa de aceitar jogadores (UC09).

| Campo | Valor |
|---|---|
| **Ator** | Mestre (da campanha) |
| **Prioridade** | Importante |
| **Requisitos** | RF18, RF05, NF-USA-01, NF-USA-03, NF-CON-01 |
| **Interfaces** | TL06, TL07 |

**Entradas e pré-condições**
- O armazenamento já foi escolhido ao iniciar o sistema (TL01).
- A campanha já existe (UC05). Enquanto a autenticação (UC02) não guarda sessão, o ID do usuário que edita é informado no menu.
- Dados de entrada: ID do usuário, ID da campanha, nome, descrição, limite de jogadores e status.

**Saídas e pós-condições**
- Sucesso: a campanha guarda os novos dados, mantendo ID, mestre e participações.
- Falha: a campanha continua como estava e o Mestre vê o motivo da recusa.

## Fluxo principal

1. Este caso de uso se inicia quando o Mestre escolhe "Campanhas" no menu principal e depois "Editar campanha" (TL06).
2. O sistema pede o ID do usuário e o ID da campanha.
3. O Mestre informa os IDs [FA1].
4. O sistema busca a campanha [FE1] e exibe os dados atuais (TL07).
5. O sistema pede o nome, a descrição, o limite de jogadores e o status (1. Ativa, 2. Encerrada).
6. O Mestre informa os dados [FA1].
7. O sistema verifica se o usuário é o mestre da campanha [FE2].
8. O sistema valida os dados com as regras do UC05 e confere que o limite não fica abaixo dos jogadores ativos [FE3]. O nome da própria campanha não conta como repetido.
9. O sistema guarda a campanha no armazenamento escolhido [FE4].
10. O sistema exibe "Campanha atualizada com sucesso." e volta ao menu de campanhas.

## Fluxos secundários

**FE1 — Campanha inexistente (passo 4)**
1. O sistema exibe "Campanha nao encontrada." e volta ao menu de campanhas sem alterar nada.

**FE2 — Usuário que não é o mestre da campanha (passo 7)**
1. O sistema exibe "Nao foi possivel editar: Apenas o mestre da campanha pode editar a campanha." e volta ao menu sem alterar nada.

**FE3 — Dados inválidos (passo 8)**
1. O sistema exibe "Campanha invalida:" seguido da regra violada, por exemplo "O limite de jogadores nao pode ser menor que o numero de jogadores na campanha." (NF-USA-01), e volta ao menu sem alterar nada.

**FE4 — Falha ao gravar o arquivo binário (passo 9)**
1. O sistema desfaz a alteração em memória e exibe uma mensagem iniciada por "Falha no armazenamento:" (NF-CON-01).

**FA1 — Valor não numérico (passos 3 e 6)**
1. O sistema exibe "Valor invalido." e volta ao menu de campanhas (NF-USA-03).
