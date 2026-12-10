## ADDED Requirements

### Requirement: RF26 — Abrir o escudo do mestre
O sistema DEVE permitir que o mestre de uma campanha abra o escudo do mestre informando o seu ID e o ID da campanha. O escudo DEVE exibir o nome, o status, a quantidade de jogadores ativos e o limite da campanha, o total de rolagens dela e, para cada personagem com participação ativa, o login do jogador, o nome, o nível, os pontos de vida, os seis atributos com o modificador e quantas rolagens o jogador fez na campanha. Só o mestre da campanha DEVE poder abrir o escudo: jogadores, inclusive os que participam, e outros mestres DEVEM ser recusados sem ver nenhuma ficha.

**Prioridade:** Importante
**Casos de uso:** UC06

#### Scenario: Mestre abre o escudo
- **GIVEN** o usuário 1 é o mestre da campanha 1 "Phandelver", com limite 4, e a jogadora "lia" participa com o personagem "Thorin" (nível 3, 27 PV, FOR 16, DES 12, CON 14, INT 8, SAB 10, CAR 13), sem rolagens
- **WHEN** o usuário informa o usuário 1 e a campanha 1
- **THEN** o sistema exibe "Escudo do mestre: Phandelver | Status: Ativa | Jogadores: 1/4 | Rolagens: 0", a linha "Thorin (jogador lia) | Nivel 3 | PV 27 | Rolagens: 0" e a linha "FOR 16 (+3) | DES 12 (+1) | CON 14 (+2) | INT 8 (-1) | SAB 10 (+0) | CAR 13 (+1)"

#### Scenario: Só participantes ativos e contagem de rolagens
- **GIVEN** a campanha 1 tem a jogadora "lia", com 2 rolagens, e o jogador "tor", que saiu da campanha, e o mestre fez 1 rolagem
- **WHEN** o mestre abre o escudo da campanha 1
- **THEN** o sistema exibe "Rolagens: 3" na linha da campanha e só a ficha de "lia", com "Rolagens: 2"

#### Scenario: Campanha sem jogadores
- **GIVEN** a campanha 2 do mestre 1 não tem participações ativas
- **WHEN** o mestre abre o escudo da campanha 2
- **THEN** o sistema exibe a linha da campanha e "Nenhum jogador ativo na campanha."

#### Scenario: Quem não é o mestre é recusado
- **GIVEN** o usuário 3 é jogador participante da campanha 1, ou o usuário 2 é mestre de outra campanha
- **WHEN** o usuário informa o usuário 3 (ou 2) e a campanha 1
- **THEN** o sistema exibe "Nao foi possivel abrir o escudo: Apenas o mestre da campanha pode abrir o escudo." e nenhuma ficha é exibida

#### Scenario: Campanha inexistente
- **GIVEN** não existe campanha de ID 9
- **WHEN** o mestre informa a campanha 9
- **THEN** o sistema exibe "Nao foi possivel abrir o escudo: Nao existe campanha com esse ID."
