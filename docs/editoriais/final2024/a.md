---
title: "Append and Panic!"
description: "Editorial em português de Append and Panic!, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Append and Panic!

<!-- editorial:final2024/a -->

## Enunciado resumido

Uma string $S$ é a concatenação de uma string $t$ com as letras distintas de $t$ em ordem alfabética. Dada $S$, qual é o tamanho de $t$? **Limite:** $|S| \le 2000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas letras tem a parte acrescentada, em função das letras de $t$?

??? dica "Dica 2"

    As letras distintas de $S$ são as mesmas de $t$? É preciso saber onde $t$ termina?

## Solução

A parte acrescentada tem uma letra de cada, e só usa letras que já estão em $t$. Então o tamanho dela é o número de letras distintas de $S$, e a resposta é $|S|$ menos esse número. Não é preciso achar onde $t$ termina.

<div class="complexidade" markdown>

**Tempo:** $\bigO{|S|}$

**Memória:** $\bigO{|S|}$

</div>

## Código

```cpp title="Append and Panic!"
--8<-- "editoriais/final2024/a.cpp"
```

**No guia:** [Seção 2.5](../../02-cpp-e-stl/associativos.md).
