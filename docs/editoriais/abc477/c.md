---
title: "Range Search Query"
description: "Editorial em português de Range Search Query, do AtCoder Beginner Contest 477."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Range Search Query

<!-- editorial:abc477/c -->

## Enunciado resumido

São dadas as strings $S$ e $T$, de letras minúsculas, e $Q$ consultas. Em cada consulta, dados $L$ e $R$, diga se o trecho de $S$ que vai do $L$-ésimo ao $R$-ésimo caractere contém $T$ como substring (letras seguidas).

**Limites:** $1 \le |S| \le 4 \cdot 10^5$; $1 \le |T| \le 10$; $1 \le Q \le 2 \cdot 10^5$; $1 \le L \le R \le |S|$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A string $T$ é sempre a mesma e tem no máximo $10$ letras. O que dá para calcular uma vez só, antes das consultas?

??? dica "Dica 2"

    Marque as posições de $S$ em que $T$ começa. Em termos dessas posições, quando a resposta é `Yes`?

??? dica "Dica 3"

    Entre todas as ocorrências que começam em $L$ ou depois, qual tem mais chance de caber no trecho?

## Solução

**Observação 1: ocorrências são posições.** $T$ *ocorre* em $p$ se $S_p S_{p+1} \ldots S_{p+|T|-1} = T$. O trecho de $L$ a $R$ contém $T$ se e só se existe uma ocorrência $p$ com

$$
p \ge L \quad\text{e}\quad p + |T| - 1 \le R.
$$

Como $|T| \le 10$, comparar $T$ com o que há em cada posição custa no máximo $4 \cdot 10^6$ passos no total.

**Observação 2: só a primeira ocorrência importa.** Todas as ocorrências têm o mesmo tamanho, então a que começa mais cedo também termina mais cedo. Seja $\mathit{prox}_L$ a primeira ocorrência $p \ge L$. Se ela não cabe no trecho, nenhuma outra cabe. A resposta é `Yes` exatamente quando $\mathit{prox}_L + |T| - 1 \le R$.

**Calcular $\mathit{prox}$.** Vamos da direita para a esquerda: se $T$ ocorre em $i$, então $\mathit{prox}_i = i$. Senão, $\mathit{prox}_i = \mathit{prox}_{i+1}$. Depois da última ocorrência, o valor é infinito.

**Por que a ideia ingênua falha.** Procurar $T$ dentro do trecho em cada consulta percorre até $4 \cdot 10^5$ letras por vez. Com $2 \cdot 10^5$ consultas, são $8 \cdot 10^{10}$ passos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Para $S = \texttt{abcdabc}$ e $T = \texttt{bc}$, as ocorrências começam em $2$ e em $6$:

    | $i$ | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
    |---|---|---|---|---|---|---|---|
    | $S_i$ | `a` | `b` | `c` | `d` | `a` | `b` | `c` |
    | $\mathit{prox}_i$ | 2 | 2 | 6 | 6 | 6 | 6 | $\infty$ |

    -   $L = 2$, $R = 6$: a ocorrência em $2$ termina em $3 \le 6$. `Yes`.

    -   $L = 3$, $R = 5$: a primeira começa em $6$ e termina em $7 > 5$. `No`.

    -   $L = 3$, $R = 7$: a mesma ocorrência termina em $7 \le 7$. `Yes`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{|S| \cdot |T| + Q}$

**Memória:** $\bigO{|S|}$

</div>

## Código

```cpp title="Range Search Query"
--8<-- "editoriais/abc477/c.cpp"
```

Perto do fim de $S$, `s.compare(i, m, t)` compara $T$ com as letras que restam, menos de $m$. O resultado é “diferente”, como deve ser, e não é preciso tratar esse caso à parte.

!!! cuidado "Erros comuns"

    -   Conferir só se a ocorrência *começa* até $R$. Ela precisa *terminar* até $R$.

    -   Com somas de prefixo, contar as ocorrências de $L$ até $R - |T| + 1$ sem verificar se esse limite é menor que $L$. O índice pode até ficar negativo.

    -   Chamar `substr` em cada consulta. Copiar o trecho já custa o tamanho dele.

    -   Usar `INT_MAX` como infinito: somar $|T| - 1$ transborda.

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md), para a alternativa com contagem de ocorrências. Se $T$ fosse longa, as ocorrências sairiam do KMP, na [Seção 14.3](../../14-strings/kmp.md).

**Testes:** os 2 exemplos oficiais, todas as strings de `a` e `b` com $|S| \le 8$ e $|T| \le 4$, em todos os trechos, contra a busca direta, e 2 casos com $|S| = 4 \cdot 10^5$. Sem envio ao juiz.
