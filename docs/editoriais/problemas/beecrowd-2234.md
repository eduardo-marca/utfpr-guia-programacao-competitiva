---
title: "Cachorros-Quentes"
description: "Editorial em português de Cachorros-Quentes, da primeira fase da Maratona SBC de 2016."
problema: https://judge.beecrowd.com/pt/problems/view/2234
---

# Cachorros-Quentes

<!-- editorial:problema -->

## Enunciado resumido

Uma competição teve $P$ participantes, que comeram juntos $H$ cachorros-quentes. Imprima a média por participante, com exatamente duas casas decimais, arredondada se preciso.

**Limites:** $1 \le H, P \le 1000$. Tempo de 1 segundo e memória de 1024 MB no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A conta é $H / P$. O que acontece em C++ quando se dividem dois inteiros?

??? dica "Dica 2"

    Procure como imprimir um número com uma quantidade fixa de casas decimais. A função já faz o arredondamento.

## Solução

A média é $H / P$. A dificuldade está em dois detalhes da linguagem.

**A divisão precisa ser real.** Em C++, `10 / 90` com dois inteiros vale `0`: a parte decimal é descartada. Basta que um dos dois lados seja `double`, e por isso escrevemos `(double)h / p`.

**Exatamente duas casas.** `printf("%.2f")` arredonda para duas casas e completa com zeros: $2$ sai como `2.00`. Com `cout`, o equivalente é `cout << fixed << setprecision(2)`. Sem o `fixed`, o `setprecision` conta os algarismos significativos, e não as casas depois do ponto.

!!! exemplo "Exemplo: alguns casos da prova"

    | $H$ | $P$ | $H / P$ | Saída |
    |---|---|---|---|
    | 10 | 90 | $0{,}1111\dots$ | `0.11` |
    | 840 | 11 | $76{,}3636\dots$ | `76.36` |
    | 34 | 1000 | $0{,}034$ | `0.03` |
    | 35 | 1000 | $0{,}035$ | `0.04` |

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

**E nos empates exatos?** Em $1/8 = 0{,}125$, o valor fica bem no meio de $0{,}12$ e $0{,}13$. O `printf` usual escreve `0.12`, porque desempata para o algarismo par. O enunciado não diz como desempatar, e o código usa o arredondamento padrão da linguagem.

## Código

```cpp title="Cachorros-Quentes"
--8<-- "editoriais/problemas/beecrowd-2234.cpp"
```

!!! cuidado "Erros comuns"

    -   Escrever `(double)(h / p)`. A conversão acontece depois da divisão inteira, quando a parte decimal já se perdeu.

    -   Usar `setprecision(2)` sem `fixed`. O valor $76{,}36$ sairia como `76`.

    -   Imprimir com vírgula. A saída usa ponto.

**No guia:** [Seção 1.3](../../01-introducao/juizes.md) (vereditos do juiz) e [Seção 2.2](../../02-cpp-e-stl/tipos.md) (tipos e precisão).

**Testes:** os 5 exemplos oficiais. Sem envio ao juiz.
