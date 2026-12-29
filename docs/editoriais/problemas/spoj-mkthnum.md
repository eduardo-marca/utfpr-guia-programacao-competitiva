---
title: "K-th Number"
description: "Editorial em português de K-th Number, do SPOJ."
problema: https://www.spoj.com/problems/MKTHNUM
---

# K-th Number

<!-- editorial:problema -->

## Enunciado resumido

Dado um vetor de $n$ inteiros **diferentes**, responda $m$ perguntas $(i, j, k)$: se o trecho $a[i..j]$ fosse ordenado, qual seria o $k$-ésimo número?

**Limites:** $1 \le n \le 100\,000$, $1 \le m \le 5000$ e valores até $10^9$ em módulo. Tempo de 1 segundo e memória de 1536 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Suponha que a pergunta fosse sempre sobre o vetor inteiro. Como uma *segment tree* sobre os **valores** acharia o $k$-ésimo?

??? dica "Dica 2"

    Agora suponha que o trecho sempre começasse em $1$. Você precisaria de uma árvore para cada prefixo.

??? dica "Dica 3"

    O trecho $a[i..j]$ é o prefixo $j$ menos o prefixo $i - 1$. E duas árvores de prefixos vizinhos são quase iguais.

## Solução

**Por que a ideia direta falha.** Ordenar o trecho em cada pergunta custa até $5000 \cdot 10^5 \cdot 17$ passos, quase $10^{10}$.

**Uma árvore sobre os valores.** Troque cada número pela posição dele no vetor ordenado. Faça uma *segment tree* em que cada nó guarda **quantos** elementos têm valor naquela faixa. Para achar o $k$-ésimo, desça da raiz: se a metade de valores menores tem pelo menos $k$ elementos, a resposta está nela; senão, desconte essa quantidade de $k$ e vá para a outra metade.

**Um trecho é uma diferença de prefixos.** Seja $T_p$ a árvore com os $p$ primeiros elementos. Em qualquer faixa de valores, a quantidade no trecho $a[i..j]$ é a de $T_j$ menos a de $T_{i-1}$. Então descemos nas duas árvores ao mesmo tempo e usamos a diferença.

**Guardar todas as árvores.** Copiar a árvore inteira para cada prefixo gastaria cerca de $10^{10}$ posições. Mas inserir um elemento muda só os nós do caminho da raiz até uma folha, no máximo $18$. Criamos cópias **apenas** desses nós e, no resto, apontamos para os nós da versão anterior. Isso é uma *segment tree* persistente: cada versão continua disponível, e o total é de cerca de $1{,}8$ milhão de nós.

!!! exemplo "Exemplo: a primeira pergunta oficial, $(2, 5, 3)$"

    O vetor é $1, 5, 2, 6, 3, 7, 4$, e o trecho é $5, 2, 6, 3$. A figura mostra a diferença entre $T_5$ e $T_1$.

    <figure class="figura" markdown="span">
    ![Descida na árvore de valores. A raiz tem 4 elementos do trecho. A metade de 1 a 4 tem 2, então a busca vai para a metade de 5 a 7 com k igual a 1, e depois para 5 a 6.](../../assets/figuras/editoriais/problemas/spoj-mkthnum.svg){ .diagrama }
    </figure>

    - Na faixa de $1$ a $4$ há $2$ elementos. Como $k = 3$, vamos para a outra metade com $k = 3 - 2 = 1$.
    - Na faixa de $5$ a $6$ há $2$ elementos, e $1 \le 2$: descemos nela.
    - No valor $5$ há $1$ elemento, e $1 \le 1$. A resposta é $5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(n + m) \log n}$

**Memória:** $\bigO{n \log n}$

</div>

## Código

```cpp title="K-th Number"
--8<-- "editoriais/problemas/spoj-mkthnum.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar $T_i$ em vez de $T_{i-1}$. O elemento $i$ faz parte do trecho.

    -   Guardar uma referência para um nó do vetor e depois inserir outro. O vetor pode mudar de lugar na memória. O código copia os índices antes.

    -   Esquecer de descontar de $k$ ao ir para a metade maior.

    -   Supor que os valores são positivos.

**No guia:** [Seção 5.8](../../05-estruturas-de-dados/segtree-avancada.md#segment-tree-persistente) (*segment tree* persistente).

**Testes:** o caso oficial, 300 vetores aleatórios com 20 perguntas cada contra a ordenação do trecho e um caso com $n = 10^5$ (0,06 s). Sem envio ao juiz.
