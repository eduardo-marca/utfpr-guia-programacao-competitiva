---
title: "Way Too Long Words"
description: "Editorial em português de Way Too Long Words, do Codeforces."
problema: https://codeforces.com/problemset/problem/71/A
---

# Way Too Long Words

<!-- editorial:problema -->

## Enunciado resumido

São dadas $n$ palavras. Cada palavra com **mais de 10** letras deve ser trocada por uma abreviação: a primeira letra, a quantidade de letras entre a primeira e a última, e a última letra. As outras ficam como estão.

**Limites:** $1 \le n \le 100$, e cada palavra tem de 1 a 100 letras minúsculas. Tempo de 1 segundo e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma palavra com 10 letras é longa?

??? dica "Dica 2"

    Se a palavra tem $t$ letras, quantas ficam entre a primeira e a última?

## Solução

**Seguir a regra.** Para cada palavra com $t$ letras:

- se $t \le 10$, imprima a palavra;
- se $t > 10$, imprima a primeira letra, o número $t - 2$ (todas, menos a primeira e a última) e a última letra.

Em C++, `s.front()` e `s.back()` dão as duas letras, e `s.size()`, o tamanho.

!!! exemplo "Exemplo: três palavras do caso oficial"

    | Palavra | Letras | Saída |
    |---|---:|---|
    | `word` | 4 | `word` |
    | `localization` | 12 | `l10n` |
    | `internationalization` | 20 | `i18n` |

<div class="complexidade" markdown>

**Tempo:** $\bigO{S}$

**Memória:** $\bigO{S}$

</div>

$S$ é a soma dos tamanhos das palavras.

## Código

```cpp title="Way Too Long Words"
--8<-- "editoriais/problemas/cf-71a.cpp"
```

!!! cuidado "Erros comuns"

    -   Abreviar palavras com exatamente 10 letras. A regra é **mais de** 10.

    -   Imprimir o tamanho total em vez do tamanho menos 2.

    -   Imprimir `s[s.size()]` como última letra. Os índices começam em 0, e a última é `s[s.size() - 1]`.

**No guia:** [Seção 2.3](../../02-cpp-e-stl/sequenciais.md) (contêineres sequenciais e `string`).

**Testes:** o caso oficial e palavras com todos os tamanhos de 1 a 100. Sem envio ao juiz.
