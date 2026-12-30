---
title: "Jogo de Vôlei"
description: "Editorial em português de Jogo de Vôlei, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Jogo de Vôlei

<!-- editorial:sbc2023/j -->

## Enunciado resumido

Uma quadra é um retângulo de lados paralelos aos eixos, com $N$ jogadores em pontos dentro dela (ou na borda). Calcule a menor distância $d$ tal que todo ponto da quadra tenha algum jogador a distância no máximo $d$. **Limites:** $N \le 10^5$ e coordenadas inteiras de até $10^5$ em módulo. Erro aceito: $10^{-5}$, absoluto ou relativo.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A resposta é a distância do ponto mais isolado da quadra ao jogador mais próximo dele. Divida a quadra pelo jogador que cuida de cada ponto. Que forma tem cada pedaço, e onde fica o ponto do pedaço mais distante do seu jogador?

??? dica "Dica 2"

    Só três tipos de ponto interessam: os cantos da quadra, os pontos da borda à mesma distância de dois jogadores e os pontos internos à mesma distância de três. O difícil é não testar todos os pares e trios.

??? dica "Dica 3"

    Num lado da quadra, o quadrado da distância a cada jogador é uma parábola, todas com a mesma abertura. No interior, só interessam os trios cujo círculo não tem outro jogador dentro: qual triangulação é feita exatamente deles?

## Solução

**Um pedaço para cada jogador.** Cada ponto da quadra é atendido pelo jogador mais próximo. Os pontos que preferem $a$ a $b$ ficam de um lado da mediatriz de $ab$, então o pedaço de $a$ é uma interseção de semiplanos com o retângulo: um polígono convexo. Essa divisão do plano é o **diagrama de Voronoi**. A distância até $a$ é uma função convexa, e num polígono convexo ela é máxima num **vértice**. Há três tipos:

-   um canto da quadra;

-   um ponto da borda à mesma distância de dois jogadores;

-   um ponto interno à mesma distância de três ou mais, chamado vértice de Voronoi.

Basta calcular a distância ao jogador mais próximo em cada um e ficar com a maior.

**No segundo exemplo.** A quadra vai de $(-1, -1)$ a $(1, 3)$, com jogadores em $(0, 0)$, $(1, 3)$ e $(-1, 3)$. Os cantos de baixo estão a $\sqrt 2 \approx 1{,}41$ do primeiro. O ponto $(0, 5/3)$ está a $5/3$ dos três jogadores, e essa é a resposta.

**Cantos.** São quatro. Para cada um, percorra todos os jogadores.

**Borda.** No lado $y = h$, o quadrado da distância do ponto $(x, h)$ ao jogador $(x_i, y_i)$ é $(x - x_i)^2 + (y_i - h)^2$. São parábolas com a mesma abertura. A diferença entre duas é linear em $x$, então elas se cruzam uma vez só, e quem tem $x_i$ maior vence da quebra em diante. A envoltória inferior sai com uma pilha, como no *convex hull trick*: com os jogadores em ordem de $x$, desempilhe enquanto a última parábola perder o seu intervalo. Entre os jogadores com o mesmo $x$, só interessa o mais próximo do lado. Os candidatos são as quebras da envoltória que caem dentro do lado. Para os lados verticais, troque $x$ e $y$.

**Interior.** Um ponto à mesma distância $r$ de três jogadores é vértice de Voronoi quando não há nenhum mais perto: o círculo pelos três não tem jogador dentro. A **triangulação de Delaunay** é a triangulação dos pontos em que todo triângulo tem essa propriedade. Ela tem menos de $2N$ triângulos, e o centro do círculo de cada um é um candidato, se estiver dentro da quadra. Círculos com mais de três jogadores na borda só repetem o mesmo centro.

**Como triangular.** O código usa a divisão e conquista de Guibas e Stolfi:

1.  ordene os pontos por $x$ e triangule cada metade;

2.  ache a tangente inferior das duas metades, que é a primeira aresta da costura;

3.  suba. Da aresta atual saem dois candidatos a terceiro vértice, um em cada metade. Antes de aceitar um candidato, apague as arestas dele cujo triângulo teria outro ponto da mesma metade no círculo;

4.  dos dois candidatos, fica aquele cujo círculo não contém o outro. Ele dá a próxima aresta. Pare quando não houver candidato acima da aresta.

Em volta de cada ponto, as arestas formam uma lista circular em ordem de ângulo, e assim inserir, apagar e achar a vizinha custam $\bigO{1}$. A costura é linear, e o total é $\bigO{N \log N}$.

**Contas exatas.** O teste do círculo é o sinal de um determinante de grau quatro nas coordenadas, da ordem de $10^{22}$: não cabe em 64 bits, mas cabe em `__int128`. O centro é uma fração de inteiros, com numerador da ordem de $10^{16}$. Os números reais só entram na divisão e na raiz.

**Ideias que falham.** Testar o centro de um trio qualquer dá distância demais, porque pode haver um jogador dentro do círculo. Subir a partir de um ponto qualquer, ou refinar só a melhor região de uma grade, para num máximo local, e há muitos. Fazer busca binária em $d$ não evita o problema, porque testar se os círculos cobrem a quadra pede os mesmos vizinhos.

**Casos de borda.** Jogadores repetidos são retirados. Com menos de três, ou todos na mesma reta, não há triângulo, e a resposta está na borda. Os quatro vértices da quadra vêm em qualquer ordem.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Jogo de Vôlei"
--8<-- "editoriais/sbc2023/j.cpp"
```

**No guia:** Seções [15.12](../../15-geometria/circulos.md) e [6.10](../../06-programacao-dinamica/otimizacoes.md).
