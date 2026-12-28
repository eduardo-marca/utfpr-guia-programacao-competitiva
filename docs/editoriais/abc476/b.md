---
title: "Wild Card"
description: "Editorial em português de Wild Card, do AtCoder Beginner Contest 476."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Wild Card

<!-- editorial:abc476/b -->

## Enunciado resumido

São dadas duas strings de tamanho $N$. $S$ só tem letras minúsculas, e $T$ tem letras minúsculas e asteriscos. Cada `*` pode ser trocado por uma letra minúscula qualquer, e asteriscos diferentes podem receber letras diferentes. Imprima `Yes` se é possível transformar $T$ em $S$, e `No` caso contrário.

**Limites:** $1 \le N \le 100$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A letra escolhida para um asterisco influencia as outras posições?

??? dica "Dica 2"

    Em uma posição $i$, quais são as combinações de $S_i$ e $T_i$ que tornam a transformação impossível?

## Solução

As duas strings têm o mesmo tamanho e cada `*` vira exatamente uma letra. Logo, a posição $i$ de $T$ sempre corresponde à posição $i$ de $S$, e as posições são independentes:

-   se $T_i$ é `*`, trocamos por $S_i$, e a posição está resolvida;

-   se $T_i$ é uma letra, ela não muda, e precisamos de $T_i = S_i$.

A resposta é `No` se e só se existe uma posição em que $T_i$ é uma letra diferente de $S_i$.

**Por que a ideia ingênua falha.** Testar todas as letras em cada asterisco dá até $26^{100}$ combinações. Não é preciso testar nada: a letra certa para a posição $i$ já é conhecida, é $S_i$.

!!! exemplo "Exemplo: os dois primeiros exemplos do enunciado"

    Com `chokudai` e `**o*u*ai`, as letras fixas são o `o` da posição $3$, o `u` da $5$, o `a` da $7$ e o `i` da $8$. Todas coincidem com as de $S$: `Yes`.

    Com `snuke` e `snake`, a posição $3$ tem `u` em $S$ e `a` em $T$: `No`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Wild Card"
--8<-- "editoriais/abc476/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Imprimir a resposta dentro do laço. Uma posição que combina não basta: é preciso olhar todas antes de dizer `Yes`.

    -   Tratar `*` como nos nomes de arquivo, em que ele vale por um trecho de qualquer tamanho. Aqui ele vale por exatamente uma letra.

    -   Trocar as strings na leitura. $S$ vem primeiro, e os asteriscos estão em $T$.

**No guia:** [Seção 14.1](../../14-strings/fundamentos.md).

**Testes:** os 3 exemplos oficiais, todos os pares com $N \le 4$ e letras de `a` a `c` contra a troca de cada asterisco por todas as letras, e 3 casos com $N = 100$. Sem envio ao juiz.
