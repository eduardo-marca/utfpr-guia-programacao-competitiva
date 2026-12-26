# Lema de Burnside e contagem de Pólya

<!-- apostila:inicio -->

**Problema.** De quantas formas podemos montar um colar com $n$ contas e $k$ cores, se dois colares que diferem por uma rotação são iguais (Counting Necklaces, CSES)? Há $k^n$ colorações, mas cada colar corresponde a várias delas, e não sempre ao mesmo número: o colar todo azul aparece uma vez, e um colar sem simetria aparece $n$ vezes. Dividir $k^n$ por $n$ não funciona.

!!! definicao "Definição 11.4"

    Um **grupo** de simetrias $G$ é um conjunto de permutações das posições que contém a identidade, a inversa de cada uma e a composição de quaisquer duas. Duas colorações são *equivalentes* se alguma $g \in G$ leva uma na outra; as classes de equivalência são as **órbitas**. Uma coloração $c$ é *fixa* por $g$ se aplicar $g$ não a muda.

!!! teorema "Teorema 11.5 (Lema de Burnside)"

    O número de órbitas é a média do número de colorações fixas:

    $$
    |\text{órbitas}| = \frac{1}{|G|} \sum_{g \in G} |\mathrm{Fix}(g)|.
    $$

??? prova "Demonstração"

    Conte os pares $(g, c)$ com $g(c) = c$ de duas formas. Somando por $g$, obtemos $\sum_g |\mathrm{Fix}(g)|$. Somando por $c$, cada $c$ é fixa por $|G|/|\text{órbita de } c|$ elementos (as simetrias que levam $c$ a um mesmo elemento da órbita formam conjuntos de tamanhos iguais). Então cada órbita contribui exatamente $|G|$ no total, e a soma é $|G|$ vezes o número de órbitas.

**Colorações fixas.** Uma permutação $g$ se decompõe em *ciclos*; uma coloração é fixa por $g$ se e só se cada ciclo tem uma cor só. Logo $|\mathrm{Fix}(g)| = k^{c(g)}$, em que $c(g)$ é o número de ciclos. Essa forma, contar colorações pelos ciclos de cada simetria, é a **contagem de Pólya**.

!!! exemplo "Exemplo: Colares e pulseiras"

    As simetrias de um colar são as $n$ rotações. A rotação de $i$ posições tem $\mdc(i, n)$ ciclos, então há $\frac1n \sum_{i=0}^{n-1} k^{\mdc(i, n)}$ colares. Agrupando os $i$ pelo valor $n/\mdc(i, n) = d$ (há $\varphi(d)$ deles, [Seção 10.6](../10-teoria-dos-numeros/phi.md)), a soma vira $\frac1n \sum_{d \mid n} \varphi(d)\, k^{n/d}$, calculada em $\bigO{\sqrt n \log n}$ mesmo com $n = 10^9$. Se o colar também pode ser virado (uma *pulseira*), somamos as $n$ reflexões: com $n$ ímpar, cada uma tem $(n+1)/2$ ciclos; com $n$ par, metade tem $n/2 + 1$ ciclos e metade, $n/2$. Para $n = 4$ e $k = 2$: 6 colares e 6 pulseiras.

<a id="cod-burnside" class="ancora"></a>

```cpp title="Código 11.7 · Lema de Burnside: grupo qualquer, colares e pulseiras"
--8<-- "11-combinatoria-e-probabilidade/burnside.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{|G| \cdot n} \text{ (grupo explícito)},\ \bigO{\sqrt n \log n} \text{ (colares)}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    -   Para um grupo pequeno dado explicitamente (as 4 rotações de uma grade quadrada, em Counting Grids, CSES), monte cada permutação como um vetor e use a função genérica.

    -   A divisão por $|G|$ é feita com o inverso modular ([Código 10.3](../10-teoria-dos-numeros/modular.md#cod-inverso)); o primo não pode dividir $|G|$.

    -   Se houver restrições (exatamente $a$ contas de uma cor, por exemplo), o lema continua valendo: conte, para cada $g$, as colorações fixas *válidas*, distribuindo as cores entre os ciclos de $g$.

<!-- apostila:fim -->
