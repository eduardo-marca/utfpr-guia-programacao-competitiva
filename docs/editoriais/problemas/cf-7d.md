---
title: "Palindrome Degree"
description: "Editorial em português de Palindrome Degree, do Codeforces."
problema: https://codeforces.com/problemset/problem/7/D
---

# Palindrome Degree

<!-- editorial:problema -->

## Enunciado resumido

Toda palavra é 0-palíndroma. Uma palavra de tamanho $n$ é **$k$-palíndroma** se ela é um palíndromo e se o seu prefixo e o seu sufixo de tamanho $\lfloor n/2 \rfloor$ são $(k-1)$-palíndromos. O **grau** de uma palavra é o maior $k$ que serve. Dada uma palavra $s$, some os graus de todos os seus prefixos.

**Limites:** $s$ tem até $5 \cdot 10^6$ letras e dígitos, e maiúsculas são diferentes de minúsculas. Tempo de 1 segundo e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se a palavra é um palíndromo, o que você sabe sobre a metade esquerda e a metade direita?

??? dica "Dica 2"

    A metade de um prefixo de $s$ também é um prefixo de $s$. Então o grau dela já foi calculado.

??? dica "Dica 3"

    Falta saber rápido se cada prefixo é um palíndromo. Junte $s$ com $s$ invertida e pense na função Z ou em *hashing*.

## Solução

**Por que a ideia direta falha.** Conferir letra por letra se cada prefixo é um palíndromo custa $\bigO{n^2}$, impossível para $n = 5 \cdot 10^6$.

**Basta olhar o prefixo da metade.** Se uma palavra é um palíndromo, o sufixo de tamanho $\lfloor n/2 \rfloor$ é o prefixo de mesmo tamanho lido ao contrário. Se esse prefixo é um palíndromo, os dois são **iguais**. Se não é, os dois têm grau $0$. Nos dois casos o grau é o mesmo, e o sufixo pode ser ignorado.

**A recorrência.** Seja $g[i]$ o grau do prefixo de tamanho $i$, com $g[0] = 0$:

$$
g[i] = \begin{cases} g[\lfloor i/2 \rfloor] + 1 & \text{se o prefixo de tamanho } i \text{ é um palíndromo}\\ 0 & \text{se não é} \end{cases}
$$

<figure class="figura" markdown="span">
![A palavra abaaba é um palíndromo. A metade, aba, também é, e a metade dela, a, também. O grau é 3.](../../assets/figuras/editoriais/problemas/cf-7d.svg){ .diagrama }
</figure>

**Achar os prefixos palíndromos.** Seja $r$ a palavra $s$ invertida, e monte $t = s + \texttt{\#} + r$. Os últimos $i$ caracteres de $t$ são o prefixo de tamanho $i$ lido ao contrário. Ele é um palíndromo exatamente quando esses caracteres são iguais aos $i$ primeiros de $t$.

É isso que a função Z responde: $z[j]$ é o tamanho do maior trecho que começa em $j$ e é igual ao começo de $t$. O prefixo de tamanho $i$ é um palíndromo quando $z[|t| - i] = i$. O separador `#`, que não aparece em $s$, impede que a comparação passe do fim de $s$.

!!! exemplo "Exemplo: `abacaba`"

    | $i$ | Prefixo | Palíndromo | $g[i]$ |
    |---|---|---|---|
    | 1 | `a` | sim | $g[0] + 1 = 1$ |
    | 2 | `ab` | não | $0$ |
    | 3 | `aba` | sim | $g[1] + 1 = 2$ |
    | 4 | `abac` | não | $0$ |
    | 5 | `abaca` | não | $0$ |
    | 6 | `abacab` | não | $0$ |
    | 7 | `abacaba` | sim | $g[3] + 1 = 3$ |

    A soma é $1 + 2 + 3 = 6$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

Com *hashing* também funciona: mantenha o hash do prefixo e o do prefixo invertido e compare os dois. A função Z tem a vantagem de não errar por colisão.

## Código

```cpp title="Palindrome Degree"
--8<-- "editoriais/problemas/cf-7d.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar $\lceil i/2 \rceil$ em vez de $\lfloor i/2 \rfloor$.

    -   Ler a palavra sem acelerar a entrada, ou montar $t$ com muitas cópias.

    -   Usar *hashing* com base e módulo conhecidos. É fácil montar um teste que cause colisões.

    -   Tratar maiúsculas e minúsculas como iguais. Em `a2A`, só o primeiro prefixo é um palíndromo.

**No guia:** [Seção 14.4](../../14-strings/z.md) (função Z) e [Seção 14.2](../../14-strings/hashing.md) (*hashing*).

**Testes:** os 2 casos oficiais, centenas de palavras curtas contra a definição escrita direto do enunciado e uma palavra com $5 \cdot 10^6$ letras iguais (0,11 s). Sem envio ao juiz.
