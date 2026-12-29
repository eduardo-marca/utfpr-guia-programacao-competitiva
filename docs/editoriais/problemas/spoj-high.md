---
title: "Highways"
description: "Editorial em português de Highways, do SPOJ."
problema: https://www.spoj.com/problems/HIGH/
---

# Highways

<!-- editorial:problema -->

## Enunciado resumido

São dadas $n$ cidades e os pares que podem ser ligados por uma estrada. De quantas formas podemos escolher estradas de modo que exista **exatamente um** caminho entre cada par de cidades? Há cerca de $1000$ casos de teste.

**Limites:** $1 \le n \le 12$, e a resposta cabe em um inteiro de 64 bits. Tempo de 7 segundos e memória de 1536 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma rede com exatamente um caminho entre cada par tem um nome. Qual?

??? dica "Dica 2"

    A pergunta é: quantas árvores geradoras tem o grafo? Com 12 cidades, elas podem passar de $10^{10}$.

??? dica "Dica 3"

    Existe um teorema que transforma essa contagem em um determinante.

## Solução

**Reconhecer o problema.** Ter exatamente um caminho entre cada par quer dizer que a rede é conexa e não tem ciclos, isto é, uma **árvore geradora**. Queremos contar as árvores geradoras do grafo.

**Por que enumerar falha.** Com $12$ cidades e todas as $66$ ligações, há $12^{10} \approx 6 \cdot 10^{10}$ árvores.

**O teorema de Kirchhoff.** Monte a matriz laplaciana $L$: na diagonal, $L_{ii}$ é o número de ligações da cidade $i$; fora dela, $L_{ij}$ é $-1$ se $i$ e $j$ podem ser ligadas e $0$ se não podem. Apague uma linha e a coluna de mesmo número. O determinante do que sobra é o número de árvores geradoras. O guia tem uma ideia da prova.

**Calcular o determinante.** A eliminação de Gauss transforma a matriz em uma triangular. Somar a uma linha um múltiplo de outra não muda o determinante, e trocar duas linhas muda o sinal. No fim, o determinante é o produto da diagonal.

Usamos `long double` e arredondamos no fim. A resposta máxima tem $11$ algarismos, e o tipo guarda cerca de $18$. Se um grafo é desconexo, alguma coluna fica zerada, e a resposta é $0$.

!!! exemplo "Exemplo: o primeiro caso oficial"

    <figure class="figura" markdown="span">
    ![Grafo com quatro cidades e as ligações 1–2, 1–3, 2–3, 2–4 e 3–4.](../../assets/figuras/editoriais/problemas/spoj-high.svg){ .diagrama }
    </figure>

    Apagando a linha e a coluna da cidade $4$:

    $$
    \det \begin{pmatrix} 2 & -1 & -1 \\ -1 & 3 & -1 \\ -1 & -1 & 3 \end{pmatrix}
    = 2 \cdot 8 + 1 \cdot (-4) - 1 \cdot 4 = 8.
    $$

    Dá para conferir à mão. Uma árvore com $4$ cidades usa $3$ das $5$ ligações, e há $10$ jeitos de escolher $3$. Só dois formam um ciclo: os triângulos $1, 2, 3$ e $2, 3, 4$. Sobram $8$.

**Uma cidade só.** Com $n = 1$, a matriz que sobra é vazia, e o produto vazio vale $1$, que é a resposta pedida.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^3}$

**Memória:** $\bigO{n^2}$

</div>

A complexidade é por caso de teste.

## Código

```cpp title="Highways"
--8<-- "editoriais/problemas/spoj-high.cpp"
```

!!! cuidado "Erros comuns"

    -   Não apagar nenhuma linha. O determinante da laplaciana inteira é sempre $0$.

    -   Converter para inteiro sem arredondar. O valor $7{,}9999$ viraria $7$.

    -   Calcular módulo $10^9 + 7$. A resposta pode ser maior que isso.

    -   Imprimir como `int`. A resposta chega a $61\,917\,364\,224$.

**No guia:** [Seção 12.3](../../12-matrizes-e-polinomios/kirchhoff.md) (teorema de Kirchhoff) e [Seção 12.2](../../12-matrizes-e-polinomios/gauss.md) (eliminação gaussiana).

**Testes:** os 4 casos oficiais, 300 grafos com até 5 cidades contra a enumeração de todas as árvores, 400 grafos com até 12 cidades contra um determinante com frações exatas e $1000$ casos com o grafo completo de 12 cidades (0,03 s). Sem envio ao juiz.
