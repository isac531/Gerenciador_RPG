# [UC05] Criar campanha

Este caso de uso é responsável por criar uma campanha e ligá-la ao usuário Mestre que vai conduzi-la (Usuário Mestre 1 → * Campanha). A campanha nasce ativa e sem jogadores. Nos moldes do UC07 (que virou "Criar personagem"), o antigo "UC05 Gerenciar campanha" foi dividido em UC05 Criar campanha, UC18 Listar campanhas, UC19 Editar campanha e UC20 Excluir campanha.

| Campo | Valor |
|---|---|
| **Ator** | Mestre |
| **Prioridade** | Essencial |
| **Requisitos** | RF16, RF05, NF-USA-01, NF-USA-03, NF-CON-01 |
| **Interfaces** | TL06, TL07 |

**Entradas e pré-condições**
- O armazenamento já foi escolhido ao iniciar o sistema (TL01).
- O mestre já tem conta com papel Mestre (UC01). Enquanto a autenticação (UC02) não guarda sessão, o ID do mestre é informado no menu.
- Dados de entrada: ID do usuário mestre, nome, descrição (pode ficar vazia) e limite de jogadores.

**Saídas e pós-condições**
- Sucesso: a campanha está guardada com um ID gerado pelo sistema, ligada ao mestre, ativa e sem participantes, e aparece na listagem (UC18).
- Falha: nada é alterado e o Mestre vê o motivo da recusa.

## Fluxo principal

1. Este caso de uso se inicia quando o Mestre escolhe "Campanhas" no menu principal e depois "Criar campanha" (TL06).
2. O sistema pede o ID do usuário mestre.
3. O Mestre informa o ID [FA1].
4. O sistema pede o nome, a descrição e o limite de jogadores (1 a 12) (TL07).
5. O Mestre informa os dados [FA1].
6. O sistema verifica se existe usuário com o ID informado [FE1] e se o papel dele é Mestre [FE2].
7. O sistema valida os dados: nome de 1 a 40 caracteres e que ainda não existe entre as campanhas do mesmo mestre, descrição de até 200 caracteres e limite de 1 a 12 [FE3].
8. O sistema gera o próximo ID de campanha e guarda a campanha ativa, sem participantes, no armazenamento escolhido [FE4].
9. O sistema exibe "Campanha criada com sucesso. ID: " seguido do ID gerado e volta ao menu de campanhas.

## Fluxos secundários

**FE1 — Mestre inexistente (passo 6)**
1. Caso não exista usuário com o ID informado, o sistema exibe "Nao foi possivel criar: Nao existe usuario com esse ID para ser o mestre.".
2. O caso de uso volta ao menu de campanhas sem alterar nada.

**FE2 — Usuário que não é Mestre (passo 6)**
1. Caso o usuário tenha papel Jogador, o sistema exibe "Nao foi possivel criar: Apenas usuarios com papel Mestre podem criar campanhas." (ADR-0002).
2. O caso de uso volta ao menu de campanhas sem alterar nada.

**FE3 — Dados inválidos (passo 7)**
1. Caso algum campo viole uma regra, o sistema exibe "Campanha invalida:" seguido da regra violada, por exemplo "O nome da campanha deve ter de 1 a 40 caracteres." ou "O mestre ja tem uma campanha com esse nome." (NF-USA-01).
2. O caso de uso volta ao menu de campanhas sem alterar nada.

**FE4 — Falha ao gravar o arquivo binário (passo 8)**
1. Caso a gravação de `campanhas.dat` falhe, o sistema desfaz a criação em memória e exibe uma mensagem iniciada por "Falha no armazenamento:" (NF-CON-01).
2. O sistema continua em execução e volta ao menu de campanhas.

**FA1 — Valor não numérico (passos 3 e 5)**
1. Caso o Mestre digite algo que não é número no ID ou no limite de jogadores, o sistema exibe "Valor invalido." e volta ao menu de campanhas (NF-USA-03).
