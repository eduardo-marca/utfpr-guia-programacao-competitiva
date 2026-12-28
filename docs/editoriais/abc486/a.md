---
title: "Phonetic Alphabet"
description: "Editorial em português de Phonetic Alphabet, do AtCoder Beginner Contest 486."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Phonetic Alphabet

<!-- editorial:abc486/a -->

## Enunciado resumido

É dada uma string $S$ de $N$ letras, todas `A`, `B` ou `C`. Troque cada `A` por `Alpha`, cada `B` por `Bravo` e cada `C` por `Charlie`, e imprima as palavras na ordem, separadas por espaços.

**Limites:** $1 \le N \le 100$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Cada letra pode ser traduzida sem olhar para as outras.

??? dica "Dica 2"

    Em vez de três `if`, dá para guardar as palavras em um vetor. Que conta transforma a letra no índice?

## Solução

Percorremos $S$ da esquerda para a direita e imprimimos a palavra de cada letra. Os caracteres `A`, `B` e `C` têm códigos consecutivos, então `s[i] - 'A'` vale $0$, $1$ ou $2$: é a posição da palavra no vetor `palavra`. Uma sequência de `if` também resolve.

!!! exemplo "Exemplo: segundo exemplo do enunciado"

    Em $S = \texttt{CCABAC}$, os índices são $2, 2, 0, 1, 0, 2$, e a saída é `Charlie Charlie Alpha Bravo Alpha Charlie`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Phonetic Alphabet"
--8<-- "editoriais/abc486/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o espaço entre as palavras ou imprimir uma por linha.

    -   Errar a grafia: é `Alpha`, com `ph`, e só a inicial é maiúscula.

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md), sobre a leitura do enunciado e o formato da saída.

**Testes:** os 2 exemplos oficiais e todas as strings de até 6 letras, conferidas pela tradução inversa. Sem envio ao juiz.
