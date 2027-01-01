---
title: "Integer Division"
description: "Editorial em português de Integer Division, do AtCoder Beginner Contest 239, problema B."
problema: https://atcoder.jp/contests/abc239/tasks/abc239_b
---

# Integer Division

<!-- editorial:problema -->

## Enunciado resumido

Dado um inteiro $X$, imprima $\lfloor X / 10 \rfloor$, o maior inteiro que não passa de $X / 10$.

**Limites:** $-10^{18} \le X \le 10^{18}$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quanto é $\lfloor -2{,}4 \rfloor$? E quanto o C++ dá para `-24 / 10`?

??? dica "Dica 2"

    O `double` guarda todos os algarismos de um número com 18 dígitos?

## Solução

**O que o C++ faz.** A divisão de inteiros corta a parte decimal, ou seja, arredonda em direção ao zero. Para positivos, isso é o piso. Para negativos, não:

| $X$ | $X / 10$ exato | C++: `X / 10` | Piso pedido |
|---:|---:|---:|---:|
| 47 | 4,7 | 4 | 4 |
| −24 | −2,4 | **−2** | **−3** |
| −30 | −3 | −3 | −3 |

**A correção.** O C++ erra só quando o número é negativo **e** a divisão tem resto. Nesse caso, o piso fica uma unidade abaixo.

Em C++, o resto tem o sinal do dividendo: `-24 % 10` é `-4`, e `-30 % 10` é 0. Então a condição `x % 10 < 0` reconhece exatamente os casos que precisam de ajuste.

**Por que não usar `floor`.** A função trabalha com `double`, que guarda só cerca de 16 algarismos. Com $X = 987654321987654321$, o resultado de `floor(x / 10.0)` é 98765432198765424, e o certo é 98765432198765432. Fique nos inteiros.

!!! exemplo "Exemplo: $X = -24$"

    1. `x / 10` dá $-2$.
    2. `x % 10` dá $-4$, que é negativo.
    3. Desce um: a resposta é $-3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Integer Division"
--8<-- "editoriais/problemas/abc239-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Ler em `int`, que só vai até cerca de $2 \cdot 10^9$.

    -   Subtrair 1 de todo negativo. Com $-30$, a divisão é exata, e a resposta é $-3$.

**No guia:** [Seção 2.2](../../02-cpp-e-stl/tipos.md) (tipos numéricos, *overflow* e precisão).

**Testes:** os 5 casos oficiais, todos os valores de $-60$ a 60, os extremos e 100 valores aleatórios grandes. Sem envio ao juiz.
