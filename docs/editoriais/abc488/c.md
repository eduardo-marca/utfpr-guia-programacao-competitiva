---
title: "Swap to Gather 2"
description: "Editorial em português de Swap to Gather 2, do AtCoder Beginner Contest 488."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Swap to Gather 2

<!-- editorial:abc488/c -->

## Enunciado resumido

É dada uma string binária $S$ de tamanho $N$ com pelo menos um `1`. Uma operação troca de lugar dois caracteres quaisquer, em posições diferentes, não necessariamente vizinhas. Qual é o menor número de operações para que todos os `1` fiquem num único bloco contíguo?

**Limites:** $2 \le N \le 5 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    As trocas não mudam a quantidade de `1`. O que isso diz sobre o tamanho do bloco final?

??? dica "Dica 2"

    Suponha que alguém já escolheu onde o bloco vai ficar. Quantas trocas são necessárias?

??? dica "Dica 3"

    Falta escolher a melhor posição. Ao mover o bloco uma casa para a direita, o que muda na conta?

## Solução

**O tamanho do bloco é fixo.** Se $S$ tem $K$ caracteres `1`, o bloco final ocupa exatamente $K$ posições seguidas. A única decisão é *onde* ele fica.

**Custo de uma posição.** Fixe uma janela de tamanho $K$ e seja $z$ o número de `0` dentro dela. O custo é exatamente $z$:

-   *bastam $z$ trocas*: a janela tem $K - z$ caracteres `1`, então há $z$ deles do lado de fora. Trocamos cada `0` de dentro com um `1` de fora;

-   *são necessárias $z$ trocas*: cada operação elimina no máximo um `0` da janela, porque só pode trazer `1` de fora e envolve apenas duas posições.

A resposta é o menor $z$ entre todas as janelas de tamanho $K$.

**Por que a ideia ingênua falha.** Recontar os zeros de cada janela custa $\bigO{NK}$. Com $N = 5 \cdot 10^5$ e $K = N/2$, são cerca de $6 \cdot 10^{10}$ passos. Mas janelas vizinhas são quase iguais: ao avançar uma casa, entra um caractere e sai outro. Atualizamos $z$ em $\bigO{1}$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Em `11000100110` há $K = 5$ caracteres `1`. Os zeros nas sete janelas, da esquerda para a direita, são $3, 3, 4, 4, 3, 2, 3$. O mínimo é $2$, na janela destacada abaixo (índices de 5 a 9). Os zeros dos índices 6 e 7 recebem os `1` dos índices 0 e 1.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc488/c-1.svg){ .diagrama }
    </figure>

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Swap to Gather 2"
--8<-- "editoriais/abc488/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Pensar em trocas de vizinhos. Aqui as posições são quaisquer, e o custo não depende da distância.

    -   Avaliar a janela antes de ela estar completa. O código só atualiza a resposta a partir de $i = K - 1$.

    -   Contar só os `0` entre o primeiro e o último `1`. No exemplo isso daria $5$, porque o bloco não precisa cobrir as pontas.

**No guia:** [Seção 3.5](../../03-tecnicas-fundamentais/janela.md). Com somas de prefixo ([Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md)) a solução também é linear.

**Testes:** os 3 exemplos oficiais e todas as strings de 2 a 9 caracteres, contra uma BFS que faz as trocas de verdade. Sem envio ao juiz.
