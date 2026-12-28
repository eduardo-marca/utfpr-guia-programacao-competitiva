---
title: "Same Side"
description: "Editorial em português de Same Side, do AtCoder Beginner Contest 485."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Same Side

<!-- editorial:abc485/a -->

## Enunciado resumido

Numa estrada reta, a casa de Takahashi fica na coordenada $0$, o supermercado na coordenada $A$ e a estação na coordenada $B$. Imprima `Yes` se o supermercado e a estação ficam na mesma direção para quem sai da casa, e `No` caso contrário.

**Limites:** $-100 \le A, B \le 100$; $A \ne 0$; $B \ne 0$; $A \ne B$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que o sinal de uma coordenada diz sobre a direção?

??? dica "Dica 2"

    A distância até a casa faz diferença?

## Solução

Coordenadas positivas ficam a leste da casa, e negativas, a oeste. Os dois lugares estão na mesma direção exatamente quando $A$ e $B$ têm o mesmo sinal. Como nenhum dos dois é $0$, basta comparar as respostas de “$A > 0$?” e “$B > 0$?”.

Outra forma é olhar o produto: $A \cdot B > 0$ se e só se os sinais são iguais.

!!! exemplo "Exemplo: os três exemplos do enunciado"

    Com $A = 40$ e $B = -20$, os sinais são diferentes: `No`.

    Com $A = -3$ e $B = -5$, os dois são negativos: `Yes`.

    Com $A = 9$ e $B = 19$, os dois são positivos: `Yes`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Same Side"
--8<-- "editoriais/abc485/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Testar só o caso em que os dois são positivos e esquecer que dois negativos também ficam do mesmo lado.

    -   Imprimir `YES` ou `yes`. A saída pedida é `Yes`, só com a primeira letra maiúscula.

**No guia:** [Seção 2.1](../../02-cpp-e-stl/recursos.md).

**Testes:** os 3 exemplos oficiais e todas as entradas válidas, contra uma conta com distâncias. Sem envio ao juiz.
