---
title: "Frações Contínuas"
description: "Editorial em português de Frações Contínuas, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Frações Contínuas

<!-- editorial:sbc2024/f -->

## Enunciado resumido

Defina $p_0 = 1$ e $p_i = \dfrac{1}{1 + p_{i-1}}$. Dado $n \le 40$, imprima o numerador de $p_n$ na forma irredutível.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se $p_{i-1} = a/b$, quanto vale $p_i$ como fração?

??? dica "Dica 2"

    Essa fração pode precisar de simplificação? Calcule os primeiros numeradores e veja se os reconhece.

## Solução

Se $p_{i-1} = a/b$, então $p_i = \dfrac{1}{1 + a/b} = \dfrac{b}{a + b}$. Guarde o par $(a, b)$ e repita $n$ vezes. A fração já sai irredutível: qualquer divisor comum de $b$ e $a + b$ também divide $a$.

Os numeradores são os números de Fibonacci ($p_{10}$ tem numerador $89$). Ponto flutuante não ajuda aqui, porque a resposta pede o numerador exato.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Frações Contínuas"
--8<-- "editoriais/sbc2024/f.cpp"
```

**No guia:** [Seção 6.1](../../06-programacao-dinamica/fundamentos.md).
