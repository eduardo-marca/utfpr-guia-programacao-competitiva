---
title: "Registration System"
description: "Editorial em português de Registration System, do Codeforces."
problema: https://codeforces.com/problemset/problem/4/C
---

# Registration System

<!-- editorial:problema -->

## Enunciado resumido

Um sistema recebe $n$ pedidos de cadastro, cada um com um nome. Se o nome está livre, ele é cadastrado e a resposta é `OK`. Se já existe, o sistema acrescenta ao nome o menor número $i \ge 1$ que forma um nome livre, cadastra esse novo nome e o mostra.

**Limites:** $1 \le n \le 10^5$, e cada nome tem até 32 letras minúsculas. Tempo de 5 segundos e memória de 64 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se o nome `ana` for pedido quatro vezes, quais são as respostas?

??? dica "Dica 2"

    É preciso testar $i = 1, 2, 3, \dots$ a cada pedido? O que basta lembrar sobre cada nome?

??? dica "Dica 3"

    Que estrutura do C++ guarda um número para cada texto?

## Solução

**Por que procurar o número a cada pedido falha.** Se o mesmo nome aparece $10^5$ vezes, testar $1, 2, 3, \dots$ desde o começo em cada pedido custa cerca de $5 \cdot 10^9$ passos.

**Basta contar.** Os pedidos têm só letras. Um nome com número, como `ana1`, nunca é pedido: só o sistema o cria, a partir de `ana`. Então os números de `ana` são usados em ordem, sem buracos. No primeiro pedido, a resposta é `OK`. No segundo, `ana1`. No terceiro, `ana2`. O número é a quantidade de pedidos **anteriores** com o mesmo nome.

Um `map<string, int>` guarda essa quantidade. Um nome que ainda não está no mapa começa com 0.

!!! exemplo "Exemplo: o primeiro caso oficial"

    | Pedido | Pedidos anteriores iguais | Resposta |
    |---|---:|---|
    | `abacaba` | 0 | `OK` |
    | `acaba` | 0 | `OK` |
    | `abacaba` | 1 | `abacaba1` |
    | `acab` | 0 | `OK` |

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

Cada operação do mapa compara textos de até 32 letras. Com `unordered_map`, o tempo médio de cada uma é constante.

## Código

```cpp title="Registration System"
--8<-- "editoriais/problemas/cf-4c.cpp"
```

!!! cuidado "Erros comuns"

    -   Procurar o nome em um vetor a cada pedido: são até $5 \cdot 10^9$ comparações de textos.

    -   Usar `vezes[nome]++` e depois ler o valor já aumentado. O número certo é o de antes.

    -   Imprimir com `endl`. Com $10^5$ linhas, isso deixa a saída lenta.

**No guia:** [Seção 2.6](../../02-cpp-e-stl/associativos.md) (contêineres associativos).

**Testes:** os casos oficiais, 300 casos aleatórios contra uma simulação que segue o enunciado ao pé da letra e dois casos com $n = 10^5$ nomes de 32 letras (0,08 s). Sem envio ao juiz.
