# rolagens Specification

## Purpose
Rolagens de dados nas campanhas (Sprint 6): o mestre e os jogadores com participação ativa lançam dados na notação `NdX+M` (D4, D6, D8, D10, D12, D20 e D100), o sistema sorteia e registra o resultado, o total, o autor e a data e hora, e o histórico fica visível ao grupo. Inclui a validação da expressão e dos limites, a listagem do histórico por campanha e a consulta de uma rolagem.

## Requirements

### Requirement: RF22 — Fazer rolagem
O sistema DEVE permitir rolar dados em uma campanha informando o ID da campanha, o ID do usuário, a expressão dos dados no formato `NdX+M` e um motivo opcional. Só o mestre da campanha e os jogadores com participação ativa nela DEVEM poder rolar. O sistema DEVE sortear cada dado entre 1 e o número de faces, calcular o total (soma dos dados mais o modificador), registrar a rolagem com o ID gerado automaticamente (sem reaproveitar IDs), o autor, a campanha e a data e hora, e exibir o resultado. O jogador rola com o personagem da participação ativa dele; a rolagem do mestre não tem personagem.

**Prioridade:** Essencial
**Casos de uso:** UC08

#### Scenario: Jogador rola dados
- **GIVEN** o jogador de ID 2 participa da campanha 1 com o personagem 1 "Thorin", e o sorteio dá 17
- **WHEN** o usuário informa a campanha 1, o usuário 2, a expressão "1d20+3" e o motivo "Ataque"
- **THEN** o sistema exibe "Rolagem registrada. ID: 1" e a linha "ID: 1 | Campanha: 1 | Autor: lia (Thorin) | 1d20+3 | Resultados: [17] | Total: 20 | " seguida da data e hora, com o motivo "Ataque" abaixo

#### Scenario: Mestre rola dados
- **GIVEN** o usuário 1 é o mestre da campanha 1, e o sorteio dá 4, 5 e 6
- **WHEN** o usuário informa a campanha 1, o usuário 1 e a expressão "3d6+2"
- **THEN** o sistema exibe "Rolagem registrada." e a linha com "Autor: isac (mestre)", "Resultados: [4, 5, 6]" e "Total: 17"

#### Scenario: IDs automáticos e sem reaproveitamento
- **GIVEN** existem as rolagens de ID 1 e 2 e a campanha delas foi excluída
- **WHEN** o mestre de outra campanha faz uma nova rolagem
- **THEN** o sistema exibe "Rolagem registrada. ID: 3"

#### Scenario: Usuário sem participação ativa
- **GIVEN** o jogador de ID 3 não participa da campanha 1, ou saiu dela, ou é o mestre de outra campanha
- **WHEN** o usuário informa a campanha 1 e o usuário 3
- **THEN** o sistema exibe "Nao foi possivel rolar: Apenas o mestre da campanha ou um jogador com participacao ativa pode usar as rolagens dela." e nada é registrado

#### Scenario: Campanha ou usuário inexistente
- **GIVEN** não existe campanha de ID 9 nem usuário de ID 9
- **WHEN** o usuário informa a campanha 9 ou o usuário 9
- **THEN** o sistema exibe "Nao foi possivel rolar:" seguido de "Nao existe campanha com esse ID." ou "Nao existe usuario com esse ID." e nada é registrado

#### Scenario: Rolagem persistida
- **GIVEN** o sistema foi iniciado com a opção "Arquivo binario" e o mestre fez uma rolagem "2d6+1" com o motivo "Iniciativa"
- **WHEN** o sistema é fechado e iniciado de novo com a mesma opção
- **THEN** o histórico da campanha mostra a mesma rolagem, com os mesmos resultados, o mesmo total, o motivo e a mesma data e hora

#### Scenario: Falha ao gravar
- **GIVEN** a gravação de `rolagens.dat` falha
- **WHEN** o mestre faz uma rolagem
- **THEN** o sistema exibe "Falha no armazenamento:" seguido do motivo e nenhuma rolagem é registrada

### Requirement: RF23 — Validar a expressão e os limites da rolagem
O sistema DEVE aceitar a expressão de dados no formato `NdX+M` ou `NdX-M` (por exemplo "1d20", "3d6+2", "2d8-1"), com `N` opcional (vale 1 quando omitido), `d` ou `D`, e espaços entre os elementos. O sistema DEVE recusar a rolagem, sem sortear nem registrar nada, quando a expressão não seguir o formato, a quantidade de dados não estiver entre 1 e 20, o dado não for D4, D6, D8, D10, D12, D20 ou D100, o modificador não estiver entre -100 e +100 ou o motivo tiver mais de 100 caracteres, informando a regra violada.

**Prioridade:** Essencial
**Casos de uso:** UC08

#### Scenario: Expressões válidas
- **GIVEN** o usuário 1 é o mestre da campanha 1
- **WHEN** o usuário rola "1d20", "d20", "4D6", "2d8-1" ou " 2 d 6 + 3 "
- **THEN** o sistema registra cada rolagem, e a expressão guardada é "1d20", "1d20", "4d6", "2d8-1" e "2d6+3"

#### Scenario: Expressão fora do formato
- **GIVEN** o usuário 1 é o mestre da campanha 1
- **WHEN** o usuário informa "dois dados", "2d", "2x6", "2d6+", "2d6*3" ou "2d6 3"
- **THEN** o sistema exibe "Rolagem invalida: Expressao invalida. Use NdX+M, por exemplo 2d6+3." e nada é registrado

#### Scenario: Quantidade de dados inválida
- **GIVEN** o usuário 1 é o mestre da campanha 1
- **WHEN** o usuário informa "0d6" ou "21d6"
- **THEN** o sistema exibe "Rolagem invalida: A quantidade de dados deve estar entre 1 e 20." e nada é registrado

#### Scenario: Dado que não é do sistema
- **GIVEN** o usuário 1 é o mestre da campanha 1
- **WHEN** o usuário informa "1d7" ou "1d0"
- **THEN** o sistema exibe "Rolagem invalida: O dado deve ser D4, D6, D8, D10, D12, D20 ou D100." e nada é registrado

#### Scenario: Modificador fora da faixa
- **GIVEN** o usuário 1 é o mestre da campanha 1
- **WHEN** o usuário informa "1d20+101" ou "1d20-101"
- **THEN** o sistema exibe "Rolagem invalida: O modificador deve estar entre -100 e +100." e nada é registrado

#### Scenario: Motivo longo demais
- **GIVEN** o usuário 1 é o mestre da campanha 1
- **WHEN** o usuário informa "1d20" com um motivo de 101 caracteres
- **THEN** o sistema exibe "Rolagem invalida: O motivo da rolagem deve ter no maximo 100 caracteres." e nada é registrado

#### Scenario: Limites aceitos
- **GIVEN** o usuário 1 é o mestre da campanha 1
- **WHEN** o usuário rola "20d100+100", "1d4-100" e "1d20" com um motivo de 100 caracteres
- **THEN** o sistema registra as três rolagens

### Requirement: RF24 — Listar rolagens da campanha
O sistema DEVE listar o histórico de rolagens de uma campanha, da mais antiga para a mais recente, mostrando o ID, o autor (login e personagem, ou "mestre"), a expressão, os resultados, o total, a data e hora e o motivo. O histórico DEVE ser visível ao grupo: o mestre da campanha e os jogadores com participação ativa nela. Quem não participa, ou saiu da campanha, NÃO DEVE vê-lo.

**Prioridade:** Importante
**Casos de uso:** UC22

#### Scenario: Histórico do grupo
- **GIVEN** a campanha 1 tem uma rolagem do mestre e uma do jogador 2, e a campanha 2 tem uma rolagem
- **WHEN** o mestre ou o jogador 2 pede o histórico da campanha 1
- **THEN** o sistema lista as 2 rolagens da campanha 1, da mais antiga para a mais recente, e nenhuma da campanha 2

#### Scenario: Campanha sem rolagens
- **GIVEN** a campanha 1 não tem rolagens
- **WHEN** o mestre pede o histórico da campanha 1
- **THEN** o sistema exibe "Nenhuma rolagem na campanha."

#### Scenario: Usuário sem participação ativa
- **GIVEN** o usuário 3 não participa da campanha 1, ou saiu dela
- **WHEN** o usuário 3 pede o histórico da campanha 1
- **THEN** o sistema exibe "Nao foi possivel listar: Apenas o mestre da campanha ou um jogador com participacao ativa pode usar as rolagens dela."

#### Scenario: Campanha ou usuário inexistente
- **GIVEN** não existe campanha de ID 9 nem usuário de ID 9
- **WHEN** o usuário pede o histórico da campanha 9, ou informa o usuário 9
- **THEN** o sistema exibe "Nao foi possivel listar:" seguido de "Nao existe campanha com esse ID." ou "Nao existe usuario com esse ID."

#### Scenario: Autor ou personagem que não existe mais
- **GIVEN** o personagem 1 foi excluído depois de uma rolagem dele na campanha 1
- **WHEN** o mestre pede o histórico da campanha 1
- **THEN** o sistema continua listando a rolagem, com "?" no lugar do nome do personagem

### Requirement: RF25 — Consultar rolagem
O sistema DEVE permitir consultar uma rolagem pelo ID, com as mesmas informações do histórico, para o mestre da campanha e para os jogadores com participação ativa nela, e informar quando o ID não existe.

**Prioridade:** Importante
**Casos de uso:** UC23

#### Scenario: Consulta pelo grupo
- **GIVEN** a rolagem 1 é do mestre da campanha 1, com o motivo "Dano da armadilha", e o jogador 2 participa da campanha
- **WHEN** o usuário 2 consulta a rolagem 1
- **THEN** o sistema exibe a rolagem com a expressão, os resultados, o total, a data e hora e o motivo

#### Scenario: ID inexistente
- **GIVEN** não existe rolagem de ID 9
- **WHEN** um usuário consulta a rolagem 9
- **THEN** o sistema exibe "Rolagem nao encontrada."

#### Scenario: Usuário sem participação ativa
- **GIVEN** o usuário 3 não participa da campanha da rolagem 1
- **WHEN** o usuário 3 consulta a rolagem 1
- **THEN** o sistema exibe "Nao foi possivel consultar: Apenas o mestre da campanha ou um jogador com participacao ativa pode usar as rolagens dela."

#### Scenario: Usuário inexistente
- **GIVEN** não existe usuário de ID 9
- **WHEN** o usuário 9 consulta a rolagem 1
- **THEN** o sistema exibe "Nao foi possivel consultar: Nao existe usuario com esse ID."
