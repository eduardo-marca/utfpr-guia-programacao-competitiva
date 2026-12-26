# Interseção de semiplanos

<!-- apostila:inicio -->

**Problema.** Um **semiplano** é uma das metades em que uma reta divide o plano. Dados $n$ semiplanos, encontrar a região comum a todos, que é um polígono convexo (possivelmente vazio ou ilimitado). Aplicações: o *núcleo* de um polígono (os pontos que enxergam todo o polígono, a interseção dos semiplanos à esquerda de cada aresta), regiões viáveis de programação linear em 2D e testes do tipo “existe um ponto que satisfaz todas estas desigualdades?”.

!!! ideia "Ideia principal"

    Represente cada semiplano pela reta orientada que o limita (a região é a esquerda dela) e ordene-os pelo ângulo da direção. Percorrendo nessa ordem, a borda da resposta é visitada no sentido anti-horário, como no fecho convexo ([Seção 15.7](fecho-convexo.md)): mantenha as bordas úteis num *deque* e, antes de inserir uma nova, retire do fim (e do início) as bordas cujo vértice ficou fora do novo semiplano.

O deque é necessário porque a borda é cíclica: um semiplano novo pode tornar inúteis tanto as bordas recentes (fim) quanto as primeiras (início). Ao final, repetimos a limpeza tratando o início como continuação do fim. Os vértices da resposta são as interseções de bordas vizinhas no deque. Cada semiplano entra e sai do deque no máximo uma vez, então, depois da ordenação, tudo é $\bigO{n}$.

Casos especiais tratados no código:

-   **Semiplanos paralelos com a mesma direção:** só o mais restritivo interessa; os outros são descartados antes da varredura.

-   **Paralelos de sentidos opostos vizinhos no deque:** só acontece quando a interseção é vazia (com a caixa limitante, há sempre uma borda da caixa entre eles, a menos que tenha sido retirada porque a faixa entre os dois é vazia).

-   **Região ilimitada:** o algoritmo supõe uma região limitada. Acrescente as quatro bordas de uma caixa grande (maior que qualquer coordenada relevante); se a resposta encostar na caixa, a região original era ilimitada.

<a id="cod-semiplanos" class="ancora"></a>

```cpp title="Código 15.14 · Interseção de semiplanos"
--8<-- "15-geometria/semiplanos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

!!! cuidado "Cuidado"

    -   O código descarta vértices que caem exatamente na borda de outro semiplano; por isso interseções de área zero (um ponto ou um segmento) são devolvidas como vazias. Se o problema considerar “encostar” como interseção, aumente um pouco cada semiplano (desloque as retas de $\varepsilon$) ou trate o caso à parte.

    -   As contas usam `long double` e a tolerância `EPS` ([Seção 15.1](precisao.md)); com coordenadas grandes, ajuste `EPS` à escala dos produtos vetoriais.

!!! exemplo "Exemplo: Núcleo de um polígono"

    Para um polígono simples em ordem anti-horária com vértices $p_0, \ldots, p_{n-1}$, o núcleo é a interseção dos semiplanos `Semiplano(p[i], p[(i+1) % n])`. Ele é não vazio se e só se existe um ponto de onde se vê o polígono inteiro (um “polígono estrelado”).

<!-- apostila:fim -->
