---
title: "Aggressive Cows"
description: "Editorial em português de Aggressive Cows, do SPOJ."
problema: https://www.spoj.com/problems/AGGRCOW
---

# Aggressive Cows

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ baias em uma linha, em posições dadas. Coloque $C$ vacas em baias diferentes, de modo que a **menor** distância entre duas vacas seja a **maior** possível. Imprima essa distância. Há vários casos de teste.

**Limites:** $2 \le C \le N \le 100\,000$ e posições entre $0$ e $10^9$. Tempo de 2 segundos e memória de 1536 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Troque a pergunta: dada uma distância $d$, dá para colocar as $C$ vacas com pelo menos $d$ entre vizinhas?

??? dica "Dica 2"

    Para responder a essa pergunta, onde vale a pena colocar a primeira vaca? E a segunda?

??? dica "Dica 3"

    Se dá para usar distância $5$, também dá para usar $4$. O que essa ordem permite fazer?

## Solução

**Por que a ideia direta falha.** Testar todas as escolhas de $C$ baias é inviável, e colocar as vacas "igualmente espaçadas" não funciona, porque as baias não estão em posições regulares.

**Trocar por uma pergunta de sim ou não.** Fixe uma distância $d$ e pergunte se cabem $C$ vacas com pelo menos $d$ entre vizinhas. Ordene as baias e use um guloso: a primeira vaca vai na primeira baia, e cada próxima vai na **primeira** baia a pelo menos $d$ da última ocupada.

**Por que o guloso está certo.** Pegue qualquer solução e mova a primeira vaca para a primeira baia. A distância até a segunda só aumenta. Depois, mova a segunda para a primeira baia que respeita $d$: ela vai para a esquerda, e sobra mais espaço para as outras. Repetindo, chegamos à escolha do guloso sem perder nenhuma vaca.

**Busca binária na resposta.** Se cabem $C$ vacas com distância $d$, a mesma escolha serve para qualquer distância menor. As respostas da pergunta são "sim, sim, ..., sim, não, não, ...", e queremos o último "sim". Mantemos `bom`, que sempre serve, e `ruim`, que nunca serve, e testamos o meio até os dois ficarem vizinhos.

O começo é seguro: distância $0$ sempre serve, e uma distância maior que a que separa a primeira baia da última nunca serve com duas vacas ou mais.

!!! exemplo "Exemplo: o caso oficial, com $C = 3$"

    As baias ordenadas são $1, 2, 4, 8, 9$.

    - $d = 3$: vacas em $1$, $4$ e $8$. Cabem três.
    - $d = 4$: vacas em $1$ e $8$. Depois de $8$ não há baia a distância $4$. Cabem só duas.

    <figure class="figura" markdown="span">
    ![Baias nas posições 1, 2, 4, 8 e 9. As vacas ficam em 1, 4 e 8, com distâncias 3 e 4.](../../assets/figuras/editoriais/problemas/spoj-aggrcow.svg){ .diagrama }
    </figure>

    A resposta é $3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N + N \log X}$

**Memória:** $\bigO{N}$

</div>

Aqui, $X$ é a distância entre a primeira e a última baia. São cerca de $30$ testes por caso.

## Código

```cpp title="Aggressive Cows"
--8<-- "editoriais/problemas/spoj-aggrcow.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer de ordenar as posições. A entrada vem em qualquer ordem.

    -   Comparar cada baia com a **anterior**, e não com a última vaca colocada.

    -   Usar um limite inicial errado, como `ruim = x.back()`, que pode ser uma resposta válida.

    -   Errar o arredondamento e entrar em laço infinito. Com `bom` e `ruim` separados, isso não acontece.

**No guia:** [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md#busca-binária-na-resposta) (busca binária na resposta).

**Testes:** o caso oficial, 1500 casos aleatórios com até 8 baias contra todas as escolhas e 10 casos com $N = 10^5$ em um arquivo (0,28 s). Sem envio ao juiz.
