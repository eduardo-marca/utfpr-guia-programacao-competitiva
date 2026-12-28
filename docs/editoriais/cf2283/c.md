---
title: "Big XOR"
description: "Editorial em português de Big XOR, do Educational Codeforces Round 196."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Big XOR

<!-- editorial:cf2283/c -->

## Enunciado resumido

Dado $n$, considere o vetor $a = (1, 2, \dots, n)$. Podemos escolher quaisquer elementos, inclusive nenhum ou todos, e multiplicar cada um por $2$, no máximo uma vez. Seja $b$ o resultado, $k$ o OU bit a bit de todos os elementos de $a$ e $m$ o XOR de todos os elementos de $b$.

Escolha os elementos de modo que $m \ge 2k$. Sempre é possível. Imprima $n$ valores $d_i$, com $d_i = 1$ se o elemento $i$ é dobrado e $d_i = 0$ se não é. Qualquer resposta válida é aceita.

**Limites:** até $10^4$ casos de teste; $1 \le n \le 2 \cdot 10^5$, e a soma dos $n$ também; tempo limite de 2 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escreva $k$ e $2k$ em binário. Qual é o maior valor que $m$ pode ter? Quantos valores de $m$ servem?

??? dica "Dica 2"

    O que acontece com o XOR total quando um único elemento $x$ é dobrado? E se $x$ for uma potência de $2$?

??? dica "Dica 3"

    Inverter bits sempre aos pares preserva alguma coisa. Qual dos bits de $m$ dá liberdade para contornar isso?

## Solução

**O alvo.** Seja $B$ o bit mais alto de $n$. Como $2^B - 1 < n$, todos os bits de $0$ a $B$ aparecem em algum elemento, e $k = 2^{B+1} - 1$. Em binário:

$$
2k = \underbrace{11\cdots1}_{\text{bits } B+1, \dots, 1} 0.
$$

Todo elemento de $b$ é menor que $2^{B+2}$, logo $m \le 2k + 1$. Só dois valores servem: $m = 2k$ e $m = 2k + 1$. Em outras palavras, os bits de $1$ a $B + 1$ devem estar ligados e o bit $0$ é **livre**.

**O efeito de dobrar.** Dobrar $x$ troca $x$ por $2x$ no XOR, ou seja, aplica $x \oplus 2x$ a ele. Com $x = 2^i$, isso inverte exatamente os bits $i$ e $i + 1$. As potências $1, 2, 4, \dots, 2^B$ estão todas no vetor, e elas bastam.

**Construção.** Comece com o XOR de $1$ a $n$ sem dobrar nada, e chame de $D$ o conjunto de bits em que ele difere do alvo. Percorra $i$ de $0$ a $B$: se o bit $i$ está em $D$, dobre $2^i$. Isso corrige o bit $i$ e inverte o bit $i + 1$, que será tratado no passo seguinte. Nenhum passo posterior mexe de novo no bit $i$.

**E o último bit?** Depois do passo $B$, só o bit $B + 1$ pode estar errado. Cada operação inverte dois bits, então a paridade do tamanho de $D$ nunca muda. Se $D$ começa com tamanho par, termina vazio. Se começa com tamanho ímpar, usamos a liberdade: mudamos o alvo de $2k$ para $2k + 1$. Isso inverte só o bit $0$ de $D$, e o tamanho passa a ser par.

**Por que as ideias ingênuas falham.** Dobrar tudo dá o dobro do XOR original, que pode ser pequeno. Para $n = 3$, esse XOR é $0$. E testar os $2^n$ subconjuntos só é viável para $n$ bem pequeno.

!!! exemplo "Exemplo: $n = 5$"

    Temos $k = 7$, alvo $2k = 14 = 1110_2$ e XOR inicial $1 \oplus 2 \oplus 3 \oplus 4 \oplus 5 = 1 = 0001_2$. Então $D = 1111_2$, com $4$ bits: a paridade já é boa.

    | $i$ | $D$ antes | ação | $D$ depois |
    |---|---|---|---|
    | $0$ | $1111$ | dobra o $1$ | $1100$ |
    | $1$ | $1100$ | nada | $1100$ |
    | $2$ | $1100$ | dobra o $4$ | $0000$ |

    O vetor fica $(2, 2, 3, 8, 5)$, cujo XOR é $14$. A resposta impressa é `1 0 0 1 0`. Ela é diferente da resposta do enunciado, e as duas são válidas.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Big XOR"
--8<-- "editoriais/cf2283/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o caso de paridade ímpar. O bit $B + 1$ ficaria desligado, e $m$ seria menor que $2k$.

    -   Percorrer os bits do maior para o menor com a mesma regra: o passo $i$ estragaria o bit $i + 1$, já corrigido.

    -   Comparar a saída com a do enunciado. Para testar, escreva um verificador que calcule $m$ e $k$.

**No guia:** [Seção 3.8](../../03-tecnicas-fundamentais/bits.md). A mesma visão, de vetores que se combinam por XOR, aparece em [Seção 12.4](../../12-matrizes-e-polinomios/base-xor.md).

**Testes:** um verificador de $m \ge 2k$ nos valores do exemplo oficial, em todo $n$ de $1$ a $3000$ e em 7 valores grandes, incluindo vizinhos de potências de $2$ e $n = 2 \cdot 10^5$. Sem envio ao juiz.
