---
title: "Typo Pairs"
description: "Editorial em português de Typo Pairs, do AtCoder Beginner Contest 483."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Typo Pairs

<!-- editorial:abc483/e -->

## Enunciado resumido

São dadas $N$ strings de tamanho $M$, formadas por letras minúsculas. Conte os pares $i < j$ em que $S_i$ e $S_j$ diferem em no máximo $2$ posições (distância de Hamming no máximo $2$). Pode haver strings repetidas.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $2 \le M \le 6$. O tempo limite é de 4 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Contar pares de strings *iguais* é fácil. Como transformar “diferem em até duas posições” em uma igualdade?

??? dica "Dica 2"

    Apague as mesmas duas posições de todas as strings e conte os pares iguais. Faça isso para cada escolha de posições. Quantas vezes é contado um par de distância $2$? E um de distância $1$? E um de distância $0$?

??? dica "Dica 3"

    Repita a conta apagando só uma posição, e depois nenhuma. Com os três resultados, separe os pares por distância.

## Solução

**Apagar posições cria igualdades.** Se $S_i$ e $S_j$ diferem em até duas posições, existem duas posições que, apagadas das duas strings, as deixam iguais. E contar pares iguais é simples: ordenamos e, em cada grupo de $c$ strings iguais, há $c(c-1)/2$ pares. Como $M \le 6$, há no máximo $\binom{6}{2} = 15$ escolhas de duas posições.

**O problema das repetições.** Somar os pares das $15$ escolhas conta alguns pares mais de uma vez. Dois textos idênticos, por exemplo, ficam iguais em todas elas. Mas sabemos *quantas* vezes cada par aparece, e isso permite corrigir.

**Contagem exata.** Seja $e_d$ o número de pares com distância exatamente $d$, e seja $g_t$ a soma dos pares iguais em todas as escolhas de $t$ posições apagadas. Um par de distância $d$ fica igual quando as $d$ posições diferentes estão entre as apagadas. As outras $t - d$ apagadas são quaisquer das $M - d$ restantes, o que dá $\binom{M-d}{t-d}$ escolhas. Então

$$
\begin{aligned}
g_0 &= e_0, \\
g_1 &= M\,e_0 + e_1, \\
g_2 &= \tbinom{M}{2}\,e_0 + (M-1)\,e_1 + e_2.
\end{aligned}
$$

Calculamos os três $g_t$ com o método de apagar e resolvemos de cima para baixo: a primeira linha dá $e_0$, a segunda dá $e_1$, e a terceira dá $e_2$. A resposta é $e_0 + e_1 + e_2$.

**Implementação.** Cada máscara de $M$ bits com até $2$ bits ligados é uma escolha de posições apagadas. São no máximo $1 + 6 + 15 = 22$. As letras que sobram viram um número em base $26$, que é menor que $26^6 \approx 3{,}1 \cdot 10^8$ e cabe em `int`. Todas as strings têm as mesmas posições apagadas, então os números são iguais exatamente quando as strings restantes são iguais.

**Por que as ideias ingênuas falham.** Comparar todos os pares custa cerca de $2 \cdot 10^{10}$ comparações. Gerar, para cada string, todas as que estão a distância até $2$ e procurá-las em uma tabela também é pesado: são $1 + 6 \cdot 25 + 15 \cdot 25^2 = 9526$ vizinhas por string, e quase $2 \cdot 10^9$ buscas.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    As strings são `abc`, `abd` e `bac`, com $M = 3$. O símbolo `*` marca uma posição apagada:

    | Apagadas | `abc` | `abd` | `bac` | Pares iguais |
    |---|---|---|---|---|
    | nenhuma | `abc` | `abd` | `bac` | 0 |
    | 1 | `*bc` | `*bd` | `*ac` | 0 |
    | 2 | `a*c` | `a*d` | `b*c` | 0 |
    | 3 | `ab*` | `ab*` | `ba*` | 1 |
    | 1, 2 | `**c` | `**d` | `**c` | 1 |
    | 1, 3 | `*b*` | `*b*` | `*a*` | 1 |
    | 2, 3 | `a**` | `a**` | `b**` | 1 |

    Logo, $g_0 = 0$, $g_1 = 1$ e $g_2 = 3$. Daí, $e_0 = 0$, $e_1 = 1$ e $e_2 = 3 - 3 \cdot 0 - 2 \cdot 1 = 1$. O par (`abc`, `abd`), de distância $1$, tinha sido contado duas vezes em $g_2$. A resposta é $0 + 1 + 1 = 2$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{M^2 \cdot N (M + \log N)}$

**Memória:** $\bigO{N \cdot M}$

</div>

## Código

```cpp title="Typo Pairs"
--8<-- "editoriais/abc483/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Responder $g_2$ sem descontar as repetições.

    -   Guardar os pares em `int`. Com todas as strings iguais, são cerca de $2 \cdot 10^{10}$ pares, e $g_2$ é $15$ vezes isso.

    -   Remover as strings repetidas da entrada: cada índice conta separadamente.

    -   Misturar em uma mesma lista os números de máscaras diferentes. Os textos `ab*` e `*ab` dariam o mesmo número.

**No guia:** [Seção 4.1](../../04-paradigmas/busca-completa.md) (enumeração de subconjuntos), [Seção 3.8](../../03-tecnicas-fundamentais/bits.md) e [Seção 11.4](../../11-combinatoria-e-probabilidade/inclusao-exclusao.md), que corrige repetições com o mesmo espírito.

**Testes:** os 2 exemplos oficiais, 3000 casos aleatórios com $N \le 21$ contra a comparação de todos os pares e dois casos com $N = 2 \cdot 10^5$ e $M = 6$: um só com strings iguais, com a resposta conferida, e um aleatório, só para medir o tempo. Sem envio ao juiz.
