# Fundamentos

<!-- apostila:inicio -->

**Problema.** (CSES *Dice Combinations*) De quantas formas é possível obter a soma $n$ lançando um dado várias vezes, se a ordem dos lançamentos importa? Para $n = 3$ há 4 formas: $1{+}1{+}1$, $1{+}2$, $2{+}1$ e $3$.

Uma busca completa gera todas as sequências, mas o número delas cresce exponencialmente com $n$. Observe porém que, depois do primeiro lançamento $d$, o que resta é exatamente o *mesmo problema* para a soma $n - d$. Seja $f(s)$ o número de formas de obter a soma $s$. Então

$$
f(0) = 1, \qquad f(s) = \sum_{d=1}^{\min(6, s)} f(s - d).
$$

A recursão direta recalcula os mesmos valores um número exponencial de vezes: $f(n-2)$ é chamado a partir de $f(n-1)$ e de $f(n)$, e assim por diante. Guardar cada $f(s)$ na primeira vez em que é calculado torna o custo linear.

!!! ideia "Ideia principal"

    Uma DP é uma recursão em que os mesmos subproblemas se repetem. Defina o **estado** (que informação descreve um subproblema), a **transição** (como a resposta de um estado depende de estados menores) e os **casos base**; depois, calcule cada estado uma única vez.

!!! definicao "Definição 6.1 (Estado, transição e complexidade)"

    O **estado** é o conjunto de parâmetros de um subproblema; a **transição** é a fórmula que relaciona estados. O custo de uma DP é (número de estados) $\times$ (custo de cada transição): em *Dice Combinations*, $n + 1$ estados com 6 termos cada, $\bigO{6n}$.

Uma DP só funciona se os subproblemas formam uma ordem sem ciclos (cada estado depende apenas de estados “menores”) e se a resposta de um subproblema não depende de *como* chegamos a ele. Em problemas de otimização, essa segunda condição é chamada de **subestrutura ótima**: a solução ótima é formada por soluções ótimas de subproblemas.

## Memorização e tabulação

Há duas formas de implementar:

-   **De cima para baixo** (*top-down*), ou **memorização**: escreva a recursão normalmente e guarde cada resposta num vetor (`memo`), consultado antes de calcular. Só os estados realmente necessários são visitados, e a ordem de cálculo sai de graça.

-   **De baixo para cima** (*bottom-up*), ou **tabulação**: preencha a tabela num laço, em uma ordem em que as dependências de cada estado já estejam prontas. Não há recursão (sem risco de estourar a pilha) e a constante é menor.

<a id="cod-dados" class="ancora"></a>

```cpp title="Código 6.1 · Dice Combinations: memorização e tabulação"
--8<-- "06-programacao-dinamica/dados.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{6n}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Para inventar a DP, comece pela recursão de busca completa ([Seção 4.1](../04-paradigmas/busca-completa.md)) e pergunte: quais parâmetros a chamada recursiva realmente precisa? Esses parâmetros são o estado. Se o número de estados possíveis é pequeno, memorize.

## Reconstrução da solução

Muitas vezes queremos não só o valor ótimo, mas também *qual* solução o atinge. Basta guardar, para cada estado, qual transição deu o melhor valor (ou recalculá-la ao final) e percorrer essas escolhas a partir do estado final, como em Códigos [6.2](classicos.md#cod-troco), [6.3](classicos.md#cod-lis) e [6.4](classicos.md#cod-lcs).

## Economia de memória

Se cada linha da tabela depende só da anterior, basta guardar duas linhas (ou até uma só, percorrida na ordem certa, como na mochila do [Código 6.6](mochila.md#cod-mochila)). Isso reduz a memória de $\bigO{n \cdot W}$ para $\bigO{W}$, o que pode ser a diferença entre **AC** e **MLE**. A reconstrução, porém, precisa da tabela inteira (ou de técnicas mais elaboradas).

!!! cuidado "Cuidado"

    -   Inicialize a memorização com um valor *impossível* (`-1` para contagens), não com $0$, que pode ser uma resposta válida.

    -   Em contagens, aplique o módulo a cada soma, não só no fim.

    -   Recursões com profundidade da ordem de $10^6$ podem estourar a pilha ([Seção 2.1](../02-cpp-e-stl/recursos.md)): prefira a tabulação.

<!-- apostila:fim -->

## Exemplos e detalhes

### O roteiro para criar uma DP

#### Defina o estado

Escreva uma frase completa para `dp[...]`.

- `dp[x]` = menor número de moedas para formar a soma `x`;
- `dp[i][j]` = quantidade de caminhos até a célula `(i, j)`;
- `dp[i][b]` = maior valor usando os primeiros `i` itens com orçamento `b`;
- `dp[mask][last]` = menor custo para visitar `mask` e terminar em `last`.

#### Encontre a transição

Pergunte quais estados menores podem produzir o atual. Para cada possibilidade, combine a resposta anterior com a escolha feita agora.

#### Escolha os casos base

Estados sem predecessores precisam de valores iniciais corretos. Eles podem representar uma solução vazia, a origem de um grid ou uma situação impossível.

#### Determine a ordem de cálculo

Todo estado precisa ser calculado depois dos estados dos quais depende. Isso exige atenção em grids, intervalos, grafos e máscaras.

#### Extraia a resposta

A resposta pode estar em `dp[target]` ou ser o máximo/mínimo entre estados finais.

### Padrões de estado frequentes

| Padrão | Estado típico | Exemplo |
|---|---|---|
| Prefixo | `dp[i]` | melhor resposta nos primeiros `i` elementos |
| Grid | `dp[i][j]` | caminhos até a célula `(i, j)` |
| Mochila | `dp[i][b]` ou `dp[b]` | itens considerados e orçamento |
| Intervalo | `dp[l][r]` | resposta para o subvetor `[l, r]` |
| Subconjunto | `dp[mask]` | elementos já escolhidos |
| Árvore | `dp[v][state]` | resposta na subárvore de `v` |
| DAG | `dp[v]` | melhor resposta ao chegar em `v` |

#### Exemplo curto: caminhos em um grid

```cpp
dp[0][0] = 1;
for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
        if (blocked[i][j]) {
            continue;
        }
        if (i > 0) dp[i][j] += dp[i - 1][j];
        if (j > 0) dp[i][j] += dp[i][j - 1];
    }
}
```

O estado `dp[i][j]` guarda apenas a quantidade de rotas até a célula; não importa qual rota específica foi usada.

### Erros comuns

1. **Estado insuficiente:** duas situações com futuros diferentes não podem compartilhar estado.
2. **Caso base incorreto:** a solução vazia pode valer `0`, `1`, `-INF` ou `INF`, conforme o problema.
3. **Zero para impossível:** em minimização, use `INF` e só faça transições de estados alcançáveis.
4. **Ordem errada:** verifique que toda leitura vem de uma versão válida do estado.
5. **Estados demais:** se existem $N \cdot M$ estados e cada um faz $K$ transições, a complexidade é $O(NMK)$.

### Antes de submeter

1. Consigo definir `dp[...]` em uma frase?
2. Cada transição usa estados já calculados?
3. Casos base e impossíveis foram inicializados?
4. A ordem dos laços respeita as dependências?
5. A resposta está no estado certo ou exige máximo/mínimo final?
6. O tipo numérico suporta os valores da DP?
