# campanhas Specification

## Purpose
CRUD de campanhas (entidade da Sprint 6): cada campanha é conduzida por um usuário Mestre, tem nome, descrição, limite de jogadores e status, e reúne os personagens dos jogadores por meio de participações (data de entrada e status ativa ou saiu). Inclui as permissões por papel (só o Mestre cria; só o mestre da campanha edita e exclui; só o Jogador entra, com um personagem dele) e a entrada e a saída de jogadores, e o Escudo do Mestre (RF26), que só o mestre da campanha abre.

## Requirements

### Requirement: RF16 — Criar campanha
O sistema DEVE permitir criar uma campanha informando o ID do usuário mestre e os dados da campanha: nome (1 a 40 caracteres, único entre as campanhas do mesmo mestre), descrição (até 200 caracteres, podendo ficar vazia) e limite de jogadores (1 a 12). Só usuário com papel Mestre DEVE poder criar campanha. A campanha DEVE nascer ativa e sem participantes. O sistema DEVE gerar o ID da campanha automaticamente, sem reaproveitar IDs, e informar o motivo de qualquer recusa.

**Prioridade:** Essencial
**Casos de uso:** UC05

#### Scenario: Criação válida
- **GIVEN** existe o usuário de ID 1 com papel Mestre
- **WHEN** o usuário cria a campanha "A Mina Perdida" para o mestre 1, com limite de 5 jogadores
- **THEN** o sistema exibe "Campanha criada com sucesso. ID: 1" e a campanha aparece ativa na listagem, com 0 de 5 jogadores

#### Scenario: IDs automáticos e sem reaproveitamento
- **GIVEN** existem as campanhas de ID 1 e 2 e a campanha 2 foi excluída
- **WHEN** o mestre cria uma nova campanha
- **THEN** o sistema exibe "Campanha criada com sucesso. ID: 3"

#### Scenario: Usuário que não é mestre
- **GIVEN** existe o usuário de ID 2 com papel Jogador
- **WHEN** o usuário tenta criar uma campanha para o usuário 2
- **THEN** o sistema exibe "Nao foi possivel criar: Apenas usuarios com papel Mestre podem criar campanhas." e nenhuma campanha é criada

#### Scenario: Mestre inexistente
- **GIVEN** não existe usuário de ID 9
- **WHEN** o usuário tenta criar uma campanha para o usuário 9
- **THEN** o sistema exibe "Nao foi possivel criar: Nao existe usuario com esse ID para ser o mestre." e nenhuma campanha é criada

#### Scenario: Nome inválido
- **GIVEN** existe o usuário de ID 1 com papel Mestre
- **WHEN** o usuário cria uma campanha com o nome vazio ou com 41 caracteres
- **THEN** o sistema exibe "Campanha invalida: O nome da campanha deve ter de 1 a 40 caracteres." e nenhuma campanha é criada

#### Scenario: Nome repetido do mesmo mestre
- **GIVEN** o mestre 1 já tem a campanha "A Mina Perdida"
- **WHEN** o mestre 1 cria outra campanha com o nome "A Mina Perdida"
- **THEN** o sistema exibe "Campanha invalida: O mestre ja tem uma campanha com esse nome." e nenhuma campanha é criada; um outro mestre pode usar esse nome

#### Scenario: Descrição longa demais
- **GIVEN** existe o usuário de ID 1 com papel Mestre
- **WHEN** o usuário cria uma campanha com descrição de 201 caracteres
- **THEN** o sistema exibe "Campanha invalida: A descricao da campanha deve ter no maximo 200 caracteres." e nenhuma campanha é criada

#### Scenario: Limite de jogadores fora da faixa
- **GIVEN** existe o usuário de ID 1 com papel Mestre
- **WHEN** o usuário cria uma campanha com limite 0 ou 13
- **THEN** o sistema exibe "Campanha invalida: O limite de jogadores deve estar entre 1 e 12." e nenhuma campanha é criada

#### Scenario: Falha ao gravar
- **GIVEN** o sistema foi iniciado com a opção "Arquivo binario" e a gravação de `campanhas.dat` falha
- **WHEN** o mestre cria uma campanha
- **THEN** o sistema exibe "Falha no armazenamento:" seguido do motivo e a campanha não é criada

### Requirement: RF17 — Listar campanhas
O sistema DEVE listar todas as campanhas em ordem de ID, mostrando ID, login do mestre, nome, status, jogadores ativos e limite, a descrição (quando houver) e as participações de cada campanha, com o personagem, o jogador, a data de entrada e o status (ativa ou saiu). Sem campanhas, o sistema DEVE informar que não há nenhuma.

**Prioridade:** Importante
**Casos de uso:** UC18

#### Scenario: Listagem com participantes
- **GIVEN** a campanha 1 "A Mina Perdida", do mestre "isac", limite 5, tem o personagem 1 "Thorin" do jogador "lia" desde 07/12/2026
- **WHEN** o usuário escolhe "Listar campanhas"
- **THEN** o sistema exibe "ID: 1 | Mestre: isac | Nome: A Mina Perdida | Status: Ativa | Jogadores: 1/5" e, abaixo, a participação "Personagem 1 (Thorin) | Jogador: lia | Entrada: 07/12/2026 | Ativa"

#### Scenario: Nenhuma campanha
- **GIVEN** não há campanhas cadastradas
- **WHEN** o usuário escolhe "Listar campanhas"
- **THEN** o sistema exibe "Nenhuma campanha cadastrada."

### Requirement: RF18 — Editar campanha
O sistema DEVE permitir ao mestre da campanha editar o nome, a descrição, o limite de jogadores e o status (ativa ou encerrada), mantendo o ID, o mestre e as participações, com as mesmas regras de dados do RF16. Quem não é o mestre da campanha NÃO DEVE poder editá-la. O limite NÃO DEVE ficar abaixo do número de jogadores ativos. O sistema DEVE informar quando o ID não existe.

**Prioridade:** Importante
**Casos de uso:** UC19

#### Scenario: Edição válida
- **GIVEN** a campanha 1, do mestre 1, tem 1 jogador ativo
- **WHEN** o usuário 1 edita a campanha 1 para o nome "A Mina Perdida II", limite 4 e status Encerrada
- **THEN** o sistema exibe "Campanha atualizada com sucesso." e a listagem mostra a nova situação, com o mesmo ID, o mesmo mestre e o jogador ativo mantido

#### Scenario: Manter o próprio nome
- **GIVEN** a campanha 1 do mestre 1 se chama "Tormenta"
- **WHEN** o usuário 1 edita só o limite e mantém o nome "Tormenta"
- **THEN** o sistema exibe "Campanha atualizada com sucesso."

#### Scenario: Usuário que não é o mestre da campanha
- **GIVEN** a campanha 1 é do mestre 1 e o usuário 3 é outro mestre ou um jogador
- **WHEN** o usuário 3 tenta editar a campanha 1
- **THEN** o sistema exibe "Nao foi possivel editar: Apenas o mestre da campanha pode editar a campanha." e a campanha não muda

#### Scenario: Limite abaixo dos jogadores ativos
- **GIVEN** a campanha 1 tem 2 jogadores ativos
- **WHEN** o mestre edita o limite para 1
- **THEN** o sistema exibe "Campanha invalida: O limite de jogadores nao pode ser menor que o numero de jogadores na campanha." e a campanha não muda

#### Scenario: Dados inválidos
- **GIVEN** a campanha 1 se chama "Tormenta"
- **WHEN** o mestre edita o nome para vazio
- **THEN** o sistema exibe "Campanha invalida: O nome da campanha deve ter de 1 a 40 caracteres." e o nome continua "Tormenta"

#### Scenario: ID inexistente
- **GIVEN** não existe campanha de ID 9
- **WHEN** o usuário pede a edição da campanha 9
- **THEN** o sistema exibe "Campanha nao encontrada." e nada é alterado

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
