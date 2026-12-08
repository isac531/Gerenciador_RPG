## MODIFIED Requirements

### Requirement: RF05 — Escolher o armazenamento
O sistema DEVE perguntar, no início da execução, onde os usuários, os personagens, os registros de acesso, as campanhas e as rolagens serão armazenados: em memória (RAM) ou em arquivo binário (`usuarios.dat`, `personagens.dat`, `acessos.dat`, `campanhas.dat` e `rolagens.dat`); no arquivo binário, os dados já gravados DEVEM ser carregados ao iniciar.

**Prioridade:** Essencial
**Casos de uso:** UC01, UC02, UC03, UC04, UC05, UC07, UC09, UC12, UC13, UC14, UC08, UC16, UC19

#### Scenario: Armazenamento em memória
- **GIVEN** o sistema é iniciado com a opção "Memoria"
- **WHEN** 2 usuários são cadastrados, o sistema é fechado e iniciado de novo com a opção "Memoria"
- **THEN** a listagem exibe "Nenhum usuario cadastrado."

#### Scenario: Armazenamento em arquivo binário
- **GIVEN** o sistema é iniciado com a opção "Arquivo binario"
- **WHEN** 2 usuários, 1 personagem, 1 campanha com 1 jogador e 1 rolagem são cadastrados, 1 login é feito, o sistema é fechado e iniciado de novo com a mesma opção
- **THEN** a listagem exibe os mesmos 2 usuários, a listagem de personagens exibe o mesmo personagem, a listagem de campanhas exibe a mesma campanha com o jogador, o histórico da campanha exibe a mesma rolagem e o relatório de acessos mostra 1 tentativa

### Requirement: RF06 — Excluir usuário
O sistema DEVE permitir excluir um usuário pelo ID, excluindo também os personagens dele, as campanhas que ele conduz como mestre (com o histórico de rolagens delas) e as rolagens que ele fez, tirando a participação dos personagens dele de outras campanhas, e informar quando o ID não existe.

**Prioridade:** Importante
**Casos de uso:** UC04

#### Scenario: Exclusão de usuário existente
- **GIVEN** existe o usuário de ID 2
- **WHEN** o usuário pede a exclusão do ID 2
- **THEN** o sistema exibe "Usuario, seus personagens e suas campanhas excluidos com sucesso." e o ID 2 some da listagem

#### Scenario: Exclusão em cascata dos personagens
- **GIVEN** o usuário de ID 2 tem 2 personagens e o usuário de ID 3 tem 1 personagem
- **WHEN** o usuário pede a exclusão do ID 2
- **THEN** os 2 personagens do usuário 2 somem da listagem de personagens e o personagem do usuário 3 continua

#### Scenario: Exclusão em cascata das campanhas do mestre
- **GIVEN** o mestre de ID 1 conduz 2 campanhas e o mestre de ID 4 conduz 1 campanha
- **WHEN** o usuário pede a exclusão do ID 1
- **THEN** as 2 campanhas do mestre 1 somem da listagem de campanhas e a campanha do mestre 4 continua

#### Scenario: Rolagens do usuário e das campanhas do mestre
- **GIVEN** o jogador de ID 2 fez 2 rolagens na campanha 1, do mestre de ID 1, que fez 1 rolagem na campanha 1 e 1 na campanha 3, de outro mestre
- **WHEN** o usuário pede a exclusão do ID 2
- **THEN** as 2 rolagens do usuário 2 deixam de existir e as do mestre continuam; ao excluir o mestre 1 em seguida, as rolagens da campanha 1 também deixam de existir

#### Scenario: Personagens do usuário saem das campanhas
- **GIVEN** o jogador de ID 2 participa da campanha 1 com o personagem 1 e o jogador de ID 3 participa dela com o personagem 2
- **WHEN** o usuário pede a exclusão do ID 2
- **THEN** a campanha 1 deixa de listar a participação do personagem 1 e continua com a do personagem 2

#### Scenario: ID inexistente
- **GIVEN** não existe usuário de ID 9
- **WHEN** o usuário pede a exclusão do ID 9
- **THEN** o sistema exibe "Usuario nao encontrado." e nada é alterado
