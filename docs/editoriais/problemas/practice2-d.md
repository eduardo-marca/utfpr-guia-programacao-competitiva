---
title: "Maxflow"
description: "Editorial em português de Maxflow, do AtCoder Library Practice Contest, problema D."
problema: https://atcoder.jp/contests/practice2/tasks/practice2_d
---

# Maxflow

<!-- editorial:problema -->

## Enunciado resumido

Um tabuleiro de $N$ linhas e $M$ colunas tem casas livres (`.`) e casas com objetos (`#`). Coloque o maior número possível de peças de $1 \times 2$, na horizontal ou na vertical, só em casas livres e sem sobreposição. Mostre a quantidade e uma forma de colocá-las. Uma peça horizontal é escrita como `><`, e uma vertical, como `v` em cima e `^` embaixo.

**Limites:** $1 \le N, M \le 100$. Tempo de 5 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Pinte o tabuleiro como um de xadrez. Quais são as cores das duas casas de uma peça?

??? dica "Dica 2"

    Cada peça forma um par entre uma casa de cada cor. Como se chama o problema de formar o maior número de pares?

??? dica "Dica 3"

    Uma peça mal colocada pode ser movida para abrir espaço para outra?

## Solução

**Por que o guloso falha.** Colocar peças onde couber pode isolar casas. Em uma fila de 4 casas, uma peça no meio impede as duas que caberiam.

**Xadrez.** Pinte as casas de duas cores, pela paridade de linha + coluna. Duas casas vizinhas têm sempre cores diferentes, então cada peça cobre uma casa de cada cor. Crie um grafo bipartido: de um lado as casas livres de soma par, do outro as de soma ímpar, com arestas entre vizinhas. Um conjunto de peças sem sobreposição é um **emparelhamento**, e queremos o maior.

**Caminhos aumentantes.** Para cada casa par sem peça, tente uma vizinha ímpar:

- se a vizinha está livre, forme a peça;
- se ela já faz par com outra casa, tente achar um novo par para **essa** casa. Se conseguir, a vizinha fica disponível.

A tentativa marca as casas visitadas para não andar em círculos. Quando nenhuma casa consegue mais um par, o emparelhamento é máximo (teorema de Berge).

!!! exemplo "Exemplo: o caso oficial"

    <figure class="figura" markdown="span">
    ![Tabuleiro de 3 por 3 pintado como xadrez, com dois objetos e três peças, uma horizontal e duas verticais.](../../assets/figuras/editoriais/problemas/practice2-d.svg){ .diagrama }
    </figure>

    Há 4 casas livres cinzas e 3 brancas. Cada peça usa uma branca, então não cabem mais que 3. As três peças da figura atingem esse limite.

**Passadas.** O código percorre todas as casas sem par em uma só passada, limpando as marcas só no começo dela, e repete enquanto alguma passada ajudar. Uma casa que falhou na passada não precisa ser visitada de novo, e isso deixa tudo bem mais rápido que limpar as marcas a cada tentativa.

**Com fluxo.** O nome do problema sugere outra solução: uma origem ligada às casas pares, as casas ímpares ligadas a um destino e capacidade 1 em tudo. O fluxo máximo é o mesmo número.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N M)^2}$

**Memória:** $\bigO{N M}$

</div>

Esse é o pior caso teórico. Nos nossos testes, todos os tabuleiros levaram menos de 0,01 s.

## Código

```cpp title="Maxflow"
--8<-- "editoriais/problemas/practice2-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Ligar casas da mesma cor, ou iniciar tentativas nas duas cores.

    -   Usar `c + 1` como vizinha sem conferir a borda. A última casa de uma linha não é vizinha da primeira da próxima.

    -   Na saída, confundir peça vertical e horizontal quando há uma só coluna: a casa de baixo também é $c + 1$.

    -   Trocar os símbolos: `v` fica em cima e `^`, embaixo.

**No guia:** [Seção 9.5](../../09-fluxo-e-emparelhamento/emparelhamento.md) (emparelhamento bipartido) e [Seção 9.3](../../09-fluxo-e-emparelhamento/dinic.md) (algoritmo de Dinic).

**Testes:** o caso oficial, 600 tabuleiros de até 4 por 4 contra todas as formas de colocar peças e 6 tabuleiros de 100 por 100. Um verificador conferiu o desenho de cada resposta. Sem envio ao juiz.
