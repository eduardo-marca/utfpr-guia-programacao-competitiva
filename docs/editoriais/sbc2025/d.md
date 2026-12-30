---
title: "Dominoes"
description: "Editorial em português de Dominoes, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Dominoes

<!-- editorial:sbc2025/d -->

## Enunciado resumido

Alice tem $n$ peças de dominó distintas, com números de $1$ a $6$. Ela compra algumas, uma por vez: a primeira vai para a mesa, e cada uma das seguintes precisa encaixar numa das pontas da linha. Para cada caso de teste, quantos subconjuntos não vazios de peças podem ser totalmente colocados, em alguma ordem de compra? **Limites:** até $10^4$ casos; $n \le 21$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se os números são vértices, o que são as peças? E uma linha de dominós?

??? dica "Dica 2"

    Que condições um conjunto de arestas precisa cumprir para formar uma trilha só?

??? dica "Dica 3"

    Quantas peças diferentes existem ao todo? O que dá para calcular uma única vez, antes de todos os casos?

## Solução

**Peças são arestas.** Os números são vértices, e a linha de dominós é um passeio que usa cada aresta uma vez. Toda trilha pode ser montada na ordem, só pela ponta direita, então a pergunta é: quantos subconjuntos de arestas formam uma **trilha euleriana**? São os conexos com no máximo dois vértices de grau ímpar.

**São sempre as mesmas peças.** Testar $2^{21}$ subconjuntos em cada um de $10^4$ casos é impossível. Mas só existem $21$ peças com números de $1$ a $6$, e daí vem o limite de $n$. Calcule uma única vez quais dos $2^{21}$ subconjuntos são válidos e, com a SOS DP, quantos subconjuntos válidos cada conjunto contém. Cada caso vira uma consulta.

**Detalhes.** Uma peça dupla, como $(2, 2)$, é um laço: soma $2$ ao grau e não muda a paridade, mas precisa estar ligada ao resto. No código, o XOR cuida disso sozinho. A conexidade é verificada expandindo um conjunto de vértices com as máscaras de vizinhos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{21 \cdot 2^{21} + \text{entrada}}$

**Memória:** $\bigO{2^{21}}$

</div>

## Código

```cpp title="Dominoes"
--8<-- "editoriais/sbc2025/d.cpp"
```

**No guia:** Seções [7.10](../../07-grafos/euler.md) e [6.9](../../06-programacao-dinamica/sos.md).
