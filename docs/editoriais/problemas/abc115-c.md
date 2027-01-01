---
title: "Christmas Eve"
description: "Editorial em português de Christmas Eve, do AtCoder Beginner Contest 115, problema C."
problema: https://atcoder.jp/contests/abc115/tasks/abc115_c
---

# Christmas Eve

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ árvores com alturas $h_i$. Escolha exatamente $K$ delas para que a diferença entre a mais alta e a mais baixa escolhida seja a menor possível. Imprima essa diferença.

**Limites:** $2 \le K < N \le 10^5$ e $1 \le h_i \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se você já decidiu qual é a mais baixa do grupo, quais são as melhores para completar?

??? dica "Dica 2"

    Com as alturas em ordem, como são os grupos que vale a pena testar?

## Solução

**Por que testar grupos falha.** A quantidade de grupos de $K$ árvores é enorme. Mas a diferença só depende da mais alta e da mais baixa.

**Ordenar.** Escolhida a árvore mais baixa do grupo, as outras $K - 1$ devem ser as mais baixas possíveis entre as que vêm depois dela na ordem. Qualquer outra escolha deixa a mais alta igual ou maior. Então o melhor grupo é formado por $K$ árvores **seguidas** na ordem das alturas.

Sobram $N - K + 1$ grupos. Para o que começa na posição $i$, a mais baixa é $h_i$ e a mais alta é $h_{i+K-1}$. A diferença sai em uma conta.

<figure class="figura" markdown="span">
![Alturas 10, 11, 12, 14 e 15 em uma reta. O grupo 10, 11, 12 tem diferença 2.](../../assets/figuras/editoriais/problemas/abc115-c.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: o primeiro caso oficial, com $K = 3$"

    Em ordem: $10, 11, 12, 14, 15$.

    | Grupo | Diferença |
    |---|---:|
    | 10, 11, 12 | **2** |
    | 11, 12, 14 | 3 |
    | 12, 14, 15 | 3 |

    A resposta é 2.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Christmas Eve"
--8<-- "editoriais/problemas/abc115-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `h[i + k]` no lugar de `h[i + k - 1]`. O grupo teria $K + 1$ árvores.

    -   Parar o laço cedo demais e não testar o último grupo.

    -   Começar o mínimo com um valor pequeno, como 1000. A diferença pode chegar perto de $10^9$.

**No guia:** [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md) (ordenação e aplicações).

**Testes:** os 2 casos oficiais, 300 casos aleatórios contra todos os grupos possíveis e dois casos com $N = 10^5$ (0,01 s). Sem envio ao juiz.
