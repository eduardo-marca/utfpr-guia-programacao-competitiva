---
title: "Festival"
description: "Editorial em português de Festival, da primeira fase da Maratona SBC de 2018."
problema: https://judge.beecrowd.com/pt/problems/view/2881
---

# Festival

<!-- editorial:problema -->

## Enunciado resumido

Um festival tem $N$ palcos, e cada palco tem uma lista de shows com início, fim e um valor $o$, que é o número de músicas conhecidas do artista. Escolha shows para assistir **inteiros**, sem que dois se sobreponham, passando por **todos** os palcos pelo menos uma vez. Um show pode começar no instante em que outro termina. Maximize a soma dos valores ou imprima $-1$ se for impossível.

**Limites:** $1 \le N \le 10$, no máximo $1000$ shows no total, horários entre $1$ e $86\,400$ e valores entre $1$ e $1000$. Tempo de 1 segundo no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Sem a exigência dos palcos, este é um problema clássico: intervalos com peso. Como você o resolveria?

??? dica "Dica 2"

    São só 10 palcos. O que dá para guardar quando um número é tão pequeno?

??? dica "Dica 3"

    Ordene os shows pelo fim e use como estado os shows já vistos e o **conjunto** de palcos visitados.

## Solução

**Primeiro sem os palcos.** Ordene os shows pelo horário de fim. Para o show $i$, há duas opções: não assistir, e a resposta é a dos $i - 1$ primeiros; ou assistir, e antes dele só servem os shows que terminam até o seu início. Como a lista está ordenada pelo fim, esses são os $p$ primeiros, e uma busca binária encontra $p$.

**Por que isso não basta.** A escolha de maior soma pode deixar um palco de fora. Precisamos lembrar quais palcos já foram visitados. Com $10$ palcos, há só $2^{10} = 1024$ conjuntos possíveis, e o conjunto cabe em um inteiro: o bit $j$ indica se o palco $j$ foi visitado.

**O estado.** Seja $dp[i][M]$ a maior soma usando os $i$ primeiros shows, com o conjunto de palcos visitados **exatamente** igual a $M$. Para o show $i$, do palco $j$ e valor $o$:

- não assistir: $dp[i-1][M]$;
- assistir, se $j$ está em $M$: $o$ mais o maior entre $dp[p][M]$, se o palco $j$ já tinha sido visitado, e $dp[p][M \setminus \{j\}]$, se é a primeira visita.

O começo é $dp[0][\varnothing] = 0$, e o resto é $-\infty$. A resposta é $dp$ com todos os shows e o conjunto completo.

!!! exemplo "Exemplo: o primeiro caso oficial"

    <figure class="figura" markdown="span">
    ![Linha do tempo com três palcos. São escolhidos o show de valor 90 no palco 1, o de valor 13 no palco 2 e os de valor 231 e 525 no palco 3.](../../assets/figuras/editoriais/problemas/beecrowd-2881.svg){ .diagrama }
    </figure>

    Os retângulos cinza são os escolhidos. O palco 2 tem um único show, de valor $13$, e ele é obrigatório. Isso impede o show de valor $95$, que acontece na mesma hora. A soma é $231 + 525 + 13 + 90 = 859$.

    Sem a exigência dos palcos, trocaríamos o $13$ pelo $95$ e chegaríamos a $941$. É por isso que o conjunto precisa estar no estado.

Com $1000$ shows e $1024$ conjuntos, são cerca de $10^6$ estados.

<div class="complexidade" markdown>

**Tempo:** $\bigO{q \cdot 2^N}$

**Memória:** $\bigO{q \cdot 2^N}$

</div>

Aqui, $q$ é o número total de shows.

## Código

```cpp title="Festival"
--8<-- "editoriais/problemas/beecrowd-2881.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar $0$ no lugar de $-\infty$ para os conjuntos ainda impossíveis. O programa daria uma soma mesmo sem passar por todos os palcos.

    -   Proibir shows que começam no instante exato em que outro termina.

    -   Ordenar pelo início e usar $p$ como se a ordem fosse pelo fim.

    -   Permitir só um show por palco. Depois da primeira visita, outros shows do mesmo palco continuam valendo.

**No guia:** [Seção 6.5](../../06-programacao-dinamica/bitmask.md) (DP com máscaras de bits) e [Seção 4.4](../../04-paradigmas/gulosos.md#escalonamento-de-intervalos) (escalonamento de intervalos).

**Testes:** os 2 casos oficiais, 300 festivais aleatórios com até 4 palcos contra todos os subconjuntos de shows (78 eram impossíveis) e um caso com 10 palcos e 1000 shows (0,01 s). Sem envio ao juiz.
