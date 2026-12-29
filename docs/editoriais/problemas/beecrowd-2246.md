---
title: "Ladrilhos"
description: "Editorial em português de Ladrilhos, da primeira fase da Maratona SBC de 2016."
problema: https://judge.beecrowd.com/pt/problems/view/2246
---

# Ladrilhos

<!-- editorial:problema -->

## Enunciado resumido

Um mosaico retangular tem ladrilhos coloridos e alguns buracos, marcados com $0$. Todos os buracos serão preenchidos com ladrilhos de **uma mesma cor**, que pode ser uma das que já existem ou uma nova. Uma área é um conjunto de ladrilhos da mesma cor ligados pelos lados. Escolhendo bem a cor, qual é o menor tamanho possível para a menor área do mosaico?

**Limites:** $1 \le H, L \le 200$ e cores de $1$ a $40\,000$. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Testar todas as cores funciona, mas são até $40\,001$. O que muda no tamanho das áreas se os buracos recebem uma cor que já existe?

??? dica "Dica 2"

    Compare com usar uma cor nova. Alguma área pode ficar menor ao escolher uma cor existente?

## Solução

**A escolha que parece difícil.** Daria para testar cada cor e medir as áreas de novo. No pior caso, são $40\,001$ cores vezes $40\,000$ ladrilhos.

**A cor nova é sempre a melhor.** Compare as duas opções:

- com uma **cor nova**, os buracos formam as suas próprias áreas, e as áreas antigas não mudam;
- com uma **cor existente**, os buracos podem se juntar a áreas vizinhas dessa cor. Áreas só se unem e crescem, nunca se dividem.

Toda área da segunda opção contém uma área da primeira. Então a menor da segunda não pode ser menor que a menor da primeira. Como queremos o menor valor possível, usamos a cor nova.

**O zero já é essa cor.** Nenhum ladrilho tem cor $0$. Basta tratar o $0$ como uma cor qualquer, sem nem alterar a matriz.

**Medir as áreas.** Para cada ladrilho ainda não visitado, faça uma busca que visita os vizinhos da mesma cor e conta quantos alcança (*flood fill*). Cada ladrilho entra na fila uma vez. A resposta é a menor contagem.

!!! exemplo "Exemplo: segundo exemplo da prova"

    <figure class="figura" markdown="span">
    ![Mosaico de 3 linhas e 7 colunas com as áreas contornadas: duas da cor 1, com 6 e 4 ladrilhos, uma da cor 2, com 4, uma da cor 3, com 3, e a dos buracos, com 4.](../../assets/figuras/editoriais/problemas/beecrowd-2246.svg){ .diagrama }
    </figure>

    Com uma cor nova, as áreas têm $6, 4, 4, 4$ e $3$ ladrilhos: a resposta é $3$. Se os buracos recebessem a cor $3$, eles se juntariam à área de $3$, que passaria a ter $7$, e a menor seria $4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{H \cdot L}$

**Memória:** $\bigO{H \cdot L}$

</div>

## Código

```cpp title="Ladrilhos"
--8<-- "editoriais/problemas/beecrowd-2246.cpp"
```

!!! cuidado "Erros comuns"

    -   Entender que se quer a menor área a **maior** possível. O exemplo acima distingue as duas leituras: a resposta é $3$, e não $4$.

    -   Ignorar os buracos na contagem. Um buraco isolado vira uma área de tamanho $1$, como no terceiro exemplo da prova.

    -   Contar os ladrilhos de cada cor. Uma cor pode formar várias áreas separadas.

    -   Usar DFS recursiva. Uma área pode ter $40\,000$ ladrilhos, e a pilha pode estourar.

**No guia:** [Seção 7.2](../../07-grafos/bfs.md) (BFS em matrizes).

**Testes:** os 3 exemplos oficiais, 400 mosaicos aleatórios de até $5 \times 5$ contra todas as escolhas de cor e um de $200 \times 200$. Sem envio ao juiz.
