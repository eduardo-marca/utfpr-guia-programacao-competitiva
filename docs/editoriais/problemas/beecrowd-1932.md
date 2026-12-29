---
title: "Bolsa de Valores"
description: "Editorial em português de Bolsa de Valores, da primeira fase da Maratona SBC de 2015."
problema: https://judge.beecrowd.com/pt/problems/view/1932
---

# Bolsa de Valores

<!-- editorial:problema -->

## Enunciado resumido

Você conhece o preço de uma ação em $N$ dias seguidos. Pode comprar e vender quantas vezes quiser, mas nunca pode ter mais de **uma** ação ao mesmo tempo. Cada compra tem uma taxa fixa $C$, além do preço. Calcule o maior lucro possível, que é $0$ se o melhor for não investir. A entrada tem vários casos de teste.

**Limites:** $1 \le N \le 2 \cdot 10^5$, $0 \le C \le 30$ e preços entre $1$ e $1000$. Tempo de 1 segundo no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    No começo de um dia, o que você precisa saber do passado para decidir o que fazer?

??? dica "Dica 2"

    Só importa se você **tem** ou **não tem** a ação. Guarde o melhor saldo de cada uma dessas duas situações.

??? dica "Dica 3"

    Escreva as duas atualizações do dia: vender leva de "tem" para "não tem", e comprar faz o contrário.

## Solução

**Por que a ideia direta falha.** Sem a taxa, bastaria somar todas as subidas de um dia para o outro. Com a taxa, uma subida pequena pode não valer a compra, e às vezes compensa **segurar** a ação durante uma queda para não pagar a taxa de novo. Decidir olhando só dois dias vizinhos não funciona.

**Olhar o estado, e não a história.** Dois históricos diferentes que terminam o dia sem a ação têm as mesmas opções dali em diante. Então só vale a pena guardar o de maior saldo. O mesmo vale para quem termina com a ação. Sobram dois números:

- `livre`: o melhor saldo sem ter a ação;
- `comprado`: o melhor saldo tendo a ação.

<figure class="figura" markdown="span">
![Dois estados, livre e comprado. Comprar leva de livre para comprado e custa P + C. Vender leva de comprado para livre e rende P. Esperar mantém o estado.](../../assets/figuras/editoriais/problemas/beecrowd-1932.svg){ .diagrama }
</figure>

Em um dia com preço $P$, cada estado novo vem de esperar ou de uma seta que chega nele:

$$
\begin{aligned}
\text{livre} &= \max(\text{livre},\; \text{comprado} + P)\\
\text{comprado} &= \max(\text{comprado},\; \text{livre} - P - C)
\end{aligned}
$$

Os valores do lado direito são os do dia anterior. No começo, `livre` vale $0$, e `comprado` vale $-\infty$, porque ainda não há ação. A resposta é `livre` no fim. Terminar com a ação nunca é melhor, pois a compra só gastou dinheiro.

!!! exemplo "Exemplo: o primeiro caso oficial, com taxa 10"

    | Dia | Preço | `livre` | `comprado` |
    |---|---|---|---|
    | início | | $0$ | $-\infty$ |
    | 1 | 100 | $0$ | $-110$ |
    | 2 | 120 | $10$ | $-110$ |
    | 3 | 130 | $20$ | $-110$ |
    | 4 | 80 | $20$ | $-70$ |
    | 5 | 50 | $20$ | $-40$ |
    | 6 | 40 | $20$ | $-30$ |

    O lucro é $20$: comprar por $100 + 10$ no dia 1 e vender por $130$ no dia 3.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Bolsa de Valores"
--8<-- "editoriais/problemas/beecrowd-1932.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar $0$ como valor inicial de `comprado`. O programa venderia no primeiro dia uma ação que não existe.

    -   Cobrar a taxa também na venda. Ela só existe na compra.

    -   Ler um caso só. A entrada continua até o fim do arquivo.

**No guia:** [Seção 6.1](../../06-programacao-dinamica/fundamentos.md) (como escolher o estado de uma DP).

**Testes:** os 3 casos oficiais, 1500 casos aleatórios contra uma força bruta que testa todas as escolhas de dias e 5 casos com $N = 2 \cdot 10^5$ em um arquivo (0,19 s). Sem envio ao juiz.
