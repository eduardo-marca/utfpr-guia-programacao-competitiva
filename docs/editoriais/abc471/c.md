---
title: "Cookies and Greedy Takahashi"
description: "Editorial em português de Cookies and Greedy Takahashi, do AtCoder Beginner Contest 471."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Cookies and Greedy Takahashi

<!-- editorial:abc471/c -->

## Enunciado resumido

Há $N$ cookies em pontos distintos de uma reta, nas coordenadas $A_1, \ldots, A_N$. Uma pessoa parte da coordenada $0$ e repete: vai até o cookie mais próximo e o recolhe. No empate, ela escolhe o de menor coordenada. Qual é a distância total percorrida até recolher todos?

**Limites:** $1 \le N \le 3 \cdot 10^5$; $-10^9 \le A_i \le 10^9$; $A_i \ne 0$; os $A_i$ são distintos e não vêm ordenados.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O caminho está todo determinado: não há nada a otimizar. O desafio é achar depressa o cookie mais próximo.

??? dica "Dica 2"

    Depois de alguns passos, que forma tem a região sem cookies? Quantos candidatos a mais próximo existem?

## Solução

**A simulação direta.** Procurar o mais próximo em toda a lista custa $\bigO{N}$ por passo. São $\bigO{N^2}$ no total, cerca de $4{,}5 \cdot 10^{10}$ comparações. É lento demais.

**Só há dois candidatos.** Ordene as coordenadas. O cookie mais próximo é sempre o primeiro que resta à esquerda ou o primeiro que resta à direita, porque os outros ficam atrás de um deles. Além disso, ninguém passa por um cookie sem recolhê-lo: se houvesse um no caminho, ele estaria mais perto que o destino. Então os cookies recolhidos formam um intervalo contíguo da lista ordenada, e a pessoa está sempre em uma das pontas dele.

**Dois ponteiros.** Guardamos `esq`, o índice do próximo cookie à esquerda, e `dir`, o do próximo à direita. No começo, `dir` aponta para a primeira coordenada positiva e `esq` para a posição anterior. A cada passo comparamos as duas distâncias, andamos para o lado mais próximo e avançamos aquele ponteiro. No empate vamos para a esquerda, onde a coordenada é menor. Se um lado acabou, só resta o outro.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Ordenadas, as coordenadas são $-11, -4, -1, 2$:

    | posição | à esquerda | à direita | destino | total |
    |---|---|---|---|---|
    | $0$ | $-1$ (distância $1$) | $2$ (distância $2$) | $-1$ | 1 |
    | $-1$ | $-4$ (distância $3$) | $2$ (distância $3$) | $-4$ | 4 |
    | $-4$ | $-11$ (distância $7$) | $2$ (distância $6$) | $2$ | 10 |
    | $2$ | $-11$ (distância $13$) | — | $-11$ | 23 |

    No segundo passo há empate, e vale a menor coordenada. A resposta é $23$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

A ordenação domina o tempo. A simulação faz $N$ passos de custo constante.

## Código

```cpp title="Cookies and Greedy Takahashi"
--8<-- "editoriais/abc471/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int`. Uma única travessia de $-10^9$ a $10^9$ mede $2 \cdot 10^9$, quase o limite do tipo. Com cookies só nesses dois pontos, o total é $3 \cdot 10^9$ e estoura.

    -   Tratar o empate com `<` no lugar de `<=`, o que levaria à direita.

    -   Acessar `a[esq]` ou `a[dir]` depois que um dos lados acabou.

    -   Tentar minimizar o total. A regra do movimento é fixa, mesmo quando outro caminho seria mais curto.

**No guia:** [Seção 3.4](../../03-tecnicas-fundamentais/dois-ponteiros.md) e [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md).

**Testes:** os 2 exemplos oficiais, $10\,000$ casos aleatórios com $N \le 9$ contra a busca em toda a lista e 2 casos com $N = 3 \cdot 10^5$. Sem envio ao juiz.
