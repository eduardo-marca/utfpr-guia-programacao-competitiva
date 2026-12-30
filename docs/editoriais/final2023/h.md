---
title: "Health in Hazard"
description: "Editorial em português de Health in Hazard, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Health in Hazard

<!-- editorial:final2023/h -->

## Enunciado resumido

Um urso sai da origem e quer chegar a algum ponto à distância $D$. São dadas $N$ retas, em ordem de tempo, que ele não pode cruzar. Ache a primeira reta a partir da qual isso é impossível. **Limites:** $N \le 2 \cdot 10^5$ e coordenadas até $10^6$. Mudar $D$ em $10^{-5}$ não altera a resposta.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O urso precisa fazer curvas? Que forma tem a região que ele alcança?

??? dica "Dica 2"

    Olhe para a circunferência de raio $D$. Que parte dela uma reta torna inalcançável?

??? dica "Dica 3"

    Mais retas só podem piorar a situação. Como usar isso para achar a primeira que fecha tudo?

## Solução

**Basta andar em linha reta.** A região alcançável é a interseção de semiplanos que contêm a origem, que é convexa. Um ponto da circunferência é alcançável se, e somente se, nenhuma reta o separa da origem.

**Cada reta tira um arco.** Seja $h$ a distância da reta à origem. Se $h \ge D$, ela não atrapalha. Senão, tira o arco centrado na direção da perpendicular, com meia abertura $\arccos \frac{h}{D}$. A pergunta vira: quando os arcos cobrem a circunferência?

**Busca binária.** Mais retas só cobrem mais. Ordene os arcos pelo começo *uma vez*. Para testar as $k$ primeiras retas, percorra essa lista ignorando as outras e veja se sobra alguma falha. São $18$ passadas lineares.

!!! cuidado "Cuidado"

    Um arco que passa pelo ângulo zero deve ser dividido em dois. E calcule $h$ com inteiros até a última divisão: o produto vetorial chega a $2 \cdot 10^{12}$ e cabe em 64 bits.

**Exagero.** Manter a interseção de semiplanos e a distância do vértice mais longe também funciona, mas pede muito mais código.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Health in Hazard"
--8<-- "editoriais/final2023/h.cpp"
```

**No guia:** [Seção 15.12](../../15-geometria/circulos.md).
