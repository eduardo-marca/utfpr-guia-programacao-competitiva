# Decomposição em raiz quadrada e algoritmo de Mo

<!-- apostila:inicio -->

!!! ideia "Ideia principal"

    Divida o vetor em blocos de tamanho $B \approx \sqrt n$. Uma operação em $[l, r]$ trata individualmente os elementos das pontas (no máximo $2B$) e trata cada bloco inteiro de uma vez (no máximo $n / B$ blocos). Com $B = \sqrt n$, isso custa $\bigO{\sqrt n}$.

Cada bloco guarda um resumo (a soma, o mínimo, uma tabela de frequências…) e, se houver atualizações em intervalo, uma marca pendente, como na lazy propagation, mas com apenas dois níveis. A técnica é menos eficiente que a segment tree, mas é muito flexível: funciona com resumos que não se combinam bem (por exemplo, “quantos elementos do bloco são $\le x$?”, com cada bloco ordenado) e é fácil de escrever corretamente.

<a id="cod-sqrt" class="ancora"></a>

```cpp title="Código 5.24 · Decomposição em raiz quadrada com soma em intervalo"
--8<-- "05-estruturas-de-dados/sqrt.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt n} \text{ por operação}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    O tamanho ótimo do bloco depende do custo das duas partes. Se tratar um bloco inteiro custa $\bigO{\log n}$ (busca binária no bloco ordenado), o equilíbrio é $B \approx \sqrt{n \log n}$. Na dúvida, teste alguns valores de $B$ com uma entrada máxima.

## Algoritmo de Mo

**Problema.** Muitas consultas “quantos valores distintos há em $a[l..r]$?” sobre um vetor fixo. Não há estrutura simples que combine respostas de intervalos, mas, dada a resposta de $[l, r]$, é fácil obter a de $[l, r + 1]$ ou $[l + 1, r]$: basta manter a frequência de cada valor e o número de valores com frequência positiva.

!!! ideia "Ideia principal"

    Responda as consultas *offline*, numa ordem que faça os dois ponteiros andarem pouco no total: agrupe as consultas pelo bloco de $l$ (blocos de tamanho $B$) e, dentro de cada bloco, ordene por $r$.

Dentro de um bloco, $r$ só cresce (no máximo $n$ passos por bloco, $n^2 / B$ no total) e $l$ anda no máximo $B$ por consulta ($qB$ no total). Com $B = n / \sqrt q$, o total é $\bigO{n \sqrt q}$ chamadas de `add`/`rem`; com $q \approx n$, $\bigO{n \sqrt n}$. Alternar o sentido de $r$ entre blocos pares e ímpares evita que $r$ volte ao início a cada bloco e costuma cortar o tempo pela metade.

<a id="cod-mo" class="ancora"></a>

```cpp title="Código 5.25 · Algoritmo de Mo (valores distintos em intervalos)"
--8<-- "05-estruturas-de-dados/mo.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{(n + q)\sqrt n} \text{ chamadas de add/rem}$

**Memória:** $\bigO{n + q}$

</div>

!!! cuidado "Cuidado"

    Ao mover os ponteiros, primeiro *aumente* a janela e só depois a diminua. Na ordem inversa, a janela pode ficar “negativa” ($L > R + 1$) e `rem` é chamado em elementos que não estão nela.

Em árvores, o Mo responde consultas em subárvores (pelo Euler tour) e em caminhos (com uma sequência de entradas e saídas): veja a [Seção 8.5](../08-arvores/mo.md).

**Mo com atualizações.** Se há também atribuições $a[p] \gets x$, acrescentamos uma terceira coordenada: o tempo $t$ (quantas atualizações valem para a consulta). Mover $t$ aplica ou desfaz uma atualização (se a posição estiver na janela, remove o valor antigo e adiciona o novo). Ordenando por bloco de $l$, bloco de $r$ e $t$, com blocos de tamanho $n^{2/3}$, o total é $\bigO{n^{5/3}}$ passos para $q \approx n$.

<a id="cod-mo-atualizacoes" class="ancora"></a>

```cpp title="Código 5.26 · Algoritmo de Mo com atualizações"
--8<-- "05-estruturas-de-dados/mo-atualizacoes.cpp"
```

<!-- apostila:fim -->
