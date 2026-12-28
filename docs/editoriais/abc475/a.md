---
title: "mnclr"
description: "Editorial em português de mnclr, do AtCoder Beginner Contest 475."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# mnclr

<!-- editorial:abc475/a -->

## Enunciado resumido

É dada uma string $S$ de letras minúsculas. Imprima a string obtida colocando uma letra `o` entre cada par de letras vizinhas de $S$.

**Limites:** $2 \le |S| \le 10$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas letras `o` entram em uma string de tamanho $|S|$?

??? dica "Dica 2"

    Se você imprimir um `o` *antes* de cada letra, qual deles está sobrando?

## Solução

Entre $|S|$ letras há $|S| - 1$ espaços, um a menos que o número de letras. Se imprimirmos `o` depois de todas as letras, sobra um no fim.

A solução é tratar o `o` como um separador: antes de cada letra, menos a primeira, imprimimos `o`; depois, a própria letra. É o mesmo cuidado de imprimir números separados por vírgula.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $S =$`mtr`: a letra `m` sai sozinha, `t` sai como `ot` e `r` sai como `or`. O resultado é `motor`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{|S|}$

**Memória:** $\bigO{|S|}$

</div>

## Código

```cpp title="mnclr"
--8<-- "editoriais/abc475/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Deixar um `o` sobrando no começo ou no fim.

    -   Pular o separador quando a letra vizinha já é `o`. A entrada `oo` vira `ooo`: a regra vale para qualquer letra.

    -   Inserir na própria string enquanto a percorre, sem ajustar o índice. O laço passa a visitar também as letras inseridas.

**No guia:** [Seção 14.1](../../14-strings/fundamentos.md).

**Testes:** os 3 exemplos oficiais e 5000 strings aleatórias, conferindo a saída posição por posição. Sem envio ao juiz.
