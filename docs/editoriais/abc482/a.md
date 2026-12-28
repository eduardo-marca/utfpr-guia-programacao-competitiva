---
title: "Nigiri"
description: "Editorial em português de Nigiri, do AtCoder Beginner Contest 482."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Nigiri

<!-- editorial:abc482/a -->

## Enunciado resumido

É dada uma string $S$ formada só pelos caracteres `o` e `.` (ponto). Imprima `odd` se a quantidade de `o` for ímpar e `even` se for par.

**Limites:** $1 \le \abs{S} \le 10$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Separe a tarefa em duas: contar e depois decidir.

??? dica "Dica 2"

    Qual é o resto da divisão de um número ímpar por $2$? E o do zero?

## Solução

Percorremos a string contando os caracteres iguais a `o`. Se a contagem deixa resto $1$ na divisão por $2$, ela é ímpar; senão, é par. Em C++, a função `count` conta em uma linha.

!!! exemplo "Exemplo: primeiro e terceiro exemplos do enunciado"

    Em `oo.o.o` há $4$ letras `o`; em `.` há $0$. Os dois são pares: `even`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\abs{S}}$

**Memória:** $\bigO{\abs{S}}$

</div>

## Código

```cpp title="Nigiri"
--8<-- "editoriais/abc482/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Trocar as palavras: `odd` é ímpar e `even` é par.

    -   Tratar o zero como um caso especial. Ele é par como os outros.

**No guia:** [Seção 2.6](../../02-cpp-e-stl/algoritmos.md), que apresenta as funções da biblioteca padrão, como `count`.

**Testes:** os 3 exemplos oficiais e todas as $2046$ strings possíveis. Sem envio ao juiz.
