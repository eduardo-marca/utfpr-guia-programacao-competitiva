---
title: "Diverse T-Shirts"
description: "Editorial em português de Diverse T-Shirts, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Diverse T-Shirts

<!-- editorial:final2024/d -->

## Enunciado resumido

Cada um de $N$ modelos de camiseta tem uma cor de texto e uma de fundo, e não há dois modelos iguais. Só se sabe, para cada par, se eles têm alguma das duas cores em comum. Qual é o maior número de modelos sem cor de texto nem de fundo repetida? **Limite:** $N \le 1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se as cores fossem conhecidas, que problema clássico seria este? Pense em cada modelo como uma aresta.

??? dica "Dica 2"

    Olhe para os modelos em conflito com $v$. Uns têm o mesmo texto, outros o mesmo fundo. Dois de tipos diferentes podem estar em conflito entre si?

??? dica "Dica 3"

    Cada cor corresponde a uma clique. Dado um par em conflito, como achar todos os modelos com a mesma cor em comum? E como separar textos de fundos no final?

## Solução

**Se as cores fossem conhecidas,** seria um emparelhamento: cada modelo é uma aresta entre a sua cor de texto e a sua cor de fundo, e queremos arestas sem ponta em comum. O trabalho é recuperar as cores.

**Como são os vizinhos de um modelo.** Os modelos em conflito com $v$ têm o mesmo texto ou o mesmo fundo que ele. Dois do primeiro tipo estão em conflito entre si, e dois do segundo também. Um de cada tipo, não: têm textos diferentes e fundos diferentes. Então a vizinhança de $v$ se divide em **no máximo duas cliques sem ligação entre elas**, uma para cada cor.

**Reconstrução.** Para um par em conflito $u$, $v$, a cor comum é formada por $u$, $v$ e todos os vizinhos comuns aos dois. Passe pelos modelos e, para cada vizinho ainda não explicado por uma clique conhecida, crie a clique do par. Cada modelo está em no máximo duas, e quem tem menos recebe uma clique só sua. São até $2N$ cliques, cada uma achada em $\bigO{N}$.

**Quem é texto e quem é fundo?** As duas cliques de um modelo têm tipos opostos. Uma coloração com duas cores separa os lados em cada componente, e trocar os dois tipos de uma componente não muda a resposta. Agora é o emparelhamento máximo, com $N$ arestas.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N^2}$

</div>

## Código

```cpp title="Diverse T-Shirts"
--8<-- "editoriais/final2024/d.cpp"
```

**No guia:** [Seção 9.5](../../09-fluxo-e-emparelhamento/emparelhamento.md).
