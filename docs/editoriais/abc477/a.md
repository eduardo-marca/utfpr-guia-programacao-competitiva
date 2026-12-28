---
title: "Traffic Light"
description: "Editorial em português de Traffic Light, do AtCoder Beginner Contest 477."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Traffic Light

<!-- editorial:abc477/a -->

## Enunciado resumido

Um semáforo repete sempre a sequência azul (`B`), amarelo (`Y`), vermelho (`R`). Dada a letra $c$ da cor atual, imprima a letra da próxima cor.

**Limites:** $c$ é `B`, `Y` ou `R`.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    São só três entradas possíveis. Qual é a resposta de cada uma?

??? dica "Dica 2"

    Para não escrever três condições, guarde o ciclo na string `BYR`. Como avançar uma posição e voltar ao começo depois da última?

## Solução

Três condições resolvem o problema. Outra forma, que continua curta em ciclos maiores, é guardar o ciclo na string `BYR` e achar a posição $p$ da cor atual. A próxima cor está na posição $(p + 1) \bmod 3$: o resto da divisão leva a posição $3$, que não existe, de volta para a $0$.

!!! exemplo "Exemplo: os três exemplos do enunciado"

    `B` está na posição $0$, e a posição $1$ tem `Y`. `Y` está na posição $1$, e a posição $2$ tem `R`. `R` está na posição $2$, e $(2 + 1) \bmod 3 = 0$, a posição de `B`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Traffic Light"
--8<-- "editoriais/abc477/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o resto da divisão. Para `R`, o programa leria a posição $3$, fora do ciclo.

    -   Escrever `if` separados que alteram a própria variável $c$. Depois de trocar `B` por `Y`, a condição seguinte vale e troca `Y` por `R`. Use `else if` ou imprima direto.

**No guia:** [Seção 2.1](../../02-cpp-e-stl/recursos.md).

**Testes:** os 3 exemplos oficiais, que são todas as entradas possíveis. Sem envio ao juiz.
