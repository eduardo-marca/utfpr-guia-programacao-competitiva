---
title: "Knockout, swiss…"
description: "Editorial em português de Knockout, swiss…, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Knockout, swiss…

<!-- editorial:sbc2025/k -->

## Enunciado resumido

Num torneio $(a, b)$, cada jogador sai ao atingir $a$ vitórias ou $b$ derrotas. Em cada rodada, os que têm o mesmo placar de vitórias e derrotas se enfrentam em pares. Qual é o menor número de jogadores com que ninguém fica sem par em nenhuma rodada, módulo $10^9 + 7$? **Limites:** $a, b \le 10^{18}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Com $n$ jogadores, quantos chegam ao placar de $w$ vitórias e $l$ derrotas? O que esse número precisa ser?

??? dica "Dica 2"

    Só o fator $2$ importa. O que o teorema de Kummer diz sobre o expoente de $2$ em um binomial?

??? dica "Dica 3"

    Você quer maximizar $w + l$ menos os vai-uns da soma, com limites para $w$ e $l$. Que DP percorre os bits de números de até $10^{18}$?

## Solução

**Quantos chegam a cada placar.** Com $n$ jogadores, metade de cada grupo vence. Chegam ao placar $(w, l)$, com $w < a$ e $l < b$, exatamente

$$
\frac{n}{2^{w + l}} \binom{w + l}{w}
$$

jogadores, um termo para cada ordem de vitórias e derrotas. Esse número precisa ser par.

**Só o fator $2$ importa.** Seja $v_2(z)$ o expoente de $2$ em $z$. A condição é $v_2(n) \ge w + l + 1 - v_2 \binom{w+l}{w}$ para todos os placares, então o menor $n$ é $2^m$, com $m$ igual ao maior valor do lado direito.

**Teorema de Kummer.** $v_2 \binom{w+l}{w}$ é o número de vai-uns na soma $w + l$ em binário. Queremos maximizar $w + l$ menos os vai-uns, com $w \le a - 1$ e $l \le b - 1$. O extremo $w = a - 1$, $l = b - 1$ nem sempre é o melhor: em $(3, 3)$, o placar $(2, 2)$ perde $1$ e só empata com $(2, 1)$. A resposta é $2^4 = 16$.

**DP nos bits.** Do bit menos para o mais significativo, o estado guarda se há vai-um e se cada número, nos bits já escolhidos, passou do seu limite. São $8$ estados e $4$ transições por bit. No fim, só servem os estados em que nenhum dos dois passou. O teste compara o resultado com a simulação do torneio para $a, b \le 7$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log(a + b)}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Knockout, swiss…"
--8<-- "editoriais/sbc2025/k.cpp"
```

**No guia:** Seções [11.2](../../11-combinatoria-e-probabilidade/binomiais.md) e [6.6.5](../../06-programacao-dinamica/digitos.md#digitos-binarios).
