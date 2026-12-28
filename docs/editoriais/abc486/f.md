---
title: "Increasing Diversity"
description: "Editorial em português de Increasing Diversity, do AtCoder Beginner Contest 486."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Increasing Diversity

<!-- editorial:abc486/f -->

## Enunciado resumido

Um quadro tem $N$ valores diferentes escritos: o inteiro $A_i$ aparece $B_i$ vezes. Em uma operação, escolhemos um dos números do quadro e somamos $1$ a ele. Com **no máximo** $M$ operações, qual é a maior quantidade de valores distintos que o quadro pode ter no fim? São $T$ casos de teste por entrada.

**Limites:** $1 \le T, N \le 2 \cdot 10^5$, com soma dos $N$ até $2 \cdot 10^5$; $1 \le A_i, B_i \le 10^9$; $0 \le M \le 10^{18}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Vale a pena deixar vazio um valor que já estava no quadro? Quais cópias são, então, livres para se mover?

??? dica "Dica 2"

    Percorra os valores da esquerda para a direita. Quando aparece um valor vazio, qual das cópias livres deve ir para lá?

??? dica "Dica 3"

    Pense nas cópias livres como parênteses que abrem e nos valores vazios como parênteses que fecham. Cada par tem um custo.

## Solução

**Observação 1: cada $A_i$ mantém uma cópia parada.** Suponha que, em uma solução, o valor $A_i$ termine vazio. Escolha uma cópia que saiu dele e deixe-a parada. Ganhamos o valor $A_i$, perdemos no máximo o destino dela, e gastamos menos. Se $A_i$ termina ocupado por uma cópia que veio de outro lugar, trocamos os destinos: ela segue para onde foi a cópia original, com o mesmo custo total.

Sobram $B_i - 1$ cópias livres em $A_i$, as *sobras*. Os valores fora do conjunto dos $A_i$ são *buracos*. Levar uma sobra de $s$ até um buraco $h > s$ custa $h - s$ e cria um valor distinto. Queremos o maior número de pares (sobra, buraco) com custo total até $M$.

**Observação 2: os pares são os dos parênteses.** Percorremos a reta da esquerda para a direita. Cada sobra abre um parêntese e cada buraco fecha o último aberto, se houver. Afirmamos que, para todo $k$, existe uma forma ótima de preencher $k$ buracos que usa só pares desse casamento.

-   Se dois pares se cruzam, com $s < s' < h < h'$ e pares $(s, h)$ e $(s', h')$, trocamos por $(s, h')$ e $(s', h)$. A soma não muda, e os pares ficam um dentro do outro.

-   Se há uma sobra não usada entre $s$ e $h$, usá-la no lugar de $s$ é mais barato. Se há um buraco vazio entre $s$ e $h$, preenchê-lo no lugar de $h$ também é. Em uma solução ótima, nada disso acontece.

Então, dentro de cada par $(s, h)$, tudo está casado, e casado lá dentro: é exatamente a condição para $s$ e $h$ serem parênteses que se correspondem.

**Consequência.** Os pares do casamento são fixos, e quaisquer deles podem ser escolhidos sem atrapalhar os outros. Logo, basta pegar os **mais baratos** enquanto couberem em $M$.

**Blocos.** Pode haver $2 \cdot 10^{14}$ sobras, então não dá para listar os pares. Mas, quando $q$ sobras de um mesmo valor $s$ preenchem $q$ buracos vizinhos $h, h + 1, \dots$, os custos são $h - s, h - s + 1, \dots$: $q$ inteiros consecutivos, guardados como um bloco. Cada bloco termina porque acabaram as sobras do topo da pilha ou porque acabaram os buracos entre dois valores $A_i$. Cada motivo ocorre no máximo $N$ vezes, e há no máximo $2N$ blocos.

**Os mais baratos.** Fazemos uma busca binária no maior $x$ tal que todos os pares de custo até $x$ cabem em $M$. Em cada teste, a quantidade e a soma em cada bloco saem da fórmula da progressão aritmética. O que sobra de $M$ paga mais alguns pares de custo $x + 1$.

**Por que as ideias ingênuas falham.** Preencher os buracos da esquerda para a direita até o dinheiro acabar não é ótimo. Com os pares $(A, B)$ iguais a $(1, 2), (2, 1), (3, 1), (8, 3)$ e $M = 3$, o primeiro buraco é o $4$, que custa $3$ e gasta tudo: ficam $5$ valores. Melhor é usar as sobras do $8$ nos buracos $9$ e $10$, por $1 + 2 = 3$, e chegar a $6$.

!!! exemplo "Exemplo: segundo caso do enunciado"

    Os números são $1, 1, 1, 2, 2, 4$ e $M = 4$. Há duas sobras no $1$ e uma no $2$. Cada arco é um par do casamento, com o seu custo:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc486/f-1.svg){ .diagrama }
    </figure>

    Valores já presentes têm fundo cinza; buracos têm borda tracejada.

    O buraco $3$ fica com a sobra do $2$, a mais próxima. Os buracos $5$ e $6$ ficam com as sobras do $1$. Os custos são $1$, $4$ e $5$. Com $M = 4$, pagamos o par de custo $1$ e restam $3$, menos que o próximo custo. A resposta é $3 + 1 = 4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N + N \log C}$

**Memória:** $\bigO{N}$

</div>

Aqui, $C = 10^{15}$ é um limite para o maior custo de um par: a busca faz cerca de $50$ testes.

## Código

```cpp title="Increasing Diversity"
--8<-- "editoriais/abc486/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar as sobras mais antigas primeiro (fila em vez de pilha). A soma de todos os pares é a mesma, mas os custos individuais não. No exemplo eles seriam $2, 4, 4$, e o primeiro par já custaria o dobro.

    -   Somar os custos em `long long`. Eles passam de $10^{28}$ quando há $2 \cdot 10^{14}$ sobras; por isso o `__int128`.

    -   Esquecer os buracos depois do maior $A_i$. Eles não acabam, e toda sobra restante vai para lá.

    -   Esquecer o resto depois da busca binária: ainda podem caber alguns pares de custo $x + 1$, mas não todos.

    -   Supor que os $A_i$ vêm ordenados.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md) (argumento de troca) e [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md) (busca binária na resposta).

**Testes:** o exemplo oficial (3 casos), 6000 casos aleatórios com até 6 números no quadro e $M \le 12$ contra a enumeração de todos os destinos, e um caso com $N = 2 \cdot 10^5$ e $M = 10^{18}$. Sem envio ao juiz.
