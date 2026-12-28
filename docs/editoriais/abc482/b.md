---
title: "Blank Bingo"
description: "Editorial em português de Blank Bingo, do AtCoder Beginner Contest 482."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Blank Bingo

<!-- editorial:abc482/b -->

## Enunciado resumido

Uma cartela $5 \times 5$ tem algumas células marcadas (`o`) e outras não (`.`). Há bingo quando as $5$ células de alguma linha, coluna ou diagonal estão todas marcadas. Qual é o menor número de células que ainda precisam ser marcadas para haver bingo?

**Limites:** a cartela tem sempre $5$ linhas de $5$ caracteres.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se já estivesse decidido qual linha, coluna ou diagonal completar, qual seria o custo?

??? dica "Dica 2"

    Quantas opções existem ao todo?

## Solução

Para completar uma reta escolhida, precisamos marcar exatamente as células dela que estão vazias, e marcar qualquer outra célula é desperdício. O custo de cada reta é o **número de pontos** que ela contém.

São só $5$ linhas, $5$ colunas e $2$ diagonais. Calculamos o custo das $12$ retas e ficamos com o menor.

Em vez de escrever um laço para cada tipo de reta, o código passa uma vez por célula. Cada célula vazia $(i, j)$, com índices a partir de $0$, soma $1$ na linha $i$ e na coluna $j$. Ela também soma na diagonal principal quando $i = j$ e na outra diagonal quando $i + j = 4$. A célula do meio está nas duas.

!!! exemplo "Exemplo: terceiro exemplo do enunciado"

    As células vazias contadas por linha e por coluna aparecem nas bordas:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc482/b-1.svg){ .diagrama }
    </figure>

    Toda linha e toda coluna precisa de pelo menos $3$ marcas. A diagonal principal, em cinza, só tem uma célula vazia, a quarta. A resposta é $1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

Para uma cartela $n \times n$, a mesma ideia custaria $\bigO{n^2}$.

## Código

```cpp title="Blank Bingo"
--8<-- "editoriais/abc482/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer as diagonais. O exemplo 3 só dá $1$ por causa de uma delas.

    -   Errar a segunda diagonal: com índices a partir de $0$, a soma $i + j$ é $4$; a partir de $1$, é $6$.

    -   Somar o que falta em retas diferentes. Basta completar uma.

**No guia:** [Seção 4.1](../../04-paradigmas/busca-completa.md): quando há poucas opções, basta testar todas.

**Testes:** os 3 exemplos oficiais e 3000 cartelas aleatórias, contra uma busca que marca conjuntos de células cada vez maiores até haver bingo. Sem envio ao juiz.
