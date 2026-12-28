---
title: "Circular Lights"
description: "Editorial em português de Circular Lights, do AtCoder Beginner Contest 490."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Circular Lights

<!-- editorial:abc490/f -->

## Enunciado resumido

Há $N$ luzes em círculo, numeradas de $1$ a $N$ em sentido horário. A luz $i$ tem a cor $A_i$, de $1$ a $8$. Uma operação escolhe uma luz e avança em $1$ a cor de $K$ luzes consecutivas, a partir dela em sentido horário; a cor $8$ volta para a $1$. Calcule o menor número de operações para que toda luz $i$ fique com a cor $B_i$, ou $-1$ se for impossível.

**Limites:** $1 \le K \le N \le 2 \cdot 10^5$; $1 \le A_i, B_i \le 8$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A ordem das operações importa? Faz sentido escolher a mesma luz $8$ vezes ou mais?

??? dica "Dica 2"

    Seja $x_i$ o número de operações que começam na luz $i$. Escreva a condição da luz $i$ e a da luz $i - 1$, e subtraia uma da outra.

??? dica "Dica 3"

    A subtração liga $x_i$ a $x_{i-K}$. Andando de $K$ em $K$ no círculo, as luzes formam ciclos. Quantas escolhas livres sobram em cada um?

## Solução

**Passo 1: escrever as equações.** A ordem não importa, e oito operações na mesma luz se anulam. Então a solução é descrita por números $x_i \in \{0, \ldots, 7\}$, e queremos minimizar $\sum x_i$. Seja $D_i = (B_i - A_i) \bmod 8$ o quanto a luz $i$ precisa avançar. Ela é afetada pelas operações que começam nela ou nas $K - 1$ luzes anteriores:

$$
x_{i-K+1} + \cdots + x_{i-1} + x_i \equiv D_i \pmod 8,
$$

com índices circulares.

**Passo 2: subtrair equações vizinhas.** As janelas das luzes $i$ e $i - 1$ diferem só nas pontas, e quase tudo se cancela:

$$
x_i - x_{i-K} \equiv D_i - D_{i-1} \pmod 8.
$$

As $N$ diferenças, junto com *uma* das equações originais, equivalem ao sistema todo: a partir dessa equação, as diferenças recuperam as outras.

**Passo 3: enxergar os ciclos.** Andando de $K$ em $K$ no círculo, voltamos ao início depois de $N/g$ passos, em que $g = \mdc(N, K)$. As luzes se dividem em $g$ ciclos, um para cada resto módulo $g$. Dentro de um ciclo, um valor de $x$ determina todos os outros. Ao dar a volta, há duas possibilidades:

-   o valor final não bate com o inicial, e a resposta é $-1$;

-   o ciclo fecha. Achamos uma solução supondo que o primeiro $x$ é $0$. As outras se obtêm somando um mesmo $t \in \{0, \ldots, 7\}$ a todos os $x$ do ciclo, módulo $8$.

**Passo 4: juntar os ciclos.** Falta a equação original que guardamos. Escolhemos a da luz $K$: $x_1 + \cdots + x_K \equiv D_K$. Entre $K$ luzes seguidas há exatamente $K/g$ de cada ciclo. Se $\beta$ é a soma dessa janela nas soluções com $t = 0$, a equação vira

$$
\beta + \frac{K}{g} \, (t_1 + t_2 + \cdots + t_g) \equiv D_K \pmod 8.
$$

Ela só depende da soma dos $t$ módulo $8$. É uma mochila pequena: seja $\mathit{dp}[s]$ o menor custo dos ciclos já vistos cuja soma dos $t$ é $s$ módulo $8$. Cada ciclo tem $8$ opções, com custo

$$
\mathit{custo}(t) = \sum_{x \text{ do ciclo}} (x + t) \bmod 8,
$$

calculado rapidamente se contamos quantos $x$ têm cada valor. No fim, a resposta é o menor $\mathit{dp}[s]$ entre os $s$ que satisfazem a equação. Pode não haver nenhum, e aí a resposta também é $-1$.

**Por que as ideias ingênuas falham.** Escolher o melhor $t$ de cada ciclo separadamente ignora a última equação. Testar todas as combinações custa $8^g$, e $g$ chega a $N$. A mochila funciona porque, das escolhas passadas, só a soma módulo $8$ importa.

!!! exemplo "Exemplo: terceiro exemplo do enunciado"

    $N = 6$, $K = 4$ e $D = (7, 6, 5, 7, 6, 5)$. Como $g = \mdc(6, 4) = 2$, há dois ciclos. O número em cada seta de $i - K$ para $i$ é $(D_i - D_{i-1}) \bmod 8$, e abaixo de cada luz está o $x$ com $t = 0$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc490/f-1.svg){ .diagrama }
    </figure>

    Os dois ciclos fecham: $7 + 7 + 2$ e $7 + 2 + 7$ são múltiplos de $8$. Os custos são:

    | $t$ | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
    |---|---|---|---|---|---|---|---|---|
    | Ciclo $\{1, 3, 5\}$ | 13 | 8 | 3 | 6 | 9 | 12 | 15 | 18 |
    | Ciclo $\{2, 4, 6\}$ | 8 | 3 | 6 | 9 | 12 | 15 | 18 | 13 |

    A janela das luzes de 1 a 4 soma $\beta = 0 + 0 + 6 + 1 = 7$, e $D_4 = 7$. Com $K/g = 2$, a equação é $7 + 2(t_1 + t_2) \equiv 7$, ou seja, $t_1 + t_2 \equiv 0$ ou $4 \pmod 8$. O melhor é $t_1 = t_2 = 2$, com custo $3 + 6 = 9$. Escolher o melhor de cada ciclo daria $3 + 3 = 6$, com $t_1 + t_2 = 3$, que não satisfaz a equação.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + 64g}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Circular Lights"
--8<-- "editoriais/abc490/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer a equação do passo 4. As diferenças garantem que todas as luzes erram pela mesma quantidade, mas não que essa quantidade é zero.

    -   Dividir a equação por $K/g$ módulo $8$. Se $K/g$ é par, não existe inverso: pode haver várias somas válidas ou nenhuma. O código testa as $8$.

    -   Deixar $D_i$ ou uma diferença negativa. Some $8$ antes de tirar o resto.

    -   Tratar $K = N$ à parte sem necessidade. Nesse caso $g = N$, cada ciclo tem uma luz só, e ele fecha quando $D_i = D_{i-1}$.

**No guia:** [Seção 10.3](../../10-teoria-dos-numeros/modular.md), [Seção 10.1](../../10-teoria-dos-numeros/divisibilidade.md) (MDC), [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md) (vetor de diferenças) e [Seção 6.3](../../06-programacao-dinamica/mochila.md).

**Testes:** os 3 exemplos oficiais; contra uma BFS em todos os estados das luzes, todas as diferenças $D$ com $N \le 5$ e todo $K$, e uma amostra de cerca de $10\%$ delas com $N = 6$. Com $N = 2 \cdot 10^5$, medimos só o tempo, abaixo de $0{,}1$ s. Sem envio ao juiz.
