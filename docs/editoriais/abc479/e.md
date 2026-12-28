---
title: "Cut and Add"
description: "Editorial em português de Cut and Add, do AtCoder Beginner Contest 479."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Cut and Add

<!-- editorial:abc479/e -->

## Enunciado resumido

É dada uma árvore com $N$ vértices, com $N$ ímpar, e arestas numeradas de $1$ a $N - 1$. Cada vértice $v$ tem um valor $x_v$, que começa em $0$. Para cada $i = 1, \ldots, N - 1$, retiramos a aresta $i$, somamos $i$ ao valor de todos os vértices da maior das duas partes e devolvemos a aresta. Imprima os valores finais. Como $N$ é ímpar, as partes nunca empatam.

**Limites:** $3 \le N < 2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Enraíze a árvore. Quais são as duas partes quando retiramos a aresta entre um vértice e o pai dele?

??? dica "Dica 2"

    Se a parte maior é uma subárvore, a operação é “somar em toda a subárvore”. E se a parte maior é o resto da árvore?

??? dica "Dica 3"

    Não atualize os vértices um a um. Deixe uma marca no topo da subárvore e, no final, faça as marcas descerem.

## Solução

**Passo 1: enraizar.** Escolhemos o vértice $1$ como raiz. Cada aresta $i$ liga um vértice $v$ ao pai dele, e retirá-la separa a subárvore de $v$ do resto da árvore. As partes têm $\mathit{tam}(v)$ e $N - \mathit{tam}(v)$ vértices. Um único percurso calcula todos os tamanhos.

**Passo 2: escrever a operação com subárvores.**

-   Se $2 \cdot \mathit{tam}(v) > N$, a parte maior é a subárvore de $v$. Somamos $i$ nessa subárvore.

-   Caso contrário, a parte maior é o resto. Somamos $i$ na árvore toda, que é a subárvore da raiz, e somamos $-i$ na subárvore de $v$.

Todas as operações viram “somar um valor em uma subárvore inteira”.

**Passo 3: adiar as somas.** Em vez de visitar a subárvore, guardamos o valor em uma marca no vértice do topo. No final, o valor de um vértice é a soma das marcas dele e de todos os ancestrais, porque são exatamente essas as subárvores que o contêm. Percorrendo a árvore de cima para baixo, basta somar em cada vértice o total já pronto do pai. É a ideia do vetor de diferenças, aplicada a uma árvore.

**Por que a ideia ingênua falha.** Somar vértice por vértice custa, em cada aresta, mais de $N/2$ passos, pois a parte escolhida é sempre a maior. O total passa de $N^2/2 = 2 \cdot 10^{10}$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com raiz $1$, os filhos de $1$ são $5$, $4$ e $3$, pelas arestas $2$, $3$ e $4$. O vértice $2$ é filho de $4$, pela aresta $1$.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc479/e-1.svg){ .diagrama }
    </figure>

    Nenhuma dessas subárvores tem mais da metade dos $5$ vértices, então cada aresta $i$ soma $i$ na raiz e $-i$ no filho. A raiz junta $1 + 2 + 3 + 4 = 10$. Descendo as marcas:

    | vértice | 1 | 2 | 3 | 4 | 5 |
    |---|---|---|---|---|---|
    | soma das marcas | $10$ | $10 - 3 - 1$ | $10 - 4$ | $10 - 3$ | $10 - 2$ |
    | $x_v$ | 10 | 6 | 6 | 7 | 8 |

    O segundo exemplo, o caminho $1 - 2 - 3$, mostra o outro caso. A subárvore de $2$ tem $2$ dos $3$ vértices, e a aresta $1$ deixa a marca $+1$ no próprio vértice $2$. A aresta $2$ deixa $+2$ na raiz e $-2$ no vértice $3$. O resultado é $2$, $3$ e $1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Cut and Add"
--8<-- "editoriais/abc479/e.cpp"
```

O percurso é uma BFS, que dá uma ordem em que todo pai vem antes dos filhos. De trás para a frente, a ordem serve para somar os tamanhos. De frente para trás, serve para descer as marcas. Assim não há recursão, que em um caminho teria profundidade $N$.

!!! cuidado "Erros comuns"

    -   Guardar os valores em `int`. A soma de todas as arestas chega a cerca de $2 \cdot 10^{10}$.

    -   Testar a metade com `tam[v] >= n / 2`. A divisão inteira arredonda para baixo, e a conta escolhe a parte menor quando $\mathit{tam}(v) = (N - 1)/2$.

    -   Supor que $A_i$ é o pai de $B_i$. A entrada só garante $A_i < B_i$, e não diz qual dos dois fica mais perto da raiz.

    -   Somar a marca do pai antes de o valor dele estar pronto. A descida precisa seguir a ordem da BFS, e não a ordem dos números.

**No guia:** [Seção 8.1](../../08-arvores/propriedades.md) e [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md), que traz o vetor de diferenças. Se houvesse consultas entre as somas, a saída seria [Seção 8.2](../../08-arvores/euler-tour.md).

**Testes:** os 3 exemplos oficiais, 5000 árvores com $N \le 21$ contra a simulação da retirada de cada aresta, e um caminho com $N = 199999$ contra uma conta direta. Sem envio ao juiz.
