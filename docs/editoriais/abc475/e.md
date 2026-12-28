---
title: "Quiz Competition: Qualifiers"
description: "Editorial em português de Quiz Competition: Qualifiers, do AtCoder Beginner Contest 475."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Quiz Competition: Qualifiers

<!-- editorial:abc475/e -->

## Enunciado resumido

$N$ participantes responderam a $K$ questões de duas alternativas, `o` ou `x`. A resposta do participante $i$ à questão $j$ é o caractere $j$ de $S_i$, e o gabarito é a string $T$. No máximo $M$ pessoas se classificam. No começo, todos estão *indefinidos*. Para cada questão $k = 1, \ldots, K$, nessa ordem:

-   se os já classificados mais os indefinidos que acertaram a questão $k$ são no máximo $M$, esses indefinidos se classificam;

-   senão, os indefinidos que *erraram* a questão $k$ são eliminados.

Quem continua indefinido no fim é eliminado.

São $Q$ consultas $(i, j)$. Cada uma troca a resposta do participante $i$ à questão $j$, de `o` para `x` ou o contrário, e pergunta se **esse participante** se classifica. As trocas são permanentes.

**Limites:** $1 \le M \le N \le 3 \cdot 10^4$; $1 \le K \le 200$; $1 \le Q \le 5 \cdot 10^4$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Depois de cada questão, o que os indefinidos que sobraram têm em comum?

??? dica "Dica 2"

    Troque as respostas por acertos e erros. Os indefinidos são todos os participantes com um certo prefixo. Que estrutura conta strings por prefixo?

??? dica "Dica 3"

    A consulta é só sobre o participante $i$. Enquanto ele está indefinido, você já sabe qual é o prefixo.

## Solução

**Observação 1: os indefinidos têm o mesmo prefixo.** Troque cada resposta por $1$ (acertou) ou $0$ (errou). Em cada questão, um destes dois casos acontece:

-   quem acertou se classifica, e continuam indefinidos só os que *erraram*;

-   quem errou é eliminado, e continuam indefinidos só os que *acertaram*.

Nos dois casos, os que sobram têm o mesmo valor na questão $k$. Depois de $k$ questões, portanto, os indefinidos são exatamente os participantes com um certo prefixo de $k$ acertos e erros.

**Observação 2: uma *trie* conta prefixos.** Guardamos as strings de $0$ e $1$ em uma *trie*, e cada nó tem a quantidade de participantes que passam por ele. Se os indefinidos são os do nó $v$, os que acertam a próxima questão são os do filho $1$ de $v$.

**Observação 3: basta seguir o participante $i$.** Enquanto $i$ está indefinido, o nó dos indefinidos está no caminho dele. Descemos por esse caminho com o número de vagas restantes, que começa em $M$. Em cada questão, seja $c$ a contagem do filho $1$:

-   se $c \le \mathit{vagas}$ e $i$ acertou, ele se classifica; se errou, as vagas diminuem em $c$ e descemos para o filho $0$;

-   se $c > \mathit{vagas}$ e $i$ errou, ele é eliminado; se acertou, descemos para o filho $1$.

**Atualização.** Para trocar uma resposta, subtraímos $1$ em todos os nós do caminho antigo, mudamos o caractere e somamos $1$ no caminho novo, criando os nós que faltam. Cada consulta faz, então, três descidas de até $K$ passos, ou $3 \cdot 10^7$ passos ao todo.

**Por que a ideia ingênua falha.** Simular a regra inteira a cada consulta custa até $N \cdot K = 6 \cdot 10^6$ passos, e $Q$ consultas chegam a $3 \cdot 10^{11}$. Só uma string muda de cada vez, e a *trie* aproveita isso.

!!! exemplo "Exemplo: terceira consulta do primeiro exemplo"

    $M = 3$ e $T =$`oxo`. Depois das três trocas, os acertos dos participantes $1$ a $5$ são $110$, $110$, $011$, $100$ e $101$. Em cada nó está a contagem, e o caminho do participante $4$ está em destaque:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc475/e-1.svg){ .diagrama }
    </figure>

    | questão | vagas | $c$ | o que acontece |
    |---|---|---|---|
    | 1 | 3 | 4 | $4 > 3$: quem errou sai; o participante 4 acertou e continua |
    | 2 | 3 | 2 | $2 \le 3$: os participantes 1 e 2 passam; o 4 errou e continua |
    | 3 | 1 | 1 | $1 \le 1$: o participante 5 passa; o 4 errou e continua |

    As questões acabam com o participante $4$ indefinido: a resposta é `No`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) K}$

**Memória:** $\bigO{(N + Q) K}$

</div>

São até $1{,}6 \cdot 10^7$ nós de $12$ bytes, ou $192$ MB. O limite é de $1024$ MiB.

## Código

```cpp title="Quiz Competition: Qualifiers"
--8<-- "editoriais/abc475/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Reservar nós só para as $N$ strings iniciais. Cada consulta pode criar até $K$ nós novos.

    -   Eliminar quem errou quando ninguém acertou. Com $c = 0$, vale $c \le \mathit{vagas}$, e todos continuam indefinidos.

    -   Tratar `o` como acerto. Quem decide é o gabarito: se $T_j$ é `x`, acerta quem respondeu `x`.

    -   Responder antes de aplicar a troca. A pergunta é sobre a situação já atualizada.

**No guia:** [Seção 14.5](../../14-strings/trie.md).

**Testes:** os 3 exemplos oficiais, 20000 casos aleatórios com $N \le 8$ e $K \le 5$ contra a simulação literal da regra, e um caso com $N$, $K$ e $Q$ máximos e resposta conhecida. Com strings aleatórias desse tamanho, o tempo ficou perto de $0{,}4$ s. Sem envio ao juiz.
