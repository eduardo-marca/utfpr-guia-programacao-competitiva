---
title: "Monocolor"
description: "Editorial em português de Monocolor, do AtCoder Beginner Contest 470."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Monocolor

<!-- editorial:abc470/b -->

## Enunciado resumido

Há $N$ bolas, e a bola $i$ tem a cor $C_i$, um número de $1$ a $N$. Uma operação troca a cor de uma bola por qualquer uma das $N$ cores. Calcule o menor número de operações para que todas as bolas fiquem da mesma cor.

**Limites:** $1 \le N \le 100$; $1 \le C_i \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Suponha que a cor final já foi escolhida. Quantas operações são necessárias?

??? dica "Dica 2"

    Qual cor final deixa mais bolas como estão?

## Solução

Fixe a cor final $c$. Toda bola de outra cor precisa de pelo menos uma operação, e uma basta. As bolas que já têm a cor $c$ não precisam de nenhuma. O custo é, então, $N$ menos a quantidade de bolas de cor $c$.

Esse custo é menor quando a quantidade é maior. A resposta é

$$
N - \max_c \mathit{qtd}_c,
$$

em que $\mathit{qtd}_c$ é o número de bolas da cor $c$. Contamos as cores num vetor e pegamos o maior valor.

Se duas cores empatam em primeiro lugar, qualquer uma serve: o custo é o mesmo.

!!! exemplo "Exemplo: terceiro exemplo do enunciado"

    As cores são $4, 2, 3, 3, 4, 1, 2, 7, 1$. As cores $1$, $2$, $3$ e $4$ aparecem duas vezes cada, e a cor $7$, uma vez. O máximo é $2$, e a resposta é $9 - 2 = 7$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Monocolor"
--8<-- "editoriais/abc470/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar as cores distintas e subtrair $1$. No primeiro exemplo, as cores $3, 1, 2, 1$ são três, e a conta também dá $2$. Mas em $1, 1, 2, 2$ ela dá $1$, e a resposta é $2$.

    -   Criar o vetor de contagem com tamanho $N$. A cor $N$ ficaria fora dele, porque os índices vão de $0$ a $N - 1$.

**No guia:** [Seção 2.3](../../02-cpp-e-stl/sequenciais.md), sobre `vector`, e [Seção 2.6](../../02-cpp-e-stl/algoritmos.md), sobre funções como `max_element`.

**Testes:** os 3 exemplos oficiais, todas as sequências com $N \le 6$ e 2000 casos aleatórios com $N \le 100$, contra o teste de cada cor final. Sem envio ao juiz.
