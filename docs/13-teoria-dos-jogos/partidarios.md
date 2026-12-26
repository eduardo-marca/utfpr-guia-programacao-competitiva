# Jogos partidários: Red-Blue Hackenbush

<!-- apostila:inicio -->

Num **jogo partidário**, os dois jogadores têm jogadas diferentes, como no xadrez. O teorema de Sprague-Grundy não vale mais, mas, em muitos desses jogos, cada posição tem um *valor* numérico, e uma soma de jogos tem como valor a soma dos valores ([Berlekamp et al., 2001](../referencia/bibliografia.md#winning-ways); [Siegel, 2013](../referencia/bibliografia.md#siegel-cgt)). Os jogadores se chamam Left e Right, e o sinal do valor decide:

-   valor $> 0$: Left vence, comece quem começar;

-   valor $< 0$: Right vence, comece quem começar;

-   valor $= 0$: quem começa perde.

No **Red-Blue Hackenbush**, as arestas são azuis (só Left pode apagá-las) ou vermelhas (só Right pode). Uma aresta azul no chão vale $+1$ (é uma jogada “de reserva” de Left), e uma vermelha, $-1$. Um bambu azul-vermelho (azul embaixo) vale $\tfrac12$: somado a outro igual e a uma aresta vermelha, dá um jogo em que quem começa perde ($\tfrac12 + \tfrac12 - 1 = 0$), o que se confere à mão.

**Valor de um talo.** Para um caminho que sai do chão (um **talo**), lido de baixo para cima: cada aresta até a primeira troca de cor vale $+1$ (azul) ou $-1$ (vermelha); a partir da troca, as arestas valem $\pm\tfrac12, \pm\tfrac14, \pm\tfrac18, \ldots$, com o sinal da sua cor. Por exemplo, azul-azul-vermelha vale $2 - \tfrac12 = \tfrac32$, e azul-vermelha-azul vale $1 - \tfrac12 + \tfrac14 = \tfrac34$. O valor de vários talos é a soma; como os valores são frações com denominador potência de 2 (*diádicos*), o [Código 13.12](#cod-hackenbush-rb) os guarda multiplicados por $2^{100}$, em `__int128`, e a comparação com zero é exata.

<a id="cod-hackenbush-rb" class="ancora"></a>

```cpp title="Código 13.12 · Red-Blue Hackenbush em talos"
--8<-- "13-teoria-dos-jogos/hackenbush-rb.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\text{total de arestas}}$

**Memória:** $\bigO{1}$

</div>

!!! cuidado "Cuidado"

    Valores numéricos assim só existem para alguns jogos partidários (como o Red-Blue Hackenbush). Em geral, o valor de um jogo partidário pode não ser um número, e o problema pede outra abordagem: força bruta com memoização sobre (posição, de quem é a vez), como no minimax da [Seção 13.8](minimax.md).

<!-- apostila:fim -->
