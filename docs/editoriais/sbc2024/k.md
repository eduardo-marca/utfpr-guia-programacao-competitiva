---
title: "Karamell"
description: "Editorial em português de Karamell, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Karamell

<!-- editorial:sbc2024/k -->

## Enunciado resumido

Há $n$ sacolas, a $i$-ésima com $a_i$ caramelos. Elas são entregues em sequência: cada uma vai para quem tem menos caramelos naquele momento, e, no empate, para Alice. Encontre uma ordem das sacolas em que Alice e Bob terminem com a mesma quantidade, ou imprima $-1$. **Limites:** $n, a_i \le 100$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Esqueça a ordem. O que precisa valer para os dois grupos de sacolas no fim?

??? dica "Dica 2"

    Dada uma divisão em dois grupos de mesma soma, você sempre consegue uma ordem que a produz? Quem recebe a próxima sacola ainda tem alguma no grupo dele?

## Solução

**Esqueça a ordem primeiro.** No fim, as sacolas ficam divididas em dois grupos de mesma soma. Se a soma total $S$ é ímpar ou não há subconjunto com soma $S/2$, a resposta é $-1$.

**A divisão sempre basta.** Dada uma divisão, simule: na vez de quem recebe, entregue uma sacola qualquer *do grupo dele*. Sempre há uma: quem tem menos (ou Alice, num empate antes do fim) ainda está abaixo de $S/2$, logo o seu grupo não acabou. Então a simulação chega ao fim com os dois grupos exatamente como planejado.

**Reconstrução.** `da[i][j]` diz se as $i$ primeiras sacolas formam a soma $j$. Voltando de `da[n][S/2]`, a sacola $i$ entra no grupo de Bob quando a soma não é possível sem ela. São $100 \times 10\,000$ estados.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n S}$

**Memória:** $\bigO{n S}$

</div>

## Código

```cpp title="Karamell"
--8<-- "editoriais/sbc2024/k.cpp"
```

**No guia:** [Seção 6.3](../../06-programacao-dinamica/mochila.md).
