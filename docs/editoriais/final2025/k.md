---
title: "Kings Conquest"
description: "Editorial em português de Kings Conquest, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Kings Conquest

<!-- editorial:final2025/k -->

## Enunciado resumido

Há $N$ reis de xadrez em células diferentes de uma grade infinita. Faça exatamente $K$ movimentos de rei, sem pôr dois na mesma célula, para que o menor retângulo que contém todos tenha a maior área possível. **Limites:** $N, K \le 10^5$; coordenadas até $10^6$ em módulo.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quanto um movimento pode aumentar a largura e a altura? Que rei, e em que direção, aumenta as duas ao mesmo tempo?

??? dica "Dica 2"

    Compare dois planos: repartir os movimentos entre largura e altura, ou dar todos a um rei só, na diagonal. Vale a pena misturar?

??? dica "Dica 3"

    O que acontece com uma borda quando o rei que você move era o único nela?

## Solução

**O que um movimento rende.** Um rei na borda esquerda que anda para a esquerda aumenta a largura em $1$. Um rei que já está num canto e anda na diagonal aumenta a largura *e* a altura em $1$. É o melhor rendimento possível, mas chegar a um canto pode custar movimentos.

**Só duas estratégias.**

-   **Dividir**: $p$ movimentos na largura e $K - p$ na altura, com reis que já estão nas bordas. A área é $(w + p)(h + K - p)$, máxima quando os dois fatores ficam o mais próximos possível.

-   **Um rei só**: escolha um rei e um canto, e faça os $K$ movimentos na diagonal. A largura final é a distância dele até o extremo oposto *dos outros reis*, mais $K$; a altura, do mesmo jeito.

**Por que não misturar.** Suponha que um rei passe a render nas duas direções. Cada movimento que ainda é feito só na largura, ou só na altura, por outro rei renderia o dobro se fosse dado a ele. Dois reis indo para cantos opostos também não ganham: a soma dos dois avanços é a mesma se um deles fizer tudo.

**O detalhe que derruba.** O rei escolhido pode ser justamente o único na borda oposta. Ao sair, a borda recua até o *segundo* extremo. Por isso guardamos os dois maiores e os dois menores valores de cada coordenada.

**Na prova,** foram $1293$ envios para $106$ aceitos. Aqui, uma força bruta com $4$ reis e $3$ movimentos vale o tempo que custa. Com $N = 1$ a resposta é sempre $1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Kings Conquest"
--8<-- "editoriais/final2025/k.cpp"
```

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md).
