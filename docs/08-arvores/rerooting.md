# Rerooting

<!-- apostila:inicio -->

**Problema.** Para cada vértice $v$, calcular a soma das distâncias de $v$ a todos os outros (CSES *Tree Distances II*). Fazer uma BFS por vértice custa $\bigO{n^2}$.

!!! ideia "Ideia principal"

    Calcule a DP para uma raiz fixa (de baixo para cima). Depois, “mova” a raiz de um vértice para um filho e atualize a resposta em $\bigO{1}$, usando o que já se sabe sobre o pai (de cima para baixo).

Para a soma das distâncias, enraíze em 0 e seja $tam[v]$ o tamanho da subárvore de $v$. A soma das distâncias de 0 a todos sai numa DP de baixo para cima. Ao trocar a raiz do pai $p$ para o filho $v$, os $tam[v]$ vértices da subárvore de $v$ ficam 1 mais perto e os outros $n - tam[v]$ ficam 1 mais longe:

$$
res[v] = res[p] - tam[v] + (n - tam[v]).
$$

Nem sempre a troca é tão simples. Para a *excentricidade* (CSES *Tree Distances I*), guardamos a maior altura para baixo e $sobe[v]$, o maior caminho que sai de $v$ pela aresta do pai. Para o filho $v$ de $p$,

$$
sobe[v] = 1 + \max\big(sobe[p],\ \text{maior altura de } p \text{ por
um filho} \ne v\big).
$$

O “filho $\ne v$” é o ponto delicado: guardando os *dois* maiores valores entre os filhos de $p$, usamos o segundo quando $v$ é o dono do primeiro.

<a id="cod-rerooting" class="ancora"></a>

```cpp title="Código 8.11 · Rerooting: soma das distâncias e excentricidade"
--8<-- "08-arvores/rerooting.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Em geral, a resposta de $p$ “sem o filho $v$” é o que o rerooting precisa. Se a operação tem inverso (soma), subtraia a contribuição de $v$. Se não tem (máximo), use os dois maiores ou prefixos e sufixos sobre a lista de filhos.

<!-- apostila:fim -->
