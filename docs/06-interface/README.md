# Descrição da interface com o usuário

> Seção 8 do modelo. Nesta fase a interface é de **console** (restrição R1). Cada tela tem um ID (TLnn) citado nos casos de uso.
> Os wireframes abaixo mostram as telas de console dos três casos de uso detalhados (UC01, UC07 e UC12) e das demais funções da Sprint 3, com uma entrada de exemplo.

## TL01 — Escolha do armazenamento

Relacionada a: todos os casos de uso · RF05, NF-MAN-01

```text
Escolha o armazenamento:
1. Memoria (RAM)
2. Arquivo binario (usuarios.dat, personagens.dat, acessos.dat e campanhas.dat)
Opcao: 2
Usando arquivos binarios usuarios.dat, personagens.dat, acessos.dat e campanhas.dat.
```

## TL02 — Menu principal e cadastro de usuário

Relacionada a: UC01, UC03, UC04, UC15 · RF01–RF04, RF06, RF12, NF-USA-01, NF-USA-03

```text
1. Cadastrar usuario
2. Excluir usuario
3. Listar usuarios
4. Personagens
5. Quantidade de entidades cadastradas
6. Entrar (login)
7. Relatorio de acessos (HTML ou PDF)
8. Campanhas
0. Sair
Opcao: 1
Login: isac
Senha: Dado#2026
Papel (1. Mestre  2. Jogador): 1
Usuario cadastrado com sucesso. ID: 1

Opcao: 3
ID: 1 | Login: isac | Papel: Mestre

Opcao: 5
Entidades cadastradas: 3 (usuarios: 1, personagens: 1, campanhas: 1)

Opcao: 2
ID do usuario: 1
Usuario, seus personagens e suas campanhas excluidos com sucesso.
```

## TL03 — Menu de personagens e listagem

Relacionada a: UC07, UC12, UC13, UC14, UC17 · RF08–RF11, RF15

```text
Personagens
1. Criar personagem
2. Listar personagens
3. Editar ficha
4. Excluir personagem
5. Desfazer ultima edicao de ficha
0. Voltar
Opcao: 2
ID: 1 | Dono: isac | Nome: Thorin | Nivel: 3 | PV: 27
    FOR 16 (+3) DES 12 (+1) CON 14 (+2) INT 8 (-1) SAB 10 (+0) CAR 9 (-1)

Opcao: 4
ID do personagem: 9
Personagem nao encontrado.

Opcao: 5
Edicao desfeita. Ficha restaurada:
ID: 1 | Dono: ID 1 | Nome: Thorin | Nivel: 3 | PV: 27
    FOR 16 (+3) DES 12 (+1) CON 14 (+2) INT 8 (-1) SAB 10 (+0) CAR 9 (-1)

Opcao: 5
Nenhuma edicao para desfazer.
```

## TL04 — Criar personagem

Relacionada a: UC07 · RF08, NF-USA-01

```text
Opcao: 1
ID do usuario dono: 1
Nome: Thorin
Nivel (1 a 20): 3
Pontos de vida: 27
FOR (1 a 30): 16
DES (1 a 30): 12
CON (1 a 30): 14
INT (1 a 30): 8
SAB (1 a 30): 10
CAR (1 a 30): 9
Personagem criado com sucesso. ID: 1
```

Recusas: `Nao foi possivel criar: Nao existe usuario com esse ID para ser o dono.` · `Ficha invalida: O nivel deve estar entre 1 e 20.` · `Valor invalido.`

## TL05 — Editar ficha

Relacionada a: UC12 · RF10, NF-USA-01

```text
Opcao: 3
ID do personagem: 1
Ficha atual:
ID: 1 | Dono: ID 1 | Nome: Thorin | Nivel: 3 | PV: 27
    FOR 16 (+3) DES 12 (+1) CON 14 (+2) INT 8 (-1) SAB 10 (+0) CAR 9 (-1)
Nome: Thorin
Nivel (1 a 20): 4
Pontos de vida: 35
FOR (1 a 30): 16
DES (1 a 30): 12
CON (1 a 30): 14
INT (1 a 30): 8
SAB (1 a 30): 10
CAR (1 a 30): 9
Ficha atualizada com sucesso.
```

## TL06 — Menu de campanhas e listagem

Relacionada a: UC05, UC09, UC18, UC19, UC20, UC21 · RF16–RF21

```text
Campanhas
1. Criar campanha
2. Listar campanhas
3. Editar campanha
4. Excluir campanha
5. Entrar em campanha
6. Sair de campanha
0. Voltar
Opcao: 2
ID: 1 | Mestre: isac | Nome: A Mina Perdida | Status: Ativa | Jogadores: 1/5
    Descricao: Aventura em Phandelver
    Personagem 1 (Thorin) | Jogador: lia | Entrada: 07/12/2026 | Ativa

Opcao: 4
ID do usuario (mestre da campanha): 1
ID da campanha: 9
Campanha nao encontrada.

Opcao: 4
ID do usuario (mestre da campanha): 3
ID da campanha: 1
Nao foi possivel excluir: Apenas o mestre da campanha pode excluir a campanha.

Opcao: 4
ID do usuario (mestre da campanha): 1
ID da campanha: 1
Campanha excluida com sucesso.

Opcao: 2
Nenhuma campanha cadastrada.
```

## TL07 — Criar e editar campanha

Relacionada a: UC05, UC19 · RF16, RF18, NF-USA-01

```text
Opcao: 1
ID do usuario mestre: 1
Nome: A Mina Perdida
Descricao (pode ficar vazia): Aventura em Phandelver
Limite de jogadores (1 a 12): 5
Campanha criada com sucesso. ID: 1

Opcao: 3
ID do usuario (mestre da campanha): 1
ID da campanha: 1
Dados atuais: A Mina Perdida | Ativa | limite 5
Nome: A Mina Perdida
Descricao (pode ficar vazia): Aventura em Phandelver
Limite de jogadores (1 a 12): 6
Status (1. Ativa  2. Encerrada): 1
Campanha atualizada com sucesso.
```

Recusas: `Nao foi possivel criar: Apenas usuarios com papel Mestre podem criar campanhas.` · `Nao foi possivel criar: Nao existe usuario com esse ID para ser o mestre.` · `Campanha invalida: O nome da campanha deve ter de 1 a 40 caracteres.` · `Campanha invalida: O mestre ja tem uma campanha com esse nome.` · `Campanha invalida: O limite de jogadores deve estar entre 1 e 12.` · `Nao foi possivel editar: Apenas o mestre da campanha pode editar a campanha.` · `Valor invalido.`

## TL08 — Entrar e sair da campanha

Relacionada a: UC09, UC10, UC21 · RF20, RF21, NF-USA-03

```text
Opcao: 5
ID da campanha: 1
ID do usuario jogador: 2
ID do personagem: 1
Personagem entrou na campanha com sucesso.

Opcao: 6
ID do usuario (dono do personagem ou mestre): 2
ID da campanha: 1
ID do personagem: 1
Personagem saiu da campanha com sucesso.
```

Recusas ao entrar: `Nao foi possivel entrar: Apenas usuarios com papel Jogador podem entrar em campanhas.` · `Nao foi possivel entrar: O personagem nao pertence a esse jogador.` · `Nao foi possivel entrar: A campanha esta encerrada e nao aceita jogadores.` · `Nao foi possivel entrar: A campanha ja atingiu o limite de jogadores.` · `Nao foi possivel entrar: Este jogador ja participa da campanha.` · `Nao foi possivel entrar: Nao existe campanha com esse ID.`

Recusas ao sair: `Nao foi possivel sair: Apenas o dono do personagem ou o mestre da campanha pode tirar o personagem dela.` · `Nao foi possivel sair: Esse personagem nao participa da campanha.`
