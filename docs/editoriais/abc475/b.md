---
title: "Change"
description: "Editorial em português de Change, do AtCoder Beginner Contest 475."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Change

<!-- editorial:abc475/b -->

## Enunciado resumido

Há moedas de $1$, $10$ e $100$ ienes e cédulas de $1000$. Takahashi começa sem moedas e com cédulas à vontade, e faz $N$ compras. Na compra $i$, que custa $A_i$, ele usa só cédulas, na menor quantidade que cobre o preço, e recebe o troco com o menor número possível de moedas. Imprima quantas moedas de $1$, de $10$ e de $100$ ele tem no fim, nessa ordem.

**Limites:** $1 \le N \le 1000$; $1 \le A_i \le 10^5$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    As moedas recebidas são usadas em alguma compra seguinte?

??? dica "Dica 2"

    O valor pago é o primeiro múltiplo de $1000$ que não é menor que $A_i$. Como obter o troco com o operador de resto?

??? dica "Dica 3"

    O troco é menor que $1000$. O que os três algarismos dele dizem?

## Solução

Takahashi paga sempre com cédulas, então as compras são independentes. Basta somar as moedas de cada troco.

**Valor do troco.** Se $A_i$ não é múltiplo de $1000$, faltam $1000 - (A_i \bmod 1000)$ ienes para o próximo múltiplo. Se é, o troco é $0$. Um segundo resto junta os dois casos:

$$
\mathit{troco} = (1000 - A_i \bmod 1000) \bmod 1000.
$$

**Menor número de moedas.** No melhor troco há no máximo nove moedas de $1$, pois dez delas podem ser trocadas por uma de $10$. Pelo mesmo motivo, há no máximo nove de $10$. Só existe um jeito de formar o troco assim: as quantidades são os algarismos da centena, da dezena e da unidade.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    | $A_i$ | pago | troco | de 1 | de 10 | de 100 |
    |---|---|---|---|---|---|
    | 1296 | 2000 | 704 | 4 | 0 | 7 |
    | 110 | 1000 | 890 | 0 | 9 | 8 |
    | 1 | 1000 | 999 | 9 | 9 | 9 |
    | total |  |  | 13 | 18 | 24 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Change"
--8<-- "editoriais/abc475/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o segundo resto. Com $A_i = 2000$, a conta daria um troco de $1000$, isto é, dez moedas de $100$ que não existem.

    -   Imprimir na ordem errada. O enunciado pede primeiro as moedas de $1$ e, por último, as de $100$.

    -   Somar todos os preços e calcular um troco só. Cada compra é paga separadamente.

**No guia:** [Seção 10.3](../../10-teoria-dos-numeros/modular.md), sobre restos, e [Seção 4.4](../../04-paradigmas/gulosos.md), sobre escolhas gulosas.

**Testes:** os 2 exemplos oficiais, todos os preços de $1$ a $10^5$, um por vez, e 300 listas aleatórias, contra uma simulação que acha o menor número de moedas por programação dinâmica. Sem envio ao juiz.
