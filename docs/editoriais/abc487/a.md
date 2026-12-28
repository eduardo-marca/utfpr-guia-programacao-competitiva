---
title: "Inch"
description: "Editorial em português de Inch, do AtCoder Beginner Contest 487."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Inch

<!-- editorial:abc487/a -->

## Enunciado resumido

Uma polegada tem exatamente $2{,}54$ cm. Uma pessoa mede $A$ polegadas e outra mede $B$ centímetros. Imprima `A` se a primeira é mais alta e `B` se a segunda é mais alta.

**Limites:** $1 \le A \le 100$; $1 \le B \le 300$; valores inteiros. As duas alturas são sempre diferentes.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Coloque as duas alturas na mesma unidade.

??? dica "Dica 2"

    Dá para escolher uma unidade em que as duas sejam números inteiros?

## Solução

A primeira pessoa mede $2{,}54 \cdot A$ centímetros, e basta comparar com $B$. Para não usar números quebrados, multiplicamos os dois lados por $100$:

$$
2{,}54 \cdot A > B \iff 254 \cdot A > 100 \cdot B.
$$

Agora a conta é toda com inteiros, sem nenhum arredondamento.

!!! exemplo "Exemplo: os dois exemplos do enunciado"

    Com $A = 40$ e $B = 123$, comparamos $254 \cdot 40 = 10160$ com $12300$: a resposta é `B`.

    Com $A = 67$ e $B = 167$, comparamos $254 \cdot 67 = 17018$ com $16700$: a resposta é `A`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Inch"
--8<-- "editoriais/abc487/a.cpp"
```

A versão com `double` também funcionaria: quando as alturas são diferentes, a diferença é de pelo menos $0{,}01$ cm, muito maior que o erro de arredondamento. Ainda assim, passar para inteiros é um bom hábito, porque dispensa essa análise.

!!! cuidado "Erros comuns"

    -   Guardar $2{,}54 \cdot A$ numa variável `int`. Com $A = 40$ e $B = 101$, os $101{,}6$ cm viram $101$, e o programa vê um empate que não existe.

    -   Imprimir a altura maior em vez da letra.

**No guia:** [Seção 2.2](../../02-cpp-e-stl/tipos.md) (tipos numéricos) e [Seção 15.1](../../15-geometria/precisao.md), sobre os cuidados com ponto flutuante.

**Testes:** os 2 exemplos oficiais e todas as entradas válidas, contra a soma das alturas unidade por unidade. Sem envio ao juiz.
