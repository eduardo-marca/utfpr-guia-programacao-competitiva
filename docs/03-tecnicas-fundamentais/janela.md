# Janela deslizante

<!-- animacao:janela antes:cod-janela -->

<!-- apostila:inicio -->

Uma **janela deslizante** (*sliding window*) é um caso particular de dois ponteiros: um intervalo contíguo que se move pelo vetor, adicionando um elemento por um lado e removendo pelo outro. Em vez de recalcular a informação da janela do zero, a atualizamos.

-   **Tamanho fixo $k$.** Ao avançar, entra $a[i]$ e sai $a[i-k]$. A soma é atualizada em $\bigO{1}$.

-   **Tamanho variável.** Avançamos $r$ e, enquanto a janela viola a condição, avançamos $l$ (como em `maior_subvetor_soma_ate`). Para condições como “no máximo $k$ valores distintos”, guardamos a frequência de cada valor na janela.

-   **Mínimo ou máximo da janela.** Não pode ser atualizado em $\bigO{1}$ com uma única variável, pois o elemento que sai pode ser o mínimo. Um `multiset` com os elementos da janela resolve em $\bigO{\log k}$ por passo; a *fila monotônica* ([Seção 5.1](../05-estruturas-de-dados/monotonica.md)) resolve em $\bigO{1}$ amortizado.

<a id="cod-janela" class="ancora"></a>

```cpp title="Código 3.7 · Janela deslizante: soma fixa, k distintos e mínimo"
--8<-- "03-tecnicas-fundamentais/janela.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ (soma)}, \bigO{n \log n} \text{ (as outras duas)}$

**Memória:** $\bigO{n}$

</div>

## Os $k$ maiores da janela { #k-maiores }

**Problema.** Para cada janela de tamanho $w$, calcule a soma dos seus $k$ maiores elementos. Um só `multiset` com a janela não basta: achar o $k$-ésimo elemento dele custa $\bigO{k}$ passos.

!!! ideia "Ideia principal"

    Guarde a janela em *dois* conjuntos: *dentro*, com os $k$ maiores, e *fora*, com o resto. Cada mudança na janela move no máximo um elemento de um conjunto para o outro, e a soma de *dentro* é corrigida junto.

O invariante é: *dentro* tem $k$ elementos (ou todos, se houver menos de $k$), e nenhum elemento de *fora* é maior que um de *dentro*.

-   **Inserir $x$:** coloque $x$ em *dentro*. Se passou de $k$ elementos, o menor de *dentro* vai para *fora*. Isso serve para qualquer $x$: se ele for pequeno, é ele mesmo que sai.

-   **Remover $x$:** se $x$ está em *fora*, apague-o e pronto. Senão, apague-o de *dentro* e traga para a vaga o maior de *fora*.

<a id="cod-k-maiores" class="ancora"></a>

```cpp title="Código 3.8 · Soma dos k maiores com dois conjuntos; mediana da janela"
--8<-- "03-tecnicas-fundamentais/k-maiores.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log w}$

**Memória:** $\bigO{w}$

</div>

!!! exemplo "Exemplo: $a = (4, 1, 7, 3, 5)$, $w = 3$, $k = 2$"

    Na primeira janela, *dentro* é $\{4, 7\}$ e *fora* é $\{1\}$: soma $11$. Entra o $3$: *dentro* vira $\{3, 4, 7\}$ e devolve o $3$. Sai o $4$, que estava *dentro*, e o maior de *fora*, $3$, ocupa a vaga: $\{3, 7\}$, soma $10$. Por fim, entra o $5$ (e o $3$ vai para *fora*) e sai o $1$: $\{5, 7\}$, soma $12$.

**Mediana da janela.** Com $k = \floor{w/2} + 1$, o menor elemento de *dentro* é a mediana (a inferior, se $w$ é par): é a função `medianas_janela` (CSES *Sliding Window Median*). Com as somas dos dois lados, sai também o custo de igualar a janela à mediana (CSES *Sliding Window Cost*; o motivo está em [Seção 4.4.4](../04-paradigmas/gulosos.md#mediana)).

!!! cuidado "Cuidado"

    `dentro.erase(x)`, com o *valor*, apaga todas as cópias de $x$. Para apagar uma só, passe o iterador: `dentro.erase(dentro.find(x))`.

<!-- apostila:fim -->

## Exemplos e detalhes

### Problema: maior subvetor sem repetições

Considere o seguinte problema:

> Dado um vetor de `N` inteiros, encontre o comprimento do maior subvetor no qual todos os elementos são distintos.

Por exemplo:

```text
N = 8

A = [1, 2, 1, 3, 2, 7, 4, 2]
```

O maior subvetor sem elementos repetidos é:

```text
[1, 3, 2, 7, 4]
```

Portanto, a resposta é:

```text
5
```

#### Solução ingênua

Uma abordagem seria considerar todos os índices iniciais `L` e expandir `R` enquanto não encontramos elementos repetidos.

Podemos usar um `set` para identificar duplicatas.

Para cada início `L`, criamos um novo conjunto e tentamos adicionar sucessivamente os valores `A[R]`.

Como podemos percorrer até `N` elementos para cada início, a abordagem tem complexidade \(O(N^2 \log N)\) usando `set`.

O problema é que descartamos todo o trabalho anterior ao mudar o início do intervalo.

Por exemplo, se já sabemos que `[1, 3, 2, 7]` não possui repetições, não precisamos verificar novamente todo esse intervalo ao tentar acrescentar o próximo elemento.

É exatamente essa informação que a janela deslizante aproveita.

#### Solução utilizando janela deslizante

Vamos manter uma janela `[L, R]` que nunca possui elementos repetidos.

Também guardaremos a última posição em que cada valor apareceu.

Quando adicionamos `A[R]`, podem ocorrer duas situações:

**Caso 1: o elemento não aparece na janela atual.**

A janela continua válida e podemos atualizar a resposta.

**Caso 2: o elemento já aparece na janela atual.**

Suponha que sua ocorrência anterior esteja no índice `p`.

Precisamos mover o início da janela até `p + 1`, eliminando a ocorrência anterior.

Assim:

\[
L = \max(L,p+1)
\]

O máximo é necessário porque a última ocorrência global de um elemento pode estar fora da janela atual.

Depois de ajustar `L`, atualizamos a última ocorrência de `A[R]` para `R`.

O comprimento da janela é:

\[
R-L+1
\]

### Simulação passo a passo

Vamos executar o algoritmo no vetor:

```text
A = [1, 2, 1, 3, 2, 7, 4, 2]
```

Inicialmente:

```text
L = 0
Resposta = 0
```

O ponteiro `R` percorre o vetor da esquerda para a direita.

| R | A[R] | Novo L | Janela válida | Maior comprimento |
|---:|---:|---:|---|---:|
| 0 | 1 | 0 | [1] | 1 |
| 1 | 2 | 0 | [1, 2] | 2 |
| 2 | 1 | 1 | [2, 1] | 2 |
| 3 | 3 | 1 | [2, 1, 3] | 3 |
| 4 | 2 | 2 | [1, 3, 2] | 3 |
| 5 | 7 | 2 | [1, 3, 2, 7] | 4 |
| 6 | 4 | 2 | [1, 3, 2, 7, 4] | 5 |
| 7 | 2 | 5 | [7, 4, 2] | 5 |

Observe o que acontece nas posições `R = 2`, `R = 4` e `R = 7`.

Essas são as situações em que encontramos elementos repetidos e precisamos mover o ponteiro `L`.

#### Exemplo: processando R = 4

Antes de processar o elemento, temos:

```text
Índice:   0   1   2   3   4   5   6   7
Vetor:   [1,  2,  1,  3,  2,  7,  4,  2]
              L           R

Janela anterior: [2, 1, 3]
```

O elemento `2` já aparece na posição `1`.

Como queremos manter apenas elementos distintos, devemos mover `L` para `2`.

A nova janela será:

```text
Índice:   0   1   2   3   4   5   6   7
Vetor:   [1,  2,  1,  3,  2,  7,  4,  2]
                  L       R

Nova janela: [1, 3, 2]
```

Agora todos os elementos são distintos novamente.

#### Exemplo: processando R = 7

Antes de processar o último elemento:

```text
Índice:   0   1   2   3   4   5   6   7
Vetor:   [1,  2,  1,  3,  2,  7,  4,  2]
                  L                   R
```

A ocorrência anterior do valor `2` está no índice `4`.

Logo:

\[
L = \max(2,4+1)=5
\]

A janela torna-se:

```text
[7, 4, 2]
```

Embora a janela tenha diminuído, não precisamos voltar a examinar os elementos anteriores.

A maior resposta encontrada continua sendo `5`.

### Implementação comentada

A implementação utiliza um `unordered_map` para armazenar a última posição de cada elemento.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    unordered_map<int, int> last;

    int l = 0;
    int answer = 0;

    for (int r = 0; r < n; r++) {
        int x = a[r];

        // Se x já apareceu, podemos precisar
        // mover o início da janela.
        if (last.count(x)) {
            l = max(l, last[x] + 1);
        }

        // Atualiza a última ocorrência.
        last[x] = r;

        // A janela [l, r] não possui repetições.
        answer = max(answer, r - l + 1);
    }

    cout << answer << '\n';

    return 0;
}
```

#### Entrada

```text
8
1 2 1 3 2 7 4 2
```

#### Saída

```text
5
```

#### Por que utilizar max ao atualizar L?

Considere o vetor:

```text
[2, 1, 1, 2]
```

Quando processamos o último elemento, a janela válida já começa na posição `2`.

A ocorrência anterior do valor `2` está na posição `0`.

Sem utilizar `max`, poderíamos atualizar:

```cpp
l = last[x] + 1;
```

Isso faria `L` voltar para `1`.

Considere também o vetor:

```text
[1, 2, 3, 1, 2, 4, 1]
```

Quando chegamos ao último `1`, precisamos garantir que `L` nunca retroceda, mesmo que a última ocorrência armazenada de algum valor esteja fora da janela atual.

A regra geral é:

```cpp
l = max(l, last[x] + 1);
```

Ela preserva a propriedade fundamental de que o ponteiro esquerdo nunca se move para trás.

### Erros comuns

#### Esquecer que o intervalo deve ser contínuo

Uma janela representa um subvetor ou substring, não uma subsequência arbitrária.

#### Mover L para trás

Em muitos problemas de dois ponteiros, a eficiência depende de os ponteiros avançarem monotonamente.

Mover `L` para trás pode tanto invalidar a lógica quanto destruir a complexidade linear.

#### Atualizar a resposta antes de corrigir a janela

Quando buscamos o maior intervalo válido, devemos atualizar a resposta somente depois de garantir que a janela atual satisfaz a condição.

#### Utilizar int para somas grandes

Mesmo que os elementos individuais caibam em um `int`, sua soma pode ultrapassar esse limite.

Prefira `long long` quando necessário.

#### Aplicar a técnica sem verificar as propriedades do problema

A janela deslizante não é uma solução universal para problemas de subvetors.

É necessário justificar por que podemos avançar os ponteiros sem perder soluções importantes.
