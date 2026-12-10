# Design: Escudo do Mestre

## Proxy de proteção

| Papel | Classe | O que faz |
|---|---|---|
| Subject | `IEscudoMestre` | `abrir(idCampanha, idUsuario)` devolve a `VisaoEscudo` |
| RealSubject | `EscudoMestre` | Lê a campanha, as fichas dos participantes ativos e o histórico de rolagens e monta a visão. Não confere quem pede |
| Proxy | `EscudoMestreProtegido` | Mesma interface; confere "campanha existe → é o mestre dela" com a cadeia `CadeiasChecagem::mestreDaCampanha` e só então repassa ao real. Quem não é o mestre é recusado antes de qualquer ficha ser lida |
| Client | `AbrirEscudoMestreComando` | Recebe o escudo pela interface; não sabe que é o proxy |

A fachada cria o real e o proxy em `inicializar()` e entrega aos comandos apenas o proxy. Nenhuma outra classe tem acesso ao `EscudoMestre`.

## Visão

`VisaoEscudo` = `Campanha` + `vector<FichaNoEscudo>` (login do jogador, personagem com a ficha completa, rolagens do jogador na campanha) + total de rolagens da campanha. Participações que saíram e personagens que não existem mais não aparecem. A ordem das fichas é a das participações (ordem de entrada).

## Mensagens

- Recusa: "Apenas o mestre da campanha pode abrir o escudo." (`PermissaoNegadaException`).
- Campanha inexistente: "Nao existe campanha com esse ID." (`IdInvalidoException`).
- Log: "Escudo do mestre aberto: campanha N" (informação) e "Escudo da campanha N recusado (usuario M): ..." (aviso).
