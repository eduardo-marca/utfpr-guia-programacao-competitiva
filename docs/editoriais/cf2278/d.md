---
title: "Lock and Unlock"
description: "Editorial em português de Lock and Unlock, do Codeforces Round 1131 (Div. 3)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Lock and Unlock

<!-- editorial:cf2278/d -->

## Enunciado resumido

É dado um vetor de $n$ inteiros. Uma operação escolhe $k \ge 1$ posições, paga custo $k$ para travá-las e então soma $1$ a todos os elementos *não* travados, ou subtrai $1$ de todos eles. Depois, tudo é destravado. Calcule o menor custo total para deixar todos os elementos iguais e, entre as formas de custo mínimo, o menor número de operações.

**Limites:** até $2 \cdot 10^4$ casos de teste; $2 \le n \le 2 \cdot 10^5$; $-10^9 \le a_i \le 10^9$; a soma dos $n$ é no máximo $2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Para o objetivo, só importam as *diferenças* entre os elementos. Somar $1$ a todos, menos a um, muda as diferenças de que outro jeito?

??? dica "Dica 2"

    Reescreva a operação falando apenas dos elementos travados. Quanto custa mover um elemento em uma unidade?

??? dica "Dica 3"

    Em quanto uma operação pode reduzir a diferença entre o máximo e o mínimo?

## Solução

**Mudar o referencial.** Queremos todos os elementos iguais, sem importar o valor final. Logo, somar o mesmo número ao vetor inteiro não muda nada. Somar $1$ aos não travados é o mesmo que somar $1$ a *todos* e subtrair $1$ dos travados. Descontando a parte comum, a operação vira:

*escolha $k \ge 1$ elementos e some $1$ a todos eles, ou subtraia $1$ de todos eles, com custo $k$.*

Agora, mover um elemento em uma unidade custa $1$.

**O custo.** Se o valor comum final é $T$, o elemento $a_i$ precisa andar pelo menos $\abs{a_i - T}$. O custo é no mínimo $\sum \abs{a_i - T}$, que é o menor possível quando $T$ é uma **mediana**. Para ver por quê, suponha que há mais elementos à direita de $T$ do que no resto da reta. Mover $T$ uma unidade para a direita aproxima mais elementos do que afasta, e a soma diminui. O equilíbrio está na mediana.

**O número de operações.** Cada operação reduz a diferença $\max - \min$ em no máximo $1$, pois os elementos movidos andam todos no mesmo sentido, uma unidade. São necessárias, portanto, pelo menos $\max - \min$ operações, qualquer que seja o custo.

**Os dois mínimos ao mesmo tempo.** Seja $T$ a mediana.

1.  Enquanto houver elementos abaixo de $T$, some $1$ a todos eles de uma vez. São $T - \min$ operações.

2.  Enquanto houver elementos acima de $T$, subtraia $1$ de todos eles. São ${\max} - T$ operações.

Cada elemento anda exatamente $\abs{a_i - T}$, então o custo é mínimo. O total de operações é $(T - \min) + ({\max} - T) = \max - \min$, também mínimo.

**Uma ideia que falha.** Usar a *média* no lugar da mediana. Para $(6, 67, 7)$, a mediana é $7$ e o custo é $1 + 60 + 0 = 61$. Com $T = 27$, perto da média, o custo seria $21 + 40 + 20 = 81$.

!!! exemplo "Exemplo: terceiro caso do exemplo oficial"

    Ordenando $(18, -2, 9, 11)$, obtemos $(-2, 9, 11, 18)$. Com $n$ par, qualquer valor entre os dois do meio serve. O programa usa $T = 11$:

    $$
    13 + 2 + 0 + 7 = 22 \text{ de custo}, \qquad
    18 - (-2) = 20 \text{ operações}.
    $$

    Com $T = 9$, o custo é $11 + 0 + 2 + 9 = 22$, o mesmo.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Lock and Unlock"
--8<-- "editoriais/cf2278/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int`. O custo chega a $10^5 \cdot 2 \cdot 10^9 = 2 \cdot 10^{14}$, e até a diferença $\max - \min$, de $2 \cdot 10^9$, já é perigosa: ela cabe em 32 bits com sinal por pouco.

    -   Pegar o elemento do meio sem ordenar o vetor.

**No guia:** [Seção 4.4.4](../../04-paradigmas/gulosos.md#mediana) (a mediana como ponto de menor soma de distâncias), [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md) e [Seção 4.4](../../04-paradigmas/gulosos.md).

**Testes:** o exemplo oficial (5 casos), todos os vetores com $n \le 4$ e valores de $-2$ a $2$ contra um Dijkstra que aplica a operação como no enunciado, e um caso com $n = 2 \cdot 10^5$ e valores extremos. Sem envio ao juiz.
