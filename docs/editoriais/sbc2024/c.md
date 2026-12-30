---
title: "Casal do BipBop"
description: "Editorial em português de Casal do BipBop, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Casal do BipBop

<!-- editorial:sbc2024/c -->

## Enunciado resumido

Uma dança é uma sequência $v_1, \ldots, v_n$ de movimentos. Cada pessoa do casal começa numa posição sorteada (todas com a mesma chance, de forma independente) e segue a sequência. Eles ficam em sincronia enquanto os movimentos coincidem e nenhum chega ao fim. Qual é o número esperado de movimentos em sincronia, como fração irredutível? **Limites:** $v_i \le n \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Para um par de posições iniciais, o tempo em sincronia é o tamanho de quê?

??? dica "Dica 2"

    Troque a ordem da soma: em quantos pares uma substring que ocorre $c$ vezes é contada?

??? dica "Dica 3"

    Que estrutura agrupa todas as substrings distintas pelo número de ocorrências?

## Solução

**O que somar.** Para as posições $i$ e $j$, o tempo em sincronia é o maior prefixo comum dos sufixos que começam nelas. A resposta é a soma sobre todos os pares ordenados, dividida por $n^2$. Para $(1, 1)$, os pares iguais contribuem $2 + 1$ e os outros dois $1$ cada: $5/4$.

**Conte por substring.** O maior prefixo comum de dois sufixos é o número de substrings que começam nos dois ao mesmo tempo. Trocando a ordem da soma: uma substring que ocorre $c$ vezes é contada em $c^2$ pares ordenados. Então o numerador é

$$
\sum_{w} (\text{ocorrências de } w)^2,
\qquad w \text{ substring distinta.}
$$

**Autômato de sufixos.** Cada estado reúne substrings com o mesmo número de ocorrências `cnt`, e são `len[v] - len[link[v]]` delas. Basta somar essa quantidade vezes o quadrado de `cnt`. O alfabeto tem até $10^5$ símbolos, por isso as transições ficam num `map` em vez do vetor de $26$ posições do guia. Outra saída é o *suffix array* com uma pilha monotônica sobre o vetor de LCP.

**Tamanho dos números.** O maior numerador, com todos os valores iguais, é cerca de $n^3 / 3$, ou $3{,}3 \cdot 10^{14}$: cabe em `long long`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Casal do BipBop"
--8<-- "editoriais/sbc2024/c.cpp"
```

**No guia:** Seções [14.8](../../14-strings/suffix-automaton.md) e [11.7](../../11-combinatoria-e-probabilidade/probabilidade.md).
