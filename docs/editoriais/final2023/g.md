---
title: "GPS on a Flat Earth"
description: "Editorial em português de GPS on a Flat Earth, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# GPS on a Flat Earth

<!-- editorial:final2023/g -->

## Enunciado resumido

Dadas $N$ torres e a distância de Manhattan exata de cada uma ao usuário, liste todas as posições inteiras possíveis. Há pelo menos uma. **Limites:** $N \le 10^5$, coordenadas até $10^4$ e distâncias até $4 \cdot 10^4$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Os pontos à mesma distância de Manhattan de uma torre formam um losango. Que mudança de coordenadas o transforma em um quadrado de lados paralelos aos eixos?

??? dica "Dica 2"

    A resposta está no contorno do quadrado da primeira torre. Estude um lado de cada vez: o que outra torre deixa passar nele?

??? dica "Dica 3"

    Uma torre deixa passar um intervalo inteiro, no máximo dois pontos ou nada. O que fazer em cada um desses casos?

## Solução

**Gire o plano.** Com $u = x + y$ e $v = x - y$, a distância de Manhattan vira $\max(\abs{\Delta u}, \abs{\Delta v})$. Os pontos à distância $D$ de uma torre formam o contorno de um quadrado de lados paralelos aos eixos.

**Um lado de cada vez.** A resposta está em um dos quatro lados do quadrado da primeira torre. Fixe o lado $u = u_0$ e veja o que cada torre $(a, b, d)$ deixa passar nele:

-   se $\abs{u_0 - a} = d$, um *intervalo* de valores de $v$, de $b - d$ a $b + d$;

-   se $\abs{u_0 - a} < d$, só os dois pontos $v = b \pm d$;

-   se $\abs{u_0 - a} > d$, nada.

Se todas dão intervalos, a resposta é a interseção deles. Se alguma deixa só dois pontos, teste os dois contra todas as torres.

**Uma tentativa que falha.** Testar cada ponto do primeiro contorno contra todas as torres parece barato, porque quase todos são eliminados logo. Mas as torres podem estar todas do mesmo lado do usuário e concordar em um segmento longo, e nenhum ponto cai cedo.

!!! cuidado "Cuidado"

    Só valem pontos com $u$ e $v$ de mesma paridade, os que correspondem a $x$ e $y$ inteiros. Os cantos do quadrado aparecem em dois lados: tire as repetições.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + D \log D}$

**Memória:** $\bigO{N + D}$

</div>

## Código

```cpp title="GPS on a Flat Earth"
--8<-- "editoriais/final2023/g.cpp"
```

**No guia:** [Seção 15.2](../../15-geometria/vetores.md).
