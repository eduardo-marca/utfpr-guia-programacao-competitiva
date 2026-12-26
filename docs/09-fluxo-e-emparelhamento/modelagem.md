# Modelagem com fluxo

<!-- apostila:inicio -->

Algumas construções aparecem em quase todo problema de fluxo:

-   **Várias fontes ou sorvedouros:** crie uma superfonte ligada a todas as fontes (e um supersorvedouro), com capacidade igual à oferta (ou demanda) de cada uma.

-   **Capacidade em vértices:** divisão de vértices ([Seção 9.4](corte-minimo.md)).

-   **Arestas não dirigidas:** duas arestas dirigidas com a mesma capacidade.

-   **Designação com limites:** trabalhador $i$ faz até $a_i$ tarefas e cada tarefa precisa de $b_j$ trabalhadores: $s \to i$ com capacidade $a_i$, $j \to t$ com $b_j$ e $i \to j$ com 1 quando $i$ pode fazer $j$. Todas as tarefas são atendidas se e somente se o fluxo é $\sum b_j$.

-   **Busca binária na resposta:** “qual o menor tempo $T$ tal que…?” vira uma sequência de testes de fluxo, cada um com a rede montada para $T$ ([Seção 3.6](../03-tecnicas-fundamentais/busca-binaria.md)).

-   **Tempo:** quando algo acontece em instantes $0, 1, \ldots, T$, crie uma cópia de cada vértice por instante (rede expandida no tempo).

!!! cuidado "Cuidado"

    Antes de modelar, estime o tamanho da rede: divisão de vértices dobra $V$, e a rede expandida no tempo multiplica $V$ e $E$ por $T$.

## Fluxo com demandas

**Problema.** Cada aresta $u \to v$ exige um fluxo entre $\ell$ e $h$ (um *limite inferior*, além da capacidade). Existe um fluxo viável? Qual o maior (ou o menor) fluxo de $s$ a $t$ que respeita os limites? Sem fonte e sorvedouro (conservação em *todos* os vértices), o problema é o da **circulação** viável.

!!! ideia "Ideia principal"

    Envie à força $\ell$ unidades em cada aresta e fique só com a folga $h - \ell$ como capacidade. Isso deixa os vértices desequilibrados: $v$ recebeu $\ell$ a mais e $u$ enviou $\ell$ a mais. Corrija os desequilíbrios com uma nova fonte $S'$ que dá a cada vértice o que ele precisa enviar e um novo sorvedouro $T'$ que recebe o que cada vértice tem sobrando. Há solução se e somente se o fluxo máximo de $S'$ a $T'$ satura todas as arestas de $S'$.

Seja $\mathit{exc}(v)$ a soma dos $\ell$ que entram em $v$ menos a dos que saem. Para $\mathit{exc}(v) > 0$, criamos $S' \to v$ com capacidade $\mathit{exc}(v)$; para $\mathit{exc}(v) < 0$, $v \to T'$ com $-\mathit{exc}(v)$. Um fluxo de $S'$ a $T'$ que satura essas arestas, somado aos $\ell$ forçados, conserva o fluxo em todo vértice: é uma circulação viável, e vice-versa.

Com fonte e sorvedouro, acrescente uma aresta $t \to s$ de capacidade infinita: o fluxo que volta por ela é o fluxo de $s$ a $t$, e o problema vira uma circulação. Para obter o *maior* fluxo, retire a aresta $t \to s$ e aumente com um fluxo máximo de $s$ a $t$ no residual; para o *menor*, devolva o que der com um fluxo máximo de $t$ a $s$.

<a id="cod-demandas" class="ancora"></a>

```cpp title="Código 9.9 · Fluxo com demandas (limites inferiores)"
--8<-- "09-fluxo-e-emparelhamento/demandas.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\text{a de um fluxo máximo (Dinic)}$

**Memória:** $\bigO{V + E}$

</div>

!!! exemplo "Exemplo: Cada linha e coluna com quantidade mínima"

    Numa grade, cada célula livre pode receber um objeto; cada linha $i$ precisa ter entre $p_i$ e $q_i$ objetos e cada coluna $j$, entre $r_j$ e $s_j$. Arestas $s \to \text{linha}_i$ com limites $[p_i, q_i]$, $\text{linha}_i \to \text{coluna}_j$ com $[0, 1]$ para cada célula livre e $\text{coluna}_j \to t$ com $[r_j, s_j]$: um fluxo viável é uma distribuição válida, e o menor fluxo usa o menor número de objetos.

<!-- apostila:fim -->
