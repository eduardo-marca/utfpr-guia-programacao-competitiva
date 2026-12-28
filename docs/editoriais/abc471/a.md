---
title: "Nine or Nein"
description: "Editorial em português de Nine or Nein, do AtCoder Beginner Contest 471."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Nine or Nein

<!-- editorial:abc471/a -->

## Enunciado resumido

Dados dois inteiros positivos $A$ e $B$, responda `Nine` se pelo menos um dos valores $A + B$, $A - B$, $A \times B$ e $A \div B$ é igual a $9$. Caso contrário, responda `Nein`. A divisão é a exata, com fração se for preciso.

**Limites:** $1 \le A, B \le 100$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Três das quatro contas são diretas. Qual delas se comporta em C++ de um jeito diferente da matemática?

??? dica "Dica 2"

    Como escrever $A \div B = 9$ sem usar divisão?

## Solução

Basta testar as quatro contas e responder `Nine` se alguma der $9$. O cuidado está na divisão. Em C++, `a / b` entre inteiros descarta a parte fracionária. O segundo exemplo foi escolhido para pegar esse erro: $66 / 7$ vale $9{,}43$ na matemática, mas `66 / 7` vale $9$.

Como $B$ é positivo, $A \div B = 9$ é o mesmo que $A = 9B$. Essa conta usa só inteiros e não tem arredondamento.

!!! exemplo "Exemplo: terceiro exemplo do enunciado"

    Com $A = 9$ e $B = 1$, a soma é $10$ e a diferença é $8$. O produto é $9$, e isso já basta. A divisão também serve, pois $9 = 9 \cdot 1$. A resposta é `Nine`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Nine or Nein"
--8<-- "editoriais/abc471/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Testar `a / b == 9`. A condição aceita $66$ e $7$, e a resposta certa é `Nein`.

    -   Testar também $B - A$. O enunciado só fala em $A - B$: com $A = 1$ e $B = 10$, a resposta é `Nein`.

    -   Trocar as palavras de saída, que só diferem em duas letras.

**No guia:** [Seção 2.2](../../02-cpp-e-stl/tipos.md), sobre os tipos numéricos do C++.

**Testes:** os 4 exemplos oficiais e os $10\,000$ pares possíveis contra uma verificação que usa o resto da divisão. Sem envio ao juiz.
