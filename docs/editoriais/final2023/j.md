---
title: "Journey of the Robber"
description: "Editorial em português de Journey of the Robber, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Journey of the Robber

<!-- editorial:final2023/j -->

## Enunciado resumido

Em uma árvore de $N$ vértices, ache para cada $i$ o vértice mais próximo com número maior que $i$. No empate, vale o menor número; se não há, a resposta é o próprio $i$. **Limite:** $N \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A condição *número maior que $i$* atrapalha. Em que ordem processar os vértices para que ela desapareça?

??? dica "Dica 2"

    Sobra o problema de inserir vértices e perguntar qual dos inseridos está mais perto. Que decomposição da árvore dá caminhos curtos para essa consulta?

??? dica "Dica 3"

    Se cada nó guarda um par, qual par já resolve o empate sozinho?

## Solução

**Tire a condição.** Processe os vértices de $N$ a $1$: quando chega a vez de $i$, os já inseridos são exatamente os maiores. Sobra o problema de inserir um vértice e achar o inserido mais próximo.

**Centroides.** É a operação clássica da árvore de centroides. Cada centroide $c$ guarda o melhor par (distância até $c$, número) entre os inseridos do seu componente. A consulta de $i$ olha os ancestrais de $i$ nessa árvore, no máximo $\log_2 N$ mais um, e soma $\mathrm{dist}(i, c)$.

**E se os dois estão no mesmo pedaço?** A soma passa por $c$ sem necessidade e fica maior que a distância real. Não atrapalha: o centroide que separa os dois dá o valor certo, que é menor.

**Empates.** Comparar os pares em ordem dá a menor distância e, nela, o menor número.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N \log N}$

</div>

## Código

```cpp title="Journey of the Robber"
--8<-- "editoriais/final2023/j.cpp"
```

**No guia:** [Seção 8.10](../../08-arvores/centroide.md).
