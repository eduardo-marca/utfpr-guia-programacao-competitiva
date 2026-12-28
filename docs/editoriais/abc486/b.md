---
title: "Player Substitution"
description: "Editorial em português de Player Substitution, do AtCoder Beginner Contest 486."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Player Substitution

<!-- editorial:abc486/b -->

## Enunciado resumido

Uma partida começa com $N$ jogadores em campo, de camisas $A_1, \dots, A_N$, todas diferentes. Acontecem $M$ substituições, em ordem: na $i$-ésima, sai a camisa $X_i$, que está em campo, e entra a camisa $Y_i$, que não está. Imprima, em ordem crescente, as camisas em campo no fim da partida.

**Limites:** $1 \le N, M \le 100$; todas as camisas vão de $1$ a $100$. Quem saiu pode voltar.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A única informação que importa é quais camisas estão em campo agora.

??? dica "Dica 2"

    Que estrutura permite inserir, remover e percorrer em ordem crescente?

## Solução

Basta simular. Guardamos as camisas em campo em um `set`, e cada substituição vira um `erase` e um `insert`. O `set` já mantém os elementos em ordem crescente, então a saída é só percorrê-lo.

Como as camisas vão só até $100$, um vetor `bool em_campo[101]` faz o mesmo papel, sem nenhuma estrutura: ligamos e desligamos posições e, no fim, imprimimos os índices ligados.

**Um atalho que falha.** Pode parecer que basta apagar todos os $X_i$ e inserir todos os $Y_i$ no final, sem olhar a ordem. No segundo exemplo, a camisa $1$ sai, volta, sai e volta. Ela aparece tanto entre os que saíram quanto entre os que entraram, e só a ordem diz onde ela terminou.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    | Momento | Sai / entra | Em campo |
    |---|---|---|
    | Início | — | $\{1, 3, 4\}$ |
    | 1ª substituição | $3 / 2$ | $\{1, 2, 4\}$ |
    | 2ª substituição | $2 / 5$ | $\{1, 4, 5\}$ |
    | 3ª substituição | $1 / 8$ | $\{4, 5, 8\}$ |

    O jogador $2$ entra e logo depois sai: a segunda substituição mexe em quem veio da primeira.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + M) \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Player Substitution"
--8<-- "editoriais/abc486/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Procurar $X_i$ só entre os jogadores iniciais. Ele pode ter entrado em uma substituição anterior.

    -   Guardar as camisas em um vetor e esquecer de ordenar no fim.

**No guia:** [Seção 2.5](../../02-cpp-e-stl/associativos.md), sobre o `set` e os outros contêineres associativos.

**Testes:** os 2 exemplos oficiais e 3000 partidas aleatórias, contra uma simulação que troca as camisas em um vetor. Sem envio ao juiz.
