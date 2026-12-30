---
title: "Sequências"
description: "Editorial em português de Sequências, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Sequências

<!-- editorial:sbc2026/b -->

## Enunciado resumido

São dados $N$ intervalos $[L_i, R_i]$, numa ordem fixa. De quantas formas dá para escolher um inteiro $x_i$ em cada um, com $x_1 < x_2 < \cdots < x_N$? Responda módulo $10^9 + 7$. **Limites:** $N \le 300$; $1 \le L_i \le R_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se os valores fossem pequenos, que DP você faria? O valor exato de $x_i$ importa, ou só em quais intervalos ele está?

??? dica "Dica 2"

    Os extremos dos intervalos dividem a reta em poucos trechos. Dentro de um trecho, que índices podem cair juntos?

??? dica "Dica 3"

    Se $k$ índices seguidos caem em um trecho com $t$ valores, de quantas formas dá para escolhê-los? Como calcular isso com $t$ até $10^9$ e $k$ pequeno?

## Solução

**A DP direta** guarda quantas escolhas terminam em cada valor e custa $N$ vezes o maior valor: impossível com $10^9$. Mas o valor exato importa pouco. O que importa é em quais intervalos ele está.

**Trechos.** Os números $L_i$ e $R_i + 1$ dividem a reta em até $2N - 1$ trechos. Dentro de um trecho, todos os valores pertencem aos mesmos intervalos.

**A DP por trechos.** Como a sequência cresce, os índices que caem num mesmo trecho são consecutivos. Percorra os trechos da esquerda para a direita, com $dp[i]$ igual ao número de formas de já ter escolhido $x_1, \ldots, x_i$. Num trecho com $t$ valores, os $k$ últimos índices ($i - k + 1, \ldots, i$) podem cair nele se todos os seus intervalos o contêm, e há $\binom{t}{k}$ formas de escolher os valores:

$$
dp[i] \mathrel{+}= dp[i - k] \cdot \binom{t}{k}.
$$

Para cada $i$, aumente $k$ e pare no primeiro intervalo que não contém o trecho. Percorra $i$ do maior para o menor, para que $dp[i - k]$ ainda não conte o trecho atual.

**Binomiais com $t$ enorme.** Aqui $t$ chega a $10^9$, e não dá para tabelar fatoriais. Mas $k \le 300$, e cada valor sai do anterior: $\binom{t}{k} = \binom{t}{k-1} \cdot \frac{t - k + 1}{k}$. O inverso de $k$ existe porque $k$ é menor que o módulo.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^3}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Sequências"
--8<-- "editoriais/sbc2026/b.cpp"
```

**No guia:** Seções [6.1](../../06-programacao-dinamica/fundamentos.md) e [11.2](../../11-combinatoria-e-probabilidade/binomiais.md).
