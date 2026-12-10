## MODIFIED Requirements

### Requirement: RF11 — Excluir personagem
O sistema DEVE permitir excluir um personagem pelo ID, tirando também a participação dele das campanhas e mantendo as rolagens que ele fez no histórico, e informar quando o ID não existe.

**Prioridade:** Importante
**Casos de uso:** UC14

#### Scenario: Exclusão de personagem existente
- **GIVEN** existe o personagem de ID 2
- **WHEN** o usuário pede a exclusão do personagem 2
- **THEN** o sistema exibe "Personagem excluido com sucesso." e o personagem some da listagem

#### Scenario: Personagem em campanha
- **GIVEN** o personagem 2 participa da campanha 1
- **WHEN** o usuário pede a exclusão do personagem 2
- **THEN** a campanha 1 deixa de listar a participação do personagem 2 e a vaga fica livre

#### Scenario: Rolagens do personagem continuam no histórico
- **GIVEN** o personagem 2 fez uma rolagem na campanha 1
- **WHEN** o usuário pede a exclusão do personagem 2
- **THEN** o histórico da campanha 1 continua com a rolagem, mostrando "?" no lugar do nome do personagem

#### Scenario: ID inexistente
- **GIVEN** não existe personagem de ID 9
- **WHEN** o usuário pede a exclusão do personagem 9
- **THEN** o sistema exibe "Personagem nao encontrado." e nada é alterado

### Requirement: RF12 — Consultar quantidade de entidades cadastradas
O sistema DEVE informar a quantidade total de entidades cadastradas (usuários, personagens, campanhas e rolagens) e a quantidade de cada tipo.

**Prioridade:** Importante
**Casos de uso:** UC15

#### Scenario: Sistema com usuários, personagens, campanhas e rolagens
- **GIVEN** existem 2 usuários, 1 personagem, 1 campanha e 3 rolagens
- **WHEN** o usuário escolhe "Quantidade de entidades cadastradas"
- **THEN** o sistema exibe "Entidades cadastradas: 7 (usuarios: 2, personagens: 1, campanhas: 1, rolagens: 3)"

#### Scenario: Sistema vazio
- **GIVEN** não há usuários, personagens, campanhas nem rolagens
- **WHEN** o usuário escolhe "Quantidade de entidades cadastradas"
- **THEN** o sistema exibe "Entidades cadastradas: 0 (usuarios: 0, personagens: 0, campanhas: 0, rolagens: 0)"
