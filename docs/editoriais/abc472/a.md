---
title: "A"
description: "Editorial em português de A, do AtCoder Beginner Contest 472."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# A

<!-- editorial:abc472/a -->

## Enunciado resumido

É dada uma string $S$ de letras maiúsculas. Imprima $S$ com todo caractere diferente de `A` trocado por um ponto (`.`).

**Limites:** $1 \le |S| \le 100$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que acontece com um caractere depende dos outros?

??? dica "Dica 2"

    O tamanho da string não muda. Dá para alterar cada posição no lugar.

## Solução

Cada posição é independente. Percorremos a string e, quando o caractere não é `A`, escrevemos um ponto no lugar dele. Os `A` ficam como estão.

!!! exemplo "Exemplo: os três exemplos do enunciado"

    Em `ATCODER`, só o primeiro caractere é `A`, e a resposta é `A......`

    Em `BANANA`, as posições $2$, $4$ e $6$ ficam: `.A.A.A`

    Em `CORRECT` não há nenhum `A`, e saem sete pontos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{|S|}$

**Memória:** $\bigO{|S|}$

</div>

## Código

```cpp title="A"
--8<-- "editoriais/abc472/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Percorrer com `for (char c : s)`, sem o `&`. A variável `c` é uma cópia, e a string não muda.

    -   Apagar os outros caracteres em vez de trocá-los. A saída tem sempre o mesmo tamanho da entrada.

    -   Escrever `"."` (string) onde se espera `'.'` (caractere).

**No guia:** [Seção 2.1](../../02-cpp-e-stl/recursos.md).

**Testes:** os 3 exemplos oficiais, todas as strings de tamanho até $6$ com as letras `A`, `B` e `Z`, e as $100$ strings de tamanho $100$ com um único `A`. Sem envio ao juiz.
