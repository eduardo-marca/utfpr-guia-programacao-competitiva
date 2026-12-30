---
title: "Jigsaw of Shadows"
description: "Editorial em português de Jigsaw of Shadows, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Jigsaw of Shadows

<!-- editorial:final2024/j -->

## Enunciado resumido

Há $N$ pessoas numa reta, na posição $X$ e com altura $H$. A luz vem da esquerda, com um ângulo de $\theta$ graus em relação ao chão. Qual é o comprimento total coberto pelas sombras? **Limites:** $10 \le \theta \le 80$; $N \le 10^5$; $X \le 3 \cdot 10^5$; $H \le 1000$; erro de até $10^{-4}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Que intervalo do chão a sombra de uma pessoa cobre?

??? dica "Dica 2"

    Com os intervalos ordenados pelo início, quanto cada um acrescenta ao que já está coberto? E se ele estiver inteiro dentro de outro?

## Solução

A sombra de uma pessoa é o intervalo de $X$ a $X + H / \tan\theta$. A resposta é o comprimento da união. Ordene pelo início e guarde o ponto mais à direita já coberto, `fim`: cada intervalo acrescenta só a parte que passa de $\max(\text{fim}, X)$.

!!! cuidado "Cuidado"

    A função `tan` recebe radianos. E um intervalo pode estar inteiro dentro do anterior: sem o `max(0, ...)`, ele *subtrairia* da resposta.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Jigsaw of Shadows"
--8<-- "editoriais/final2024/j.cpp"
```

**No guia:** [Seção 15.11](../../15-geometria/varredura.md).
