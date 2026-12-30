---
title: "Harmônicos Interferentes"
description: "Editorial em português de Harmônicos Interferentes, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Harmônicos Interferentes

<!-- editorial:sbc2024/h -->

## Enunciado resumido

São dadas duas strings binárias, $M$ (até $500$ caracteres) e $N$ (até $16$), em que alguns caracteres foram trocados por `*`; ao todo, no máximo $16$ asteriscos. Complete os asteriscos de modo que $N$ divida $M$, como números em binário, e imprima $M$. Qualquer resposta serve.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos asteriscos há nas duas strings juntas? Quantas combinações são?

??? dica "Dica 2"

    Fixado $N$, você não precisa de $M$ inteiro, só do resto. Quanto cada bit ligado de $M$ soma a esse resto?

??? dica "Dica 3"

    Como obter o resto de uma escolha de asteriscos a partir de outra com um bit a menos? Que valor de $N$ precisa ser pulado?

## Solução

**O limite que importa.** São no máximo $16$ asteriscos nas duas strings juntas: $2^{16} = 65\,536$ combinações. O que não dá é recalcular $M \bmod N$ do zero, com $500$ bits, em cada uma: seriam mais de $3 \cdot 10^7$ passos com divisões, o que ainda passaria, mas dá para fazer melhor sem esforço.

**Separe as duas escolhas.** Fixe $N$. O resto de $M$ é a soma dos restos das potências de $2$ dos bits ligados. Calcule uma vez o resto dos bits fixos e o de cada asterisco. Depois, percorra as escolhas $y$ dos asteriscos de $M$: o resto de $y$ é o de $y$ sem o menor bit ligado, já calculado, mais o desse bit.

**Cuidado.** $N = 0$ não divide nada: pule essa escolha. $M = 0$ é divisível por qualquer $N$. $M$ não cabe em nenhum tipo inteiro, então só guardamos os restos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^a (|M| + 2^b)} \text{, com } a + b \le 16$

**Memória:** $\bigO{2^b}$

</div>

## Código

```cpp title="Harmônicos Interferentes"
--8<-- "editoriais/sbc2024/h.cpp"
```

**No guia:** Seções [4.1](../../04-paradigmas/busca-completa.md) e [10.3](../../10-teoria-dos-numeros/modular.md).
