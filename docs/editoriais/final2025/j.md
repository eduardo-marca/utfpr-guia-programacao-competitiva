---
title: "Judgmental Crowd"
description: "Editorial em português de Judgmental Crowd, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Judgmental Crowd

<!-- editorial:final2025/j -->

## Enunciado resumido

Numa string $S$, cada ocorrência de `ha` vale $1$ ponto, cada `boooo` vale $-1$ e cada `bravo` vale $3$. Qual é o total? **Limite:** $|S| \le 1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Com $|S| \le 1000$, dá para testar cada posição como começo de cada palavra?

??? dica "Dica 2"

    Que função da `string` compara um trecho sem que você precise tratar o fim dela?

## Solução

Para cada posição, compare o trecho que começa nela com as três palavras. O `compare` com posição e tamanho não sai dos limites da string: no fim, ele compara um trecho mais curto, que é diferente.

<div class="complexidade" markdown>

**Tempo:** $\bigO{|S|}$

**Memória:** $\bigO{|S|}$

</div>

## Código

```cpp title="Judgmental Crowd"
--8<-- "editoriais/final2025/j.cpp"
```

**No guia:** [Seção 14.1](../../14-strings/fundamentos.md).
