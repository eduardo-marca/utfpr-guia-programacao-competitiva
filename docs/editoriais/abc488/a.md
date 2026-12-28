---
title: "AB"
description: "Editorial em português de AB, do AtCoder Beginner Contest 488."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# AB

<!-- editorial:abc488/a -->

## Enunciado resumido

São dadas três strings $S$, $T$ e $U$. Escolhemos uma letra de $S$ e uma letra de $T$ e as escrevemos nessa ordem. Diga se é possível obter $U$.

**Limites:** as três strings têm exatamente $2$ letras maiúsculas.

**Saída:** `Yes` ou `No`.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    De qual string vem a primeira letra de $U$? E a segunda?

??? dica "Dica 2"

    A escolha feita em $S$ atrapalha a escolha feita em $T$?

## Solução

A ordem é fixa: a primeira letra de $U$ sai de $S$ e a segunda sai de $T$. Como as duas escolhas são independentes, a resposta é `Yes` exatamente quando $U_1$ aparece em $S$ **e** $U_2$ aparece em $T$.

Também dá para testar as $2 \times 2 = 4$ escolhas com dois laços. As duas formas são corretas; separar as condições só deixa o código mais curto.

!!! exemplo "Exemplo: os exemplos 3 e 4 do enunciado"

    Com $S = \texttt{XY}$, $T = \texttt{AB}$ e $U = \texttt{YA}$, a letra `Y` está em $S$ e a letra `A` está em $T$: `Yes`.

    Com $S = \texttt{AB}$, $T = \texttt{CD}$ e $U = \texttt{CA}$, a letra `C` não está em $S$: `No`. As duas letras de $U$ existem na entrada, mas nas strings trocadas.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="AB"
--8<-- "editoriais/abc488/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Ignorar a ordem e aceitar $U_1$ vindo de $T$. O exemplo 4 existe para pegar esse erro.

    -   Escrever `YES` ou `yes`: a saída é `Yes` e `No`, só com a inicial maiúscula.

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md), sobre a leitura do enunciado.

**Testes:** os 4 exemplos oficiais e todas as $4096$ entradas com letras de `A` a `D`, contra o teste das quatro escolhas. Sem envio ao juiz.
