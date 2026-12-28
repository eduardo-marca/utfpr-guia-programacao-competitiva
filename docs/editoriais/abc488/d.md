---
title: "Moving Rooms"
description: "Editorial em português de Moving Rooms, do AtCoder Beginner Contest 488."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Moving Rooms

<!-- editorial:abc488/d -->

## Enunciado resumido

Há $N$ salas e $N$ pessoas; no início, a pessoa $i$ está na sala $i$. Em cada operação, todos que estão na sala $i$ vão para a sala $P_i$, ao mesmo tempo para todo $i$. Conte os pares $x < y$ tais que as pessoas $x$ e $y$ ficam na mesma sala depois de algum número de operações.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le P_i \le N$. Os valores de $P$ podem se repetir.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se duas pessoas se encontram, o que acontece com elas daí em diante?

??? dica "Dica 2"

    Existe um momento a partir do qual ninguém mais se encontra pela primeira vez? Pense no que acontece quando todos já estão em ciclos.

??? dica "Dica 3"

    Se basta olhar um único momento bem distante, como chegar lá sem simular operação por operação?

## Solução

Desenhe uma seta de cada sala $i$ para $P_i$. Cada sala tem exatamente uma seta de saída: é um *grafo funcional*. Quem anda por ele percorre uma cauda e depois entra num ciclo, de onde não sai mais.

**Observação 1: quem se encontra não se separa.** Duas pessoas na mesma sala seguem a mesma seta, para sempre. Então “se encontram em algum momento” equivale a “estão juntas em todo momento suficientemente distante”.

**Observação 2: $N$ operações bastam.** Uma cauda tem no máximo $N - 1$ salas, porque o ciclo tem pelo menos uma. Depois de $N$ operações, todos estão em ciclos. Dentro dos ciclos, salas diferentes levam a salas diferentes, então quem ainda está separado continuará separado.

Juntando as duas: $x$ e $y$ se encontram **se, e somente se**, estão na mesma sala depois de $M$ operações, para qualquer $M \ge N$. Calculamos a sala final de cada pessoa e agrupamos: uma sala com $c$ pessoas contribui com $c(c-1)/2$ pares.

**Por que a ideia ingênua falha.** Simular $N$ operações para $N$ pessoas custa $\bigO{N^2}$, ou $4 \cdot 10^{10}$ passos. Em vez disso, dobramos o salto. Se $f_k(i)$ é a sala onde está a pessoa $i$ depois de $k$ operações, então

$$
f_{2k}(i) = f_k(f_k(i)).
$$

Começando de $f_1 = P$, chegamos a $k \ge N$ com $18$ duplicações, pois $2^{18} = 262144$. Como podemos passar de $N$ sem problema, não é preciso decompor $N$ em binário.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Para $P = (4, 5, 4, 1, 2, 3)$, há dois ciclos, $1 \leftrightarrow 4$ e $2 \leftrightarrow 5$, e a cauda $6 \to 3 \to 4$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc488/d-1.svg){ .diagrama }
    </figure>

    | Pessoa | 1 | 2 | 3 | 4 | 5 | 6 |
    |---|---|---|---|---|---|---|
    | Depois de 1 operação | 4 | 5 | 4 | 1 | 2 | 3 |
    | Depois de 2 operações | 1 | 2 | 1 | 4 | 5 | 4 |
    | Depois de 8 operações | 1 | 2 | 1 | 4 | 5 | 4 |

    No fim, a sala 1 tem as pessoas $\{1, 3\}$ e a sala 4 tem $\{4, 6\}$. As salas 2 e 5 têm uma pessoa cada. São $1 + 1 = 2$ pares. As pessoas 1 e 4 estão no mesmo ciclo, mas nunca se encontram: uma está sempre uma sala à frente da outra.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Moving Rooms"
--8<-- "editoriais/abc488/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar pares na mesma *componente* do grafo, com DSU. No exemplo, isso juntaria 1, 3, 4 e 6 e daria $6 + 1 = 7$ pares.

    -   Guardar a resposta em `int`: se todos se encontram, são quase $2 \cdot 10^{10}$ pares.

    -   Atualizar o vetor `salto` no próprio lugar. Os valores novos seriam lidos antes da hora; por isso o vetor auxiliar.

**No guia:** [Seção 7.11](../../07-grafos/funcionais.md), com a detecção de ciclos e o binary lifting.

**Testes:** os 3 exemplos oficiais, 5000 casos aleatórios com $N \le 12$ contra a simulação par a par e um caso com $N = 2 \cdot 10^5$. Sem envio ao juiz.
