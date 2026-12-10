# [UC06] Usar escudo do mestre

Este caso de uso é responsável por mostrar ao mestre de uma campanha, numa única tela, o que ele precisa para conduzir a sessão e que os jogadores não veem juntos: a ficha completa de cada personagem com participação ativa e as rolagens da mesa (glossário: Escudo do Mestre). O acesso é exclusivo do mestre da campanha (padrão Proxy de proteção, ADR-0014).

| Campo | Valor |
|---|---|
| **Ator** | Mestre (da campanha) |
| **Prioridade** | Importante |
| **Requisitos** | RF26, RF05, NF-USA-03 |
| **Interfaces** | TL06, TL11 |

**Entradas e pré-condições**
- O armazenamento já foi escolhido ao iniciar o sistema (TL01).
- A campanha existe (UC05).
- Dados de entrada: ID do usuário que pede e ID da campanha.

**Saídas e pós-condições**
- Sucesso: o sistema exibe a campanha (nome, status, jogadores ativos e limite, total de rolagens) e, para cada personagem com participação ativa, o jogador, o nível, os pontos de vida, os seis atributos com o modificador e quantas rolagens o jogador fez na campanha. Nada é alterado.
- Falha: nenhuma ficha é exibida e o usuário vê o motivo da recusa.

## Fluxo principal

1. Este caso de uso se inicia quando o usuário escolhe "Campanhas" no menu principal e depois "Escudo do mestre" (TL06).
2. O sistema pede o ID do usuário e o ID da campanha (TL11).
3. O usuário informa os dois IDs [FA1].
4. O sistema verifica se a campanha existe [FE1].
5. O sistema verifica se o usuário é o mestre da campanha [FE2].
6. O sistema monta o escudo com as fichas dos participantes ativos e as rolagens da campanha e o exibe [FA2].
7. O sistema volta ao menu de campanhas.

## Fluxos secundários

**FE1 — Campanha inexistente (passo 4)**
1. O sistema exibe "Nao foi possivel abrir o escudo: Nao existe campanha com esse ID." e volta ao menu.

**FE2 — Usuário não é o mestre da campanha (passo 5)**
1. O sistema exibe "Nao foi possivel abrir o escudo: Apenas o mestre da campanha pode abrir o escudo." e volta ao menu, sem ler nenhuma ficha. Vale para jogadores, inclusive os que participam da campanha, e para mestres de outras campanhas.

**FA1 — Valor não numérico (passo 3)**
1. O sistema exibe "Valor invalido." e volta ao menu de campanhas (NF-USA-03).

**FA2 — Campanha sem jogadores ativos (passo 6)**
1. O sistema exibe a linha da campanha e "Nenhum jogador ativo na campanha.".
