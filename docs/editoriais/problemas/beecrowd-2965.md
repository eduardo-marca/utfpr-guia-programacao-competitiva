---
title: "Delação Premiada"
description: "Editorial em português de Delação Premiada, da primeira fase da Maratona SBC de 2019."
problema: https://judge.beecrowd.com/pt/problems/view/2965
---

# Delação Premiada

<!-- editorial:problema -->

## Enunciado resumido

Uma máfia tem $N$ membros. O chefe é o $1$, e cada um dos outros tem um superior direto. Quando alguém é preso, denuncia o seu superior, que também é preso e denuncia o dele, até o chefe. A polícia pode escolher até $K$ membros para prender primeiro. Ache o maior número de presos.

**Limites:** $3 \le N \le 10^5$ e $1 \le K < N$. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A hierarquia é uma árvore. Cada escolha prende um caminho até a raiz. Vale a pena escolher alguém que tem subordinados?

??? dica "Dica 2"

    Com $K = 1$, a escolha é óbvia. Depois dela, quanto a segunda acrescenta?

??? dica "Dica 3"

    Divida a árvore em caminhos que não se repetem, sempre deixando subir o mais longo. O que os $K$ maiores representam?

## Solução

**A tarefa.** Escolher $K$ nós para que a união dos caminhos até a raiz seja a maior possível. Só folhas interessam: trocar um nó por uma folha abaixo dele prende os mesmos e mais alguns.

**Por que as $K$ folhas mais fundas não servem.** Os caminhos podem se sobrepor. Duas folhas irmãs muito fundas acrescentam quase o mesmo grupo. Vale mais um ramo menos fundo, mas novo.

**O guloso certo.** A cada passo, escolha a folha que prende mais gente **ainda solta**. Refazer essa conta a cada escolha custaria $K \cdot N$. Mas dá para calcular tudo de uma vez.

**Dividir em caminhos.** Processe a árvore das folhas para a raiz. Em cada nó chegam os caminhos dos filhos:

- o **mais longo** continua subindo e passa a incluir o nó;
- os outros **param ali**, e o tamanho de cada um é guardado.

Cada nó fica em exatamente um caminho. O maior é o caminho da raiz até a folha mais funda, e cada um dos outros é o que uma folha acrescenta depois que o ramo mais longo já foi preso.

**Por que começar pela folha mais funda.** Seja $f$ a folha mais funda, e suponha uma escolha ótima sem ela. Suba a partir de $f$ até o primeiro preso, $v$. Ele foi preso por causa de alguma folha $g$ escolhida abaixo dele. Troque $g$ por $f$:

- perdemos, no máximo, os nós entre $v$ e $g$;
- ganhamos os nós entre $v$ e $f$, que são pelo menos tantos quanto aqueles, porque $f$ é a mais funda.

A troca não piora, então existe uma escolha ótima com $f$. Com o caminho dela preso, restam subárvores soltas, e o mesmo argumento vale para a próxima folha.

**Somar os $K$ maiores.** Os ganhos desse guloso são os tamanhos dos caminhos, do maior para o menor. Um caminho que para em um nó nunca é mais longo que o que continuou dali para cima, então, ao escolher os maiores, cada um sempre encosta em gente já presa.

!!! exemplo "Exemplo: primeiro exemplo da prova, com K = 2"

    <figure class="figura" markdown="span">
    ![Árvore com 8 membros dividida em três caminhos: 8, 6, 4, 2, 1, com 5 pessoas; 5, 3, com 2; e 7, com 1.](../../assets/figuras/editoriais/problemas/beecrowd-2965.svg){ .diagrama }
    </figure>

    Os traços grossos são os caminhos que continuam. No nó $4$, chegam o caminho de $8$ e $6$, com $2$ pessoas, e o do $7$, com $1$. O primeiro sobe.

    Os tamanhos são $5$, $2$ e $1$. Os dois maiores somam $7$: basta escolher o $8$ e o $5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

O $\log N$ vem da ordenação dos tamanhos.

## Código

```cpp title="Delação Premiada"
--8<-- "editoriais/problemas/beecrowd-2965.cpp"
```

!!! cuidado "Erros comuns"

    -   Escolher as $K$ folhas mais fundas. Elas podem compartilhar quase todo o caminho.

    -   Contar o chefe uma vez para cada caminho. Só o que chega à raiz o inclui.

    -   Supor que o superior tem número menor. O enunciado não garante isso, e por isso o código monta a ordem das folhas para a raiz.

    -   Somar $K$ caminhos quando há menos de $K$ folhas. O código usa o menor dos dois.

**No guia:** [Seção 8.1](../../08-arvores/propriedades.md) (travessias), [Seção 8.9](../../08-arvores/hld.md) (decomposição em caminhos) e [Seção 4.4](../../04-paradigmas/gulosos.md) (gulosos).

**Testes:** os 2 exemplos oficiais, 400 árvores aleatórias com até 9 membros contra todas as escolhas e dois casos com $N = 10^5$, um deles em linha. Sem envio ao juiz.
