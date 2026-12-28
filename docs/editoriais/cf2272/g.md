---
title: "Ranges"
description: "Editorial em português de Ranges, do Codeforces Round 1130 (Div. 2)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Ranges

<!-- editorial:cf2272/g -->

## Enunciado resumido

Cada intervalo $[l, r]$ com $1 \le l \le r \le n$ tem um valor. Podemos obter o valor de um intervalo com uma consulta direta, que custa $1$, ou de graça, juntando os valores já obtidos de $[l, k]$ e $[k + 1, r]$. O caminho inverso não existe: conhecer $[l, r]$ não revela nada sobre as partes.

Há $m$ intervalos pedidos. Calcule o menor número de consultas diretas que permite obter todos. Depois vêm $q$ modificações, e cada uma substitui um dos intervalos pedidos por outro. Imprima a resposta inicial e a resposta após cada modificação. Cada configuração é independente: começa sempre sem nenhum valor obtido.

**Limites:** até $10^4$ casos de teste; $1 \le n, m, q \le 2 \cdot 10^5$; a soma dos $n$, a dos $m$ e a dos $q$ são, cada uma, no máximo $2 \cdot 10^5$; tempo limite de 5 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Pense nos cortes entre as posições, numerados de $0$ a $n$. Que objeto liga dois cortes? O que acontece com ele quando juntamos dois intervalos vizinhos?

??? dica "Dica 2"

    Resolva uma configuração fixa. Se os pedidos ligam os cortes $2$, $5$ e $9$ entre si, quantas consultas bastam? Dá para usar menos?

??? dica "Dica 3"

    Agora só falta manter um número sob inserções e remoções de arestas. Você conhece todas as modificações de antemão.

## Solução

**Passo 1: intervalos são arestas.** Numere os cortes entre posições de $0$ a $n$. O intervalo $[l, r]$ vai do corte $l - 1$ ao corte $r$, e o vemos como uma **aresta** entre os dois. Juntar $[l, k]$ e $[k + 1, r]$ é emendar as arestas $(l - 1, k)$ e $(k, r)$. Assim, um intervalo pode ser obtido exatamente quando existe um caminho de consultas diretas de $l - 1$ a $r$ que anda sempre para a direita.

**Passo 2: a resposta para uma configuração.** Considere o grafo dos $n + 1$ cortes com as arestas pedidas, e seja $C$ o número de componentes conexas. A resposta é

$$
(n + 1) - C.
$$

-   *Bastam essas.* Em uma componente com cortes $c_1 < c_2 < \cdots < c_s$, consultamos os $s - 1$ intervalos entre cortes seguidos, de $c_i$ a $c_{i+1}$. Todo par de cortes da componente fica ligado por um caminho para a direita, então todos os pedidos saem. Somando $s - 1$ sobre as componentes, temos $(n + 1) - C$.

-   *Menos não dá.* As pontas de cada pedido precisam estar ligadas pelas consultas diretas. Logo, cortes na mesma componente do grafo de pedidos também estão na mesma componente do grafo de consultas, que tem no máximo $C$ componentes. Com $n + 1$ vértices, isso exige pelo menos $(n + 1) - C$ arestas.

Esse número é também o de uniões bem-sucedidas em um DSU que recebe as arestas pedidas.

**Passo 3: as modificações.** Trocar um pedido é remover uma aresta e inserir outra. O DSU não sabe remover, e refazê-lo a cada modificação custa da ordem de $q(n + m) = 8 \cdot 10^{10}$ passos. Mas conhecemos toda a entrada antes de responder, e cada aresta existe durante um *intervalo de tempo*. Isso é conectividade dinâmica *offline*:

1.  montamos uma segment tree sobre os instantes $0, 1, \ldots, q$;

2.  guardamos cada aresta nos $\bigO{\log q}$ nós que cobrem o seu tempo de vida;

3.  percorremos a árvore em profundidade. Ao entrar em um nó, unimos as arestas dele. Ao chegar à folha do instante $i$, o DSU contém exatamente as arestas vivas em $i$, e imprimimos o número de uniões. Ao sair do nó, desfazemos o que ele uniu.

Desfazer é fácil se o DSU une por tamanho e **não comprime caminhos**: cada união muda uma única raiz, que fica anotada em uma pilha.

**Por que as ideias ingênuas falham.** Contar os pedidos distintos ignora as junções. Descontar só os pedidos que são a junção de outros também falha. Em $[1, 2]$, $[3, 5]$, $[1, 4]$ e $[5, 5]$, nenhum é junção dos outros, e a conta daria $4$. Mas bastam $3$ consultas: $[1, 2]$, $[3, 4]$ e $[5, 5]$. A consulta $[3, 4]$, que ninguém pediu, completa dois pedidos. No grafo, as quatro arestas formam um ciclo nos cortes $0$, $2$, $5$ e $4$.

!!! exemplo "Exemplo: primeiro caso do exemplo oficial"

    Com $n = 5$, os cortes vão de $0$ a $5$. Os pedidos iniciais $[1, 2]$, $[3, 5]$ e $[2, 4]$ são as arestas $(0, 2)$, $(2, 5)$ e $(1, 4)$. À direita, a primeira modificação troca $[2, 4]$ por $[1, 5]$, a aresta $(0, 5)$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/cf2272/g-1.svg){ .diagrama }
    </figure>

    À esquerda, as componentes são $\{0, 2, 5\}$, $\{1, 4\}$ e $\{3\}$. À direita, a aresta $(0, 5)$ fecha um ciclo e não custa nada: as componentes são $\{0, 2, 5\}$, $\{1\}$, $\{3\}$ e $\{4\}$. A última configuração tem os pedidos $[2, 2]$, $[4, 5]$ e $[1, 5]$, com componentes $\{1, 2\}$, $\{0, 3, 5\}$ e $\{4\}$, e a resposta volta a ser $3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + (m + q) \log q \log n}$

**Memória:** $\bigO{n + (m + q) \log q}$

</div>

Com $n = m = q = 2 \cdot 10^5$, os dois casos que medimos levaram menos de $0{,}5$ s.

## Código

```cpp title="Ranges"
--8<-- "editoriais/cf2272/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Ligar $l$ a $r$, em vez de $l - 1$ a $r$. Com isso, $[1, 2]$ e $[3, 5]$ não teriam um corte em comum, e $[2, 2]$ viraria um laço.

    -   Criar o DSU com $n$ vértices. São $n + 1$ cortes.

    -   Usar compressão de caminhos junto com o *rollback*. Ela muda pais que não estão anotados na pilha.

    -   Esquecer as arestas que nunca são trocadas, ou as que sobram no fim. Elas vivem até o instante $q$.

    -   Apagar uma aresta quando outro pedido igual ainda existe. No código, cada pedido tem o próprio tempo de vida.

**No guia:** [Seção 5.2](../../05-estruturas-de-dados/dsu.md), que traz o DSU com *rollback* e a conectividade dinâmica *offline*, e [Seção 16.2](../../16-topicos-adicionais/offline.md). Ver um intervalo como a ligação entre dois cortes é a mesma ideia das somas de prefixo ([Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md)).

**Testes:** o exemplo oficial, 2000 casos aleatórios com $n \le 5$ contra todos os conjuntos de consultas diretas e um caso com $n = m = q = 2 \cdot 10^5$ e resposta calculada na mão. O tempo foi medido em outros dois casos desse tamanho. Sem envio ao juiz.
