---
title: "Cheese"
description: "Editorial em português de Cheese, do AtCoder Beginner Contest 229, problema C."
problema: https://atcoder.jp/contests/abc229/tasks/abc229_c
---

# Cheese

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ tipos de queijo. O tipo $i$ tem $B_i$ gramas, e cada grama vale $A_i$ pontos de sabor. Você pode usar no máximo $W$ gramas ao todo, somando os tipos que quiser. Qual é o maior sabor total?

**Limites:** $1 \le N \le 3 \cdot 10^5$, $1 \le W \le 3 \cdot 10^8$, $1 \le A_i \le 10^9$ e $1 \le B_i \le 1000$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Imagine que você vai colocar um grama por vez. Qual queijo escolhe para o primeiro grama?

??? dica "Dica 2"

    O segundo grama segue a mesma regra. Quando você muda de queijo?

??? dica "Dica 3"

    Não é preciso repetir o processo $W$ vezes. Quantos gramas do melhor queijo dá para colocar de uma vez?

## Solução

**Por que testar combinações falha.** Cada tipo pode entrar com qualquer quantidade de $0$ a $B_i$. A quantidade de combinações é enorme.

**Um grama por vez.** Cada grama ocupa o mesmo espaço, e a única diferença é o sabor. Então o melhor é usar sempre o queijo **mais saboroso por grama** que ainda não acabou. Ordenamos os queijos do maior $A_i$ para o menor e usamos de cada um o máximo que couber: `min(b, w)`.

**Por que é o melhor.** Suponha uma solução em que sobrou um grama de um queijo de sabor $x$, mas foi usado um grama de sabor $y < x$. Trocar esse grama pelo outro mantém o peso e aumenta o total em $x - y$. Logo, essa solução não era a melhor. Também nunca vale a pena deixar espaço sobrando enquanto há queijo, porque todo sabor é positivo. A única solução que não dá para melhorar assim é a do algoritmo, a menos de empates. Essa ideia se chama **argumento de troca**.

!!! exemplo "Exemplo: o primeiro caso oficial"

    São $W = 5$ gramas e três queijos: sabor $3$ com $1$ grama, sabor $4$ com $2$ gramas e sabor $2$ com $3$ gramas.

    <figure class="figura" markdown="span">
    ![Cinco gramas: dois do queijo de sabor 4, um do de sabor 3 e dois do de sabor 2. O total é 15.](../../assets/figuras/editoriais/problemas/abc229-c.svg){ .diagrama }
    </figure>

    | Queijo | Tem | Cabe | Usa | Total |
    |---|---|---|---|---|
    | sabor 4 | 2 g | 5 g | 2 g | 8 |
    | sabor 3 | 1 g | 3 g | 1 g | 11 |
    | sabor 2 | 3 g | 2 g | 2 g | 15 |

    O último queijo entra só em parte.

**Quando este guloso não serve.** Este problema é a **mochila fracionária**: dá para usar uma parte de cada item. Se cada item só pudesse entrar inteiro, a escolha gulosa poderia errar. Com $W = 4$, um item de $3$ gramas com sabor $5$ por grama e dois itens de $2$ gramas com sabor $4$ por grama, o guloso pega o primeiro e soma $15$, mas os outros dois juntos somam $16$. Esse outro problema se resolve com programação dinâmica.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Cheese"
--8<-- "editoriais/problemas/abc229-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int` no total. Ele chega a $3 \cdot 10^{17}$.

    -   Ordenar pelo sabor total $A_i \cdot B_i$, ou pela quantidade $B_i$. O que importa é o sabor por grama.

    -   Supor que sempre há queijo para completar $W$ gramas. No segundo caso oficial, sobra espaço.

    -   Pegar o queijo só quando ele cabe inteiro.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md) (algoritmos gulosos) e [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md) (ordenação).

**Testes:** os 3 casos oficiais, 400 casos aleatórios contra todas as combinações de quantidades e um caso com $N = 3 \cdot 10^5$ e a maior resposta possível (0,04 s). Sem envio ao juiz.
