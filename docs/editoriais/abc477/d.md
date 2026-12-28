---
title: "Masking Tape"
description: "Editorial em português de Masking Tape, do AtCoder Beginner Contest 477."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Masking Tape

<!-- editorial:abc477/d -->

## Enunciado resumido

Há $N$ quadrados em fila, todos com a cor `a` e sem nada em cima. Processe $Q$ operações, em ordem:

-   `1 X`: se não há placa sobre o quadrado $X$, coloque uma; se há, retire-a;

-   `2 C`: pinte com a cor $C$ todos os quadrados sem placa.

Imprima a cor final de cada quadrado, esteja ele coberto ou não.

**Limites:** $1 \le N, Q \le 3 \cdot 10^5$; $1 \le X \le N$; $C$ é uma letra minúscula.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma pintura muda muitos quadrados, mas uma operação do tipo 1 mexe em um só. Dá para anotar a pintura sem percorrer os quadrados?

??? dica "Dica 2"

    Enquanto um quadrado está descoberto, de quantas das pinturas feitas até agora você precisa se lembrar?

??? dica "Dica 3"

    No momento em que uma placa é colocada, como saber se houve alguma pintura desde que o quadrado ficou descoberto?

## Solução

**Observação 1: só a última pintura conta.** Cada pintura apaga a anterior. A cor de um quadrado descoberto é a da última pintura feita *desde que ele ficou descoberto*. Se não houve nenhuma, é a cor que ele já tinha.

**Observação 2: dá para adiar.** Não precisamos saber a cor de um quadrado enquanto ele está descoberto. Ela só precisa ser registrada em dois momentos: quando ele é coberto, porque dali em diante a cor fica congelada, e no fim do processo.

Guardamos então:

-   a cor e o instante da última pintura, comuns a todos;

-   para cada quadrado, a última cor registrada, se há placa e o instante em que ele foi descoberto pela última vez.

Quando o quadrado $X$ é coberto, comparamos os instantes. Se a última pintura veio depois da descoberta, a cor registrada passa a ser a da pintura. Senão, ela continua valendo. Quando $X$ é descoberto, só anotamos o instante. No fim, fazemos a mesma comparação para os quadrados sem placa.

A pintura custa $\bigO{1}$, porque só troca as duas informações comuns.

**Por que a ideia ingênua falha.** Pintar os quadrados um a um custa $N$ passos por pintura. Com $N = Q = 3 \cdot 10^5$, são $9 \cdot 10^{10}$ passos.

**Outro caminho: de trás para a frente.** O estado final das placas é fácil de calcular. Desfazendo as operações do fim para o começo, a *primeira* pintura que encontra um quadrado descoberto decide a cor dele, e o quadrado sai da lista. Como cada um sai uma vez só, o total também é pequeno.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    São $3$ quadrados e os instantes vão de $0$ a $4$. No começo, a última pintura e as descobertas têm o instante $-1$.

    | instante | operação | o que acontece | cores registradas |
    |---|---|---|---|
    | 0 | `1 2` | cobre o $2$; não houve pintura | `a a a` |
    | 1 | `2 b` | anota: última pintura `b`, no instante $1$ | `a a a` |
    | 2 | `1 1` | cobre o $1$; $1 > -1$, registra `b` | `b a a` |
    | 3 | `1 2` | descobre o $2$ no instante $3$ | `b a a` |
    | 4 | `2 c` | anota: última pintura `c`, no instante $4$ | `b a a` |
    | fim |  | $2$: $4 > 3$; $3$: $4 > -1$; registra `c` nos dois | `b c c` |

    O quadrado $1$ terminou coberto e ficou com a cor que tinha sob a placa.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Masking Tape"
--8<-- "editoriais/abc477/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Registrar a última cor ao cobrir o quadrado sem comparar os instantes. Em `1 1`, `2 b`, `1 1`, `1 1`, o quadrado $1$ estava coberto durante a pintura e deve continuar `a`.

    -   Esquecer a passada final pelos quadrados descobertos.

    -   Começar os instantes das descobertas em $0$ com a primeira operação também no instante $0$. Se ela for uma pintura, seria ignorada.

    -   Imprimir algo diferente para os quadrados cobertos. O enunciado pede a cor do quadrado, e não o que está em cima.

**No guia:** [Seção 5.6](../../05-estruturas-de-dados/segtree-lazy.md), que usa a mesma ideia de anotar uma atualização e aplicá-la só quando alguém precisa do valor. Aqui, nem é preciso ter a árvore.

**Testes:** os 2 exemplos oficiais, $50000$ casos aleatórios com $N \le 5$ e $Q \le 15$ contra a simulação direta e um caso com $N = Q = 3 \cdot 10^5$. Sem envio ao juiz.
