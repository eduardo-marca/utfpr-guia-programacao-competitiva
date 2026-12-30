---
title: "Collatz polynomial"
description: "Editorial em português de Collatz polynomial, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Collatz polynomial

<!-- editorial:sbc2025/c -->

## Enunciado resumido

Um polinômio de grau $n \le 20$ tem coeficientes $0$ ou $1$. Se ele tem termo constante, multiplique-o por $x + 1$, some $1$ e apague os termos com coeficiente $2$. Se não tem, divida-o por $x$. Quantas operações até chegar a $1$?

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Apagar os termos com coeficiente $2$ é fazer contas módulo quanto? Como guardar o polinômio em um inteiro?

??? dica "Dica 2"

    Que operações de bits correspondem a multiplicar por $x + 1$, somar $1$ e dividir por $x$? O grau pode crescer sem parar?

## Solução

Apagar os coeficientes $2$ é fazer contas módulo $2$, e um polinômio com coeficientes $0$ e $1$ é um número em binário. Nessa representação:

-   multiplicar por $x$ é `p << 1`, então $(x + 1) p$ é `p ^ (p << 1)`, e somar $1$ é `^ 1`;

-   dividir por $x$ é `p >> 1`.

**Termina rápido?** A multiplicação aumenta o grau em $1$ e anula o termo constante ($1 + 1$). Depois dela vem pelo menos uma divisão, então o grau não cresce ao longo do processo. O número tem no máximo $22$ bits, e a simulação é curta. Para $x^3 + 1$ são $11$ operações.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\text{passos}}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Collatz polynomial"
--8<-- "editoriais/sbc2025/c.cpp"
```

**No guia:** [Seção 3.8](../../03-tecnicas-fundamentais/bits.md).
