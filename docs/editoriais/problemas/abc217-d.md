---
title: "Cutting Woods"
description: "Editorial em português de Cutting Woods, do AtCoder Beginner Contest 217, problema D."
problema: https://atcoder.jp/contests/abc217/tasks/abc217_d
---

# Cutting Woods

<!-- editorial:problema -->

## Enunciado resumido

Uma madeira de $L$ metros tem uma marca em cada metro. Cada consulta corta a madeira em uma marca $x$ ou pergunta o comprimento do pedaço que contém a marca $x$. Nenhuma consulta usa uma marca já cortada.

**Limites:** $1 \le L \le 10^9$, $1 \le Q \le 2 \cdot 10^5$ e $1 \le x_i \le L - 1$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que define o pedaço que contém a marca $x$?

??? dica "Dica 2"

    Guardando os cortes em ordem, como achar o vizinho de cada lado de $x$?

??? dica "Dica 3"

    Como tratar o pedaço da ponta, que não tem corte de um dos lados?

## Solução

**O pedaço está entre dois cortes.** O comprimento é a distância entre o corte mais próximo à direita de $x$ e o mais próximo à esquerda.

**Por que um vetor não serve.** Procurar os vizinhos em uma lista sem ordem custa o número de cortes, e seriam até $10^{10}$ passos. Em um vetor ordenado, a busca é rápida, mas inserir no meio empurra os outros.

**O `set`.** Ele guarda os cortes sempre em ordem, com inserção e busca em $\log Q$:

- `lower_bound(x)` aponta para o primeiro corte maior ou igual a $x$. É o vizinho da direita, já que $x$ nunca foi cortado;
- o elemento anterior, obtido com `prev`, é o vizinho da esquerda.

**As pontas.** Comece com 0 e $L$ dentro do `set`. Assim toda marca tem um vizinho de cada lado, e não há caso especial.

<figure class="figura" markdown="span">
![Madeira de 0 a 100 com cortes em 31, 53 e 59. A marca 58 está no pedaço entre 53 e 59, de comprimento 6.](../../assets/figuras/editoriais/problemas/abc217-d.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: o começo do terceiro caso oficial, com $L = 100$"

    | Consulta | Cortes | Vizinhos de $x$ | Saída |
    |---|---|---|---:|
    | corta 31 | 0, 31, 100 | | |
    | mede 41 | 0, 31, 100 | 31 e 100 | 69 |
    | corta 59 | 0, 31, 59, 100 | | |
    | mede 26 | 0, 31, 59, 100 | 0 e 31 | 31 |
    | corta 53 | 0, 31, 53, 59, 100 | | |
    | mede 58 | 0, 31, 53, 59, 100 | 53 e 59 | 6 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{Q \log Q}$

**Memória:** $\bigO{Q}$

</div>

## Código

```cpp title="Cutting Woods"
--8<-- "editoriais/problemas/abc217-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `lower_bound(cortes.begin(), cortes.end(), x)` em vez de `cortes.lower_bound(x)`. A versão geral anda de um em um no `set` e dá TLE.

    -   Não colocar 0 e $L$ e acessar um vizinho que não existe.

    -   Criar um vetor com $L$ posições. Com $L = 10^9$, seriam gigabytes.

**No guia:** [Seção 2.6](../../02-cpp-e-stl/associativos.md) (contêineres associativos).

**Testes:** os 3 casos oficiais, 300 sequências aleatórias contra a busca direta e um caso com $Q = 2 \cdot 10^5$ (0,07 s). Sem envio ao juiz.
