---
title: "Appender"
description: "Editorial em português de Appender, do AtCoder Beginner Contest 476."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Appender

<!-- editorial:abc476/a -->

## Enunciado resumido

É dada uma palavra $S$. Se ela termina com `e`, acrescente `r` ao fim. Caso contrário, acrescente `er`. Imprima o resultado.

**Limites:** $S$ tem de $1$ a $10$ letras minúsculas.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Qual é a única letra de $S$ que importa para a decisão?

??? dica "Dica 2"

    O que os dois casos têm em comum no fim da palavra pronta?

## Solução

Nos dois casos, o resultado termina com `er`. A diferença é só se o `e` já está lá. Então fazemos em dois passos: se a última letra não é `e`, acrescentamos um `e`; depois, acrescentamos `r` sempre.

Em C++, `s.back()` é a última letra de uma string não vazia, e o enunciado garante que $S$ tem pelo menos uma letra.

!!! exemplo "Exemplo: os três exemplos do enunciado"

    `live` termina com `e` e vira `liver`.

    `femur` termina com `r`. Recebe o `e`, depois o `r`, e vira `femurer`.

    `chimpanzee` termina com `e` e vira `chimpanzeer`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\abs{S}}$

**Memória:** $\bigO{\abs{S}}$

</div>

## Código

```cpp title="Appender"
--8<-- "editoriais/abc476/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Procurar um `e` em qualquer lugar da palavra. Em `femur` há um `e`, mas não no fim.

    -   Comparar com `"e"`, entre aspas duplas. `s.back()` é um `char`, e a comparação é com `'e'`.

    -   Ler a posição `s[s.size()]`, que fica depois da última letra.

**No guia:** [Seção 2.3](../../02-cpp-e-stl/sequenciais.md), sobre `string`.

**Testes:** os 3 exemplos oficiais, todas as palavras de até 3 letras e 2000 palavras aleatórias de até 10 letras, conferindo o começo, o fim e o tamanho da resposta. Sem envio ao juiz.
