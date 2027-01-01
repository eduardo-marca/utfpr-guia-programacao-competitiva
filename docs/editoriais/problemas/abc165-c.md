---
title: "Many Requirements"
description: "Editorial em português de Many Requirements, do AtCoder Beginner Contest 165, problema C."
problema: https://atcoder.jp/contests/abc165/tasks/abc165_c
---

# Many Requirements

<!-- editorial:problema -->

## Enunciado resumido

Escolha uma sequência não decrescente de $N$ inteiros entre 1 e $M$. Há $Q$ regras $(a, b, c, d)$: se $A_b - A_a = c$, você ganha $d$ pontos. Qual é a maior pontuação possível?

**Limites:** $2 \le N \le 10$, $1 \le M \le 10$, $1 \le Q \le 50$ e $1 \le d_i \le 10^5$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Há $10^{10}$ sequências com 10 números de 1 a 10. Todas são permitidas?

??? dica "Dica 2"

    Quantas são não decrescentes?

??? dica "Dica 3"

    Como gerar só as não decrescentes, sem passar pelas outras?

## Solução

**Contar antes de desistir.** Sem a condição de ordem, seriam $10^{10}$ sequências. Mas uma sequência não decrescente fica definida por quantas vezes cada valor aparece. São $\binom{N + M - 1}{N}$, e com $N = M = 10$ isso dá $\binom{19}{10} = 92378$. Com 50 regras para cada uma, são menos de 5 milhões de testes.

**Gerar só as válidas.** Construa a sequência da esquerda para a direita com uma função recursiva. Na posição $i$, o valor vai do anterior até $M$. Nunca é preciso descartar nada, porque toda sequência montada já está em ordem.

Quando a sequência está completa, percorra as regras, some os pontos e guarde o maior total.

!!! exemplo "Exemplo: $N = 3$, $M = 4$ e as regras do primeiro caso oficial"

    As regras são: $A_3 - A_1 = 3$ vale 100, $A_2 - A_1 = 2$ vale 10 e $A_3 - A_2 = 2$ vale 10.

    | Sequência | $A_3 - A_1$ | $A_2 - A_1$ | $A_3 - A_2$ | Pontos |
    |---|---:|---:|---:|---:|
    | 1, 1, 4 | **3** | 0 | 3 | 100 |
    | 1, 2, 4 | **3** | 1 | **2** | 110 |
    | 1, 3, 4 | **3** | **2** | 1 | 110 |
    | 1, 3, 3 | 2 | **2** | 0 | 10 |

    São 20 sequências ao todo, e nenhuma passa de 110. As duas regras de 10 pontos não valem juntas: somadas, pediriam diferença 4.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\binom{N + M - 1}{N} \cdot Q}$

**Memória:** $\bigO{N + Q}$

</div>

## Código

```cpp title="Many Requirements"
--8<-- "editoriais/problemas/abc165-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Gerar todas as $M^N$ sequências e filtrar depois. Com $10^{10}$, dá TLE.

    -   Começar cada posição em 1, e não no valor anterior.

    -   Exigir que a sequência seja estritamente crescente. Valores iguais são permitidos.

**No guia:** [Seção 4.2](../../04-paradigmas/backtracking.md) (*backtracking* e poda).

**Testes:** os 3 casos oficiais, 300 casos aleatórios contra outra geração das sequências e um caso com todos os limites no máximo (0,01 s). Sem envio ao juiz.
