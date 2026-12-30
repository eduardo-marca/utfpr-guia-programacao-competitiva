---
title: "Generating patterns"
description: "Editorial em português de Generating patterns, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Generating patterns

<!-- editorial:sbc2025/g -->

## Enunciado resumido

Um padrão tem $8$ bits. Partindo de $n$ zeros, cada operação aplica o padrão com XOR a partir de uma posição, de $-7$ a $n - 1$ (o que cai fora é ignorado). Dada a string final, encontre o padrão que a produz com menos operações e essa quantidade; no empate, o padrão de menor valor, lido como número binário. **Limites:** $8 \le n \le 4096$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos padrões existem? Vale a pena usar a mesma posição duas vezes?

??? dica "Dica 2"

    Fixe o padrão e percorra as células da esquerda para a direita. Se as operações anteriores já foram decididas, qual delas a célula atual força?

??? dica "Dica 3"

    Poucas operações no começo ficam livres, e quantas são depende dos zeros à esquerda do padrão. Some as simulações de todos os padrões: cabe no tempo?

## Solução

**Fixe o padrão.** São só $256$. Repetir uma operação na mesma posição a cancela, então cada posição é usada ou não.

**Da esquerda para a direita, quase tudo é forçado.** Seja $f$ o número de zeros no começo do padrão. A célula $i$ só é alcançada por operações que começam até a posição $i - f$. Se as anteriores já foram decididas, a célula $i$ força a última: usá-la ou não é o que acerta o bit.

**O que é livre.** Só as operações que começam antes de $-f$: são $7 - f$ posições, com $2^{7 - f}$ escolhas. As que começam depois de $n - 1 - f$ não alteram nada e não são usadas.

**A conta.** Há $2^{7-f}$ padrões com $f$ zeros no começo, cada um com $2^{7-f}$ escolhas livres: $4^7 + 4^6 + \cdots + 1 = 21\,845$ simulações de $n$ passos, cerca de $9 \cdot 10^7$ no total. Para cada passo ser rápido, guarde as $7$ últimas decisões numa máscara e consulte uma tabela com o efeito delas na célula atual. Interromper quando a contagem já não melhora a resposta ajuda na prática.

**Empates.** Percorra os padrões em ordem crescente e só troque quando a contagem for estritamente menor. Se a string é toda zero, o padrão `00000000` com nenhuma operação vence.

<div class="complexidade" markdown>

**Tempo:** $\bigO{4^7 \, n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Generating patterns"
--8<-- "editoriais/sbc2025/g.cpp"
```

**No guia:** Seções [4.1](../../04-paradigmas/busca-completa.md) e [3.8](../../03-tecnicas-fundamentais/bits.md).
