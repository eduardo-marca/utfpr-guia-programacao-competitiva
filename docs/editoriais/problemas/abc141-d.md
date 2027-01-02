---
title: "Powerful Discount Tickets"
description: "Editorial em português de Powerful Discount Tickets, do AtCoder Beginner Contest 141, problema D."
problema: https://atcoder.jp/contests/abc141/tasks/abc141_d
---

# Powerful Discount Tickets

<!-- editorial:problema -->

## Enunciado resumido

Você vai comprar $N$ itens, com preços $A_i$, e tem $M$ cupons. Usar $Y$ cupons em um item de preço $X$ reduz o preço para $\lfloor X / 2^Y \rfloor$. Qual é o menor gasto total?

**Limites:** $1 \le N, M \le 10^5$ e $1 \le A_i \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Usar 2 cupons em um item é o mesmo que dividir por 2, arredondar e dividir por 2 de novo?

??? dica "Dica 2"

    Com um único cupom, em qual item ele economiza mais?

??? dica "Dica 3"

    Depois de usar o cupom, o preço do item mudou. Que estrutura entrega sempre o maior preço do momento?

## Solução

**Um cupom de cada vez.** Dividir por 2 com arredondamento para baixo, $Y$ vezes seguidas, dá o mesmo que $\lfloor X / 2^Y \rfloor$. Por isso podemos pensar em um cupom por vez, cada um cortando o preço atual pela metade.

**Onde usar o próximo.** Um cupom no preço $x$ economiza $x - \lfloor x / 2 \rfloor$, que é metade de $x$, arredondada para cima. Quanto maior o preço, maior a economia. A regra é usar sempre no item mais caro **do momento**.

**Por que a escolha gulosa é ótima.** Em um mesmo item, as economias dos cupons seguidos nunca aumentam: com preço 13, são 7, 3, 2 e 1. Escrevendo as economias de todos os itens em uma lista só, o máximo que $M$ cupons podem economizar é a soma das $M$ maiores. A regra pega exatamente essas, na ordem. E isso é possível, porque a economia de um cupom nunca fica disponível depois de uma menor do mesmo item.

**A estrutura.** É preciso retirar o maior, mudar e devolver, até $10^5$ vezes. Reordenar o vetor a cada cupom seria lento. A `priority_queue` faz cada passo em tempo $\log N$.

!!! exemplo "Exemplo: preços 2, 13 e 8, com 3 cupons"

    | Cupom | Mais caro | Vira | Preços depois |
    |---:|---:|---:|---|
    | 1 | 13 | 6 | 2, 6, 8 |
    | 2 | 8 | 4 | 2, 6, 4 |
    | 3 | 6 | 3 | 2, 3, 4 |

    O total é $2 + 3 + 4 = 9$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + M) \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Powerful Discount Tickets"
--8<-- "editoriais/problemas/abc141-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Ordenar uma vez e dar um cupom para cada um dos $M$ mais caros. No exemplo, o item de 13 recebe dois.

    -   Somar em `int`. O total pode chegar a $10^{14}$.

    -   Parar quando os preços viram 0 e estragar a contagem. Dividir 0 por 2 continua dando 0, e não é preciso um caso à parte.

**No guia:** [Seção 2.5](../../02-cpp-e-stl/adaptadores.md) (pilha, fila e fila de prioridade) e [Seção 4.4](../../04-paradigmas/gulosos.md) (algoritmos gulosos).

**Testes:** os 4 casos oficiais, 300 casos aleatórios contra todas as divisões dos cupons e um caso com $N = M = 10^5$ (0,03 s). Sem envio ao juiz.
