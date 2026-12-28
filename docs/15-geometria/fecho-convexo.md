# Fecho convexo

<!-- animacao:fecho antes:cod-fecho -->

<!-- apostila:inicio -->

O **fecho convexo** de um conjunto de pontos é o menor polígono convexo que contém todos eles; imagine um elástico solto em volta de pregos. Ele aparece diretamente (CSES *Convex Hull*) e como passo de outros algoritmos: o par de pontos mais distante, por exemplo, está sempre entre os vértices do fecho.

!!! ideia "Ideia principal"

    Ordene os pontos por $x$ (e por $y$ em caso de empate). Percorrendo-os da esquerda para a direita, a parte de baixo do fecho só “vira para a esquerda”: sempre que o último ponto adicionado formar uma curva para a direita (ou uma reta) com o novo ponto, ele não pertence ao fecho e é removido. A parte de cima é feita da mesma forma, da direita para a esquerda.

O **algoritmo de Andrew** (*monotone chain*) mantém os pontos numa pilha. Para cada ponto $p$, em ordem, desempilha enquanto $\mathrm{ccw}(h_{k-2}, h_{k-1}, p) \le 0$ e então empilha $p$. Depois da parte de baixo, repete o processo percorrendo os pontos de trás para a frente, sem desempilhar o que já é da parte de baixo. O primeiro ponto aparece no início e no fim, e a cópia final é descartada.

<figure class="figura" markdown="span" id="fig-fecho">
![Um passo da parte de baixo do fecho: ao chegar em p, a curva h_1 → h_2 → p vira para a direita, então h_2 sai da pilha. Como h_0 → h_1 → p vira para a esquerda, h_1 fica, e p entra (traço grosso).](../assets/figuras/15-geometria/fecho.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 15.4.</strong> Um passo da parte de baixo do fecho: ao chegar em $p$, a curva $h_1 \to h_2 \to p$ vira para a direita, então $h_2$ sai da pilha. Como $h_0 \to h_1 \to p$ vira para a esquerda, $h_1$ fica, e $p$ entra (traço grosso).</figcaption>
</figure>

<a id="cod-fecho" class="ancora"></a>

```cpp title="Código 15.7 · Fecho convexo (Andrew)"
--8<-- "15-geometria/fecho.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

**Correção.** Cada ponto removido está dentro do triângulo formado por dois pontos do fecho parcial e um ponto mais à direita, ou sobre um segmento entre eles; portanto, não é vértice do fecho. Os pontos que ficam formam sempre uma cadeia que só vira para a esquerda, e cada ponto entra e sai da pilha no máximo uma vez: depois da ordenação, o algoritmo é linear.

!!! cuidado "Cuidado"

    -   Com `<= 0`, pontos colineares nas arestas são descartados. Se o problema pede *todos* os pontos sobre a borda (como o CSES *Convex Hull*), não basta trocar para `< 0`: quando todos os pontos são colineares, a cadeia de cima repete os da de baixo. Uma solução segura é calcular o fecho sem colineares e depois acrescentar os pontos de entrada que estão em cada aresta (`no_segmento`, [Código 15.3](retas-segmentos.md#cod-segmentos)).

    -   Pontos repetidos são removidos antes (`unique`), e com menos de 3 pontos distintos o resultado tem 1 ou 2 pontos.

    -   Com coordenadas inteiras, use `Pt<ll>`: o algoritmo inteiro fica exato.

<!-- apostila:fim -->

## Exemplos e detalhes

### O que fazer depois do fecho

Com `h` vértices no hull, várias tarefas ficam menores:

- área e perímetro: percorra as `h` arestas;
- ponto em polígono convexo: consultas em $O(\log h)$;
- diâmetro (par mais distante): *rotating calipers* em $O(h)$;
- largura mínima e pares antipodais: também por calipers;
- soma de Minkowski de dois polígonos convexos: mescle as sequências de direções das arestas.

Para o diâmetro, avance um segundo ponteiro enquanto a área do paralelogramo aumenta. Cada ponteiro faz no máximo uma volta, por isso o algoritmo é linear após o hull.

### Casos de borda

- nenhum ponto: trate conforme a interface do problema;
- um ponto: o hull tem um vértice;
- todos colineares: com `<=0`, o resultado contém apenas os dois extremos;
- pontos repetidos: remova antes de construir;
- coordenadas grandes: calcule `cross` em `__int128`.

!!! dica "Hull não resolve par mais próximo"
    O par mais distante pertence ao hull, mas o par mais próximo pode estar completamente no interior. Não aplique convex hull a problemas de menor distância sem uma justificativa adicional.
