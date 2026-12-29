---
title: "Shortest Path"
description: "Editorial em português de Shortest Path, do Codeforces."
problema: https://codeforces.com/problemset/problem/59/E
---

# Shortest Path

<!-- editorial:problema -->

## Enunciado resumido

Há $n$ cidades e $m$ estradas de mão dupla, todas do mesmo tamanho. São dadas $k$ trincas proibidas $(a, b, c)$: não se pode visitar $a$, $b$ e $c$ **em seguida e nessa ordem**. Encontre um caminho da cidade $1$ à cidade $n$ com o menor número de estradas e imprima a quantidade e o caminho. Se não existir, imprima $-1$.

**Limites:** $2 \le n \le 3000$, $1 \le m \le 20\,000$ e $0 \le k \le 10^5$. Tempo de 3 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma BFS comum, que visita cada cidade uma vez, falha. Tente achar um caso em que é preciso passar duas vezes pela mesma cidade.

??? dica "Dica 2"

    Estando em uma cidade, saber só onde você está não diz para onde pode ir. O que mais falta saber?

??? dica "Dica 3"

    Use como estado o par (cidade anterior, cidade atual). Quantos pares existem?

## Solução

**Por que a BFS comum falha.** Ela guarda o primeiro jeito de chegar a cada cidade. Mas as saídas permitidas dependem de **onde viemos**. O primeiro caminho até uma cidade pode estar bloqueado, e outro mais longo, não.

**Colocar o que falta no estado.** A proibição envolve três cidades seguidas. Se o estado é o par $(u, v)$, com $u$ a cidade anterior e $v$ a atual, ele já tem tudo para decidir o próximo passo: podemos ir para $w$ se existe a estrada $v$–$w$ e se $(u, v, w)$ não é proibida. O novo estado é $(v, w)$.

Cada estado é uma estrada percorrida em um sentido, então são no máximo $2m + 1 = 40\,001$, contando o inicial $(0, 1)$, em que $0$ é uma cidade falsa. Todos os passos custam $1$, e uma BFS nesse novo grafo dá o menor caminho. Paramos na primeira vez em que $v = n$.

!!! exemplo "Exemplo: o terceiro caso oficial"

    As trincas proibidas são $(1, 2, 3)$ e $(1, 3, 4)$.

    <figure class="figura" markdown="span">
    ![Grafo com as estradas 1–2, 2–3, 3–4 e 1–3. As setas numeradas mostram o caminho 1, 3, 2, 3, 4.](../../assets/figuras/editoriais/problemas/cf-59e.svg){ .diagrama }
    </figure>

    Chegar a $3$ vindo de $1$ é rápido, mas dali não se pode ir para $4$. A saída é ir até $2$ e voltar: o caminho $1, 3, 2, 3, 4$ usa $4$ estradas e visita a cidade $3$ duas vezes. Os estados $(1, 3)$ e $(2, 3)$ são diferentes, e por isso a BFS permite as duas visitas.

**Verificar as trincas rápido.** Ordenamos as trincas e usamos busca binária. Para fazer poucas buscas, testamos **antes** se $(v, w)$ já foi visitado. Assim, cada busca ou visita um estado novo ou encontra uma trinca proibida. Cada trinca é encontrada no máximo uma vez, então são no máximo $2m + k$ buscas.

**Reconstruir o caminho.** Para cada estado $(v, w)$, guardamos a cidade $u$ que veio antes. No fim, voltamos de $(u, n)$ até o começo e invertemos a lista.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sum \deg(v)^2 + (m + k) \log k}$

**Memória:** $\bigO{n^2 + k}$

</div>

A soma vem de testar, para cada estado $(u, v)$, todos os vizinhos de $v$. No pior caso, são cerca de $6 \cdot 10^7$ testes simples.

## Código

```cpp title="Shortest Path"
--8<-- "editoriais/problemas/cf-59e.cpp"
```

!!! cuidado "Erros comuns"

    -   Marcar cidades como visitadas, e não pares.

    -   Tratar a trinca como se valesse em qualquer ordem. $(a, b, c)$ proibida não proíbe $(a, c, b)$ nem $(c, b, a)$.

    -   Usar uma tabela $n \times n \times n$ para as trincas. Seriam $2{,}7 \cdot 10^{10}$ posições.

    -   Reconstruir o caminho guardando só o anterior de cada cidade. A mesma cidade pode aparecer duas vezes.

**No guia:** [Seção 7.2](../../07-grafos/bfs.md) (BFS).

**Testes:** os 3 casos oficiais, 500 grafos aleatórios com até 6 cidades contra uma busca por número de passos (70 eram impossíveis), conferindo também o caminho, e um caso com 3000 cidades e perto de $10^5$ trincas (0,10 s). Sem envio ao juiz.
