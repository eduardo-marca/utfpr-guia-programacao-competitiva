# Eliminação gaussiana

<!-- apostila:inicio -->

**Problema.** Resolver um sistema de $n$ equações lineares em $m$ incógnitas, $A x = b$: decidir se há solução, se ela é única e encontrá-la.

!!! ideia "Ideia principal"

    Operações elementares nas linhas (trocar duas linhas, multiplicar uma por constante não nula, somar a uma linha um múltiplo de outra) não mudam o conjunto de soluções. Use-as para zerar, em cada coluna, tudo menos um *pivô*.

Trabalhamos com a *matriz aumentada* $[A \mid b]$. Para cada coluna, escolhemos uma linha ainda não usada com valor não nulo nela (o pivô), trocamos essa linha para cima e subtraímos múltiplos dela de todas as outras linhas, zerando a coluna. Ao fim (forma escalonada reduzida):

-   uma linha $0 = c$ com $c \ne 0$ significa que **não há solução**;

-   se toda coluna tem pivô, a solução é **única** e é lida diretamente;

-   colunas sem pivô são **variáveis livres**: há infinitas soluções (ou $p^{\text{livres}}$ delas, módulo um primo $p$).

O número de pivôs é o **posto** da matriz.

**Em reais.** Para reduzir erros de arredondamento, escolha como pivô o elemento de *maior valor absoluto* da coluna (pivoteamento parcial) e compare com uma tolerância, nunca com zero exato.

<a id="cod-gauss" class="ancora"></a>

```cpp title="Código 12.3 · Eliminação gaussiana em reais"
--8<-- "12-matrizes-e-polinomios/gauss.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n m \min(n, m)}$

**Memória:** $\bigO{n m}$

</div>

**Módulo primo.** Com $p$ primo, todo valor não nulo tem inverso, e a eliminação funciona *exatamente*, sem erros de arredondamento (CSES *System of Linear Equations*). O mesmo escalonamento dá:

-   o **determinante**: o produto dos pivôs, trocando o sinal a cada troca de linhas (zero se faltar pivô);

-   a **matriz inversa**: escalone $[A \mid I]$; se $A$ tem posto completo, o lado direito vira $A^{-1}$.

<a id="cod-gauss-mod" class="ancora"></a>

```cpp title="Código 12.4 · Eliminação gaussiana módulo primo: posto, determinante, sistema e inversa"
--8<-- "12-matrizes-e-polinomios/gauss-mod.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^3}$

**Memória:** $\bigO{n^2}$

</div>

!!! cuidado "Cuidado"

    Em reais, um sistema “quase singular” pode dar respostas absurdas. Se as entradas são inteiras e a resposta é exata (por exemplo, “o sistema tem solução?”), prefira trabalhar módulo um primo grande: a resposta está errada só se o primo dividir algum determinante envolvido, o que é muito improvável com um primo aleatório.

<!-- apostila:fim -->
