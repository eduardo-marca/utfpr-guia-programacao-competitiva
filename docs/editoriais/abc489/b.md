---
title: "Matchups"
description: "Editorial em português de Matchups, do AtCoder Beginner Contest 489."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Matchups

<!-- editorial:abc489/b -->

## Enunciado resumido

Um torneio com $N$ jogadores teve $M$ partidas. A partida $i$ foi entre $A_i$ e $B_i$. Conte quantas duplas diferentes de jogadores se enfrentaram. A ordem dentro da dupla não importa, e uma dupla que jogou várias vezes conta uma vez só.

**Limites:** $2 \le N \le 100$; $1 \le M \le 100$; $A_i \ne B_i$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se nenhuma dupla se repetisse, a resposta seria $M$. Que estrutura da STL descarta elementos repetidos?

??? dica "Dica 2"

    Para o computador, $(2, 3)$ e $(3, 2)$ são pares diferentes. Como escrever os dois da mesma forma?

## Solução

Guardamos as duplas num `set` e respondemos o tamanho dele. O cuidado é dar a cada dupla **uma única representação**: antes de inserir, colocamos o menor número na frente. Assim, duas partidas geram o mesmo par exatamente quando envolvem os mesmos dois jogadores.

Essa ideia se chama *normalizar*. Ela volta sempre que objetos iguais podem ser escritos de mais de uma forma.

Como $N$ é pequeno, também serve uma matriz $N \times N$ de booleanos: marcamos `jogou[a][b]` e `jogou[b][a]` e contamos as posições marcadas com $a < b$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    | Partida | Par normalizado | Conjunto depois da inserção |
    |---|---|---|
    | $1\;3$ | $(1, 3)$ | $(1,3)$ |
    | $2\;3$ | $(2, 3)$ | $(1,3), (2,3)$ |
    | $3\;2$ | $(2, 3)$ | $(1,3), (2,3)$ |
    | $1\;4$ | $(1, 4)$ | $(1,3), (1,4), (2,3)$ |
    | $1\;3$ | $(1, 3)$ | $(1,3), (1,4), (2,3)$ |

    A resposta é $3$. Sem normalizar, o conjunto teria também $(3, 2)$, e a resposta seria $4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{M \log M}$

**Memória:** $\bigO{M}$

</div>

## Código

```cpp title="Matchups"
--8<-- "editoriais/abc489/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer que a ordem não importa e tratar $(2, 3)$ e $(3, 2)$ como duplas diferentes.

    -   Contar quantos jogadores participaram, em vez de quantas duplas.

**No guia:** [Seção 2.5](../../02-cpp-e-stl/associativos.md) (`set` e `map`).

**Testes:** os 3 exemplos oficiais e 3000 casos aleatórios, contra a solução com matriz. Sem envio ao juiz.
