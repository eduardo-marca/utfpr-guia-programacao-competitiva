---
title: "Independent Set"
description: "Editorial em português de Independent Set, do AtCoder Educational DP Contest, problema P."
problema: https://atcoder.jp/contests/dp/tasks/dp_p
---

# Independent Set

<!-- editorial:problema -->

## Enunciado resumido

Dada uma árvore com $N$ vértices, pinte cada um de branco ou preto, sem que dois vizinhos sejam pretos. De quantas maneiras isso pode ser feito? Responda com o resto da divisão por $10^9 + 7$.

**Limites:** $1 \le N \le 10^5$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Pendure a árvore por um vértice. O que um filho precisa saber sobre o pai?

??? dica "Dica 2"

    Conte separadamente as pinturas da subárvore de $v$ com $v$ branco e com $v$ preto.

??? dica "Dica 3"

    As subárvores dos filhos são independentes entre si. Some ou multiplique?

## Solução

**Por que testar todas as pinturas falha.** São $2^{100000}$.

**Duas contagens por vértice.** Pendure a árvore pelo vértice 1. Para cada $v$, conte as pinturas válidas da subárvore dele:

- $B(v)$, com $v$ **branco**: cada filho pode ter qualquer cor;
- $P(v)$, com $v$ **preto**: todos os filhos devem ser brancos.

Dentro de um filho, somamos as opções, porque são casos diferentes. Entre filhos, multiplicamos, porque a escolha em uma subárvore não afeta a outra:

$$
B(v) = \prod_{f} (B(f) + P(f)), \qquad P(v) = \prod_{f} B(f).
$$

Uma folha tem $B = P = 1$, o produto vazio. A resposta é $B(1) + P(1)$.

!!! exemplo "Exemplo: uma árvore com 5 vértices"

    <figure class="figura" markdown="span">
    ![Árvore com 1 no topo, 2 e 3 abaixo, 4 e 5 abaixo do 2, com os valores de B e P de cada vértice.](../../assets/figuras/editoriais/problemas/dp-p.svg){ .diagrama }
    </figure>

    - Vértice 2: $B = (1 + 1)(1 + 1) = 4$ e $P = 1 \cdot 1 = 1$.
    - Vértice 1: $B = (4 + 1)(1 + 1) = 10$ e $P = 4 \cdot 1 = 4$.

    São $10 + 4 = 14$ pinturas.

**Sem recursão.** O código usa a ordem de uma busca em largura, em que o pai vem antes dos filhos, e a percorre de trás para frente. Assim, cada vértice já está pronto quando é usado pelo pai.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Independent Set"
--8<-- "editoriais/problemas/dp-p.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar o maior conjunto em vez da quantidade de conjuntos. O nome é parecido, mas a conta é outra.

    -   Começar os produtos com 0.

    -   Esquecer que deixar todos os vértices brancos também é uma pintura válida.

**No guia:** [Seção 6.7](../../06-programacao-dinamica/arvores.md) (DP em árvores).

**Testes:** os 4 casos oficiais, 300 árvores aleatórias com até 10 vértices contra todas as pinturas e árvores com $N = 10^5$ em forma de caminho e de estrela (0,02 s). Sem envio ao juiz.
