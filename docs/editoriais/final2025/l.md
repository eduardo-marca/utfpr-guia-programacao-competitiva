---
title: "Lonely Creatures"
description: "Editorial em português de Lonely Creatures, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Lonely Creatures

<!-- editorial:final2025/l -->

## Enunciado resumido

São dadas $N$ retas diferentes $y = M_i x + C_i$ e a parábola $y = A x^2 + B$, com $A > 0$. Quantos pares de retas se cruzam estritamente acima da parábola? **Limites:** $N \le 10^5$; $1 \le A \le 10^4$; $|B|, |M_i|, |C_i| \le 10^4$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A região acima da parábola é convexa. Que parte de cada reta fica dentro dela?

??? dica "Dica 2"

    Olhe só para as pontas dessas cordas na parábola. Em que ordem elas aparecem quando duas cordas se cruzam?

??? dica "Dica 3"

    Pontas iguais não podem ser confundidas com pontas próximas. Como comparar dois números da forma $M \pm \sqrt{D}$ só com inteiros?

## Solução

**Retas viram cordas.** A região acima da parábola é convexa. Uma reta que entra nela a corta em dois pontos, e a parte de dentro é uma corda. Uma reta que não corta, ou só toca, nunca tem ponto dentro.

**Quando duas cordas se cruzam.** Exatamente quando as pontas se alternam na borda, como num círculo. Pelas abscissas das pontas, a corda $i$ vira o intervalo $(e_i, d_i)$, e queremos os pares com

$$
e_1 < e_2 < d_1 < d_2.
$$

As desigualdades são estritas: ponta em comum é encontro na borda, que não conta. É uma contagem com Fenwick, percorrendo as pontas esquerdas em ordem.

**A dificuldade é a precisão.** As pontas são raízes de $A x^2 - M x + (B - C) = 0$, ou seja, $\frac{M \pm \sqrt{D}}{2A}$, com $D = M^2 - 4A(B - C)$. Como $2A$ é comum, basta ordenar os números $M \pm \sqrt{D}$. Pontas iguais precisam ser reconhecidas como iguais, e com ponto flutuante valores muito próximos se confundem com elas.

**Comparar só com inteiros.** Para saber o sinal de $k + \sqrt{p}$, com $k$ negativo, compare $k^2$ com $p$. Para dois radicais, passe um deles para o outro lado: comparar $k \pm \sqrt{p}$ com $\pm\sqrt{q}$ recai no sinal de cada lado e, se são iguais, na comparação dos quadrados, que tem um radical só. O maior número é o quadrado de $k^2 + p - q$, com $D \le 9 \cdot 10^8$: cabe em `long long`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Lonely Creatures"
--8<-- "editoriais/final2025/l.cpp"
```

**No guia:** Seções [15.1](../../15-geometria/precisao.md) e [5.4](../../05-estruturas-de-dados/fenwick.md).
