---
title: "Acordes Intergaláticos"
description: "Editorial em português de Acordes Intergaláticos, da primeira fase da Maratona SBC de 2017."
problema: https://judge.beecrowd.com/pt/problems/view/2658
---

# Acordes Intergaláticos

<!-- editorial:problema -->

## Enunciado resumido

Um piano tem $N$ teclas, numeradas de $0$ a $N - 1$, e cada uma guarda uma nota de $0$ a $8$. No começo, todas guardam a nota $1$. São tocados $Q$ acordes. O acorde $[a, b]$ encontra a nota $f$ mais frequente entre as teclas de $a$ a $b$ e, no empate, a maior delas. Depois, soma $f$ a todas as notas do intervalo, módulo $9$. Imprima as notas de todas as teclas no final.

**Limites:** $2 \le N \le 10^5$, $1 \le Q \le 10^5$ e $0 \le a < b < N$. Tempo de 1 segundo e memória de 1024 MB no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Cada acorde faz uma consulta e uma atualização no mesmo intervalo. Que estrutura costuma resolver isso?

??? dica "Dica 2"

    Só existem $9$ notas. Para saber a mais frequente de um intervalo, o que cada nó de uma *segment tree* pode guardar?

??? dica "Dica 3"

    Se você sabe quantas teclas do nó têm cada nota, o que acontece com essas contagens quando todas as notas aumentam em $f$?

## Solução

**Por que a ideia ingênua falha.** Contar e atualizar tecla por tecla custa até $N$ por acorde: $10^5 \times 10^5 = 10^{10}$ passos.

**O que guardar em cada nó.** A nota mais frequente de um intervalo não sai da mais frequente de cada metade: uma nota pode ficar em segundo lugar nas duas e ganhar no total. Mas as **contagens** se somam. Como só há $9$ notas, cada nó guarda um vetor de $9$ posições, em que `cont[x]` é quantas teclas do nó têm a nota $x$. Juntar dois nós é somar os vetores.

**A atualização é uma rotação.** Somar $f$ a todas as teclas do nó transforma toda nota $x$ em $(x + f) \bmod 9$. As contagens não mudam de valor, só de lugar: o vetor gira $f$ posições.

<figure class="figura" markdown="span">
![Dois vetores de 9 posições. Antes: contagens 2, 1, 3 e 1 nas notas 1, 3, 4 e 6. Depois de somar 4: contagens 2, 1, 3 e 1 nas notas 5, 7, 8 e 1. Setas ligam cada contagem à nova posição.](../../assets/figuras/editoriais/problemas/beecrowd-2658.svg){ .diagrama }
</figure>

**Propagação preguiçosa.** Girar custa $9$ passos, sem olhar para as teclas. Então o nó gira na hora e anota quanto ainda deve somar aos filhos. Várias somas se acumulam em uma só, também módulo $9$: girar $2$ e depois $5$ é o mesmo que girar $7$.

**Cada acorde.** Some as contagens dos nós que cobrem $[a, b]$. Percorra as notas de $0$ a $8$ e fique com a de maior contagem, trocando também no empate, para terminar com a maior nota. Depois, atualize o intervalo com $f$. No final, uma descida por toda a árvore repassa o que falta e imprime as folhas.

!!! exemplo "Exemplo: primeiro exemplo da prova, com 5 teclas"

    | Acorde | Notas antes | Mais frequente | Notas depois |
    |---|---|---|---|
    | $[1, 2]$ | $1, 1, 1, 1, 1$ | $f = 1$ | $1, 2, 2, 1, 1$ |
    | $[0, 4]$ | $1, 2, 2, 1, 1$ | $f = 1$, com três teclas | $2, 3, 3, 2, 2$ |
    | $[0, 2]$ | $2, 3, 3, 2, 2$ | $f = 3$, com duas teclas | $5, 6, 6, 2, 2$ |

<div class="complexidade" markdown>

**Tempo:** $\bigO{9 \, (N + Q \log N)}$

**Memória:** $\bigO{9N}$

</div>

## Código

```cpp title="Acordes Intergaláticos"
--8<-- "editoriais/problemas/beecrowd-2658.cpp"
```

!!! cuidado "Erros comuns"

    -   Guardar só a nota mais frequente de cada nó. Ela não basta para juntar dois nós.

    -   Desempatar pela menor nota. O enunciado pede a maior, e por isso a comparação é `>=`.

    -   Girar o vetor no próprio lugar, sem cópia. As contagens que ainda seriam lidas são sobrescritas.

    -   Usar um *lazy* que substitui em vez de acumular.

    -   Imprimir as teclas sem repassar as somas pendentes até as folhas.

**No guia:** [Seção 5.6](../../05-estruturas-de-dados/segtree-lazy.md) (propagação preguiçosa) e [Seção 5.5](../../05-estruturas-de-dados/segtree.md) (*segment tree*).

**Testes:** os 2 exemplos oficiais, 300 casos aleatórios com até 9 teclas contra a simulação direta e um caso com $N = Q = 10^5$, em cerca de 0,2 s no nosso computador. Sem envio ao juiz.
