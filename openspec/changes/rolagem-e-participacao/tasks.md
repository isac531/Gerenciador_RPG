# Tarefas: Rolagem de dados e evolução da Participação

## 1. Especificação
- [x] 1.1 `docs(specs): propor change rolagem-e-participacao`

## 2. Domínio
- [x] 2.1 `refactor(model): promover participacao a classe de dominio`
- [x] 2.2 `feat(model): criar rolagem, expressao NdX+M e tipos de dado`
- [x] 2.3 `feat(exception): adicionar excecoes de rolagem e de participacao ausente`
- [x] 2.4 `feat(sorteio): criar o sorteador de dados`
- [x] 2.5 `feat(validation): validar o pedido de rolagem`

## 3. Persistência
- [x] 3.1 `feat(repository): definir o contrato IRolagemRepositorio`
- [x] 3.2 `feat(infra): guardar rolagens em memoria e em arquivo binario`

## 4. Controle, comandos e fachada
- [x] 4.1 `feat(control): criar controle de rolagem com acesso por participacao`
- [x] 4.2 `feat(command): criar comandos de rolagem`
- [x] 4.3 `feat(rolagem): expor rolagens na fachada e nas exclusoes em cascata`

## 5. Interface e testes
- [x] 5.1 `feat(ui): adicionar menu de rolagens`
- [x] 5.2 `test(rolagem): cobrir expressao, regras, sorteio, repositorios e fachada`

## 6. Documentação
- [x] 6.1 Casos de uso UC08, UC22 e UC23, TL09 e TL10, análise, ADR-0011, `08-projeto.md`
- [x] 6.2 `openspec archive rolagem-e-participacao`
