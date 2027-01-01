---
title: "Yet Another Sigma Problem"
description: "Editorial em português de Yet Another Sigma Problem, do AtCoder Beginner Contest 353, problema E."
problema: https://atcoder.jp/contests/abc353/tasks/abc353_e
---

# Yet Another Sigma Problem

<!-- editorial:problema -->

## Enunciado resumido

São dadas $N$ palavras. Para cada par, calcule o tamanho do maior começo em comum. Imprima a soma de todos os pares.

**Limites:** $2 \le N \le 3 \cdot 10^5$, com no máximo $3 \cdot 10^5$ letras ao todo. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos pares existem?

??? dica "Dica 2"

    Em vez de olhar pares, olhe um começo, como `ab`. Quantos pontos ele contribui para a soma?

??? dica "Dica 3"

    Que estrutura junta as palavras pelos começos em comum?

## Solução

**Por que comparar pares falha.** Com $N = 3 \cdot 10^5$, são $4{,}5 \cdot 10^{10}$ pares.

**Trocar a ordem da conta.** Se duas palavras têm um começo em comum de 3 letras, elas compartilham 3 começos: o de 1, o de 2 e o de 3 letras. Então a soma pedida é o total, entre todos os começos possíveis, de **pares de palavras que têm aquele começo**.

Se $k$ palavras têm certo começo, ele contribui com $\frac{k(k-1)}{2}$.

**A trie.** Cada nó de uma *trie* representa um começo. Insira as palavras uma por uma e guarde em cada nó quantas já passaram por ele. Ao chegar a um nó com uma palavra nova, ela forma par com cada uma das que passaram ali antes. Some essa quantidade e depois aumente o contador.

Isso dá $0 + 1 + \dots + (k - 1) = \frac{k(k-1)}{2}$ por nó, sem precisar de uma segunda passada.

<figure class="figura" markdown="span">
![Trie com as palavras ab, abc e arc. Pelo nó a passam 3 palavras, pelo nó ab passam 2 e pelos outros passa 1.](../../assets/figuras/editoriais/problemas/abc353-e.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: `ab`, `abc` e `arc`"

    | Começo | Palavras | Pares |
    |---|---:|---:|
    | `a` | 3 | 3 |
    | `ab` | 2 | 1 |
    | `abc` | 1 | 0 |
    | `ar` | 1 | 0 |
    | `arc` | 1 | 0 |

    A soma é 4.

<div class="complexidade" markdown>

**Tempo:** $\bigO{L}$

**Memória:** $\bigO{26 \cdot L}$

</div>

$L$ é o total de letras, no máximo $3 \cdot 10^5$. Ordenar as palavras e contar blocos de começos iguais também resolve.

## Código

```cpp title="Yet Another Sigma Problem"
--8<-- "editoriais/problemas/abc353-e.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int` na soma. Com palavras iguais de uma letra, ela passa de $4 \cdot 10^{10}$.

    -   Contar a raiz. O começo vazio não soma nada.

    -   Aumentar o contador antes de somar. A palavra formaria par com ela mesma.

**No guia:** [Seção 14.5](../../14-strings/trie.md) (trie).

**Testes:** os 2 casos oficiais, 300 listas aleatórias contra a comparação de todos os pares e três casos com cerca de $3 \cdot 10^5$ letras (0,04 s). Sem envio ao juiz.
