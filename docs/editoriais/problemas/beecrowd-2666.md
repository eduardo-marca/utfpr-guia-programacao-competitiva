---
title: "Imposto Real"
description: "Editorial em português de Imposto Real, da primeira fase da Maratona SBC de 2017."
problema: https://judge.beecrowd.com/pt/problems/view/2666
---

# Imposto Real

<!-- editorial:problema -->

## Enunciado resumido

Um reino tem $N$ cidades ligadas por $N - 1$ estradas, com um único caminho entre duas cidades quaisquer. A cidade $i$ deve $E_i$ kg de ouro. Uma carruagem sai da capital, a cidade $1$, e leva até $C$ kg por vez. Toda cidade tem um cofre sem limite, em que ela pode deixar ouro para buscar depois. Ache a menor distância que a carruagem percorre até que todo o ouro esteja na capital.

**Limites:** $2 \le N \le 10^4$, $1 \le C \le 100$, $0 \le E_i \le 100$, e o comprimento de cada estrada vai de $1$ a $100$. Tempo de 1 segundo e memória de 1024 MB no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Não tente planejar a rota inteira. Olhe para **uma** estrada: quanto ouro precisa passar por ela, e em que direção?

??? dica "Dica 2"

    Se $x$ kg precisam subir por uma estrada, quantas vezes a carruagem tem de atravessá-la carregada? E vazia?

??? dica "Dica 3"

    Os cofres servem para juntar todo o ouro de uma subárvore antes de atravessar. O mínimo de cada estrada pode ser atingido em todas ao mesmo tempo?

## Solução

**Por que planejar a rota é difícil.** Há muitas ordens possíveis: buscar cada cidade separadamente, juntar o ouro de vizinhas, deixar uma parte no caminho. Em vez de escolher uma rota, contamos quantas vezes **cada estrada** precisa ser usada.

**O mínimo de uma estrada.** Enraíze a árvore na capital. Considere a estrada entre $u$ e a cidade de cima, e seja $x$ o ouro total da subárvore de $u$. Não há outro caminho, então os $x$ kg passam por essa estrada. Com $C$ kg por vez, são pelo menos

$$
\left\lceil \frac{x}{C} \right\rceil
$$

subidas. A carruagem começa na capital, do lado de cima, e para cada subida precisa antes ter descido. A estrada é usada pelo menos $2 \lceil x / C \rceil$ vezes.

**O mínimo é atingido em todas.** É aqui que os cofres ajudam. Resolva a árvore de baixo para cima: ao chegar em $u$, a carruagem primeiro traz para o cofre de $u$ todo o ouro da subárvore. Só então faz as viagens entre $u$ e a cidade de cima, sempre cheia, menos talvez na última. A primeira descida é a que levou a carruagem até $u$. Assim, cada estrada é usada exatamente o mínimo, e a soma é a resposta:

$$
\sum_{\text{estradas}} 2 \cdot \left\lceil \frac{x}{C} \right\rceil \cdot \text{comprimento}.
$$

Uma subárvore sem ouro tem $x = 0$ e não é visitada. Uma busca em profundidade calcula o $x$ de cada estrada somando as subárvores.

!!! exemplo "Exemplo: primeiro exemplo da prova, com C = 10"

    <figure class="figura" markdown="span">
    ![Árvore com a capital 1 ligada às cidades 4 e 5, e a cidade 5 ligada a 3, 2 e 6. A estrada entre 5 e 1 leva 40 kg em 4 viagens e está em traço grosso. As outras levam 10 kg cada.](../../assets/figuras/editoriais/problemas/beecrowd-2666.svg){ .diagrama }
    </figure>

    | Estrada | Ouro que sobe | Viagens | Comprimento | Distância |
    |---|---|---|---|---|
    | 4–1 | 10 | 1 | 7 | 14 |
    | 3–5 | 10 | 1 | 3 | 6 |
    | 2–5 | 10 | 1 | 2 | 4 |
    | 6–5 | 10 | 1 | 2 | 4 |
    | 5–1 | 40 | 4 | 2 | 16 |

    O total é $44$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Imposto Real"
--8<-- "editoriais/problemas/beecrowd-2666.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar $\lceil E_i / C \rceil$ de cada cidade no lugar de $\lceil x / C \rceil$ da subárvore. Isso ignora que o ouro de várias cidades pode dividir a mesma viagem.

    -   Contar o ouro da capital. Ele já está no lugar e não passa por nenhuma estrada.

    -   Fazer a divisão para baixo, com `x / C`. Para arredondar para cima, use `(x + C - 1) / C`.

    -   Usar `int` na distância total. No caso maior que testamos, ela foi de quase $10^{12}$.

**No guia:** [Seção 8.1](../../08-arvores/propriedades.md) (tamanho de subárvore e travessias) e [Seção 4.4](../../04-paradigmas/gulosos.md) (algoritmos gulosos).

**Testes:** os 3 exemplos oficiais, 150 árvores aleatórias com até 4 cidades contra uma busca que simula a carruagem e os cofres, e um caminho com $10^4$ cidades. Sem envio ao juiz.
