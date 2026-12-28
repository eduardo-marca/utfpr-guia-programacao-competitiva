---
title: "Subsegment Sum Finder"
description: "Editorial em português de Subsegment Sum Finder, do AtCoder Beginner Contest 484."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Subsegment Sum Finder

<!-- editorial:abc484/e -->

## Enunciado resumido

É dada uma lista $A$ de $N$ inteiros, que podem ser negativos. Conte os trechos contíguos não vazios cuja soma fica entre $L$ e $R$, inclusive. Trechos em posições diferentes contam separadamente, mesmo que tenham os mesmos valores.

**Limites:** $1 \le N \le 3 \cdot 10^5$; $-10^{18} \le L \le R \le 10^{18}$; $-10^{12} \le A_i \le 10^{12}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escreva a soma de um trecho como a diferença de dois números.

??? dica "Dica 2"

    Fixe o fim do trecho. Que valores o prefixo do começo pode ter?

??? dica "Dica 3"

    Você precisa de uma estrutura que insira um valor e conte quantos dos já inseridos estão num intervalo.

## Solução

**Do trecho ao par de prefixos.** Seja $P_i$ a soma dos $i$ primeiros elementos, com $P_0 = 0$. O trecho que vai de $i + 1$ a $j$ soma $P_j - P_i$, e queremos contar os pares $i < j$ com $L \le P_j - P_i \le R$. Isolando $P_i$:

$$
P_j - R \;\le\; P_i \;\le\; P_j - L.
$$

**Contar com $j$ fixo.** Percorremos $j$ da esquerda para a direita e mantemos os prefixos anteriores numa estrutura. Para cada $j$, perguntamos quantos deles estão no intervalo acima e depois inserimos $P_j$. Como só entram prefixos anteriores, a condição $i < j$ está garantida.

**A estrutura.** Uma árvore de Fenwick conta elementos por posição, mas os prefixos chegam a $3 \cdot 10^{17}$ em módulo. Por isso usamos *compressão de coordenadas*: ordenamos os valores distintos dos prefixos e trocamos cada um pela sua posição nessa lista. Os extremos do intervalo não precisam estar na lista. Uma busca binária diz quantos valores são menores que $P_j - R$ e quantos são menores que $P_j - L + 1$, e a diferença entre as duas somas de prefixo na árvore é a contagem.

**Por que as ideias ingênuas falham.** Testar todos os trechos são $4{,}5 \cdot 10^{10}$ somas. Dois ponteiros exigem que a soma cresça quando o trecho aumenta, e isso não vale com números negativos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $A = (3, -1, -4, -1, 5)$, $L = -2$ e $R = 3$, os prefixos são $0, 3, 2, -2, -3, 2$:

    | $j$ | $P_j$ | Intervalo para $P_i$ | Prefixos anteriores | Contagem |
    |---|---|---|---|---|
    | 1 | $3$ | $[0, 5]$ | $\mathbf{0}$ | 1 |
    | 2 | $2$ | $[-1, 4]$ | $\mathbf{0}, \mathbf{3}$ | 2 |
    | 3 | $-2$ | $[-5, 0]$ | $\mathbf{0}, 3, 2$ | 1 |
    | 4 | $-3$ | $[-6, -1]$ | $0, 3, 2, \mathbf{-2}$ | 1 |
    | 5 | $2$ | $[-1, 4]$ | $\mathbf{0}, \mathbf{3}, \mathbf{2}, -2, -3$ | 3 |

    Os prefixos em negrito estão no intervalo. O total é $8$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Subsegment Sum Finder"
--8<-- "editoriais/abc484/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer $P_0 = 0$. Sem ele, os trechos que começam no primeiro elemento não são contados.

    -   Inverter os extremos. O limite maior, $R$, dá o extremo *inferior* do intervalo de $P_i$.

    -   Usar `int` nos prefixos ou na resposta, que chega a $4{,}5 \cdot 10^{10}$. As contas com $L$ e $R$ ficam abaixo de $1{,}4 \cdot 10^{18}$ e cabem em `long long`.

    -   Contar com um `multiset` e `distance`. Essa função anda elemento por elemento, e a solução volta a ser quadrática.

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md) e [Seção 5.4](../../05-estruturas-de-dados/fenwick.md).

**Testes:** os 3 exemplos oficiais, 5000 casos aleatórios com $N \le 12$ contra a soma de todos os trechos e 2 casos com $N = 3 \cdot 10^5$ e valores extremos. Sem envio ao juiz.
