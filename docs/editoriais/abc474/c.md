---
title: "Remove and Append"
description: "Editorial em português de Remove and Append, do AtCoder Beginner Contest 474."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Remove and Append

<!-- editorial:abc474/c -->

## Enunciado resumido

É dada uma permutação $P$ de $1, \ldots, N$. Em cada uma das $Q$ operações, o elemento de valor $a_q$ sai de onde está e vai para o fim de $P$. Imprima $P$ depois de todas as operações.

**Limites:** $1 \le N, Q \le 2 \cdot 10^5$; $1 \le a_q \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Depois da última operação, qual é o último elemento de $P$? E o penúltimo?

??? dica "Dica 2"

    Se um valor é movido várias vezes, quais dessas operações afetam o resultado final?

??? dica "Dica 3"

    Em que ordem ficam os elementos que nunca foram movidos?

## Solução

**Por que a ideia ingênua falha.** Apagar de um `vector` e inserir no fim custa $\bigO{N}$ por operação, porque os elementos seguintes precisam andar uma casa. No total, são cerca de $4 \cdot 10^{10}$ passos.

**Observação 1: só a última operação de cada valor importa.** Se um valor é movido duas vezes, a segunda o tira de onde a primeira o colocou. A primeira não deixa rastro na ordem dos outros elementos.

**Observação 2: o fim de $P$ é conhecido.** O último elemento é $a_Q$. Antes dele vem o valor diferente movido mais recentemente, e assim por diante. Os que nunca foram movidos ficam no começo, na ordem original.

**Algoritmo.** Montamos a resposta do fim para o começo. Percorremos as operações da última para a primeira e colocamos cada valor na resposta, se ele ainda não estiver lá. Depois percorremos $P$ do fim para o começo e fazemos o mesmo com o que sobrou. No fim, invertemos a lista.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $P = (2, 4, 3, 1)$ e as operações $3$ e $2$, a leitura de trás para frente é:

    | **Origem** | **Valor** | **Ação** | **Lista** |
    |---|---|---|---|
    | operação 2 | 2 | entra | 2 |
    | operação 1 | 3 | entra | 2, 3 |
    | $P_4$ | 1 | entra | 2, 3, 1 |
    | $P_3$ | 3 | já está | 2, 3, 1 |
    | $P_2$ | 4 | entra | 2, 3, 1, 4 |
    | $P_1$ | 2 | já está | 2, 3, 1, 4 |

    Invertendo a lista, a resposta é $(4, 1, 3, 2)$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q}$

**Memória:** $\bigO{N + Q}$

</div>

## Código

```cpp title="Remove and Append"
--8<-- "editoriais/abc474/c.cpp"
```

**Outra solução.** Uma lista ligada, com um vetor que guarda onde está cada valor, faz cada operação em $\bigO{1}$. É a simulação direta, sem a parte lenta. Em C++, `list` e um vetor de iteradores resolvem.

!!! cuidado "Erros comuns"

    -   Confundir valor com posição. A operação move o elemento de *valor* $a_q$, e não o que está na posição $a_q$.

    -   Esquecer de inverter a lista no fim.

    -   Percorrer $P$ do começo para o fim na segunda parte. Como a lista será invertida, os elementos parados sairiam na ordem trocada.

**No guia:** [Seção 16.2](../../16-topicos-adicionais/offline.md), que inclui processar de trás para frente, e [Seção 2.3](../../02-cpp-e-stl/sequenciais.md), sobre `vector` e `list`.

**Testes:** os 3 exemplos oficiais, 20 000 casos aleatórios com $N \le 8$ e $Q \le 12$ contra a simulação direta e um caso com $N = Q = 2 \cdot 10^5$. Sem envio ao juiz.
