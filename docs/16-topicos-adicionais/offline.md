# Técnicas offline

<!-- apostila:inicio -->

Um problema é **offline** quando todas as consultas podem ser lidas antes de responder a primeira. Isso permite reordená-las, agrupá-las ou até processá-las “de trás para frente”, o que muitas vezes troca uma estrutura de dados complicada por uma simples. Já vimos dois exemplos: o algoritmo de Mo ([Código 5.27](../05-estruturas-de-dados/sqrt.md#cod-mo)) e a conectividade dinâmica com DSU com rollback ([Código 5.5](../05-estruturas-de-dados/dsu.md#cod-conectividade-offline)). Esta seção mostra as outras técnicas mais comuns.

!!! dica "Dica"

    Antes de procurar uma estrutura *online* para um problema, leia o enunciado de novo: se as consultas vêm todas na entrada e nenhuma depende da resposta da anterior, as técnicas desta seção valem. Um enunciado que “codifica” cada consulta com a resposta anterior (por exemplo, $l = l' \oplus \text{\emph{última}}$) está proibindo justamente isso.

## Ordenar as consultas

**Problema.** Quantos valores distintos há em $a[l..r]$, para $q$ consultas (Distinct Values Queries, CSES)? Com Mo, o custo é $\bigO{(n + q)\sqrt n}$; dá para fazer melhor.

!!! ideia "Ideia principal"

    Responda as consultas em ordem crescente de $r$. Com o prefixo $a[0..r]$ já visto, marque com 1, para cada valor, apenas a sua *última* ocorrência até $r$. Um valor aparece em $[l, r]$ se e só se a sua última ocorrência até $r$ é $\ge l$: a resposta é a soma das marcas em $[l, r]$, uma consulta de Fenwick.

<a id="cod-distintos-offline" class="ancora"></a>

```cpp title="Código 16.3 · Valores distintos em intervalos, offline"
--8<-- "16-topicos-adicionais/distintos-offline.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{(n + q) \log n}$

**Memória:** $\bigO{n + q}$

</div>

O mesmo esquema (ordenar consultas e eventos por uma coordenada e usar uma Fenwick na outra) resolve contagens 2D, como “quantos pontos com $x \le X$ e $y \le Y$”: é a varredura da [Seção 15.11](../15-geometria/varredura.md) aplicada a consultas.

## Busca binária paralela

**Problema.** As arestas de um grafo chegam uma a uma. Para cada uma de $q$ consultas $(u, v)$, quando $u$ e $v$ ficam conectados pela primeira vez? Para *uma* consulta, basta uma busca binária no número $k$ de arestas: “com as $k$ primeiras, $u$ e $v$ estão conectados?” é monótono em $k$, e cada teste reconstrói um DSU em $\bigO{m}$. Para $q$ consultas, isso dá $\bigO{q\,m \log m}$.

!!! ideia "Ideia principal"

    Faça as $q$ buscas binárias *ao mesmo tempo*, em rodadas. Em cada rodada, cada consulta tem um intervalo $[\mathit{lo}, \mathit{hi}]$ e quer testar o seu meio. Ordene as consultas pelo meio e percorra as arestas uma única vez, acrescentando-as ao DSU e respondendo cada teste quando o DSU chegar ao seu meio.

Cada rodada custa $\bigO{m + q}$ operações de DSU (mais a ordenação), e cada busca termina em $\bigO{\log m}$ rodadas: o total é $\bigO{(m + q) \log m}$. A técnica vale sempre que a resposta de cada consulta é uma busca binária num “tempo” e testar um tempo exige *simular* os eventos até ele: simular uma vez por rodada atende todas as consultas.

<a id="cod-busca-paralela" class="ancora"></a>

```cpp title="Código 16.4 · Busca binária paralela com DSU"
--8<-- "16-topicos-adicionais/busca-paralela.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{(m + q) \log m \cdot \alpha(n) + q \log q \log m}$

**Memória:** $\bigO{n + m + q}$

</div>

## Divisão e conquista em consultas (CDQ)

**Problema.** Dados $n$ pontos $(a, b, c)$, contar para cada um quantos outros são menores ou iguais nas três coordenadas (*dominância* em 3D). Em 2D, isso é ordenar por $a$ e usar uma Fenwick em $b$; com três coordenadas, uma Fenwick 2D custaria memória demais.

!!! ideia "Ideia principal"

    Ordene por $a$ e divida ao meio. Os pares dentro de cada metade são resolvidos recursivamente. Nos pares com um ponto em cada metade, o da esquerda já tem $a$ menor ou igual: sobram duas coordenadas, e isso é o problema 2D, resolvido com ordenação por $b$ e Fenwick em $c$ em $\bigO{k \log n}$ para $k$ pontos.

Cada nível da recursão processa $n$ pontos, então o total é $\bigO{n \log^2 n}$. A técnica, chamada *CDQ* (das iniciais de Chen Danqi, que a popularizou), tira uma dimensão de um problema *a cada nível de recursão*: a primeira coordenada pode ser também o *tempo*, transformando um problema com atualizações e consultas intercaladas (“some $v$ no ponto $(x, y)$” e “soma no retângulo $[0, X] \times [0, Y]$”) num problema estático, em que as atualizações da primeira metade do tempo contribuem para as consultas da segunda. Pontos iguais precisam de cuidado (todos se dominam mutuamente): o código os agrupa antes.

<a id="cod-cdq" class="ancora"></a>

```cpp title="Código 16.5 · CDQ: dominância em 3D"
--8<-- "16-topicos-adicionais/cdq.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log^2 n}$

**Memória:** $\bigO{n}$

</div>

## Processar de trás para frente

Remoções são mais difíceis que inserções para várias estruturas (o DSU não sabe desunir). Se o problema apaga arestas de um grafo e pergunta pela conectividade, leia tudo, comece pelo grafo *final* e processe as operações ao contrário: cada remoção vira uma inserção no DSU, e as respostas são impressas na ordem original. Quando inserções e remoções se misturam, o DSU com rollback ([Código 5.5](../05-estruturas-de-dados/dsu.md#cod-conectividade-offline)) resolve.

<!-- apostila:fim -->
