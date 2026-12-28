---
title: "Faucets and Drains"
description: "Editorial em português de Faucets and Drains, do AtCoder Beginner Contest 485."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Faucets and Drains

<!-- editorial:abc485/b -->

## Enunciado resumido

Um tanque tem $N$ torneiras e $M$ ralos, e exatamente uma dessas $N + M$ peças está entupida. É dada uma tabela com $N$ linhas e $M$ colunas: na linha $i$ e coluna $j$ há um `o` se a água da torneira $i$ sai pelo ralo $j$, isto é, se nenhum dos dois está entupido, e um `x` caso contrário. Imprima `Faucet` $i$ se a peça entupida é a torneira $i$, ou `Drain` $j$ se é o ralo $j$. A resposta é sempre única.

**Limites:** $2 \le N, M \le 100$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Desenhe a tabela quando a torneira $2$ está entupida. E quando o ralo $2$ está?

??? dica "Dica 2"

    Que linha ou coluna procurar?

## Solução

Se a torneira $i$ está entupida, a água dela não sai por ralo nenhum, e a linha $i$ só tem `x`. Todas as outras peças funcionam, então o resto da tabela é `o`. Se quem está entupido é o ralo $j$, acontece o mesmo com a coluna $j$.

Basta então procurar uma linha sem nenhum `o` e uma coluna sem nenhum `o`.

**Por que não há confusão.** Com a torneira $i$ entupida, toda coluna tem algum `o`, porque $N \ge 2$ e existe outra linha. Do mesmo modo, com um ralo entupido, toda linha tem algum `o`, porque $M \ge 2$. Logo, o programa imprime exatamente uma resposta.

!!! exemplo "Exemplo: os dois primeiros exemplos do enunciado"

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc485/b-1.svg){ .diagrama }
    </figure>

<div class="complexidade" markdown>

**Tempo:** $\bigO{NM}$

**Memória:** $\bigO{NM}$

</div>

## Código

```cpp title="Faucets and Drains"
--8<-- "editoriais/abc485/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Parar no primeiro `x` e culpar a torneira daquela linha. Um `x` isolado também aparece quando o ralo está entupido.

    -   Trocar $N$ por $M$ nos laços das colunas. Com a tabela quadrada do exemplo 3, o erro passa despercebido.

    -   Esquecer de somar $1$ ao índice na hora de imprimir.

**No guia:** [Seção 2.3](../../02-cpp-e-stl/sequenciais.md) (vetores e strings).

**Testes:** os 3 exemplos oficiais e todas as peças entupidas possíveis em todas as tabelas de $2 \times 2$ a $12 \times 12$ e nas de $100 \times 100$, $2 \times 100$ e $100 \times 2$. Sem envio ao juiz.
