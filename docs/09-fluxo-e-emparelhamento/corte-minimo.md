# Corte mínimo e aplicações

<!-- apostila:inicio -->

**Recuperando o corte.** Depois do fluxo máximo, os vértices alcançáveis de $s$ no residual formam o lado $S$ do corte mínimo (função `lado_s` do [Código 9.2](dinic.md#cod-dinic)). As arestas originais de $S$ para fora de $S$ são as arestas do corte.

!!! exemplo "Exemplo: Police Chase, CSES"

    Fechar o menor número de ruas (não dirigidas) para que não haja caminho de 1 a $n$: é o corte mínimo com capacidades 1, e as ruas fechadas são as arestas que cruzam o corte.

## Caminhos disjuntos

!!! teorema "Teorema 9.4 (Menger)"

    O número máximo de caminhos de $s$ a $t$ sem arestas em comum é igual ao menor número de arestas cuja remoção separa $s$ de $t$.

É o teorema do corte mínimo com capacidades 1. Pela integralidade, o fluxo máximo é formado por arestas com fluxo 0 ou 1, e os caminhos saem seguindo, a partir de $s$, arestas com fluxo 1 ainda não usadas (CSES *Distinct Routes*).

**Caminhos disjuntos em vértices.** Se os caminhos não podem compartilhar *vértices*, use a **divisão de vértices**: troque cada vértice $v$ por $v_{in}$ e $v_{out}$, ligados por uma aresta $v_{in} \to v_{out}$ de capacidade 1; toda aresta $(u, v)$ vira $u_{out} \to v_{in}$. A mesma técnica impõe uma capacidade em qualquer vértice.

## Seleção de projetos

**Problema.** Cada projeto tem um lucro (positivo) ou um custo (lucro negativo), e há requisitos “escolher $a$ obriga a escolher $b$”. Qual o maior lucro total?

!!! ideia "Ideia principal"

    Comece supondo que todos os projetos lucrativos são feitos e pague as “perdas” com um corte mínimo: cortar $s \to a$ significa desistir de $a$; cortar $b \to t$ significa fazer $b$ e pagar seu custo.

Crie $s \to a$ com capacidade $\text{lucro}(a)$ para cada projeto lucrativo, $b \to t$ com capacidade $-\text{lucro}(b)$ para cada projeto com custo, e uma aresta $a \to b$ de capacidade infinita para cada requisito. No corte $(S, T)$, $S \setminus \{s\}$ são os projetos escolhidos: uma aresta infinita de $S$ para $T$ violaria um requisito, então o corte mínimo nunca a usa. O lucro máximo é a soma dos lucros positivos menos o corte mínimo.

<a id="cod-fluxo-aplicacoes" class="ancora"></a>

```cpp title="Código 9.3 · Caminhos disjuntos e seleção de projetos"
--8<-- "09-fluxo-e-emparelhamento/fluxo-aplicacoes.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\text{a de um fluxo máximo (Dinic)}$

**Memória:** $\bigO{V + E}$

</div>

<!-- apostila:fim -->
