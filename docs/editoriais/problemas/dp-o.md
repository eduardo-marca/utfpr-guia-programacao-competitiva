---
title: "Matching"
description: "Editorial em português de Matching, do AtCoder Educational DP Contest, problema O."
problema: https://atcoder.jp/contests/dp/tasks/dp_o
---

# Matching

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ homens e $N$ mulheres, e uma tabela diz quais pares são compatíveis. De quantas maneiras é possível formar $N$ pares compatíveis, com cada pessoa em exatamente um? Responda com o resto da divisão por $10^9 + 7$.

**Limites:** $1 \le N \le 21$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Forme os pares na ordem dos homens: 1, 2, 3, ... O que é preciso lembrar quando chega a vez do próximo?

??? dica "Dica 2"

    Importa **quais** mulheres já têm par, mas importa com quem?

??? dica "Dica 3"

    Represente o conjunto de mulheres com par como um número de $N$ bits.

## Solução

**Por que testar todas as formas falha.** São $21! \approx 5 \cdot 10^{19}$ distribuições.

**O que lembrar.** Atenda os homens em ordem. Depois de alguns, só importa o **conjunto** $s$ de mulheres que já têm par. Quem está com quem não muda as opções dos próximos. E o número de homens atendidos é o tamanho de $s$. São $2^{21} \approx 2$ milhões de conjuntos.

**A transição.** Seja $jeitos(s)$ o número de maneiras de dar as mulheres de $s$ aos $|s|$ primeiros homens. O último deles, o de número $|s|$, ficou com alguma mulher $j$ de $s$ compatível com ele:

$$
jeitos(s) = \sum_{\substack{j \in s \\ j \text{ compatível}}} jeitos(s \setminus \{j\}), \qquad jeitos(\emptyset) = 1.
$$

!!! exemplo "Exemplo: o primeiro caso oficial"

    O homem 1 aceita as mulheres 2 e 3. O homem 2 aceita 1 e 3. O homem 3 aceita todas.

    | $s$ | Último homem | Conta | $jeitos$ |
    |---|---:|---|---:|
    | $\{1\}$ | 1 | nenhuma compatível | 0 |
    | $\{2\}$ | 1 | fica com a 2 | 1 |
    | $\{3\}$ | 1 | fica com a 3 | 1 |
    | $\{1, 2\}$ | 2 | com a 1: $jeitos(\{2\})$ | 1 |
    | $\{1, 3\}$ | 2 | com a 1: $jeitos(\{3\})$; com a 3: $jeitos(\{1\})$ | $1 + 0 = 1$ |
    | $\{2, 3\}$ | 2 | com a 3: $jeitos(\{2\})$ | 1 |
    | $\{1, 2, 3\}$ | 3 | $1 + 1 + 1$ | 3 |

**Ordem.** Tirar um elemento de $s$ dá um número menor. Percorrendo $s$ em ordem crescente, tudo de que precisamos já está pronto.

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^N \cdot N}$

**Memória:** $\bigO{2^N}$

</div>

São $4{,}4 \cdot 10^7$ passos. Guardar as compatibilidades de cada homem em bits deixa o teste rápido.

## Código

```cpp title="Matching"
--8<-- "editoriais/problemas/dp-o.cpp"
```

!!! cuidado "Erros comuns"

    -   Guardar também o homem no estado. São 21 vezes mais memória, e ele já é dado pelo tamanho de $s$.

    -   Trocar o último homem: com índices a partir de 0, é $|s| - 1$.

    -   Usar um algoritmo de emparelhamento. Ele acha **um** emparelhamento, e o pedido é contar todos.

**No guia:** [Seção 6.5](../../06-programacao-dinamica/bitmask.md#designação) (DP com máscaras de bits: designação).

**Testes:** os 4 casos oficiais, 300 tabelas aleatórias com $N \le 6$ contra todas as distribuições e a tabela completa com $N = 21$, cuja resposta é $21!$ (0,28 s). Sem envio ao juiz.
