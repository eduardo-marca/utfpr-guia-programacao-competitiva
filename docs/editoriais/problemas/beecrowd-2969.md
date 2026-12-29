---
title: "Interplanetário"
description: "Editorial em português de Interplanetário, da primeira fase da Maratona SBC de 2019."
problema: https://judge.beecrowd.com/pt/problems/view/2969
---

# Interplanetário

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ planetas, cada um com uma temperatura, e $R$ rotas de mão dupla com distâncias. Cada um dos $Q$ clientes quer ir do planeta $A$ ao $B$ pelo caminho mais curto, mas só aceita passar por planetas intermediários que tenham uma das $K$ temperaturas **mais frias**, se $T = 0$, ou das $K$ **mais quentes**, se $T = 1$. A restrição não vale para $A$ e $B$. Imprima a distância, ou $-1$ se for impossível.

!!! nota "Um esclarecimento da organização"

    O enunciado permitia duas leituras quando há planetas com temperaturas iguais. A organização da prova esclareceu que contam as $K$ temperaturas **diferentes**, não importa quantos planetas tenham cada uma.

**Limites:** $2 \le N \le 400$, $0 \le R \le N(N-1)/2$, distâncias de $1$ a $1000$, $1 \le Q \le 10^5$, $1 \le K \le N$ e temperaturas entre $-10^9$ e $10^9$. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Um Dijkstra por cliente é lento demais. Quantas restrições **diferentes** existem, contando só $K$ e $T$?

??? dica "Dica 2"

    Com $T = 0$, o que muda nos planetas permitidos quando $K$ aumenta em $1$?

??? dica "Dica 3"

    Existe um algoritmo de caminhos mínimos entre todos os pares que libera um vértice intermediário de cada vez. Em que ordem ele precisa liberá-los?

## Solução

**Por que um Dijkstra por cliente falha.** Com até $80\,000$ rotas e $10^5$ clientes, seriam cerca de $10^{10}$ passos.

**Lembrar como o Floyd-Warshall funciona.** Ele começa com `dist[a][b]` igual à rota direta e **libera** um planeta $p$ de cada vez como intermediário:

$$
\text{dist}[a][b] = \min(\text{dist}[a][b],\; \text{dist}[a][p] + \text{dist}[p][b]).
$$

Depois de liberar um conjunto de planetas, `dist[a][b]` é a menor distância de $a$ a $b$ usando **só eles** no meio do caminho. As pontas não precisam estar liberadas. É exatamente a restrição dos clientes.

**Escolher a ordem.** O algoritmo funciona com os planetas em qualquer ordem. Então liberamos do mais frio para o mais quente. Quando as $K$ temperaturas mais frias foram liberadas, a tabela responde todos os clientes com esse $K$ e $T = 0$. Para $T = 1$, repetimos do mais quente para o mais frio.

**Temperaturas iguais.** Os planetas com a mesma temperatura formam um grupo e são liberados juntos. O $K$ conta **grupos**, e não planetas. Se $K$ passa do número de temperaturas diferentes, todos os planetas são permitidos, e basta usar o último grupo.

**Guardar os pedidos, e não as tabelas.** Salvar a tabela de cada $K$ ocuparia $2 \cdot 400^3$ inteiros, cerca de 512 MB. Em vez disso, lemos todos os clientes antes, separamos por $T$ e $K$ e respondemos cada um no momento em que a tabela está pronta para ele. No fim, imprimimos na ordem da entrada.

!!! exemplo "Exemplo: o caso divulgado com o esclarecimento"

    <figure class="figura" markdown="span">
    ![Cinco planetas em ciclo. As rotas 1–2 e 2–3 têm distância 100, 3–4 e 4–5 têm distância 1, e 5–1 tem distância 100. Os planetas 1, 2 e 3 têm temperatura 1, e os planetas 4 e 5, temperatura 2.](../../assets/figuras/editoriais/problemas/beecrowd-2969.svg){ .diagrama }
    </figure>

    Os três clientes vão do planeta $1$ ao $3$:

    | $K$ | $T$ | Temperaturas permitidas | Caminho | Distância |
    |---|---|---|---|---|
    | 1 | 0 | 1 | $1, 2, 3$ | $200$ |
    | 2 | 0 | 1 e 2 | $1, 5, 4, 3$ | $102$ |
    | 1 | 1 | 2 | $1, 5, 4, 3$ | $102$ |

    O segundo cliente mostra a diferença entre as leituras. Contando planetas, os dois mais frios teriam temperatura $1$, e a resposta seria $200$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^3 + Q}$

**Memória:** $\bigO{N^2 + Q}$

</div>

São duas passadas de $400^3 = 6{,}4 \cdot 10^7$ passos simples. O nosso maior teste levou cerca de $0{,}12$ s.

## Código

```cpp title="Interplanetário"
--8<-- "editoriais/problemas/beecrowd-2969.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar $K$ planetas, e não $K$ temperaturas diferentes.

    -   Exigir que $A$ e $B$ também respeitem a restrição. Ela vale só para os intermediários.

    -   Responder no meio de um grupo. Todos os planetas com a mesma temperatura precisam ser liberados antes.

    -   Continuar a segunda passada com a tabela da primeira. Ela precisa recomeçar das rotas diretas.

    -   Usar $\text{INF} = 2 \cdot 10^9$ em `int`. A soma de dois infinitos estoura.

**No guia:** [Seção 7.5](../../07-grafos/menor-caminho.md) (Floyd-Warshall) e [Seção 16.2](../../16-topicos-adicionais/offline.md) (responder consultas *offline*).

**Testes:** os 2 exemplos oficiais, o caso divulgado com o esclarecimento, 400 grafos aleatórios com até 7 planetas e temperaturas repetidas contra um Dijkstra por cliente e um caso com $N = 400$ e $Q = 10^5$. Sem envio ao juiz.
