# Pilha, fila e fila de prioridade

<!-- animacao:heap antes:cod-adaptadores -->

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Erros comuns

#### Esperar que `pop` devolva o elemento

`pop()` não devolve nada. Leia com `top()` ou `front()` antes de retirar.

#### Esquecer o `greater`

`priority_queue<int>` devolve o maior. No Dijkstra, isso processa os vértices mais distantes primeiro, e o programa pode ficar lento sem dar erro.

#### Querer mudar um valor que já está dentro

Não há como alterar nem remover um elemento do meio. Insira o valor novo e ignore o velho quando ele sair, ou use um `set`, que permite apagar.
