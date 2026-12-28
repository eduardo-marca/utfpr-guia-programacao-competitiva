---
title: "ABC|ABC|ABC"
description: "Editorial em português de ABC|ABC|ABC, do AtCoder Beginner Contest 485."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# ABC|ABC|ABC

<!-- editorial:abc485/d -->

## Enunciado resumido

É dada uma string $S$ de tamanho $N$, só com as letras `A`, `B` e `C`. Escolhemos dois cortes $1 \le i < j < N$, que dividem $S$ em três pedaços: $S_1 \ldots S_i$, $S_{i+1} \ldots S_j$ e $S_{j+1} \ldots S_N$. Conte os pares $(i, j)$ em que cada um dos três pedaços contém as três letras.

**Limites:** $3 \le N \le 3 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se um pedaço já tem as três letras e aumenta, ele continua tendo. O que isso diz sobre o primeiro pedaço? E sobre o terceiro?

??? dica "Dica 2"

    Fixe o segundo corte, $j$. Quais valores de $i$ servem para o primeiro pedaço? E para o do meio?

??? dica "Dica 3"

    Para o pedaço do meio, basta saber a última posição de cada letra até $j$.

## Solução

**Observação 1: cada condição é um limite.** Um pedaço que tem as três letras continua tendo se for aumentado. Por isso:

-   o *primeiro pedaço* serve quando $i \ge i_{\min}$, em que $i_{\min}$ é o menor prefixo com as três letras;

-   o *terceiro pedaço* serve quando começa em uma posição $j + 1 \le \mathit{ini}$. Ele precisa alcançar a última ocorrência de cada letra, então $\mathit{ini}$ é a menor das três últimas ocorrências em $S$.

**Observação 2: o pedaço do meio também.** Fixado $j$, seja $m_j$ a menor entre as últimas posições de `A`, `B` e `C` em $S_1 \ldots S_j$. O pedaço $S_{i+1} \ldots S_j$ tem as três letras se e só se começa em $m_j$ ou antes: $i + 1 \le m_j$.

**Juntar.** Para cada $j < \mathit{ini}$, os valores válidos de $i$ formam o intervalo $i_{\min} \le i \le m_j - 1$, que tem

$$
\max(0,\; m_j - i_{\min})
$$

elementos. A restrição $i < j$ vale sozinha, pois $m_j \le j$. Percorremos $j$ da esquerda para a direita, atualizando a última posição da letra $S_j$, e somamos essas quantidades.

**Por que a ideia ingênua falha.** Há cerca de $N^2/2$ pares de cortes, ou $4{,}5 \cdot 10^{10}$. Mesmo testando cada par em tempo constante com somas de prefixo, é demais. O ganho vem de contar todos os $i$ de uma vez.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $S =$`AABCCABCCBCA`. O menor prefixo completo é `AABC`, logo $i_{\min} = 4$. As últimas ocorrências em $S$ são `A` em $12$, `B` em $10$ e `C` em $11$, logo $\mathit{ini} = 10$ e $j \le 9$.

    | $j$ | 4 | 5 | 6 | 7 | 8 | 9 |
    |---|---|---|---|---|---|---|
    | último `A` | 2 | 2 | 6 | 6 | 6 | 6 |
    | último `B` | 3 | 3 | 3 | 7 | 7 | 7 |
    | último `C` | 4 | 5 | 5 | 5 | 8 | 9 |
    | $m_j$ | 2 | 2 | 3 | 5 | 6 | 6 |
    | $\max(0, m_j - 4)$ | 0 | 0 | 0 | 1 | 2 | 2 |

    A soma é $5$. Para $j = 8$, por exemplo, os cortes são $i = 4$ e $i = 5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="ABC|ABC|ABC"
--8<-- "editoriais/abc485/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar em `int`. Em `ABCABC`$\ldots$ com $N = 3 \cdot 10^5$, a resposta é $44997750028$.

    -   Somar $m_j - i_{\min}$ quando a diferença é negativa. Nesse caso não há nenhum $i$ válido, e a contribuição é $0$.

    -   Errar por um no terceiro pedaço. Ele começa em $j + 1$, e não em $j$.

    -   Não tratar a letra que não aparece em $S$. Aqui a última posição dela vale $0$, o laço não executa nenhuma vez e a resposta é $0$.

**No guia:** [Seção 3.4](../../03-tecnicas-fundamentais/dois-ponteiros.md) e [Seção 3.5](../../03-tecnicas-fundamentais/janela.md), que usam a mesma propriedade: aumentar o trecho nunca estraga a condição.

**Testes:** os 3 exemplos oficiais, todas as strings com $N \le 10$ e 2000 strings aleatórias com $N \le 40$ contra o teste de todos os cortes, e `ABCABC`$\ldots$ com $N = 3 \cdot 10^5$. Sem envio ao juiz.
