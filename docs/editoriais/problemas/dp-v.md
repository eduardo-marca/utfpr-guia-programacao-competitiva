---
title: "Subtree"
description: "Editorial em português de Subtree, do AtCoder Educational DP Contest, problema V."
problema: https://atcoder.jp/contests/dp/tasks/dp_v
---

# Subtree

<!-- editorial:problema -->

## Enunciado resumido

Dada uma árvore com $N$ vértices, pinte cada um de preto ou branco de modo que os pretos formem um pedaço conectado. Para cada vértice $v$, conte as pinturas em que $v$ é preto, módulo $M$.

**Limites:** $1 \le N \le 10^5$ e $2 \le M \le 10^9$. $M$ pode não ser primo. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Com a raiz obrigatoriamente preta, como contar as pinturas a partir dos filhos?

??? dica "Dica 2"

    Resolver com cada vértice como raiz custaria $N^2$. O que muda quando a raiz passa de um vértice para o vizinho?

??? dica "Dica 3"

    Para tirar um filho de um produto, você pensaria em dividir. Por que isso não funciona aqui? O que usar no lugar?

## Solução

**Uma raiz fixa.** Seja `baixo[v]` o número de pinturas da subárvore de $v$ em que $v$ é preto e os pretos estão conectados. Cada filho $u$ tem duas opções:

- $u$ é preto: `baixo[u]` formas;
- $u$ é branco: a subárvore dele inteira fica branca, senão os pretos se separam. Uma forma.

Os filhos são independentes, então:

$$\text{baixo}[v] = \prod_{u \text{ filho de } v} (\text{baixo}[u] + 1)$$

Isso resolve a raiz. Repetir para cada vértice custaria $N^2$.

**O lado do pai.** Para um vértice qualquer $v$, falta a parte da árvore que está fora da subárvore dele. Seja `cima[v]` o número de opções para essa parte, já com a opção de deixá-la toda branca. A resposta é

$$\text{baixo}[v] \cdot \text{cima}[v]$$

Na raiz, `cima` vale 1. Para um filho $u$ de $v$, a parte de cima é formada por $v$, pelo que está acima de $v$ e pelos **irmãos** de $u$:

$$\text{cima}[u] = 1 + \text{cima}[v] \cdot \prod_{w \ne u} (\text{baixo}[w] + 1)$$

O 1 é o caso em que $v$ é branco.

<figure class="figura" markdown="span">
![Para calcular cima[u], multiplicam-se cima[v] e os fatores baixo + 1 dos irmãos a e b, sem o de u.](../../assets/figuras/editoriais/problemas/dp-v.svg){ .diagrama }
</figure>

**O produto sem um dos filhos.** Dividir o produto total pelo fator de $u$ não funciona: $M$ pode não ser primo, e o fator pode até ser 0 módulo $M$. Use produtos acumulados nos dois sentidos. Para o filho na posição $i$, o produto dos outros é (os que vêm antes) vezes (os que vêm depois). Calcular as duas listas custa o número de filhos.

!!! exemplo "Exemplo: o caminho 1 – 2 – 3, com raiz em 1"

    | Vértice | `baixo` | `cima` | Resposta |
    |---:|---:|---|---:|
    | 1 | $2 + 1 = 3$ | 1 | 3 |
    | 2 | $1 + 1 = 2$ | $1 + 1 = 2$ | 4 |
    | 3 | 1 | $1 + 2 = 3$ | 3 |

    Para o vértice 2, as 4 pinturas têm os pretos em {2}, {1, 2}, {2, 3} ou {1, 2, 3}.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

O código percorre os vértices em uma ordem calculada antes, sem recursão. Em um caminho com $10^5$ vértices, a recursão teria $10^5$ níveis.

## Código

```cpp title="Subtree"
--8<-- "editoriais/problemas/dp-v.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular o inverso modular do fator. Ele pode não existir.

    -   Percorrer todos os irmãos para cada filho. Em uma estrela, isso custa $N^2$.

    -   Esquecer o $+1$ em `cima`, que representa o pai branco.

**No guia:** [Seção 8.7](../../08-arvores/rerooting.md) (*rerooting*).

**Testes:** os 4 casos oficiais, 300 árvores aleatórias contra todas as pinturas, com módulos primos e não primos, e três casos com $N = 10^5$ (0,04 s). Sem envio ao juiz.
