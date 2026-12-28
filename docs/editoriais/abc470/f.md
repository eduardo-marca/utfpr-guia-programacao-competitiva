---
title: "Googol Swaps"
description: "Editorial em português de Googol Swaps, do AtCoder Beginner Contest 470."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Googol Swaps

<!-- editorial:abc470/f -->

## Enunciado resumido

São dados uma string $S$ de $N$ letras minúsculas e $M$ pares distintos $(A_i, B_i)$, com $A_i < B_i$. Uma operação escolhe um dos pares e troca as letras das posições $A_i$ e $B_i$. Conte as strings que podem resultar de *exatamente* $10^{100}$ operações, módulo $998244353$.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le M \le 2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Veja as posições como vértices e os pares como arestas. Ignorando o número de operações, até onde uma letra consegue ir?

??? dica "Dica 2"

    O número $10^{100}$ é enorme, então quase não limita nada. Mas ele é par. O que isso impede?

??? dica "Dica 3"

    E se duas letras iguais puderem ser trocadas entre si?

## Solução

**Passo 1: componentes.** No grafo em que as posições são vértices e os pares são arestas, uma letra nunca sai da sua componente conexa. Dentro da componente, todas as reordenações são possíveis: para trocar as letras de duas posições quaisquer, levamos uma até a outra por um caminho e desfazemos os passos intermediários na volta. Com várias trocas dessas, chegamos a qualquer ordem.

Se o número de operações fosse livre, uma componente com $t$ posições e $q_a, q_b, \ldots, q_z$ letras de cada tipo daria

$$
\frac{t!}{q_a!\, q_b! \cdots q_z!}
$$

strings, e a resposta seria o produto dessas quantidades.

**Passo 2: o que muda com exatamente $10^{100}$ operações.** Cada troca inverte a paridade da permutação das posições. Como $10^{100}$ é par, só alcançamos permutações *pares*. E alcançamos todas as que respeitam as componentes: cada uma se faz com um número par de trocas, muito menor que $10^{100}$, e as que sobram são gastas repetindo a mesma troca, de duas em duas, o que não muda nada.

A paridade é da permutação inteira, e não de cada componente. Duas componentes podem ter permutações ímpares ao mesmo tempo.

**Passo 3: quando a paridade importa.** Há dois casos.

-   *Alguma componente tem duas letras iguais.* Se uma string é obtida por uma permutação ímpar, trocamos também essas duas letras iguais. A string é a mesma, e a permutação agora é par. A paridade não elimina nada, e a resposta é o produto do passo 1.

-   *Nenhuma componente tem letras iguais.* Cada string vem de uma única permutação, então contamos as permutações pares. Como $M \ge 1$, existe uma aresta. Compor com a troca dessa aresta associa cada permutação par a uma ímpar, e vice-versa. As pares são exatamente a metade, e a resposta é o produto dividido por $2$.

Letras iguais em componentes *diferentes* não ajudam, porque não podem ser trocadas entre si.

**A divisão no módulo.** Seja $p = 998244353$. Dividir por $2$ é multiplicar pelo inverso de $2$ módulo $p$, que é $(p + 1)/2$. Os fatoriais do denominador também são tratados com inversos.

!!! exemplo "Exemplo: os dois primeiros exemplos do enunciado"

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc470/f-1.svg){ .diagrama }
    </figure>

    Em `miria`, a componente $\{1, 3\}$ tem $2! = 2$ ordens, e a componente $\{2, 4, 5\}$ tem $\frac{3!}{2!} = 3$. Há dois `i` na mesma componente, então a resposta é $2 \cdot 3 = 6$.

    Em `yiwayi`, as componentes têm as letras `yiw` e `ayi`. As letras `y` e `i` se repetem na string, mas não dentro de uma componente. A resposta é $\frac{3! \cdot 3!}{2} = 18$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + M)\,\alpha(N) + 26\,N}$

**Memória:** $\bigO{26\,N}$

</div>

## Código

```cpp title="Googol Swaps"
--8<-- "editoriais/abc470/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Dividir por $2$ uma vez para cada componente. A restrição de paridade é uma só, para a permutação inteira.

    -   Procurar letras repetidas na string toda, e não em cada componente. O segundo exemplo dá $36$ nesse caso.

    -   Escrever `resp / 2` depois de reduzir no módulo. O resto pode ser ímpar.

**No guia:** [Seção 5.2](../../05-estruturas-de-dados/dsu.md), [Seção 11.1](../../11-combinatoria-e-probabilidade/principios.md) (anagramas), [Seção 10.3](../../10-teoria-dos-numeros/modular.md) (inverso modular) e [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md) (paridade de uma permutação).

**Testes:** os 3 exemplos oficiais, 3000 casos aleatórios com $N \le 6$ contra a geração de todas as strings alcançáveis e 3 casos de resposta conhecida, com $N$ até $2 \cdot 10^5$. Sem envio ao juiz.
