---
title: "Circular RMQ"
description: "Editorial em português de Circular RMQ, do Codeforces."
problema: https://codeforces.com/problemset/problem/52/C
---

# Circular RMQ

<!-- editorial:problema -->

## Enunciado resumido

Um vetor **circular** $a_0, \dots, a_{n-1}$ recebe dois tipos de operação: somar $v$ a todos os elementos de um trecho e perguntar o menor valor de um trecho. Um trecho com $lf > rg$ dá a volta: com $n = 5$, o trecho de $3$ a $1$ tem os índices $3, 4, 0, 1$.

Uma linha com dois números é uma pergunta, e uma linha com três números é uma soma.

**Limites:** $1 \le n \le 200\,000$, até $200\,000$ operações, valores iniciais e somas entre $-10^6$ e $10^6$. Tempo de 1,5 segundo e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Esqueça o círculo. Que estrutura soma em um trecho e responde o mínimo de um trecho?

??? dica "Dica 2"

    Um trecho que dá a volta pode ser escrito com dois trechos comuns.

??? dica "Dica 3"

    Na leitura, como descobrir se a linha tem dois ou três números?

## Solução

**Por que a ideia direta falha.** Percorrer o trecho em cada operação custa até $200\,000$ passos. Com $200\,000$ operações, são $4 \cdot 10^{10}$.

**Desfazer o círculo.** Se $lf \le rg$, o trecho é comum. Se $lf > rg$, ele é a união de dois trechos comuns: de $lf$ até $n - 1$ e de $0$ até $rg$. Uma soma é feita nos dois. Uma pergunta é o menor dos dois mínimos.

<figure class="figura" markdown="span">
![Vetor 5 2 7 4 9 1. O trecho de 4 até 1 é formado pelos índices 4 e 5 e pelos índices 0 e 1.](../../assets/figuras/editoriais/problemas/cf-52c.svg){ .diagrama }
</figure>

No exemplo da figura, o trecho de $4$ a $1$ tem mínimo $\min(\min(9, 1), \min(5, 2)) = 1$.

**A estrutura.** Uma *segment tree* guarda o mínimo de cada pedaço do vetor. Para somar em um trecho sem visitar todos os elementos, usamos a ideia preguiçosa: quando um nó está todo dentro do trecho, somamos $v$ ao seu mínimo, anotamos $v$ no nó e **não descemos**. Somar $v$ a todos os elementos soma $v$ ao mínimo, por isso a conta fecha.

**Sem empurrar a anotação.** O código usa uma variação curta: a anotação fica no nó para sempre. O mínimo de um nó é o menor dos filhos **mais** a anotação do próprio nó. Na consulta, quem desce por um nó soma a anotação dele na volta. Isso funciona porque somas podem ser feitas em qualquer ordem.

**A leitura.** As operações não dizem o tipo. Lemos a linha inteira e tentamos extrair três números. Se o terceiro existe, é uma soma.

!!! exemplo "Exemplo: o caso oficial, com vetor $1, 2, 3, 4$"

    | Operação | Trechos comuns | Resultado |
    |---|---|---|
    | mínimo de 3 a 0 | $[3,3]$ e $[0,0]$ | $\min(4, 1) = 1$ |
    | soma $-1$ de 3 a 0 | $[3,3]$ e $[0,0]$ | vetor $0, 2, 3, 3$ |
    | mínimo de 0 a 1 | $[0,1]$ | $0$ |
    | mínimo de 2 a 1 | $[2,3]$ e $[0,1]$ | $\min(3, 0) = 0$ |

<div class="complexidade" markdown>

**Tempo:** $\bigO{(n + m) \log n}$

**Memória:** $\bigO{n}$

</div>

Aqui, $m$ é o número de operações.

## Código

```cpp title="Circular RMQ"
--8<-- "editoriais/problemas/cf-52c.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int`. Com $200\,000$ somas de $10^6$, um valor chega a $2 \cdot 10^{11}$.

    -   Esquecer o resto da linha depois de ler $m$. O primeiro `getline` leria uma linha vazia.

    -   Inverter $lf$ e $rg$ quando $lf > rg$. O trecho entre eles é justamente o que **não** foi pedido.

    -   Usar um valor neutro pequeno demais no mínimo, como $10^9$.

**No guia:** [Seção 5.6](../../05-estruturas-de-dados/segtree-lazy.md) (propagação preguiçosa).

**Testes:** o caso oficial, 300 casos aleatórios com 30 operações cada contra um vetor simples e um caso com $n = m = 200\,000$ e trechos que dão a volta (0,15 s). Sem envio ao juiz.
