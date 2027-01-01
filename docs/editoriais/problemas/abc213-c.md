---
title: "Reorder Cards"
description: "Editorial em português de Reorder Cards, do AtCoder Beginner Contest 213, problema C."
problema: https://atcoder.jp/contests/abc213/tasks/abc213_c
---

# Reorder Cards

<!-- editorial:problema -->

## Enunciado resumido

Em uma grade $H \times W$ de cartas, $N$ têm um número, e as outras estão em branco. Enquanto houver uma linha ou coluna só com cartas em branco, ela é removida, e as restantes se juntam. Diga a posição final de cada carta numerada.

**Limites:** $1 \le H, W \le 10^9$ e $1 \le N \le \min(10^5, H \cdot W)$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Remover uma linha em branco pode deixar alguma coluna em branco?

??? dica "Dica 2"

    Quais linhas sobram no fim? O que define a posição final de uma delas?

??? dica "Dica 3"

    Dá para tratar linhas e colunas separadamente?

## Solução

**A grade não cabe na memória.** Ela pode ter $10^{18}$ cartas. Só as numeradas importam, e são no máximo $10^5$.

**O que sobra.** Uma linha com alguma carta numerada nunca é removida, e uma linha em branco é removida em algum momento. Tirar linhas em branco não muda quais colunas têm carta numerada, nem o contrário. Então os dois lados são independentes.

**A posição final.** A linha final de uma carta é a quantidade de linhas com alguma carta numerada que estão acima dela, mais um. Ou seja, a posição da linha dela entre as linhas distintas que aparecem na entrada, em ordem. Com as colunas, é igual.

<figure class="figura" markdown="span">
![Grade 4 por 5 com as cartas 1, na linha 3 e coluna 2, e 2, na linha 2 e coluna 5. Sobram as linhas 2 e 3 e as colunas 2 e 5, e a grade final é 2 por 2.](../../assets/figuras/editoriais/problemas/abc213-c.svg){ .diagrama }
</figure>

**Compressão de coordenadas.** Esse processo tem três passos, feitos uma vez para as linhas e outra para as colunas:

1. copie os valores e ordene;
2. tire os repetidos, com `unique` e `erase`;
3. troque cada valor pela posição dele nessa lista, com busca binária.

A ordem entre os valores é mantida, e os buracos somem.

!!! exemplo "Exemplo: o primeiro caso oficial"

    As cartas estão em $(3, 2)$ e $(2, 5)$.

    | | Valores distintos em ordem | Troca |
    |---|---|---|
    | Linhas | 2, 3 | 2 vira 1, 3 vira 2 |
    | Colunas | 2, 5 | 2 vira 1, 5 vira 2 |

    A carta 1 vai para $(2, 1)$, e a carta 2, para $(1, 2)$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Reorder Cards"
--8<-- "editoriais/problemas/abc213-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Não tirar os repetidos. Duas cartas na mesma linha ficariam em linhas diferentes.

    -   Chamar `unique` sem ordenar antes. Ele só junta iguais que são vizinhos.

    -   Esquecer o $+1$: as posições do problema começam em 1.

**No guia:** [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md) (ordenação e aplicações).

**Testes:** os 2 casos oficiais, 300 grades aleatórias de até $7 \times 7$ contra a remoção direta e um caso com $N = 10^5$ (0,07 s). Sem envio ao juiz.
