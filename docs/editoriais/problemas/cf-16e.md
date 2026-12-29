---
title: "Fish"
description: "Editorial em português de Fish, do Codeforces."
problema: https://codeforces.com/problemset/problem/16/E
---

# Fish

<!-- editorial:problema -->

## Enunciado resumido

Há $n$ peixes em um lago. A cada dia, um par de peixes se encontra, e todos os pares têm a mesma chance. Se os peixes $i$ e $j$ se encontram, $i$ come $j$ com probabilidade $a_{ij}$, e $j$ come $i$ com probabilidade $1 - a_{ij}$. Isso continua até sobrar um peixe. Calcule, para cada peixe, a probabilidade de ser o último.

**Limites:** $1 \le n \le 18$, com resposta de pelo menos 6 casas decimais. Tempo de 3 segundos e memória de 128 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Para saber o que pode acontecer amanhã, você precisa saber a ordem em que os peixes morreram?

??? dica "Dica 2"

    Só importa **quem está vivo**. Com 18 peixes, quantos conjuntos de vivos existem?

??? dica "Dica 3"

    Calcule a chance de o lago passar por cada conjunto, do conjunto completo para os menores. De um conjunto, para onde se pode ir em um dia?

## Solução

**Por que a ideia direta falha.** Seguir todas as histórias possíveis, com todas as ordens de mortes, passa de $18! \approx 6 \cdot 10^{15}$ caminhos.

**O estado é o conjunto de vivos.** Dois históricos diferentes que deixam os mesmos peixes vivos têm o mesmo futuro. Existem só $2^{18} = 262\,144$ conjuntos, e um inteiro de $18$ bits representa cada um.

**A transição.** Seja $P[M]$ a probabilidade de o lago passar pelo conjunto $M$, que tem $k$ peixes. No próximo dia, cada par tem chance $\frac{2}{k(k-1)}$. O peixe $j$ morre se o par sorteado é $(i, j)$, para algum $i$ de $M$, e $i$ vence. Então $M$ vira $M \setminus \{j\}$ com probabilidade

$$
\frac{2}{k(k-1)} \sum_{i \in M} a_{ij}.
$$

Começamos com $P[\text{todos}] = 1$ e, para cada conjunto, somamos a parte dele em cada conjunto com um peixe a menos. Tirar um peixe diminui o número da máscara, então basta percorrer as máscaras da maior para a menor. A resposta do peixe $i$ é $P[\{i\}]$.

Podemos somar as chances de caminhos diferentes porque o lago passa por **exatamente um** conjunto de cada tamanho.

!!! exemplo "Exemplo: 3 peixes"

    O peixe $1$ sempre vence o $2$, e os outros encontros são meio a meio: $a_{12} = 1$ e $a_{13} = a_{23} = \frac12$.

    <figure class="figura" markdown="span">
    ![Do conjunto de três peixes, o lago vai para {1, 3} com chance 1/2, para {1, 2} com 1/3 e para {2, 3} com 1/6. No fim, o peixe 1 sobrevive com 7/12, o peixe 2 com 1/12 e o peixe 3 com 1/3.](../../assets/figuras/editoriais/problemas/cf-16e.svg){ .diagrama }
    </figure>

    O peixe $2$ morre no primeiro dia com chance $\frac13 (a_{12} + a_{32}) = \frac13 \left(1 + \frac12\right) = \frac12$. Isso explica a seta para $\{1, 3\}$.

    O peixe $1$ termina com $\frac12 \cdot \frac12 + \frac13 \cdot 1 = \frac{7}{12}$. As três respostas somam $\frac{7}{12} + \frac{1}{12} + \frac{4}{12} = 1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^n \cdot n^2}$

**Memória:** $\bigO{2^n}$

</div>

São cerca de $8{,}5 \cdot 10^7$ passos no limite de cima, e menos na prática, pois só os peixes vivos contam.

## Código

```cpp title="Fish"
--8<-- "editoriais/problemas/cf-16e.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer de dividir pelo número de pares **do conjunto atual**. Ele muda a cada dia.

    -   Trocar os índices: $a_{ij}$ é a chance de $i$ comer $j$, então quem morre é $j$.

    -   Imprimir com poucas casas decimais. O padrão do `cout` mostra 6 algarismos, e não 6 casas.

    -   Dividir por zero quando resta um peixe só. Com $n = 1$, a resposta é $1$.

**No guia:** [Seção 6.5](../../06-programacao-dinamica/bitmask.md) (DP com máscaras de bits) e [Seção 6.8](../../06-programacao-dinamica/probabilidade.md) (DP com probabilidade).

**Testes:** os 2 casos oficiais, 200 matrizes aleatórias com até 5 peixes contra uma simulação de todos os encontros possíveis e um caso com $n = 18$ (0,17 s). Sem envio ao juiz.
