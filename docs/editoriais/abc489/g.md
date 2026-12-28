---
title: "LCA Hash"
description: "Editorial em português de LCA Hash, do AtCoder Beginner Contest 489."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# LCA Hash

<!-- editorial:abc489/g -->

## Enunciado resumido

É dada uma árvore com $N$ vértices e raiz $1$, em que $p_i$ é o pai de $i$, e um valor $v_i$ para cada vértice. O vetor $u$ começa zerado. Para cada vértice $i$, seja $a_1 < a_2 < \cdots < a_k$ a lista dos vértices da subárvore de $i$, incluindo o próprio $i$, em ordem de número. Para cada $j$ de $1$ a $k - 1$, somamos $2^j v_i$ em $u_{\mathrm{LCA}(a_j, a_{j+1})}$. Imprima todos os $u_i$ módulo $998244353$.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le v_i < 998244353$. O número $p_i$ pode ser maior que $i$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Compare a lista de um vértice com as listas dos filhos dele. Quando dois números são vizinhos na lista de $i$, mas não eram vizinhos na lista de nenhum filho, qual é o LCA deles?

??? dica "Dica 2"

    Um par de vizinhos existe durante um trecho do caminho até a raiz. Nesse trecho, o LCA não muda, mas a posição $j$ muda. Como somar $2^j v_i$ a todos os pares de uma vez?

??? dica "Dica 3"

    Numa segment tree sobre os números dos vértices, cada par de vizinhos pode pertencer a um único nó. Qual?

## Solução

**Observação 1: o LCA aparece sozinho.** Suponha que $x$ e $y$ são vizinhos na lista de $i$, mas não na de nenhum filho de $i$. Então o LCA deles é $i$. De fato, se os dois estivessem na subárvore de um mesmo filho, não haveria nenhum número entre eles na lista de $i$, e muito menos na desse filho, que é parte dela: já seriam vizinhos lá.

Assim, cada par de vizinhos *nasce* no próprio LCA. Subindo na árvore, ele continua vizinho até que algum número entre os dois entre na lista. Depois disso, nunca mais volta. Nenhum LCA precisa ser calculado.

**Observação 2: cada par tem um dono.** Guardamos a lista de cada vértice numa segment tree sobre os números de $1$ a $N$, criando só os nós que têm algum elemento. O par de vizinhos $(x, y)$ se separa em um único nó: aquele em que $x$ é o maior da metade esquerda e $y$ é o menor da metade direita. Esse nó guarda o LCA do par.

**Somar em todos os pares de uma vez.** Se há $q$ elementos na metade esquerda de um nó e $s$ elementos antes do intervalo dele, a posição do par desse nó é $j = s + q$. Então

$$
2^j v_i = \bigl(2^s v_i\bigr) \cdot 2^q.
$$

Guardamos em cada nó uma marca `tag`, a soma dos valores $2^s v_i$ que ainda não foram distribuídos. Processar o vértice $i$ é só somar $v_i$ à marca da raiz, em que $s = 0$. Ao *descer* a marca $t$ de um nó:

-   o LCA do par desse nó recebe $t \cdot 2^q$;

-   o filho esquerdo recebe $t$, porque nada entrou antes dele;

-   o filho direito recebe $t \cdot 2^q$, porque há mais $q$ elementos antes dele.

**Juntar as listas.** Processamos os vértices dos mais profundos para a raiz. Quando a árvore de um filho está pronta, ela é juntada à do pai com o *merge* de segment trees: percorremos as duas ao mesmo tempo e, quando uma das partes está vazia, aproveitamos a outra inteira. Onde as duas têm um nó, fazemos três coisas:

1.  descemos as marcas dos dois nós, porque $q$ e o par vão mudar;

2.  juntamos os filhos;

3.  olhamos o par novo. Se é igual ao de um dos nós antigos, mantemos o LCA que ele tinha. Se não é, o par nasceu agora, e o LCA é o pai.

No fim, descemos todas as marcas que restam na árvore da raiz.

**Por que é rápido.** As $N$ árvores iniciais têm, juntas, $\bigO{N \log N}$ nós. Cada passo do merge em que os dois nós existem descarta um deles, então há no máximo $\bigO{N \log N}$ desses passos.

**Por que a ideia ingênua falha.** Montar a lista de cada vértice é quadrático num caminho: são $N(N + 1)/2 \approx 2 \cdot 10^{10}$ elementos. E não dá para somar uma única vez por par, porque a posição $j$ depende de qual ancestral está sendo processado.

!!! exemplo "Exemplo: um caso pequeno"

    O vértice $4$ é filho da raiz $1$, e os filhos de $4$ são $2$ e $3$. Os valores são $v = (1, 2, 3, 4)$.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc489/g-1.svg){ .diagrama }
    </figure>

    À esquerda, a árvore dada. À direita, a segment tree final, com o par de cada nó. Os nós destacados têm pares de LCA $4$.

    -   *Vértices 2 e 3*: listas de um elemento, sem pares.

    -   *Vértice 4*: a lista é $2, 3, 4$. Nascem $(2, 3)$ e $(3, 4)$, com LCA $4$. A marca da raiz da segment tree vira $v_4 = 4$.

    -   *Junção com o vértice 1*: antes de mudar, a raiz desce a marca $4$ com $q = 1$. O par $(2, 3)$ soma $4 \cdot 2 = 8$ em $u_4$, e o nó $[3, 4]$ fica com a marca $8$. Nasce $(1, 2)$, com LCA $1$. Os outros dois pares continuam.

    -   *Vértice 1*: a marca da raiz vira $v_1 = 1$. Na descida final, agora com $q = 2$, o par $(2, 3)$ soma $1 \cdot 4$ em $u_4$. O nó $[1, 2]$ recebe $1$, e o par $(1, 2)$ soma $1 \cdot 2$ em $u_1$. O nó $[3, 4]$ acumula $8 + 4 = 12$, e o par $(3, 4)$ soma $12 \cdot 2 = 24$ em $u_4$.

    O resultado é $u = (2, 0, 0, 36)$. Conferindo pela definição, o par $(3, 4)$ está na posição $2$ da lista de $4$ e na posição $3$ da lista de $1$, e contribui com $2^2 \cdot 4 + 2^3 \cdot 1 = 24$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N \log N}$

</div>

## Código

```cpp title="LCA Hash"
--8<-- "editoriais/abc489/g.cpp"
```

O nó $0$ representa a árvore vazia, com quantidade $0$. Por isso, `desce` e `par` funcionam mesmo quando falta um filho.

!!! cuidado "Erros comuns"

    -   Comparar os pares depois de juntar os filhos. O merge reaproveita os nós de `a`, e o par antigo já teria sido alterado. Por isso `par_a` e `par_b` são guardados antes.

    -   Descer as marcas depois do merge: o valor de $q$ já seria outro.

    -   Supor $p_i < i$ e processar os vértices de $N$ até $1$. A ordem correta vem de uma BFS.

    -   Percorrer a árvore dada com recursão: ela pode ser um caminho de $2 \cdot 10^5$ vértices.

    -   Guardar uma referência para um elemento de `no` enquanto novos nós são criados. O `vector` pode mudar de lugar na memória.

**No guia:** [Seção 5.8.3](../../05-estruturas-de-dados/segtree-avancada.md#segtree-merge) (merge de segment trees). A base está em [Seção 5.8](../../05-estruturas-de-dados/segtree-avancada.md) (segment tree dinâmica), [Seção 5.6](../../05-estruturas-de-dados/segtree-lazy.md) e [Seção 8.8](../../08-arvores/small-to-large.md), que também junta as listas dos filhos.

**Testes:** os 3 exemplos oficiais, 3000 árvores aleatórias com $N \le 15$ contra a simulação do enunciado e três árvores com $N = 2 \cdot 10^5$, uma delas um caminho, conferindo a soma de todos os $u_i$. Sem envio ao juiz.
