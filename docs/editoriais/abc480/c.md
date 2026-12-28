---
title: "Self-Stopping Shower"
description: "Editorial em português de Self-Stopping Shower, do AtCoder Beginner Contest 480."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Self-Stopping Shower

<!-- editorial:abc480/c -->

## Enunciado resumido

Um chuveiro tem um botão. Quem o aperta no instante $t$ garante água até o instante $t + K$, inclusive. Se o botão é apertado com a água aberta, os $K$ segundos passam a contar do último aperto. Outras $N$ pessoas apertam o botão uma vez cada, a $i$-ésima no instante $A_i$. Calcule quantas vezes, no mínimo, Takahashi precisa apertá-lo para que haja água sem interrupção do instante $0$ ao instante $T$.

**Limites:** $1 \le N \le 2 \cdot 10^5$; $1 \le K, T \le 10^9$; $0 \le A_i \le 10^9$; todos inteiros. Os $A_i$ não vêm necessariamente em ordem.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Pense em cada aperto como um intervalo de comprimento $K$. O que os outros já cobrem de graça?

??? dica "Dica 2"

    Até que instante Takahashi pode esperar para apertar o botão? Vale a pena apertar antes disso?

??? dica "Dica 3"

    Se a água acaba no instante $f$ e a próxima pessoa só aperta em $x > f$, quantos apertos cobrem esse vão?

## Solução

**Reformulação.** Um aperto em $t$ cobre o intervalo $[t, t + K]$. Apertar com a água aberta nunca atrapalha, porque o novo fim é sempre mais tarde que o anterior. Então os intervalos simplesmente se somam, e queremos cobrir $[0, T]$ com os $N$ intervalos dados e o menor número de intervalos novos.

**O guloso.** Seja $f$ o instante até o qual a água está garantida. No começo, $f = 0$. Takahashi só deve apertar o botão em $f$, no último momento possível. Um aperto anterior a $f$, trocado por um em $f$, continua cobrindo tudo o que falta e ainda alcança mais longe. Repetindo a troca, da esquerda para a direita, qualquer solução vira a do guloso sem gastar mais apertos.

**Pular os apertos repetidos.** Percorremos os $A_i$ em ordem crescente. Para cada $x = A_i$:

-   se $x \le f$, a água ainda está aberta e nenhum aperto é necessário;

-   se $x > f$, há um vão de comprimento $x - f$. Takahashi aperta em $f, f + K, f + 2K, \ldots$ até alcançar $x$, o que custa $\ceil{(x - f) / K}$ apertos.

Nos dois casos, a água passa a estar garantida até $x + K$. No segundo, isso vale porque os apertos de Takahashi param antes de $x$, e o de $x$ é o último. Quando $x \ge T$, o aperto não ajuda mais, e resta fechar o vão entre $f$ e $T$ com a mesma conta.

**Por que as ideias ingênuas falham.** Simular aperto por aperto pode custar $10^9$ passos, com $K = 1$ e $T = 10^9$. Já somar o tempo descoberto e dividir por $K$ dá resposta baixa demais. Com $K = 4$, $T = 8$ e um aperto alheio em $2$, faltam os trechos de $0$ a $2$ e de $6$ a $8$. São $4$ segundos no total, mas um só aperto não alcança os dois trechos: a resposta é $2$. O arredondamento precisa ser feito *em cada vão*.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $K = 4$, $T = 20$ e $A = (6, 7, 12)$. Os traços pretos são os apertos de Takahashi e os cinza, os das outras pessoas:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc480/c-1.svg){ .diagrama }
    </figure>

    |  | $f$ antes | apertos | $f$ depois |
    |---|---|---|---|
    | $x = 6$ | 0 | $\ceil{6/4} = 2$ | 10 |
    | $x = 7$ | 10 | 0 | 11 |
    | $x = 12$ | 11 | $\ceil{1/4} = 1$ | 16 |
    | $T = 20$ | 16 | $\ceil{4/4} = 1$ | — |

    Total: $4$ apertos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Self-Stopping Shower"
--8<-- "editoriais/abc480/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer de ordenar os $A_i$. Os exemplos já vêm em ordem e não acusam o erro.

    -   Contar um aperto em $0$ sem olhar os $A_i$. Se alguém aperta em $0$, Takahashi não precisa fazê-lo.

    -   Confiar em `int` sem fazer a conta. As somas $x + K$ e $x - f + K - 1$ chegam a quase $2 \cdot 10^9$, muito perto do limite do tipo. Com `long long` não há o que verificar.

    -   Processar os $A_i$ maiores que $T$ e pagar por vãos que estão fora do período pedido.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md) (argumento de troca) e [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md).

**Testes:** os 2 exemplos oficiais, 1500 casos aleatórios com $T \le 5$ contra todos os conjuntos de instantes múltiplos de meio segundo e 5 casos escolhidos à mão, quatro deles com valores próximos de $10^9$. Sem envio ao juiz.
