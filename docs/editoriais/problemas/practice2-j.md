---
title: "Segment Tree"
description: "Editorial em português de Segment Tree, do AtCoder Library Practice Contest, problema J."
problema: https://atcoder.jp/contests/practice2/tasks/practice2_j
---

# Segment Tree

<!-- editorial:problema -->

## Enunciado resumido

Dado um vetor com $N$ números, processe $Q$ pedidos de três tipos:

- `1 X V`: o elemento na posição $X$ passa a valer $V$;
- `2 L R`: mostre o maior valor entre as posições $L$ e $R$;
- `3 X V`: mostre a primeira posição $j \ge X$ com valor pelo menos $V$, ou $N + 1$ se não houver.

**Limites:** $1 \le N, Q \le 2 \cdot 10^5$ e valores de 0 a $10^9$. Tempo de 5 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Os dois primeiros tipos são o uso clássico de uma estrutura. Qual?

??? dica "Dica 2"

    No terceiro tipo, uma busca binária sobre a resposta funciona. Quanto ela custa com consultas de máximo?

??? dica "Dica 3"

    Olhe a árvore de cima para baixo. Se o maior valor de um nó é menor que $V$, o que você sabe sobre o trecho dele?

## Solução

**Tipos 1 e 2.** Uma *segment tree* em que cada nó guarda o maior valor do seu trecho faz as duas operações em $\bigO{\log N}$.

**Tipo 3: descer pela árvore.** Comece na raiz e procure a primeira posição que serve. Em cada nó:

- se o trecho termina antes de $X$, ou se o maior valor dele é menor que $V$, nada ali serve. Volte sem olhar os filhos;
- se é uma folha, ela é a resposta;
- senão, procure no filho **esquerdo**. Só se ele não tiver resposta, procure no direito.

A ordem esquerda e depois direita garante a primeira posição.

!!! exemplo "Exemplo: o segundo pedido do caso oficial, `3 2 3`, no vetor 1, 2, 3, 2, 1"

    <figure class="figura" markdown="span">
    ![Árvore de segmentos sobre 1, 2, 3, 2, 1. O caminho destacado vai da raiz até a posição 3. O nó com máximo 2 está tracejado.](../../assets/figuras/editoriais/problemas/practice2-j.svg){ .diagrama }
    </figure>

    O nó tracejado cobre as posições 1 e 2 e tem máximo 2, menor que 3. Ele é descartado inteiro. O caminho grosso chega à posição 3.

**Por que a descida é rápida.** Um nó que atravessa a posição $X$ pode falhar depois de olhar os filhos, mas há só um desses por nível. Um nó inteiro à direita de $X$ com máximo pelo menos $V$ **com certeza** tem uma resposta, então a busca nunca volta dele de mãos vazias. O total é $\bigO{\log N}$.

**Detalhe de implementação.** As folhas são completadas até uma potência de 2 com o valor $-1$. Como $V \ge 0$, elas nunca são resposta.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) \log N}$

**Memória:** $\bigO{N}$

</div>

Uma busca binária com consultas de máximo custa $\log^2 N$ por pedido e também passa.

## Código

```cpp title="Segment Tree"
--8<-- "editoriais/problemas/practice2-j.cpp"
```

!!! cuidado "Erros comuns"

    -   Completar as folhas com 0. Com $V = 0$, uma posição fora do vetor poderia ser a resposta.

    -   Ir direto para o filho esquerdo quando o máximo dele é pelo menos $V$. Esse máximo pode estar antes de $X$.

    -   Misturar índices que começam em 0 e em 1. A entrada e a saída começam em 1.

    -   Esquecer de atualizar os nós acima da folha trocada.

**No guia:** [Seção 5.5](../../05-estruturas-de-dados/segtree.md) (segment tree) e [Seção 5.7](../../05-estruturas-de-dados/segtree-adaptar.md) (como adaptar a segment tree a um problema).

**Testes:** o caso oficial, 600 vetores aleatórios com 20 pedidos cada contra a busca direta e dois casos com $N = Q = 2 \cdot 10^5$ (0,06 s). Sem envio ao juiz.
