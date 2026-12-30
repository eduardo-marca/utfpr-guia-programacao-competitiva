---
title: "Clumsy Courier"
description: "Editorial em português de Clumsy Courier, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Clumsy Courier

<!-- editorial:final2026/c -->

## Enunciado resumido

Conte os caminhos de $(1, 1)$ a $(R, C)$ em uma grade com exatamente $U$ passos para cima e $L$ para a esquerda, sem sair da grade e podendo repetir cruzamentos. Responda módulo $998\,244\,353$. **Limites:** $R, C, U, L \le 2000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Um passo vertical muda alguma coisa no movimento horizontal?

??? dica "Dica 2"

    Conte os caminhos em cada eixo separadamente. De quantas formas um caminho vertical e um horizontal podem ser intercalados?

??? dica "Dica 3"

    Em um eixo, o total de passos é fixo. Que estado basta para contar os caminhos que não saem da grade?

## Solução

**Separe os eixos.** Os passos verticais não mudam a coluna, nem os horizontais a linha. Um caminho na grade é um caminho vertical com $a = R - 1 + 2U$ passos, um horizontal com $b = C - 1 + 2L$ passos e a escolha de como intercalar os dois:

$$
\binom{a + b}{a} \cdot V \cdot H .
$$

**Um eixo.** $V$ conta os caminhos de $1$ a $R$ com $a$ passos de $\pm 1$, sem sair de $[1, R]$. O número de passos para trás já está fixo pelo total. Uma DP por passo e posição faz no máximo $6000 \cdot 2000 = 12$ milhões de contas.

**Exemplo.** Com $R = C = 3$ e $U = L = 1$, são $4$ passos em cada eixo, $V = H = 2$ e $\binom{8}{4} = 70$. A resposta é $70 \cdot 2 \cdot 2 = 280$.

**Uma tentativa que falha.** A DP direta precisa de linha, coluna, $U$ e $L$ ao mesmo tempo, e nem cabe na memória.

<div class="complexidade" markdown>

**Tempo:** $\bigO{R(R + U) + C(C + L)}$

**Memória:** $\bigO{R + U + C + L}$

</div>

## Código

```cpp title="Clumsy Courier"
--8<-- "editoriais/final2026/c.cpp"
```

**No guia:** [Seção 11.2](../../11-combinatoria-e-probabilidade/binomiais.md).
