---
title: "On a Diet"
description: "Editorial em português de On a Diet, do AtCoder Beginner Contest 472."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# On a Diet

<!-- editorial:abc472/c -->

## Enunciado resumido

Durante $N$ dias, é servido um lanche por dia, e o do dia $i$ tem $A_i$ calorias. Takahashi decide na ordem dos dias. No dia $i$, ele come o lanche se, contando com ele, o total de calorias *comidas* nos últimos $M$ dias (do dia $\max(i - M + 1, 1)$ ao dia $i$) é no máximo $K$. Senão, ele pula o lanche. Para cada dia, diga se ele come.

**Limites:** $1 \le M \le N \le 2 \cdot 10^5$; $1 \le K \le 10^{15}$; $1 \le A_i \le 10^9$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    As decisões são forçadas: basta simular. O que você precisa saber no dia $i$ para decidir?

??? dica "Dica 2"

    Do dia $i - 1$ para o dia $i$, quais dias entram na janela e quais saem dela?

??? dica "Dica 3"

    Quando um dia sai da janela, quanto ele realmente contribuía para a soma?

## Solução

**Observação 1: só a soma importa.** Para decidir o dia $i$, basta a soma do que foi comido nos $M - 1$ dias anteriores. Os detalhes de cada dia não interessam.

**Observação 2: a soma muda pouco.** De um dia para o outro, a janela perde um único dia, o $i - M$, e ganha o dia $i$. Então mantemos a variável $\mathit{soma}$ e fazemos, em cada dia:

1.  se $i - M \ge 1$, subtrair o que foi comido no dia $i - M$;

2.  se $\mathit{soma} + A_i \le K$, comer: somar $A_i$ e anotar $\mathit{comido}_i = A_i$;

3.  senão, pular: $\mathit{comido}_i = 0$.

O vetor $\mathit{comido}$ é o ponto delicado. O dia que sai da janela pode ter sido pulado, e nesse caso não há nada a subtrair. Guardar $0$ para os dias pulados resolve isso sem nenhum teste extra.

**Por que a ideia ingênua falha.** Somar de novo os últimos $M$ dias em cada decisão custa $\bigO{NM}$. Com $M = N/2$, são cerca de $10^{10}$ parcelas.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $M = 3$ e $K = 83$. A coluna “soma” já não conta o dia que saiu.

    | dia | sai da janela | soma | $A_i$ | soma $+\, A_i$ | come? |
    |---|---|---|---|---|---|
    | 1 | — | 0 | 48 | 48 | `Yes` |
    | 2 | — | 48 | 73 | 121 | `No` |
    | 3 | — | 48 | 59 | 107 | `No` |
    | 4 | dia 1 (48) | 0 | 90 | 90 | `No` |
    | 5 | dia 2 (0) | 0 | 21 | 21 | `Yes` |

    No dia $5$, sai o dia $2$, que foi pulado: subtraímos $0$, e não $73$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="On a Diet"
--8<-- "editoriais/abc472/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Subtrair $A_{i-M}$ mesmo quando o lanche daquele dia foi pulado. No exemplo, a soma ficaria negativa no dia $5$.

    -   Decidir o dia $i$ antes de retirar o dia $i - M$. A janela teria $M + 1$ dias.

    -   Usar `int` para $K$ ou para a soma. $K$ chega a $10^{15}$, e a soma, a $2 \cdot 10^{14}$.

    -   Calcular somas de prefixos de $A$ antes de começar. O que entra na soma depende das decisões, e elas só são conhecidas durante a simulação.

**No guia:** [Seção 3.5](../../03-tecnicas-fundamentais/janela.md).

**Testes:** os 3 exemplos oficiais, $30000$ casos com $N \le 12$ contra a soma refeita a cada dia, e um caso com $N = 2 \cdot 10^5$ e resposta conhecida. Sem envio ao juiz.
