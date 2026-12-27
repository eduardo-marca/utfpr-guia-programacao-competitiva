# Problemas ad hoc e construtivos

<!-- apostila:inicio -->

Um problema **ad hoc** não se encaixa em nenhuma técnica catalogada: a solução sai de uma *observação* específica sobre ele. Em maratonas, eles são comuns entre os problemas “fáceis” e “médios”, e muitas equipes perdem tempo tentando encaixá-los num algoritmo conhecido. Não há receita, mas há um repertório de estratégias que funciona com frequência: procurar padrões em casos pequenos, procurar invariantes, construir a resposta aos poucos e simular com cuidado. Esta seção mostra cada uma, com um exemplo.

!!! dica "Dica"

    Num problema sem técnica aparente: resolva à mão os casos pequenos (e os exemplos do enunciado), escreva uma força bruta, olhe para os extremos (tudo igual, tudo diferente, $n = 1$) e pergunte o que *não muda* quando a operação do enunciado é aplicada.

## Observação de padrões

Quando a resposta depende só de $n$ (ou de poucos parâmetros), escreva uma força bruta, imprima a resposta para $n = 1, 2, \ldots, 30$ e procure um padrão: periodicidade, potências de 2, diferenças constantes, uma recorrência. O padrão é só uma conjectura: depois, prove-o ou, pelo menos, confira a fórmula contra a força bruta em muitos valores (o *stress test* da [Seção A.4](../a-ambiente-de-prova/stress.md)).

!!! exemplo "Exemplo: Problema de Josephus com $k = 2$"

    As pessoas $0, 1, \ldots, n - 1$ estão em círculo; a cada passo, pula-se uma pessoa e a seguinte sai (é o processo do CSES *Josephus Problem I*, que pede a ordem de saída). Quem sobra? Simulando para $n = 1, \ldots, 9$, quem sobra é

    $$
    0,\ 0,\ 2,\ 0,\ 2,\ 4,\ 6,\ 0,\ 2.
    $$

    A resposta volta a 0 em cada potência de 2 e cresce de 2 em 2 entre elas: com $n = 2^a + L$ e $0 \le L < 2^a$, sobra a pessoa $2L$. Prova: depois que $L$ pessoas saem (as de posição ímpar $1, 3, \ldots, 2L - 1$), restam $2^a$ pessoas e a contagem recomeça na pessoa $2L$; com uma potência de 2, cada volta completa elimina metade das pessoas e a primeira nunca sai.

Para $k$ qualquer, a observação é uma recorrência: depois que a primeira pessoa sai (a de posição $k - 1$), sobram $m - 1$ pessoas e a contagem recomeça na posição $k$; renumerando a partir dela, o problema é o mesmo com $m - 1$ pessoas, deslocado de $k$. Logo $J(1) = 0$ e $J(m) = (J(m - 1) + k) \bmod m$.

<a id="cod-josephus" class="ancora"></a>

```cpp title="Código 16.11 · Problema de Josephus"
--8<-- "16-topicos-adicionais/josephus.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ (e } \bigO{1} \text{ para } k = 2)$

**Memória:** $\bigO{1}$

</div>

## Invariantes e monovariantes

Um **invariante** é uma quantidade que as operações do problema não mudam. Ele prova *impossibilidade*: se o estado inicial e o final têm valores diferentes, nenhuma sequência de operações leva de um ao outro. Os mais comuns são a paridade (de uma soma, de uma contagem, de uma permutação), restos módulo um número e somas ou xors de todos os elementos. Muitas vezes o invariante também é suficiente: todos os estados com o mesmo valor são alcançáveis, e a resposta é só comparar.

!!! definicao "Definição 16.2"

    A **paridade de uma permutação** é a paridade do número de inversões (pares $i < j$ com $p_i > p_j$). Trocar dois elementos quaisquer muda a paridade.

Contar inversões custa $\bigO{n \log n}$ ([Código 4.7](../04-paradigmas/divisao-conquista.md#cod-merge-sort)), mas há um jeito mais simples: uma permutação com $c$ ciclos (contando os pontos fixos) é produto de exatamente $n - c$ trocas, pois cada troca de dois elementos do mesmo ciclo o divide em dois. Logo a paridade é $(n - c) \bmod 2$.

!!! exemplo "Exemplo: Quebra-cabeça de 15"

    Num tabuleiro $4 \times 4$ com 15 peças e um espaço vazio, cada movimento troca o vazio com uma peça vizinha: muda a paridade da permutação (vendo o vazio como uma peça) e muda em 1 a distância de Manhattan do vazio ao canto inferior direito. A soma das duas paridades é um invariante, e ela é par na configuração resolvida: configurações com soma ímpar são impossíveis. A recíproca também vale (toda configuração com soma par é resolvível), o que o teste do código confere por BFS nos tabuleiros pequenos.

<a id="cod-paridade" class="ancora"></a>

```cpp title="Código 16.12 · Paridade de permutação e quebra-cabeça deslizante"
--8<-- "16-topicos-adicionais/paridade.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

Um **monovariante** é uma quantidade que muda sempre no mesmo sentido (por exemplo, diminui a cada operação). Ele prova que um processo *termina*: se a quantidade é um inteiro não negativo e diminui a cada passo, o processo para depois de no máximo o seu valor inicial em passos. É o argumento por trás de algoritmos que “repetem enquanto houver melhora” (como a busca local por um corte grande: mover um vértice de lado sempre que isso aumenta o corte termina, porque o corte é limitado pelo número de arestas).

## Construções

Num **problema construtivo**, pede-se *um* objeto com certa propriedade (uma permutação, uma matriz, um grafo) ou que se diga que não existe. Estratégias:

-   **Casos pequenos e força bruta.** Uma busca exaustiva para $n$ pequeno mostra para quais $n$ há resposta e sugere uma estrutura (“as soluções sempre começam pelos pares”).

-   **Indução.** Construa a resposta para $n$ a partir da de $n - 1$ ou $n - 2$ (acrescentando elementos nas pontas), e cuide dos casos base à parte.

-   **Padrões regulares.** Xadrez (colorir pela paridade de $i + j$), espirais, blocos repetidos, pares e depois ímpares.

-   **Escreva um verificador.** Uma função que confere se a resposta satisfaz a propriedade, para usar no *stress test*: em problemas construtivos, há muitas respostas certas e o verificador substitui a comparação de saídas.

!!! exemplo "Exemplo: Permutação sem vizinhos consecutivos"

    Ordenar $1, \ldots, n$ de modo que elementos vizinhos não difiram de 1 (CSES *Permutations*). A força bruta mostra que não há resposta para $n = 2$ e $n = 3$. Para $n \ge 4$, escreva primeiro os pares e depois os ímpares: $2, 4, \ldots, 1, 3, \ldots$ Dentro de cada bloco, vizinhos diferem de 2; na junção, o maior par (pelo menos 4) fica ao lado do 1.

## Simulação

Alguns problemas pedem apenas que o processo descrito seja executado. A dificuldade é a implementação: ler o enunciado com cuidado, escolher uma representação simples do estado e testar os casos de borda. Quando o número de passos é enorme ($10^{18}$) mas o número de estados possíveis é pequeno, o processo é *eventualmente periódico*: guarde em que passo cada estado apareceu; ao rever um estado, o período é conhecido e os passos restantes são reduzidos módulo ele. Se o estado é um vértice de um grafo funcional, o algoritmo de Floyd e o *binary lifting* da [Seção 7.11](../07-grafos/funcionais.md) fazem o mesmo com menos memória.

<a id="cod-simulacao-ciclo" class="ancora"></a>

```cpp title="Código 16.13 · Simulação de muitos passos com detecção de ciclo"
--8<-- "16-topicos-adicionais/simulacao-ciclo.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{E \log E}, \text{ com } E \text{ estados distintos visitados}$

**Memória:** $\bigO{E}$

</div>

!!! cuidado "Cuidado"

    Simulações erram nos detalhes: ordem das operações, empates, “a partir de quem” a contagem recomeça, índices de 0 ou de 1. Confira cada regra com os exemplos do enunciado, simulando à mão antes de codificar.

<!-- apostila:fim -->
