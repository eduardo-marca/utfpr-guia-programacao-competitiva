---
title: "Colored Passage Seals"
description: "Editorial em português de Colored Passage Seals, do AtCoder Beginner Contest 490."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Colored Passage Seals

<!-- editorial:abc490/d -->

## Enunciado resumido

Há $N$ locais e $M$ passagens de mão dupla. A passagem $i$ liga $U_i$ a $V_i$ e tem a cor $C_i$, de $1$ a $8$. Só atravessa uma passagem de cor $c$ quem tem o adesivo da cor $c$, que custa $P_c$ ienes e vale para quantas travessias quisermos. Os adesivos são comprados todos antes de começar a andar, com gasto total de no máximo $Y$ ienes. Cada travessia leva 1 minuto. Calcule o menor tempo para ir do local $1$ ao local $N$, ou $-1$ se for impossível.

**Limites:** $2 \le N \le 5000$; $1 \le M \le 5000$; $U_i \ne V_i$; $1 \le P_c \le 10^8$; $0 \le Y \le 10^9$. Os preços das $8$ cores são sempre dados.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se alguém já decidiu quais adesivos comprar, o que sobra é um problema conhecido. Qual?

??? dica "Dica 2"

    Quantas decisões de compra diferentes existem?

## Solução

O problema mistura duas decisões: o que comprar e por onde andar. A segunda é fácil quando a primeira está tomada.

**Com os adesivos escolhidos, é uma BFS.** Fixado um conjunto $S$ de cores, só existem as passagens com cor em $S$. Toda travessia custa 1 minuto, então a BFS a partir do local $1$ dá o menor tempo.

**Há só $2^8 = 256$ conjuntos.** Testamos todos. Para cada um, somamos os preços; se o total passa de $Y$, descartamos. Senão, fazemos a BFS e guardamos a menor distância até $N$. Uma solução ótima usa *algum* conjunto de adesivos dentro do orçamento, e ele está entre os testados.

Cada BFS custa $\bigO{N + M}$, e as $256$ juntas ficam em torno de $256 \cdot 10^4 \approx 2{,}6 \cdot 10^6$ passos.

Representamos o conjunto pelos bits de um inteiro: o bit $c$ vale $1$ se compramos o adesivo da cor $c$. Assim, um laço de $0$ a $255$ percorre todos os conjuntos.

**Por que as ideias ingênuas falham.** Achar o caminho mais curto sem olhar os preços e só depois conferir o orçamento erra: ele pode ser caro demais, enquanto um caminho mais longo é viável. Tratar o preço como peso da passagem também erra, porque o adesivo é pago uma vez só, e não a cada travessia.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    As cores $1$, $2$ e $3$ custam $3$, $2$ e $4$, e $Y = 5$. O rótulo de cada passagem é a cor dela:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc490/d-1.svg){ .diagrama }
    </figure>

    | Conjunto | Preço | Distância de 1 a 4 |
    |---|---|---|
    | $\{1\}$ | 3 | 2, por $1 \to 2 \to 4$ |
    | $\{2\}$ | 2 | não chega |
    | $\{3\}$ | 4 | **1**, por $1 \to 4$ |
    | $\{1, 2\}$ | 5 | 2 |
    | $\{1, 3\}$ | 7 | acima do orçamento |
    | $\{2, 3\}$ | 6 | acima do orçamento |

    As cores de $4$ a $8$ não aparecem em nenhuma passagem e não ajudam. A resposta é $1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^C (N + M)}$

**Memória:** $\bigO{N + M}$

</div>

Aqui, $C = 8$ é o número de cores.

## Código

```cpp title="Colored Passage Seals"
--8<-- "editoriais/abc490/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer de reiniciar o vetor de distâncias a cada conjunto.

    -   Ler só os preços das cores que aparecem nas passagens. A entrada sempre tem $8$ preços.

    -   Imprimir o valor usado como infinito, em vez de $-1$, quando nenhum conjunto chega a $N$.

    -   Guardar as passagens em um sentido só. Elas são de mão dupla.

**No guia:** [Seção 7.2](../../07-grafos/bfs.md), [Seção 3.8](../../03-tecnicas-fundamentais/bits.md) e [Seção 4.1](../../04-paradigmas/busca-completa.md) (enumeração de subconjuntos).

**Testes:** os 3 exemplos oficiais, 5000 casos aleatórios com $N \le 6$ contra a enumeração de todos os caminhos simples e um caminho com $N = 5000$ que exige as 8 cores. Sem envio ao juiz.
