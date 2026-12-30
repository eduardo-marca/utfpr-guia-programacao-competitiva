---
title: "Atenção à Reunião"
description: "Editorial em português de Atenção à Reunião, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Atenção à Reunião

<!-- editorial:sbc2024/a -->

## Enunciado resumido

Os $n$ diretores falam em sequência, todos pelo mesmo tempo inteiro $d$, com $1$ minuto de intervalo entre duas falas. Qual é o maior $d$ para que a reunião dure no máximo $k$ minutos? **Limites:** $n \le 100$; $n \le k \le 1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Com $n$ falas, quantos intervalos há entre elas?

??? dica "Dica 2"

    Escreva a duração total em função de $d$ e isole o $d$.

## Solução

São $n$ falas e $n - 1$ intervalos: $n d + (n - 1) \le k$, então $d = \floor{(k - n + 1) / n}$. No exemplo, $n = 7$ e $k = 120$ dão $114 / 7$, ou seja, $16$. O erro comum é contar $n$ intervalos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Atenção à Reunião"
--8<-- "editoriais/sbc2024/a.cpp"
```

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md).
