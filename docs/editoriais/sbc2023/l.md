---
title: "Lexicograficamente Agradável"
description: "Editorial em português de Lexicograficamente Agradável, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Lexicograficamente Agradável

<!-- editorial:sbc2023/l -->

## Enunciado resumido

Dada uma string $s$ de letras minúsculas e um inteiro $k$, você pode trocar $s_i$ com $s_{i+k}$ quantas vezes quiser, para qualquer $i$. Qual é a menor string, em ordem lexicográfica, que dá para obter? **Limites:** $1 \le k < |s| \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A partir da posição $r$, a que posições uma letra pode chegar?

??? dica "Dica 2"

    Dentro de uma dessas cadeias, que ordenações as trocas de vizinhos conseguem? Uma cadeia interfere na outra?

## Solução

As posições $r, r + k, r + 2k, \ldots$ formam uma cadeia em que só se trocam vizinhos. Trocas de vizinhos bastam para qualquer ordenação (é o *bubble sort*), e cadeias diferentes nunca se misturam. Então cada cadeia pode ser ordenada separadamente, e ordenar todas dá a menor string: em cada posição fica a menor letra possível, dadas as anteriores.

No exemplo `njoab` com $k = 2$, as cadeias são `nob` e `ja`; ordenadas, `bno` e `aj`, que intercaladas dão `banjo`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Lexicograficamente Agradável"
--8<-- "editoriais/sbc2023/l.cpp"
```

**No guia:** [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md).
