---
title: "Polyline"
description: "Editorial em português de Polyline, do AtCoder Beginner Contest 481."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Polyline

<!-- editorial:abc481/b -->

## Enunciado resumido

No plano, o ponto $i$ tem coordenadas $(i, A_i)$, para $i$ de $1$ a $N$. Ligamos cada ponto ao seguinte por um segmento, formando uma poligonal. Conte quantos pontos dela, incluindo as pontas, têm altura $y = K$.

**Limites:** $2 \le N \le 100$; $1 \le A_i, K \le 100$; $A_i \ne A_{i+1}$; todos inteiros. Como nenhum segmento é horizontal, a quantidade é finita.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas vezes um único segmento pode passar pela altura $K$?

??? dica "Dica 2"

    Some os cruzamentos de todos os segmentos. Que pontos são contados duas vezes?

## Solução

Um segmento que não é horizontal passa por cada altura no máximo uma vez. Ele chega à altura $K$ quando $K$ está entre $A_i$ e $A_{i+1}$.

**Por que a ideia ingênua falha.** Contar os segmentos com $\min(A_i, A_{i+1}) \le K \le \max(A_i, A_{i+1})$ conta duas vezes um ponto $i$ do meio da poligonal com $A_i = K$, porque ele é a ponta de dois segmentos.

**Separar em dois tipos.** Todo ponto da poligonal é um dos $N$ pontos dados ou está no interior de um único segmento. Então somamos, sem repetição:

-   os pontos dados com $A_i = K$;

-   os segmentos que cruzam a altura $K$ no interior, isto é, com $\min(A_i, A_{i+1}) < K < \max(A_i, A_{i+1})$. As desigualdades são estritas, para deixar as pontas de fora.

Não é preciso calcular a abscissa de nenhum cruzamento.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    As alturas são $1, 3, 1, 5, 1$ e $K = 3$.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc481/b-1.svg){ .diagrama }
    </figure>

    Só o ponto $2$ tem altura $3$: um. Os segmentos de $3$ a $4$ e de $4$ a $5$ cruzam a altura $3$ no interior: mais dois. A resposta é $3$. A contagem ingênua daria $4$, com o ponto $2$ repetido.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Polyline"
--8<-- "editoriais/abc481/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Corrigir a repetição subtraindo todos os pontos com $A_i = K$. O primeiro e o último pertencem a um segmento só e não se repetem.

    -   Supor $A_i < A_{i+1}$. O segmento pode descer, por isso usamos `min` e `max`.

    -   Acessar `a[i + 1]` quando $i$ é o último ponto.

**No guia:** [Seção 1.8](../../01-introducao/depuracao.md), sobre testar casos de borda.

**Testes:** os 3 exemplos oficiais, 5000 casos aleatórios com $N \le 8$ contra o conjunto das abscissas dos cruzamentos, guardadas como frações exatas, e um caso com $N = 100$. Sem envio ao juiz.
