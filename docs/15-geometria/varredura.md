# Algoritmos de varredura (sweep line)

<!-- apostila:inicio -->

A técnica de **varredura** (*sweep line*) move uma reta imaginária pelo plano (em geral, da esquerda para a direita) e processa *eventos* nos pontos onde algo muda: um segmento começa, termina, um ponto aparece. Entre eventos, uma estrutura de dados mantém o “estado” da reta, por exemplo os objetos que ela corta, em ordem.

**Ordenação de eventos.** Ordene os eventos pela coordenada da varredura e, em empates, decida com cuidado o que vem antes. Por exemplo, para contar o máximo de intervalos fechados que se sobrepõem, um início em $x$ deve vir antes de um fim em $x$ (os dois intervalos se tocam em $x$); com intervalos abertos, o contrário.

## Existe interseção entre segmentos?

**Problema.** Dados $n$ segmentos, algum par se intersecta?

A varredura de **Shamos-Hoey** mantém os segmentos que a reta corta, ordenados pela altura em que são cortados. Enquanto não há interseção, essa ordem não muda entre eventos.

<figure class="figura" markdown="span" id="fig-varredura">
![Estado da varredura: a reta corta A, B e C, nessa ordem de cima para baixo. B e C, que se cruzam mais à direita, já são vizinhos; o par foi testado quando C entrou.](../assets/figuras/15-geometria/varredura.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 15.6.</strong> Estado da varredura: a reta corta $A$, $B$ e $C$, nessa ordem de cima para baixo. $B$ e $C$, que se cruzam mais à direita, já são vizinhos; o par foi testado quando $C$ entrou.</figcaption>
</figure>

!!! teorema "Teorema 15.3"

    Se há interseções, então no momento imediatamente anterior à mais à esquerda delas, os dois segmentos envolvidos são *vizinhos* na ordem da varredura.

Basta, então, testar pares que se tornam vizinhos: ao inserir um segmento, teste-o com o de cima e o de baixo; ao remover, teste o de cima com o de baixo. São $\bigO{n}$ testes e $\bigO{n \log n}$ no total. A comparação de alturas é exata com coordenadas inteiras: a altura do segmento em $x_0$ é uma fração, e comparamos frações multiplicando em cruz com `__int128`.

<a id="cod-intersecao-segmentos" class="ancora"></a>

```cpp title="Código 15.11 · Existe par de segmentos que se intersectam? (Shamos-Hoey)"
--8<-- "15-geometria/intersecao-segmentos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

!!! cuidado "Cuidado"

    Esse algoritmo só diz *se* há interseção (e um par). Listar *todas* as $k$ interseções é outra varredura (Bentley-Ottmann), bem mais delicada. Com segmentos só horizontais e verticais, contar as interseções é simples: varra em $x$ e use uma Fenwick sobre $y$ com os horizontais ativos (CSES *Intersection Points*).

## Ordenação angular

Ordenar vetores pelo ângulo é a base da varredura *angular* (girando uma semirreta em torno de um ponto). `atan2` funciona, mas erra com coordenadas grandes e vetores quase paralelos. A forma exata: divida o plano em duas metades (ângulo em $[0, \pi)$ e em $[\pi, 2\pi)$); dentro da mesma metade, $a$ vem antes de $b$ se e somente se $a \times b > 0$.

<a id="cod-angular" class="ancora"></a>

```cpp title="Código 15.12 · Ordenação angular exata"
--8<-- "15-geometria/angular.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{1}$

</div>

!!! exemplo "Exemplo: Nearest vectors, CF 598C"

    Qual par de vetores forma o menor ângulo? Ordene angularmente: o par ótimo é vizinho na ordem (incluindo o último com o primeiro). Para comparar dois ângulos sem erro, compare cossenos e senos com `long double` ou frações exatas.

## Área da união de retângulos

**Problema.** Dados $n$ retângulos com lados paralelos aos eixos, calcular a área da sua união (Area of Rectangles, CSES). Somar as áreas conta várias vezes as regiões sobrepostas, e a inclusão-exclusão tem $2^n$ termos.

!!! ideia "Ideia principal"

    Varra uma reta vertical da esquerda para a direita. Entre dois eventos consecutivos (lados verticais de retângulos), o conjunto de retângulos que a reta corta não muda, e a área varrida é o comprimento *coberto* da reta vezes a distância percorrida. Basta manter esse comprimento sob inserções e remoções de intervalos de $y$.

Com os $y$ comprimidos, cada intervalo elementar $[y_i, y_{i+1}]$ é uma folha de uma segment tree. Cada nó guarda $\mathit{cnt}$, o número de retângulos que cobrem o nó *inteiro* (sem propagar para os filhos), e $\mathit{cob}$, o comprimento coberto dentro dele: se $\mathit{cnt} > 0$, é o tamanho todo do nó; senão, a soma dos filhos. Como cada retângulo é removido exatamente nos mesmos nós em que foi inserido, nunca é preciso empurrar marcas, ao contrário da lazy propagation. O comprimento coberto total é $\mathit{cob}$ da raiz.

<a id="cod-uniao-retangulos" class="ancora"></a>

```cpp title="Código 15.13 · Área da união de retângulos"
--8<-- "15-geometria/uniao-retangulos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    A mesma varredura calcula o *perímetro* da união (some a variação do comprimento coberto a cada evento, nas duas direções) e, trocando a área pela contagem de pontos inteiros, quantos pontos da grade estão cobertos.

<!-- apostila:fim -->

## Exemplos e detalhes

### Receita da varredura

1. escolha uma direção de varredura, normalmente `x` crescente;
2. crie eventos de entrada, saída e consulta;
3. ordene eventos por coordenada e defina desempates;
4. mantenha uma estrutura ativa ordenada na outra coordenada;
5. prove quais objetos podem ser removidos sem afetar respostas futuras.

O último item é a parte essencial. A estrutura de dados só é correta se a prova mostrar que objetos removidos nunca mais podem ser relevantes.

### Outros usos

- união de retângulos: eventos de início/fim em `x` e segment tree de cobertura em `y`;
- contar cruzamentos entre segmentos horizontais e verticais: eventos em `x` e Fenwick tree sobre `y` comprimido;
- intervalos temporais: a mesma ideia sem geometria, com entradas, saídas e consultas;
- linha de visada e sobreposições: mantenha a ordem dos objetos ativos.

!!! cuidado "Comparador mutável em std::set"
    Em C++, não altere a coordenada global usada pelo comparador de um `std::set` enquanto elementos já estiverem no conjunto: isso viola a ordenação interna. Implemente eventos cuidadosamente ou use uma formulação que mantenha uma ordem fixa.
