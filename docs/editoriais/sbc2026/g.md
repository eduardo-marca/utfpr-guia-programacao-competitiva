---
title: "Genes"
description: "Editorial em português de Genes, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Genes

<!-- editorial:sbc2026/g -->

## Enunciado resumido

São dados um texto $T$ e uma lista de $G$ genes distintos, do mais ao menos relevante. Para cada uma de $Q$ consultas $[L, R]$, diga o menor índice de um gene que ocorre inteiro dentro de $T[L..R]$, ou $-1$. O alfabeto é `ACGT`. **Limites:** $|T|, Q \le 10^5$; soma $S$ dos tamanhos dos genes até $5 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos genes podem terminar na mesma posição do texto? Pense em quantos tamanhos diferentes cabem na soma $S$.

??? dica "Dica 2"

    Se dá para passar por todas as ocorrências, que estrutura as encontra sem perder tempo com nós que não são genes?

??? dica "Dica 3"

    Responda às consultas em ordem de $R$. São muitas atualizações e poucas consultas: que estrutura atualiza em $\bigO{1}$, mesmo que a consulta seja mais cara?

## Solução

**Quantas ocorrências existem?** Numa posição fixa do texto terminam, no máximo, um gene de cada tamanho. Com $k$ tamanhos diferentes, $S \ge 1 + 2 + \cdots + k$, e portanto $k \le 999$. É a observação central: o total de ocorrências é $\bigO{|T| \sqrt{S}}$, até $10^8$. Dá para passar por todas, desde que cada uma custe $\bigO{1}$.

**Achar as ocorrências.** O Aho-Corasick percorre o texto e diz, em cada posição, o estado atual. Subir pelos *links* de sufixo passaria por muitos nós que não são genes. Guarde em cada nó um segundo link, `dic`, para o maior sufixo próprio que *é* um gene: cada passo por ele encontra uma ocorrência.

**Responder offline.** Ordene as consultas por $R$ e avance o fim $r$ pelo texto. Ao achar uma ocorrência $[l, r]$ do gene $g$, faça $pos[l] = \min(pos[l], g)$. A resposta de $[L, R]$, no momento em que $r = R$, é o mínimo de $pos[L..R]$: tudo o que está anotado já termina até $R$.

**A estrutura certa.** São até $10^8$ atualizações e só $10^5$ consultas. Uma *segment tree* cobraria $\log |T|$ de cada atualização e tomaria **TLE**. Com blocos de tamanho próximo de $\sqrt{|T|}$, a atualização mexe em dois números e a consulta custa $\bigO{\sqrt{|T|}}$: o custo fica onde há poucas operações.

<div class="complexidade" markdown>

**Tempo:** $\bigO{|T| \sqrt{S} + Q \sqrt{|T|}}$

**Memória:** $\bigO{|T| + S + Q}$

</div>

## Código

```cpp title="Genes"
--8<-- "editoriais/sbc2026/g.cpp"
```

**No guia:** Seções [14.6](../../14-strings/aho-corasick.md) e [5.9](../../05-estruturas-de-dados/sqrt.md).
