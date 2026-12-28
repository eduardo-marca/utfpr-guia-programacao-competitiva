---
title: "Melonpan"
description: "Editorial em português de Melonpan, do AtCoder Beginner Contest 487."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Melonpan

<!-- editorial:abc487/c -->

## Enunciado resumido

Uma grade $N \times N$ tem uma dureza $A_{i,j}$ em cada célula. Começamos comendo a célula do canto superior esquerdo e, a cada passo, comemos uma célula ainda não comida que seja vizinha por lado da anterior. As durezas precisam alternar: a 2ª, a 4ª, a 6ª…células comidas são *menores* que a anterior, e a 3ª, a 5ª, a 7ª…são *maiores*, sempre estritamente. Qual é o menor número de células comidas até comer a do canto inferior direito, contando com ela? Se for impossível, imprima $-1$.

**Limites:** $1 \le N \le 500$; $1 \le A_{i,j} \le 10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Menor número de passos numa grade lembra qual algoritmo?

??? dica "Dica 2"

    A regra muda conforme a ordem em que a célula é comida. A célula $(1, 2)$ pode ser a 2ª. Ela pode ser a 3ª? E a 4ª?

??? dica "Dica 3"

    Pinte a grade como um tabuleiro de xadrez.

## Solução

Se não fosse a alternância, seria uma BFS comum. A dificuldade é que o movimento permitido depende de a ordem atual ser par ou ímpar.

**Observação 1: a célula já diz a paridade.** Cada passo muda $i + j$ em exatamente $1$. A primeira célula tem $i + j = 2$, que é par. Logo, as células de ordem ímpar são as que têm $i + j$ par, e as de ordem par são as que têm $i + j$ ímpar, qualquer que seja o caminho. Cada célula tem então uma regra fixa de saída:

-   se $i + j$ é par, a próxima célula tem que ser *menor*;

-   se $i + j$ é ímpar, a próxima célula tem que ser *maior*.

Isso é um grafo dirigido comum, com $N^2$ vértices e no máximo $4N^2$ arcos.

**Observação 2: não repetir células sai de graça.** Um caminho mínimo nunca passa duas vezes pelo mesmo vértice, pois o trecho entre as duas visitas poderia ser cortado. A BFS já respeita a regra de só comer células novas.

Basta então uma BFS a partir de $(1, 1)$, com distância inicial $1$ porque o problema conta células, e não passos.

**Por que a ideia ingênua falha.** Testar todos os caminhos com backtracking é exponencial. Outra saída é usar o estado (célula, paridade). Ela dá a resposta certa, mas metade dos estados nunca é alcançada, pela observação 1.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    À esquerda, as durezas; à direita, a ordem em que as células são comidas no caminho mínimo. As células cinza têm $i + j$ par.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc487/c-1.svg){ .diagrama }
    </figure>

    As durezas no caminho são $7 > 6 < 8 > 3 < 5 > 1 < 3$, com os sinais alternando. O caminho direto pela direita não serve: ele desceria de $7$ para $5$ e depois precisaria subir, mas os vizinhos novos são $1$ e $5$. A resposta é $7$, mais que as $5$ células de um caminho sem desvios.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N^2}$

</div>

## Código

```cpp title="Melonpan"
--8<-- "editoriais/abc487/c.cpp"
```

O código usa índices a partir de $0$. A soma $i + j$ diminui em $2$, e a paridade não muda.

!!! cuidado "Erros comuns"

    -   Aceitar durezas iguais. As duas comparações são estritas, como mostra o exemplo 2, em que tudo vale $1$ e a resposta é $-1$.

    -   Começar a distância em $0$. O enunciado conta as células comidas, e com $N = 1$ a resposta é $1$.

    -   Andar só para a direita e para baixo. O exemplo 1 precisa subir.

**No guia:** [Seção 7.2](../../07-grafos/bfs.md), que trata também de grades.

**Testes:** os 2 exemplos oficiais e $10^5$ grades aleatórias com $N \le 5$, contra uma busca em todos os caminhos sem repetição. Sem envio ao juiz.
