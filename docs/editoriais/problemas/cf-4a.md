---
title: "Watermelon"
description: "Editorial em português de Watermelon, do Codeforces."
problema: https://codeforces.com/problemset/problem/4/A
---

# Watermelon

<!-- editorial:problema -->

## Enunciado resumido

Uma melancia pesa $w$ quilos. É possível dividi-la em duas partes, as duas com um número **par** e positivo de quilos? As partes não precisam ser iguais.

**Limites:** $1 \le w \le 100$. Tempo de 1 segundo e memória de 64 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A soma de dois números pares é par ou ímpar?

??? dica "Dica 2"

    Teste os valores pequenos à mão. Algum número par não funciona?

## Solução

**Os ímpares não servem.** A soma de dois pares é sempre par. Se $w$ é ímpar, não há como.

**Os pares servem, menos um.** Se $w$ é par, separe 2 quilos. Sobram $w - 2$, que também é par. Só falta que essa parte seja positiva, o que exige $w > 2$. Com $w = 2$, a única divisão em partes positivas é $1 + 1$, e 1 é ímpar.

!!! exemplo "Exemplo: alguns pesos"

    | $w$ | Divisão | Resposta |
    |---:|---|:---:|
    | 2 | só $1 + 1$ | `NO` |
    | 4 | $2 + 2$ | `YES` |
    | 5 | par + par nunca dá 5 | `NO` |
    | 8 | $2 + 6$ | `YES` |

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

Como $w \le 100$, testar todas as divisões também passa. É uma boa forma de conferir a regra.

## Código

```cpp title="Watermelon"
--8<-- "editoriais/problemas/cf-4a.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o caso $w = 2$. É o erro mais comum deste problema.

    -   Achar que as partes precisam ser iguais, e responder `NO` para $w = 6$.

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md) (lendo e analisando um problema).

**Testes:** todos os pesos de 1 a 100, inclusive o do caso oficial, contra o teste de todas as divisões. Sem envio ao juiz.
