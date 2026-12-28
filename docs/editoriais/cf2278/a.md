---
title: "Fraction and Six"
description: "Editorial em português de Fraction and Six, do Codeforces Round 1131 (Div. 3)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Fraction and Six

<!-- editorial:cf2278/a -->

## Enunciado resumido

As letras da string $p$ são variáveis multiplicadas no numerador de uma fração, e as da string $q$, no denominador. A ordem das letras não importa. Uma ocorrência de uma letra em $p$ pode ser cancelada com uma ocorrência da mesma letra em $q$. Diga se é possível cancelar até sobrar exatamente `six`, em alguma ordem, no numerador e nada no denominador.

**Limites:** até $100$ casos de teste; $p$ e $q$ têm de $1$ a $100$ letras minúsculas.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se a letra `a` aparece $5$ vezes em cima e $3$ embaixo, o que sobra dela depois de todos os cancelamentos?

??? dica "Dica 2"

    Para cada letra, que diferença entre as duas quantidades é necessária para sobrar `six`?

## Solução

Para cada letra $c$, chame de *saldo* o número de vezes que ela aparece em $p$ menos o número de vezes que aparece em $q$. Um cancelamento tira uma ocorrência de cada lado, portanto **não muda o saldo**.

No fim, queremos uma ocorrência de `s`, uma de `i` e uma de `x` no numerador, e o denominador vazio. O saldo dessas três letras é $1$, e o das outras é $0$. Como o saldo nunca muda, ele já precisa ser esse no começo.

A condição também basta. Se o saldo de uma letra é $0$, todas as suas ocorrências se cancelam. Se é $1$, sobra exatamente uma, no numerador.

**Uma ideia que falha.** Verificar apenas se `s`, `i` e `x` aparecem em $p$ ignora o que resta no denominador e as letras extras. No segundo caso do exemplo oficial, $p$ contém as três letras, mas o `i` e os dois `x` são cancelados.

!!! exemplo "Exemplo: dois casos do exemplo oficial"

    Com $p = \texttt{sinx}$ e $q = \texttt{n}$, o saldo de `n` é $1 - 1 = 0$, e os de `s`, `i` e `x` são $1$. A resposta é `YES`.

    Com $p = \texttt{xixsms}$ e $q = \texttt{mixsxim}$, os saldos são:

    | letra | `s` | `i` | `x` | `m` |
    |---|---|---|---|---|
    | em $p$ | 2 | 1 | 2 | 1 |
    | em $q$ | 1 | 2 | 2 | 2 |
    | saldo | $1$ | $-1$ | $0$ | $-1$ |

    Sobram `i` e `m` no denominador. A resposta é `NO`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Fraction and Six"
--8<-- "editoriais/cf2278/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Não verificar as letras fora de `six`: o saldo delas precisa ser zero.

    -   Aceitar saldo maior que $1$ em `s`, `i` ou `x`. Com $p = \texttt{ssix}$ e um $q$ sem `s`, sobra um `s` a mais.

    -   Não zerar os contadores entre os casos de teste.

**No guia:** [Seção 2.3](../../02-cpp-e-stl/sequenciais.md) (vetores de tamanho fixo) e [Seção 14.1](../../14-strings/fundamentos.md).

**Testes:** o exemplo oficial (5 casos) e $20000$ casos aleatórios contra a simulação dos cancelamentos, par a par. Sem envio ao juiz.
