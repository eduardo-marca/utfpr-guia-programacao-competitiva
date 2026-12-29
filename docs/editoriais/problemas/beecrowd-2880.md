---
title: "Enigma"
description: "Editorial em português de Enigma, da primeira fase da Maratona SBC de 2018."
problema: https://judge.beecrowd.com/pt/problems/view/2880
---

# Enigma

<!-- editorial:problema -->

## Enunciado resumido

A máquina Enigma nunca trocava uma letra por ela mesma. São dadas uma mensagem cifrada e uma palavra que talvez esteja nela, chamada de *crib*. Uma posição é possível para o *crib* se, colocando a palavra ali, **nenhuma** letra coincide com a letra da mensagem que fica acima dela. Conte as posições possíveis.

**Limites:** a mensagem tem de $1$ a $10^4$ letras, e o *crib* tem no máximo o tamanho da mensagem. Só letras maiúsculas. Tempo de 1 segundo no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas posições o *crib* pode ocupar, se a mensagem tem $n$ letras e ele tem $m$?

??? dica "Dica 2"

    Calcule quantas comparações são necessárias no pior caso. Cabe em 1 segundo?

## Solução

**A força bruta resolve.** Este é um problema de fazer a conta antes de procurar algo complicado. O *crib* pode começar em $n - m + 1$ lugares, e testar um lugar custa até $m$ comparações:

$$
(n - m + 1) \cdot m.
$$

Esse produto é máximo quando $m$ é cerca de metade de $n$. Com $n = 10^4$, são $5001 \cdot 5000 \approx 2{,}5 \cdot 10^7$ comparações, o que é rápido.

**Testar uma posição.** Comparamos letra por letra. Uma coincidência já elimina a posição, e podemos parar ali.

!!! exemplo "Exemplo: mensagem `BANANA` e *crib* `NAB`"

    | Início | Trecho da mensagem | *Crib* | Coincide? | Possível |
    |---|---|---|---|---|
    | 1 | `BAN` | `NAB` | `A` na 2ª letra | não |
    | 2 | `ANA` | `NAB` | nenhuma | sim |
    | 3 | `NAN` | `NAB` | `N` e `A` | não |
    | 4 | `ANA` | `NAB` | nenhuma | sim |

    A resposta é $2$.

Repare que a condição é o contrário da busca de um padrão: lá, **todas** as letras precisam coincidir. Por isso, algoritmos como o KMP não se aplicam direto.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \cdot m}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Enigma"
--8<-- "editoriais/problemas/beecrowd-2880.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar as posições em que alguma letra é diferente. Todas precisam ser diferentes.

    -   Parar o laço uma posição antes. O último início é $n - m$, contando do zero.

    -   Fazer `n - m` com `size()` sem converter para `int`. O tipo não tem sinal e pode dar a volta.

**No guia:** [Seção 4.1](../../04-paradigmas/busca-completa.md) (busca completa) e [Seção 3.1](../../03-tecnicas-fundamentais/complexidade.md) (estimar o tempo antes de programar).

**Testes:** os 2 casos oficiais, 300 casos aleatórios contra outra implementação e um caso com $10^4$ letras e *crib* de $5000$ sem nenhuma coincidência (0,03 s). Sem envio ao juiz.
