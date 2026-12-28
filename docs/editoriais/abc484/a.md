---
title: "Chocolate Bar Count"
description: "Editorial em português de Chocolate Bar Count, do AtCoder Beginner Contest 484."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Chocolate Bar Count

<!-- editorial:abc484/a -->

## Enunciado resumido

Uma barra de chocolate tem $30$ linhas e $30$ colunas de pedaços. Primeiro retiramos a última linha $B$ vezes; depois, a última coluna $R$ vezes. Calcule quantos pedaços sobram.

**Limites:** $1 \le B, R \le 29$, inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Que forma tem o chocolate depois das retiradas?

??? dica "Dica 2"

    Quantas linhas e quantas colunas ela tem?

## Solução

Retirar linhas e colunas das bordas sempre deixa um retângulo. Sobram $30 - B$ linhas e $30 - R$ colunas, então a resposta é

$$
(30 - B)(30 - R).
$$

Quem prefere subtrair o que saiu precisa de cuidado. São $30B$ pedaços nas linhas, mas cada coluna retirada depois já está mais curta e leva só $30 - B$ pedaços. A conta $900 - 30B - 30R$ desconta duas vezes o canto comum, que tem $B \cdot R$ pedaços.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $B = 8$ e $R = 8$, sobram $22$ linhas e $22$ colunas, ou seja, $22 \cdot 22 = 484$ pedaços. A conta errada daria $900 - 240 - 240 = 420$, que são $8 \cdot 8 = 64$ a menos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Chocolate Bar Count"
--8<-- "editoriais/abc484/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Descontar $30R$ pelas colunas, sem notar que elas já perderam $B$ pedaços cada uma.

    -   Esquecer os parênteses: `30 - b * 30 - r` é outra conta.

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md), sobre a leitura do enunciado.

**Testes:** os 3 exemplos oficiais e todas as $841$ entradas possíveis contra uma simulação das retiradas. Sem envio ao juiz.
