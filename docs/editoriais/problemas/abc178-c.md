---
title: "Ubiquity"
description: "Editorial em português de Ubiquity, do AtCoder Beginner Contest 178, problema C."
problema: https://atcoder.jp/contests/abc178/tasks/abc178_c
---

# Ubiquity

<!-- editorial:problema -->

## Enunciado resumido

Conte as sequências de $N$ algarismos, de 0 a 9, que têm pelo menos um 0 e pelo menos um 9. Responda módulo $10^9 + 7$.

**Limites:** $1 \le N \le 10^6$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Contar "pelo menos um" direto é difícil. É fácil contar o quê?

??? dica "Dica 2"

    Do total, tire as sequências sem 0 e as sem 9. Alguma foi tirada duas vezes?

## Solução

**Contar o contrário.** Há $10^N$ sequências ao todo. As ruins são as que não têm 0 ou não têm 9. Contar sequências **sem** um algarismo é fácil: sobram 9 opções por posição.

- sem 0: $9^N$;
- sem 9: $9^N$;
- sem 0 e sem 9: $8^N$.

**Corrigir a repetição.** Ao tirar as sem 0 e depois as sem 9, as que não têm nenhum dos dois foram descontadas duas vezes. Some de volta uma vez:

$$10^N - 2 \cdot 9^N + 8^N$$

É a **inclusão-exclusão** com dois conjuntos.

!!! exemplo "Exemplo: $N = 2$"

    $100 - 2 \cdot 81 + 64 = 2$. As duas sequências são 09 e 90.

**O módulo.** Aplique o resto a cada multiplicação. Depois da subtração, o resultado pode ficar negativo, mesmo com a conta certa, porque os restos perdem a ordem de tamanho. Some $10^9 + 7$ antes do último resto.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

Com exponenciação rápida, o tempo cai para $\log N$. Com $N \le 10^6$, o laço simples basta.

## Código

```cpp title="Ubiquity"
--8<-- "editoriais/problemas/abc178-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Escolher uma posição para o 0, outra para o 9 e completar com $10^{N-2}$. Sequências com vários zeros seriam contadas mais de uma vez.

    -   Esquecer de somar $8^N$ de volta.

    -   Imprimir um número negativo.

**No guia:** [Seção 11.4](../../11-combinatoria-e-probabilidade/inclusao-exclusao.md) (inclusão-exclusão).

**Testes:** os 3 casos oficiais, $N$ de 1 a 5 contra a geração de todas as sequências e três casos grandes. Sem envio ao juiz.
