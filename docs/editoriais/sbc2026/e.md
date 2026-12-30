---
title: "Edição de Rede"
description: "Editorial em português de Edição de Rede, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Edição de Rede

<!-- editorial:sbc2026/e -->

## Enunciado resumido

Uma rede é um grafo simples com $N$ vértices. Uma intervenção troca uma aresta $u$–$v$ por $v$–$w$, com $u$, $v$ e $w$ distintos e $v$–$w$ ainda ausente. Quantas intervenções, no mínimo, levam a rede atual ($M_1$ arestas) à desejada ($M_2$ arestas)? Imprima $-1$ se for impossível. **Limites:** $2 \le N \le 500$; $0 \le M_1, M_2 \le 500$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quando a resposta é $-1$? O que uma intervenção não consegue mudar?

??? dica "Dica 2"

    Acompanhe uma aresta do começo ao fim. Quanto custa, no mínimo, levá-la até cada destino possível?

??? dica "Dica 3"

    Retire as arestas comuns às duas redes. Cada par com uma ponta em comum economiza $1$: como formar o maior número desses pares?

## Solução

**O impossível.** O número de arestas nunca muda: se $M_1 \ne M_2$, a resposta é $-1$.

**Cada aresta tem um destino.** Acompanhe cada aresta física do começo ao fim. Ir de $e$ a $f$ custa pelo menos $0$ se $e = f$, $1$ se elas têm uma ponta em comum e $2$ se não têm. O problema vira escolher os destinos com a menor soma.

**As arestas comuns ficam paradas.** Suponha que $e$ está nas duas redes, mas $g$ vai para $e$ e $e$ vai para $f$. Isso custa pelo menos $1 + 1$. Deixar $e$ parada e levar $g$ direto a $f$ custa no máximo $2$: nunca é pior. Sobram $d$ arestas que saem e $d$ que entram. Cada par com ponta em comum economiza $1$, então a resposta é

$$
2d - (\text{emparelhamento máximo entre as que saem e as que entram}),
$$

em que duas arestas são ligadas se têm uma ponta em comum.

**E a aresta que já existe?** Falta mostrar que a proibição não atrapalha. Para levar $a$–$b$ a $c$–$d$, sem ponta em comum, passe por $a$–$c$. Se ela já existe, use-a: leve primeiro $a$–$c$ até $c$–$d$ e depois $a$–$b$ até $a$–$c$. São duas intervenções do mesmo jeito, e a rede final é a mesma. É o que acontece no terceiro exemplo da prova. O destino nunca está ocupado, porque só recebe a sua aresta uma vez.

**Tamanho.** O grafo bipartido tem até $500$ vértices de cada lado e $E \le 250\,000$ arestas: folgado para o Hopcroft-Karp, e o algoritmo de Kuhn também passa.

<div class="complexidade" markdown>

**Tempo:** $\bigO{E \sqrt{M_1}}$

**Memória:** $\bigO{E}$

</div>

## Código

```cpp title="Edição de Rede"
--8<-- "editoriais/sbc2026/e.cpp"
```

**No guia:** [Seção 9.5](../../09-fluxo-e-emparelhamento/emparelhamento.md).
