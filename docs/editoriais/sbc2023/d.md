---
title: "Desvio"
description: "Editorial em português de Desvio, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Desvio

<!-- editorial:sbc2023/d -->

## Enunciado resumido

Num mapa com $n$ cidades e ruas de mão dupla de comprimentos positivos, imprima, para cada rua $u$–$v$, o tamanho do menor caminho de $u$ a $v$ que não usa essa rua, ou $-1$ se não houver. **Limites:** $n \le 300$; comprimentos até $10^6$; no máximo uma rua por par.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Um Dijkstra por rua é caro demais. Quantos você consegue fazer se cada um sair de uma cidade?

??? dica "Dica 2"

    Em que lugar do caminho de $u$ a $v$ a própria rua $u$–$v$ poderia aparecer?

??? dica "Dica 3"

    Só importa o primeiro vizinho do caminho. Quantas distâncias por vértice bastam, se no máximo um primeiro vizinho é proibido?

## Solução

**Um Dijkstra por rua é demais.** Há até $44\,850$ ruas. Um Dijkstra denso por rua faria cerca de $4 \cdot 10^9$ passos.

**Quando um caminho usa a rua.** Um caminho simples de $u$ a $v$ que passa pela rua $u$–$v$ é só essa rua: para usá-la, ele teria de estar em $u$, que é o começo. Então “não usar a rua” é o mesmo que “**não começar** por ela”.

**Dois rótulos.** Fixe a origem $s$. Para cada vértice, guarde as duas menores distâncias cujos caminhos têm *primeiro vizinho* diferente. Para a rua $s$–$v$, a resposta é o melhor rótulo de $v$ cujo primeiro vizinho não é $v$. Dois rótulos bastam, pois no máximo um é proibido. E eles se propagam como no Dijkstra comum: se um terceiro vizinho fosse necessário em $v$ passando por $u$, um dos dois rótulos de $u$ já daria algo melhor ou igual.

**Implementação.** Cada vértice é finalizado no máximo duas vezes, e o Dijkstra sem heap custa $\bigO{n^2}$ por origem. A origem não recebe rótulo: voltar a ela nunca ajuda. No pior caso, o programa levou cerca de $0{,}4$ s no nosso teste.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^3}$

**Memória:** $\bigO{n^2}$

</div>

## Código

```cpp title="Desvio"
--8<-- "editoriais/sbc2023/d.cpp"
```

**No guia:** [Seção 7.5](../../07-grafos/menor-caminho.md).
