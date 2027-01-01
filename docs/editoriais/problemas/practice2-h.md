---
title: "Two SAT"
description: "Editorial em português de Two SAT, do AtCoder Library Practice Contest, problema H."
problema: https://atcoder.jp/contests/practice2/tasks/practice2_h
---

# Two SAT

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ bandeiras. A bandeira $i$ pode ficar na posição $X_i$ ou na posição $Y_i$ de uma reta. Duas bandeiras quaisquer devem ficar a uma distância de pelo menos $D$. Diga se é possível e, se for, mostre uma posição para cada uma. Qualquer resposta certa é aceita.

**Limites:** $1 \le N \le 1000$, $0 \le D \le 10^9$ e $0 \le X_i < Y_i \le 10^9$. Tempo de 5 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Cada bandeira tem duas opções. Que tipo de problema tem variáveis de duas opções e restrições entre pares?

??? dica "Dica 2"

    Se a bandeira 1 em $X_1$ fica perto demais da bandeira 2 em $X_2$, o que a escolha de $X_1$ obriga?

??? dica "Dica 3"

    Desenhe um grafo em que os vértices são as opções e as setas significam "obriga". Quando há contradição?

## Solução

**Por que testar tudo falha.** São $2^{1000}$ combinações.

**Escolhas que obrigam outras.** Crie dois vértices por bandeira, um para cada opção. Se a opção $a$ de uma bandeira e a opção $b$ de outra estão a menos de $D$, elas não podem valer juntas. Então:

- quem escolhe $a$ é obrigado a usar a **outra** opção da bandeira de $b$;
- quem escolhe $b$ é obrigado a usar a outra opção da bandeira de $a$.

Cada obrigação é uma seta. Este é um problema de **2-SAT**.

**Quando é impossível.** Se as setas levam de $X_i$ a $Y_i$ e também de $Y_i$ a $X_i$, qualquer escolha para a bandeira $i$ obriga a oposta. Isso acontece quando os dois vértices estão na mesma **componente fortemente conexa**. Se não acontece com nenhuma bandeira, sempre há solução.

**Como escolher.** Numere as componentes em ordem topológica, de modo que as setas entre componentes vão da menor para a maior. Para cada bandeira, use a opção que aparece **depois**. Assim, uma opção escolhida nunca obriga uma opção recusada.

!!! exemplo "Exemplo: o primeiro caso oficial, com $D = 2$"

    <figure class="figura" markdown="span">
    ![Três bandeiras. A primeira pode ficar em 1 ou 4, a segunda em 2 ou 5 e a terceira em 0 ou 6. Estão escolhidas as posições 4, 2 e 0.](../../assets/figuras/editoriais/problemas/practice2-h.svg){ .diagrama }
    </figure>

    Comece com a bandeira 1 na posição 1. A bandeira 2 não pode ficar em 2, então vai para 5. A bandeira 3 não pode ficar em 6, então vai para 0. Mas 0 está a distância 1 da bandeira 1: ela é obrigada a sair da posição 1. Essa escolha leva à opção oposta.

    Com a bandeira 1 em 4, a 2 é obrigada a ficar em 2. A 3 pode ficar em 0. Uma resposta é 4, 2, 0.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N^2}$

</div>

São até $4N^2$ setas, cerca de 4 milhões.

## Código

```cpp title="Two SAT"
--8<-- "editoriais/problemas/practice2-h.cpp"
```

!!! cuidado "Erros comuns"

    -   Criar só uma das duas setas de cada conflito. O grafo precisa das duas.

    -   Criar conflito entre as duas opções da mesma bandeira. Só uma delas será usada.

    -   Tratar distância igual a $D$ como conflito. Ela é permitida.

    -   Inverter a regra da ordem topológica. Ela depende do algoritmo: no de Tarjan, as componentes saem na ordem contrária.

**No guia:** [Seção 7.9](../../07-grafos/2sat.md) (2-SAT) e [Seção 7.7](../../07-grafos/scc.md) (componentes fortemente conexas).

**Testes:** os 2 casos oficiais, 900 casos aleatórios com até 7 bandeiras contra todas as combinações (625 com solução) e 4 casos com $N = 1000$ (0,04 s). Um verificador conferiu as posições e as distâncias de cada resposta. Sem envio ao juiz.
