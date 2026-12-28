---
title: "Christmas Wish Exchange"
description: "Editorial em português de Christmas Wish Exchange, do AtCoder Beginner Contest 489."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Christmas Wish Exchange

<!-- editorial:abc489/d -->

## Enunciado resumido

Cada uma de $N$ pessoas levou um presente a uma festa: a pessoa $i$ levou o presente $i$ e quer o presente $A_i$, de outra pessoa. Distribua os presentes de modo que cada pessoa receba exatamente um, que ninguém receba o mesmo que outro e que a pessoa $i$ fique com $A_i$ ou com o próprio presente $i$. Qual é o maior número de pessoas que podem receber o que querem?

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le A_i \le N$; $A_i \ne i$. Várias pessoas podem querer o mesmo presente.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se a pessoa $i$ recebe o presente $A_i$, o que a pessoa $A_i$ é obrigada a fazer?

??? dica "Dica 2"

    Desenhe uma seta de $i$ para $A_i$ e siga a obrigação da dica anterior. Onde essa sequência termina?

??? dica "Dica 3"

    Uma pessoa que está fora de um ciclo, mas cuja seta leva até ele, pode ser atendida?

## Solução

**Uma troca puxa a outra.** Chame de *atendida* a pessoa que recebe o que quer. Se $i$ é atendida, o presente $A_i$ saiu das mãos da pessoa $A_i$. Ela não pode mais ficar com o próprio presente, e a única opção que resta é ser atendida também. A obrigação passa de $A_i$ para $A_{A_i}$, e assim por diante.

**O desenho.** Com uma seta de cada $i$ para $A_i$, temos um grafo em que cada vértice tem exatamente uma seta de saída: um *grafo funcional*. Toda caminhada nele acaba num ciclo.

**Só os ciclos podem ser atendidos.** Suponha que $i$ é atendida, mas não está em um ciclo. Todos no caminho a partir de $i$ são atendidos, até o ciclo e ao longo dele. Seja $c$ o primeiro vértice do ciclo nesse caminho. Duas pessoas atendidas apontam para $c$: a que vem antes dele no caminho, de fora do ciclo, e a que vem antes dele no ciclo. As duas receberiam o presente $c$, o que é proibido.

**Todos os ciclos podem ser atendidos juntos.** Em cada ciclo, todos recebem o que querem; fora deles, cada um fica com o seu. Dentro de um ciclo, os presentes só mudam de mão entre os membros, então nenhum se repete.

A resposta é o **número de vértices que estão em ciclos**.

**Como contar.** Um presente que ninguém quer pertence a alguém fora dos ciclos. Removemos essa pessoa. Isso pode deixar outro presente sem interessados, e repetimos. É a ordenação topológica com fila: quem está fora dos ciclos acaba removido, e os ciclos sobram, porque ali cada vértice sempre tem uma seta chegando.

**Por que as ideias ingênuas falham.** Testar todas as escolhas custa $2^N$. Já contar os presentes *distintos* que alguém quer dá um valor alto demais: no exemplo 1, seriam $4$, mas a pessoa 5 só consegue o presente 4 se a pessoa 4 pegar o 3, que já vai para a pessoa 2.

!!! exemplo "Exemplo: terceiro exemplo do enunciado"

    Para $A = (6, 3, 5, 7, 2, 4, 4, 7, 3)$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc489/d-1.svg){ .diagrama }
    </figure>

    Ninguém quer os presentes 1, 8 e 9, então essas três pessoas saem primeiro. Sem a pessoa 1, ninguém mais quer o presente 6, e a pessoa 6 também sai. Sobram os ciclos $\{4, 7\}$ e $\{2, 3, 5\}$, com $2 + 3 = 5$ pessoas.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Christmas Wish Exchange"
--8<-- "editoriais/abc489/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar os ciclos em vez dos vértices que estão neles.

    -   Contar a componente inteira, com DSU. As caudas não entram.

    -   Procurar os ciclos com uma DFS recursiva sem cuidado: o caminho pode ter $2 \cdot 10^5$ vértices. A versão com fila não tem recursão.

**No guia:** Seções [7.4](../../07-grafos/topologica.md) e [7.11](../../07-grafos/funcionais.md). A remoção com fila é o algoritmo de Kahn, da ordenação topológica.

**Testes:** os 3 exemplos oficiais, 3000 casos aleatórios com $N \le 10$ contra as $2^N$ escolhas e dois casos com $N = 2 \cdot 10^5$. Sem envio ao juiz.
