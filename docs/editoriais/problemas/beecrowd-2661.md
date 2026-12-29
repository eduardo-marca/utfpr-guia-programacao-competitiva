---
title: "Despojados"
description: "Editorial em português de Despojados, da primeira fase da Maratona SBC de 2017."
problema: https://judge.beecrowd.com/pt/problems/view/2661
---

# Despojados

<!-- editorial:problema -->

## Enunciado resumido

Um inteiro é despojado se é o produto de dois ou mais primos **diferentes**, sem repetir nenhum. Assim, $6 = 2 \cdot 3$ é despojado, mas $28 = 2^2 \cdot 7$, $17$ e $1$ não são. Conte quantos divisores de $N$ são despojados.

**Limites:** $1 \le N \le 10^{12}$. Tempo de 1 segundo e memória de 1024 MB no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Um divisor despojado de $N$ só usa primos que dividem $N$. Os expoentes deles em $N$ importam?

??? dica "Dica 2"

    Cada divisor despojado corresponde a uma escolha de primos. Quantas escolhas existem com $k$ primos? Quais delas não valem?

??? dica "Dica 3"

    Falta só contar os primos distintos de $N$. Até onde é preciso testar divisores?

## Solução

**Do divisor à escolha de primos.** Sejam $p_1, \dots, p_k$ os primos distintos de $N$. Um divisor despojado é o produto de alguns deles, cada um no máximo uma vez. Escolher o divisor é o mesmo que escolher um **subconjunto** dos primos, e subconjuntos diferentes dão produtos diferentes, porque a fatoração é única.

São $2^k$ subconjuntos. Dois tipos não valem: o vazio, que dá o número $1$, e os $k$ que têm um primo só. Logo

$$
\text{resposta} = 2^k - k - 1.
$$

Os expoentes não importam: $6$, $12$ e $36$ têm a mesma resposta.

**Contar os primos distintos.** Listar os divisores de $N$ e fatorar cada um funciona, mas é trabalho a mais. Percorrer todos os números até $N = 10^{12}$ é lento demais. A saída é testar os divisores $p$ **até a raiz de $N$**, que é no máximo $10^6$. Ao achar um, contamos o primo e dividimos $N$ por ele enquanto der, para não o contar de novo. Todo $p$ que ainda divide o que sobrou é primo, porque os fatores menores já saíram.

No fim, se sobrou algo maior que $1$, é um último primo: um número sem divisores até a sua raiz não pode ser composto.

!!! exemplo "Exemplo: N = 252"

    | $p$ | Divide? | $N$ depois | Primos |
    |---|---|---|---|
    | 2 | sim, duas vezes | $63$ | 1 |
    | 3 | sim, duas vezes | $7$ | 2 |
    | fim | $4^2 > 7$ | $7$, sobrou um primo | 3 |

    Com $k = 3$, a resposta é $2^3 - 3 - 1 = 4$. São eles: $6 = 2 \cdot 3$, $14 = 2 \cdot 7$, $21 = 3 \cdot 7$ e $42 = 2 \cdot 3 \cdot 7$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt N}$

**Memória:** $\bigO{1}$

</div>

Com $N \le 10^{12}$, há no máximo $11$ primos distintos, então $2^k$ é pequeno.

## Código

```cpp title="Despojados"
--8<-- "editoriais/problemas/beecrowd-2661.cpp"
```

!!! cuidado "Erros comuns"

    -   Ler $N$ em `int`. Ele chega a $10^{12}$.

    -   Declarar `p` como `int` e comparar `p * p <= n`. O produto passa de $2 \cdot 10^9$ e estoura.

    -   Esquecer o primo que sobra no fim. Para $N = 14$, o laço só encontra o $2$.

    -   Contar os primos com repetição, como se $252$ tivesse cinco.

**No guia:** [Seção 10.5](../../10-teoria-dos-numeros/fatoracao.md) (fatoração e divisores) e [Seção 11.1](../../11-combinatoria-e-probabilidade/principios.md) (contagem de subconjuntos).

**Testes:** os 5 exemplos oficiais, todos os $N$ de $1$ a $699$ contra a definição e um primo próximo de $10^{12}$. Sem envio ao juiz.
