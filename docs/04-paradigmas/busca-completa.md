# Busca completa

<!-- apostila:inicio -->

A **busca completa** (ou **força bruta**) gera todas as soluções candidatas e escolhe a melhor (ou conta as válidas). É o primeiro paradigma a considerar: se a estimativa de operações cabe no limite de tempo ([Tabela 1.1](../01-introducao/lendo-problema.md#tab-limites-introducao)), a força bruta é a solução mais simples e com menor risco de erro. Mesmo quando não cabe, ela serve de *solução de referência* para testar a solução rápida com *stress testing* ([Seção A.4](../a-ambiente-de-prova/stress.md)).

!!! ideia "Ideia principal"

    Identifique o espaço de busca (pares, subconjuntos, permutações, valores possíveis da resposta), estime o seu tamanho e verifique se cabe no tempo. Se não couber, procure reduzir o espaço: fixar uma variável e calcular as outras, aproveitar simetrias ou cortar candidatos inválidos.

## Gerando subconjuntos

Há $2^n$ subconjuntos de $\{0, \ldots, n-1\}$. Duas formas de gerá-los:

-   **Máscaras de bits.** Cada inteiro $m \in [0, 2^n)$ representa um subconjunto ([Seção 3.8](../03-tecnicas-fundamentais/bits.md)): o elemento $i$ pertence a ele se o bit $i$ de $m$ está ligado.

-   **Recursão.** Para cada elemento, em ordem, decidimos se ele entra ou não; ao chegar ao fim, temos um subconjunto. A recursão forma uma árvore binária de decisões com $2^n$ folhas.

## Gerando permutações

Há $n!$ permutações de $n$ elementos. A forma mais simples é `next_permutation` ([Seção 2.6](../02-cpp-e-stl/algoritmos.md)), começando do vetor ordenado. A versão recursiva escolhe, em cada nível, um dos elementos ainda não usados, e “desmarca” a escolha ao voltar; ela é a base do backtracking, pois permite interromper a geração no meio.

<a id="cod-subconjuntos" class="ancora"></a>

```cpp title="Código 4.1 · Subconjuntos e permutações"
--8<-- "04-paradigmas/subconjuntos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^n \cdot n} \text{ e } \bigO{n! \cdot n}$

**Memória:** $\bigO{n} \text{ além da saída}$

</div>

!!! exemplo "Exemplo: Apple Division, CSES"

    Dividir $n \le 20$ maçãs com pesos $p_i$ em dois grupos com a menor diferença de peso possível. Basta testar todos os $2^n \approx 10^6$ subconjuntos como “grupo 1”: para cada máscara, calcule a soma $s$ do grupo e a diferença $\abs{\mathit{total} - 2s}$. São $2^{20} \cdot 20 \approx 2 \cdot 10^7$ operações.

!!! dica "Dica"

    Muitas vezes fixar uma parte da solução determina o resto. Para contar triplas $a + b + c = x$ com valores em $[0, n]$, não é preciso testar $c$: fixados $a$ e $b$, $c = x - a - b$ é único, e basta verificar se está no intervalo. Isso reduz $\bigO{n^3}$ para $\bigO{n^2}$.

<!-- apostila:fim -->
