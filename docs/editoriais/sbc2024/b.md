---
title: "Bacon Number"
description: "Editorial em português de Bacon Number, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Bacon Number

<!-- editorial:sbc2024/b -->

## Enunciado resumido

São $n \le 100$ filmes e $m \le 10^6$ atores, com os elencos somando até $10^6$. Para cada uma de $q \le 10^4$ consultas $(x, y)$, imprima uma sequência que alterna atores e filmes, começa em $x$, termina em $y$ e em que cada filme tem os dois atores vizinhos, ou $-1$ se não existir. Qualquer sequência válida serve.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Compare as quantidades: $10^6$ atores e só $100$ filmes. Em qual dos lados fazer a busca?

??? dica "Dica 2"

    Que informação guardar para cada par de filmes, para escrever a resposta depois?

??? dica "Dica 3"

    Os dois atores da consulta podem ter vários filmes. Como começar a BFS de todos ao mesmo tempo?

## Solução

**Qual lado é pequeno?** Uma BFS por consulta no grafo de atores e filmes custaria $10^4 \times 10^6$. Mas há só $100$ filmes: o caminho pode ser procurado **entre os filmes**, ligando dois que têm um ator em comum e guardando um desses atores para a resposta.

**Montar o grafo.** Ao ler o filme $f$, para cada ator dele, ligue $f$ a todos os filmes anteriores desse ator. Como cada ator tem no máximo $100$ filmes, são no máximo $100$ passos por item da entrada.

**Consulta.** Faça uma BFS que começa em *todos* os filmes de $y$ e pare no primeiro filme de $x$ que sair da fila. Seguindo os pais a partir dele, a sequência sai na ordem certa, de $x$ para $y$. Cada BFS olha a matriz $100 \times 100$ uma vez.

**Por que o mais curto.** Num caminho mínimo nenhum ator se repete: se o mesmo ator aparecesse duas vezes, os filmes entre elas poderiam ser pulados.

<div class="complexidade" markdown>

**Tempo:** $\bigO{100 \cdot E + 100^2 q} \text{, com } E \text{ a soma dos elencos}$

**Memória:** $\bigO{E + 100^2}$

</div>

## Código

```cpp title="Bacon Number"
--8<-- "editoriais/sbc2024/b.cpp"
```

**No guia:** [Seção 7.2](../../07-grafos/bfs.md).
