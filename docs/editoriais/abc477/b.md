---
title: "Standing Outliers"
description: "Editorial em português de Standing Outliers, do AtCoder Beginner Contest 477."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Standing Outliers

<!-- editorial:abc477/b -->

## Enunciado resumido

Há $N$ pessoas numa reta, e a pessoa $i$ está na coordenada $X_i$. Pode haver várias no mesmo ponto. Uma pessoa está *afastada* se a distância dela até cada uma das outras é pelo menos $D$. Imprima quantas pessoas estão afastadas e, na linha seguinte, os números delas em ordem crescente. Se não houver nenhuma, a segunda linha fica vazia.

**Limites:** $2 \le N \le 100$; $1 \le D \le 10^9$; $1 \le X_i \le 10^9$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Com $N \le 100$, quantos pares de pessoas existem? Dá para olhar todos?

??? dica "Dica 2"

    Para a pessoa $i$, comece supondo que ela está afastada e procure alguém que prove o contrário.

## Solução

Seguimos a definição. Para cada pessoa $i$, percorremos todas as outras. Se alguma pessoa $j \ne i$ tem $|X_i - X_j| < D$, a pessoa $i$ não está afastada. Se nenhuma tem, $i$ entra na lista. Como $i$ é testada em ordem crescente, a lista já sai ordenada.

São no máximo $100 \cdot 99 = 9900$ comparações. Se $N$ fosse grande, bastaria ordenar as pessoas pela coordenada e comparar cada uma só com as duas vizinhas na ordem, que são as mais próximas dela.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $D = 3$ e $X = (1, 5, 7)$:

    -   a pessoa $1$ está a distâncias $4$ e $6$ das outras: afastada;

    -   a pessoa $2$ está a distância $2$ da pessoa $3$: não está;

    -   a pessoa $3$, pelo mesmo motivo, também não.

    A saída é $1$ na primeira linha e $1$ na segunda: uma pessoa, a de número $1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Standing Outliers"
--8<-- "editoriais/abc477/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Comparar a pessoa com ela mesma. A distância é $0 < D$, e ninguém estaria afastado.

    -   Pular os pares com $X_i = X_j$ em vez dos pares com $i = j$. Duas pessoas no mesmo ponto não estão afastadas, como no segundo exemplo.

    -   Usar $\le D$ no lugar de $< D$. A distância exatamente igual a $D$ é permitida.

    -   Imprimir só o $0$ quando não há ninguém. O enunciado pede também uma segunda linha, vazia.

**No guia:** [Seção 4.1](../../04-paradigmas/busca-completa.md).

**Testes:** os 3 exemplos oficiais e $20000$ casos aleatórios com $N \le 100$, contra a solução que ordena e olha só os vizinhos. Sem envio ao juiz.
