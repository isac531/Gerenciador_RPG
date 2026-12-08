## MODIFIED Requirements

### Requirement: RF19 — Excluir campanha
O sistema DEVE permitir ao mestre da campanha excluí-la pelo ID, com as participações e o histórico de rolagens dela, e informar quando o ID não existe. Quem não é o mestre da campanha NÃO DEVE poder excluí-la.

**Prioridade:** Importante
**Casos de uso:** UC20

#### Scenario: Exclusão pelo mestre
- **GIVEN** existe a campanha 1, do mestre 1
- **WHEN** o usuário 1 pede a exclusão da campanha 1
- **THEN** o sistema exibe "Campanha excluida com sucesso." e a campanha some da listagem

#### Scenario: Histórico de rolagens apagado junto
- **GIVEN** a campanha 1 tem 3 rolagens e a campanha 2 tem 1 rolagem
- **WHEN** o mestre da campanha 1 a exclui
- **THEN** as 3 rolagens da campanha 1 deixam de existir e a rolagem da campanha 2 continua

#### Scenario: Usuário que não é o mestre da campanha
- **GIVEN** existe a campanha 1, do mestre 1
- **WHEN** o usuário 2, jogador ou outro mestre, pede a exclusão da campanha 1
- **THEN** o sistema exibe "Nao foi possivel excluir: Apenas o mestre da campanha pode excluir a campanha." e a campanha continua

#### Scenario: ID inexistente
- **GIVEN** não existe campanha de ID 9
- **WHEN** o usuário pede a exclusão da campanha 9
- **THEN** o sistema exibe "Campanha nao encontrada." e nada é alterado

### Requirement: RF20 — Entrar em campanha com um personagem
O sistema DEVE permitir a um usuário com papel Jogador entrar em uma campanha com um personagem dele, criando uma participação ativa com a data de entrada. O sistema NÃO DEVE aceitar a entrada quando a campanha estiver encerrada, quando já tiver o número máximo de jogadores ativos, quando o jogador já participar dela com algum personagem, quando o usuário não for Jogador ou quando o personagem for de outro usuário. A participação ativa dá ao jogador o direito de rolar dados na campanha (RF22). O mesmo personagem PODE participar de campanhas diferentes. O sistema DEVE informar o motivo de qualquer recusa.

**Prioridade:** Essencial
**Casos de uso:** UC09, UC10

#### Scenario: Entrada válida
- **GIVEN** existe a campanha 1 ativa, com limite 2 e sem jogadores, e o personagem 1 do usuário 2, que é Jogador
- **WHEN** o usuário informa a campanha 1, o jogador 2 e o personagem 1
- **THEN** o sistema exibe "Personagem entrou na campanha com sucesso." e a listagem mostra a campanha com 1/2 jogadores e o personagem 1 com status Ativa

#### Scenario: Entrada dá acesso às rolagens
- **GIVEN** o jogador 2 não participa da campanha 1 e por isso não pode rolar dados nela
- **WHEN** o jogador 2 entra na campanha 1 com o personagem 1
- **THEN** o jogador 2 passa a poder rolar dados na campanha 1 e a ver o histórico dela

#### Scenario: Usuário que não é jogador
- **GIVEN** o usuário 1 tem papel Mestre e o personagem 5 é dele
- **WHEN** o usuário informa a campanha 1, o usuário 1 e o personagem 5
- **THEN** o sistema exibe "Nao foi possivel entrar: Apenas usuarios com papel Jogador podem entrar em campanhas." e nada é alterado

#### Scenario: Personagem de outro usuário
- **GIVEN** o personagem 1 pertence ao usuário 2
- **WHEN** o usuário 3, que é Jogador, tenta entrar na campanha 1 com o personagem 1
- **THEN** o sistema exibe "Nao foi possivel entrar: O personagem nao pertence a esse jogador." e nada é alterado

#### Scenario: IDs inexistentes
- **GIVEN** não existe campanha 9, usuário 9 nem personagem 9
- **WHEN** o usuário informa um desses IDs inexistentes
- **THEN** o sistema exibe "Nao foi possivel entrar:" com "Nao existe campanha com esse ID.", "Nao existe usuario com esse ID para ser o jogador." ou "Nao existe personagem com esse ID." e nada é alterado

#### Scenario: Campanha encerrada
- **GIVEN** a campanha 1 está encerrada
- **WHEN** um jogador tenta entrar nela
- **THEN** o sistema exibe "Nao foi possivel entrar: A campanha esta encerrada e nao aceita jogadores."

#### Scenario: Campanha cheia
- **GIVEN** a campanha 1 tem limite 1 e 1 jogador ativo
- **WHEN** outro jogador tenta entrar nela
- **THEN** o sistema exibe "Nao foi possivel entrar: A campanha ja atingiu o limite de jogadores."

#### Scenario: Jogador já participa
- **GIVEN** o jogador 2 já participa da campanha 1 com o personagem 1
- **WHEN** o jogador 2 tenta entrar na campanha 1 com o personagem 1 ou com outro personagem dele
- **THEN** o sistema exibe "Nao foi possivel entrar: Este jogador ja participa da campanha."

#### Scenario: Entrada persistida
- **GIVEN** o sistema foi iniciado com a opção "Arquivo binario" e o jogador 2 entrou na campanha 1
- **WHEN** o sistema é fechado e iniciado de novo com a mesma opção
- **THEN** a listagem mostra a campanha 1 com o personagem 1 ativo e a mesma data de entrada

#### Scenario: Falha ao gravar
- **GIVEN** a gravação de `campanhas.dat` falha
- **WHEN** o jogador tenta entrar em uma campanha
- **THEN** o sistema exibe "Falha no armazenamento:" seguido do motivo e a campanha continua sem a participação

### Requirement: RF21 — Sair da campanha
O sistema DEVE permitir tirar um personagem de uma campanha, marcando a participação ativa como "saiu" e mantendo-a no histórico da campanha, o que libera a vaga. Só o dono do personagem ou o mestre da campanha DEVE poder fazê-lo. Um jogador que saiu PODE entrar de novo, e isso cria uma nova participação. Quem saiu perde o acesso às rolagens da campanha (RF22, RF24 e RF25), mas as rolagens que fez continuam no histórico.

**Prioridade:** Importante
**Casos de uso:** UC21

#### Scenario: Jogador sai da campanha
- **GIVEN** o personagem 1, do jogador 2, participa da campanha 1, que tem limite 1
- **WHEN** o usuário 2 informa a campanha 1 e o personagem 1 para sair
- **THEN** o sistema exibe "Personagem saiu da campanha com sucesso.", a listagem mostra a campanha com 0/1 jogadores e a participação do personagem 1 com status Saiu, e outro jogador já pode entrar

#### Scenario: Mestre tira um jogador
- **GIVEN** o personagem 1 participa da campanha 1, do mestre 1
- **WHEN** o usuário 1 informa a campanha 1 e o personagem 1 para sair
- **THEN** o sistema exibe "Personagem saiu da campanha com sucesso."

#### Scenario: Outro usuário
- **GIVEN** o personagem 1, do jogador 2, participa da campanha 1, do mestre 1
- **WHEN** o usuário 3, ou o mestre 4 de outra campanha, tenta tirar o personagem 1 da campanha 1
- **THEN** o sistema exibe "Nao foi possivel sair: Apenas o dono do personagem ou o mestre da campanha pode tirar o personagem dela." e a participação continua ativa

#### Scenario: Personagem sem participação ativa
- **GIVEN** o personagem 1 não participa da campanha 1
- **WHEN** o usuário informa a campanha 1 e o personagem 1 para sair
- **THEN** o sistema exibe "Nao foi possivel sair: Esse personagem nao participa da campanha."

#### Scenario: Sair tira o acesso às rolagens e mantém o histórico
- **GIVEN** o jogador 2 fez uma rolagem na campanha 1 e saiu dela
- **WHEN** o jogador 2 tenta rolar dados ou pedir o histórico da campanha 1, e depois o mestre pede o histórico
- **THEN** o sistema recusa o jogador 2 com "Apenas o mestre da campanha ou um jogador com participacao ativa pode usar as rolagens dela." e o histórico do mestre continua com a rolagem do jogador 2

#### Scenario: Voltar depois de sair
- **GIVEN** o jogador 2 saiu da campanha 1 com o personagem 1
- **WHEN** o jogador 2 entra de novo na campanha 1 com o personagem 1
- **THEN** a listagem mostra duas participações do personagem 1, a primeira com status Saiu e a segunda com status Ativa, e a campanha conta 1 jogador
