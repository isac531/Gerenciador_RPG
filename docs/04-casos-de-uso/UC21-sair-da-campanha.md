# [UC21] Sair da campanha

Este caso de uso é responsável por tirar um personagem de uma campanha. A participação não é apagada: ela passa a ter o status "saiu" e fica no histórico da campanha (glossário: Participação), e a vaga volta a ficar livre.

| Campo | Valor |
|---|---|
| **Ator** | Jogador (dono do personagem) ou Mestre (da campanha) |
| **Prioridade** | Importante |
| **Requisitos** | RF21, RF05, NF-USA-03, NF-CON-01 |
| **Interfaces** | TL06, TL08 |

**Entradas e pré-condições**
- O armazenamento já foi escolhido ao iniciar o sistema (TL01).
- O personagem participa da campanha com status ativa (UC09).
- Dados de entrada: ID do usuário que age, ID da campanha e ID do personagem.

**Saídas e pós-condições**
- Sucesso: a participação do personagem passa a "saiu", a campanha tem uma vaga a mais e o jogador pode entrar de novo (UC09), o que cria uma nova participação.
- Falha: nada é alterado e o usuário vê o motivo da recusa.

## Fluxo principal

1. Este caso de uso se inicia quando o usuário escolhe "Campanhas" no menu principal e depois "Sair de campanha" (TL06).
2. O sistema pede o ID do usuário, o ID da campanha e o ID do personagem (TL08).
3. O usuário informa os três IDs [FA1].
4. O sistema verifica se a campanha existe e se o personagem tem participação ativa nela [FE1].
5. O sistema verifica se o usuário é o dono do personagem ou o mestre da campanha [FE2].
6. O sistema marca a participação como "saiu" e guarda a campanha no armazenamento escolhido [FE3].
7. O sistema exibe "Personagem saiu da campanha com sucesso." e volta ao menu de campanhas.

## Fluxos secundários

**FE1 — Campanha ou participação inexistente (passo 4)**
1. O sistema exibe "Nao foi possivel sair:" seguido de "Nao existe campanha com esse ID." ou "Esse personagem nao participa da campanha." e volta ao menu sem alterar nada.

**FE2 — Usuário sem permissão (passo 5)**
1. O sistema exibe "Nao foi possivel sair: Apenas o dono do personagem ou o mestre da campanha pode tirar o personagem dela." e volta ao menu sem alterar nada.

**FE3 — Falha ao gravar o arquivo binário (passo 6)**
1. O sistema desfaz a alteração em memória e exibe uma mensagem iniciada por "Falha no armazenamento:" (NF-CON-01).

**FA1 — Valor não numérico (passo 3)**
1. O sistema exibe "Valor invalido." e volta ao menu de campanhas (NF-USA-03).
