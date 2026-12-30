---
title: "Apple Pie"
description: "Editorial em português de Apple Pie, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Apple Pie

<!-- editorial:final2025/a -->

## Enunciado resumido

Uma sequência de números de $1$ a $N$ é boa se cada par de números diferentes aparece exatamente uma vez em posições vizinhas, e não há dois vizinhos iguais. Dados o começo (com $P$ números) e o fim (com $Q$) de uma sequência, com o meio perdido, ela pode ter sido boa? O meio pode ser vazio. **Limites:** $2 \le N \le 1000$; $P, Q \le 5 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Transforme os números em vértices. O que é cada par de vizinhos? E uma sequência boa?

??? dica "Dica 2"

    Marque o que as duas partes conhecidas já usaram. Que tipo de caminho o meio perdido precisa ser?

??? dica "Dica 3"

    Além dos graus, o que mais precisa valer para esse caminho existir? E se uma das partes for vazia?

## Solução

**Traduza.** Os números são vértices, e cada par vizinho é uma aresta. Uma sequência boa é uma trilha que usa todas as arestas do grafo completo exatamente uma vez.

**O que já foi usado.** Marque as arestas das duas partes. Se alguma se repete, ou se há dois vizinhos iguais, a resposta é `N`. O que falta é uma trilha pelas arestas restantes, do último número da primeira parte, $a$, ao primeiro da segunda, $b$.

**Quando ela existe.** Pelo teorema de Euler, as arestas restantes precisam estar todas numa componente que contenha $a$ e $b$, e:

-   se $a \ne b$, os vértices de grau ímpar são exatamente $a$ e $b$;

-   se $a = b$, não há grau ímpar;

-   se uma das partes é vazia, uma ponta é livre: ou não há grau ímpar, ou há dois, e a ponta conhecida é um deles.

Não é preciso tratar $N$ par separadamente: para $N \ge 4$ par, sobram graus ímpares demais, e a regra já responde.

!!! cuidado "Cuidado"

    Se nenhuma aresta falta e as duas partes não são vazias, a resposta é `N`: $a$ e $b$ estão em posições vizinhas, e o par deles precisaria de uma aresta. E a conexidade importa: é possível gastar as arestas em volta de $a$ e deixar o resto isolado.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2 + P + Q}$

**Memória:** $\bigO{N^2}$

</div>

## Código

```cpp title="Apple Pie"
--8<-- "editoriais/final2025/a.cpp"
```

**No guia:** [Seção 7.10](../../07-grafos/euler.md).
