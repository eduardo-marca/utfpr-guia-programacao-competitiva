---
title: "Happy Birthday! 2"
description: "Editorial em português de Happy Birthday! 2, do AtCoder Beginner Contest 200, problema D."
problema: https://atcoder.jp/contests/abc200/tasks/abc200_d
---

# Happy Birthday! 2

<!-- editorial:problema -->

## Enunciado resumido

Dados $N$ inteiros positivos, encontre dois grupos **diferentes** e não vazios de posições cujas somas deixem o mesmo resto na divisão por 200. Os grupos podem ter elementos em comum. Se não existem, responda `No`.

**Limites:** $2 \le N \le 200$ e $1 \le A_i \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Com $N = 200$, há $2^{200}$ grupos. Quantos restos diferentes existem?

??? dica "Dica 2"

    Quantos números bastam para haver mais grupos do que restos?

## Solução

**Mais grupos do que restos.** Só existem 200 restos. Com 8 números, há $2^8 - 1 = 255$ grupos não vazios. Se cada resto fosse de no máximo um grupo, caberiam só 200. Então dois grupos têm o mesmo resto. É o **princípio da casa dos pombos**.

Por isso, com $N \ge 8$, a resposta é sempre `Yes`, e os 8 primeiros números bastam. Os outros podem ser ignorados.

Com $N < 8$, há no máximo 127 grupos. Nos dois casos, dá para testar todos.

**O programa.** Percorra os grupos como números de 1 a $2^n - 1$, em que o bit $i$ diz se a posição $i$ está no grupo. Calcule o resto da soma. Guarde, para cada resto, o grupo que o deu. Se o resto já tem dono, os dois grupos são a resposta.

!!! exemplo "Exemplo: 180, 186, 189, 191 e 218"

    | Grupo | Soma | Resto por 200 |
    |---|---:|---:|
    | {1} | 180 | 180 |
    | {2} | 186 | 186 |
    | {1, 2} | 366 | 166 |
    | {3} | 189 | 189 |
    | … | … | … |
    | {3, 4} | 380 | 180 |

    O grupo {3, 4} repete o resto de {1}. Qualquer par válido é aceito.

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^n \cdot n}$

**Memória:** $\bigO{200}$

</div>

$n$ é o menor entre $N$ e 8. Uma DP sobre os restos também resolve, mas é mais longa.

## Código

```cpp title="Happy Birthday! 2"
--8<-- "editoriais/problemas/abc200-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Testar os $2^N$ grupos sem cortar $N$.

    -   Procurar grupos sem elementos em comum. O problema só pede que sejam diferentes.

    -   Incluir o grupo vazio, que não é permitido.

    -   Imprimir as posições a partir de 0.

**No guia:** [Seção 11.1](../../11-combinatoria-e-probabilidade/principios.md) (princípios de contagem e casa dos pombos).

**Testes:** os 3 casos oficiais, 300 listas com menos de 8 números contra o teste de todos os grupos (128 com resposta `Yes`) e 100 listas maiores. Um verificador confere os dois grupos impressos. Sem envio ao juiz.
