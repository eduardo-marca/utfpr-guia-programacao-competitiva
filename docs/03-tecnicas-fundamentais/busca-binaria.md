# Busca binária

<!-- animacao:busca-binaria antes:"## Busca binária na resposta" -->

<!-- apostila:inicio -->

## Busca em vetor ordenado

!!! ideia "Ideia principal"

    Num vetor ordenado, compare $x$ com o elemento do meio: metade do vetor pode ser descartada. Após $\bigO{\log n}$ passos, sobra um único candidato.

A forma mais útil de busca binária não procura “$x$ está no vetor?”, e sim “qual é o *primeiro* índice com $a[i] \ge x$?” (o `lower_bound`). A implementação mantém um **invariante**: a resposta está sempre em $[\mathit{lo}, \mathit{hi}]$. Se $a[\mathit{mid}] \ge x$, $\mathit{mid}$ é candidato e a resposta está em $[\mathit{lo}, \mathit{mid}]$; caso contrário, está em $[\mathit{mid} + 1, \mathit{hi}]$. O intervalo diminui a cada passo e o laço termina com $\mathit{lo} = \mathit{hi}$.

## Busca binária na resposta

A mesma ideia funciona sem vetor algum. Seja $\mathit{ok}(x)$ um predicado **monótono**: falso para valores pequenos e verdadeiro a partir de um ponto ($\mathtt{F\,F\,F\,F\,V\,V\,V}$). A busca binária encontra o primeiro verdadeiro com $\bigO{\log(\mathit{hi} - \mathit{lo})}$ avaliações.

Isso transforma problemas de *otimização* (“qual o menor tempo?”) em problemas de *decisão* (“dá para fazer em tempo $T$?”), que costumam ser bem mais fáceis.

!!! exemplo "Exemplo: Factory Machines, CSES"

    Há $n$ máquinas; a máquina $i$ fabrica um produto a cada $k_i$ segundos, e todas trabalham em paralelo. Qual o menor tempo para fabricar $t$ produtos? Responder diretamente é difícil, mas *decidir* se o tempo $T$ basta é fácil: em $T$ segundos, a máquina $i$ fabrica $\floor{T / k_i}$ produtos, então $T$ basta se $\sum_i \floor{T/k_i} \ge t$. Esse predicado é monótono (mais tempo nunca atrapalha), e a resposta está entre $0$ e $t \cdot \min k_i$ (só a máquina mais rápida já basta). A função `tempo_minimo` do [Código 3.9](#cod-busca-binaria) resolve o problema em $\bigO{n \log(t \cdot \min k_i)}$.

## Busca em reais

Quando a resposta é um número real, não há “próximo valor”. Em vez de parar quando $\mathit{hi} - \mathit{lo} < \varepsilon$ (que pode nunca acontecer por erros de arredondamento), fazemos um número fixo de iterações: cada uma divide o intervalo por 2, e 100 iterações reduzem qualquer intervalo razoável abaixo da precisão do `double`.

<a id="cod-busca-binaria" class="ancora"></a>

```cpp title="Código 3.9 · Busca binária: em vetor, na resposta e em reais"
--8<-- "03-tecnicas-fundamentais/busca-binaria.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n} \text{ avaliações do predicado}$

**Memória:** $\bigO{1}$

</div>

!!! cuidado "Cuidado"

    -   **Laço infinito.** Com `mid = (lo + hi) / 2`, a atualização deve ser `hi = mid` e `lo = mid + 1`. Usar `lo = mid` faz o laço parar de progredir quando $\mathit{hi} = \mathit{lo} + 1$.

    -   **Limites.** O valor inicial de $\mathit{hi}$ precisa ser uma resposta garantidamente válida, e $\mathit{lo}$ precisa cobrir a menor resposta possível. Limites errados dão respostas erradas sem nenhum aviso.

    -   **Overflow no predicado.** Para $T$ grande, somas como $\sum T/k_i$ podem estourar até `long long`; pare de somar assim que atingir o necessário, como em `tempo_minimo`.

    -   **Negativos.** `(lo + hi) / 2` arredonda em direção a zero; `lo + (hi - lo) / 2` é seguro para qualquer sinal.

<!-- apostila:fim -->

## Exemplos e detalhes

### Passo a passo: valor presente

Vamos procurar `7` no vetor abaixo.

```text
Índice:  0  1  2  3  4  5   6
Vetor:  [1, 3, 4, 6, 7, 8, 11]
```

| Iteração | low | high | mid | values[mid] | Decisão | Próximo intervalo |
|---:|---:|---:|---:|---:|---|---|
| 1 | 0 | 6 | 3 | 6 | `7 > 6`, descartar a esquerda e o meio. | `[4, 6]` |
| 2 | 4 | 6 | 5 | 8 | `7 < 8`, descartar a direita e o meio. | `[4, 4]` |
| 3 | 4 | 4 | 4 | 7 | Encontramos o alvo. | — |

Em apenas três comparações encontramos a posição `4`. Uma busca linear poderia precisar percorrer os sete elementos.

#### Visualizando as escolhas

```text
[1, 3, 4, 6, 7, 8, 11]   mid = 6  → procurar à direita
             ^

[7, 8, 11]               mid = 8  → procurar à esquerda
    ^

[7]                      mid = 7  → encontrado
 ^
```

Na implementação, não criamos novos vetores. Apenas atualizamos `low` e `high`.

### Passo a passo: valor ausente

Também é importante entender como a busca termina quando o valor não aparece. Vamos procurar `5` no mesmo vetor.

| Iteração | low | high | mid | values[mid] | Decisão | Próximo intervalo |
|---:|---:|---:|---:|---:|---|---|
| 1 | 0 | 6 | 3 | 6 | `5 < 6`, procurar à esquerda. | `[0, 2]` |
| 2 | 0 | 2 | 1 | 3 | `5 > 3`, procurar à direita. | `[2, 2]` |
| 3 | 2 | 2 | 2 | 4 | `5 > 4`, procurar à direita. | `[3, 2]` |

Ao final, `low > high`. Não há mais índices candidatos, portanto `5` não está no vetor.

!!! dica "O que a busca retorna?"
    A versão mais simples retorna qualquer índice que contenha o alvo, ou `-1` se ele não existir. Para vetores com valores repetidos, talvez seja necessário procurar especificamente a primeira ou a última ocorrência; veremos essas variações adiante.

### Problema: Factory Machines

Vamos utilizar como exemplo o problema
[Factory Machines — CSES](https://cses.fi/problemset/task/1620/).

Temos `N` máquinas, e a máquina `i` precisa de `t[i]` unidades de tempo para produzir um produto.

Todas as máquinas trabalham simultaneamente e podem produzir quantos produtos forem necessários, um de cada vez.

Nosso objetivo é produzir pelo menos `T` produtos no menor tempo possível.

#### Exemplo

Considere três máquinas:

| Máquina | Tempo por produto |
|---|---:|
| A | 2 |
| B | 3 |
| C | 7 |

Queremos produzir pelo menos `8` produtos.

Quanto tempo precisamos esperar?

#### Transformando em um problema de decisão

Em vez de calcular diretamente o menor tempo, vamos verificar se determinado tempo `X` é suficiente.

Uma máquina que produz um produto a cada `t[i]` unidades de tempo consegue produzir:

$$
\left\lfloor \frac{X}{t[i]} \right\rfloor
$$

produtos em `X` unidades de tempo.

Como todas trabalham simultaneamente, a produção total é:

$$
P(X)=\sum_{i=1}^{N}
\left\lfloor \frac{X}{t[i]} \right\rfloor
$$

Portanto:

$$
possible(X) =
\begin{cases}
\text{true}, & P(X)\ge T\\
\text{false}, & P(X)<T
\end{cases}
$$

#### Verificando X = 8

Em oito unidades de tempo:

| Máquina | Produtos |
|---|---:|
| A | $\lfloor 8/2 \rfloor=4$ |
| B | $\lfloor 8/3 \rfloor=2$ |
| C | $\lfloor 8/7 \rfloor=1$ |
| **Total** | **7** |

Como precisamos de oito produtos, esse tempo não é suficiente.

Logo:

```text
possible(8) = false
```

#### Verificando X = 9

Em nove unidades de tempo:

| Máquina | Produtos |
|---|---:|
| A | $\lfloor 9/2 \rfloor=4$ |
| B | $\lfloor 9/3 \rfloor=3$ |
| C | $\lfloor 9/7 \rfloor=1$ |
| **Total** | **8** |

Portanto:

```text
possible(9) = true
```

Como a produção não diminui quando aumentamos o tempo, a função `possible(X)` é monotônica.

Assim, podemos utilizar busca binária.

### Aplicando a busca na resposta

Precisamos definir um intervalo inicial que contenha a resposta.

#### Limite inferior

O menor tempo possível é zero:

```cpp
long long low = 0;
```

Para `T >= 1`, sabemos que esse tempo é insuficiente, mas podemos utilizá-lo como limite inferior da busca.

#### Limite superior

Mesmo que todas as outras máquinas fiquem paradas, a máquina mais rápida consegue produzir os `T` produtos sozinha.

Se `minTime` é o menor tempo de produção entre as máquinas, então:

$$
high = minTime \cdot T
$$

Esse valor é um limite superior válido, embora nem sempre seja a resposta ótima.

Para nosso exemplo:

$$
high=2\cdot8=16
$$

Portanto, começamos procurando no intervalo:

$$
[0,16]
$$

#### Simulação passo a passo

Em cada iteração, calculamos:

$$
mid=low+\left\lfloor\frac{high-low}{2}\right\rfloor
$$

Se `possible(mid)` for verdadeiro, sabemos que a resposta é menor ou igual a `mid`.

Caso contrário, a resposta deve ser maior que `mid`.

| Iteração | low | high | mid | P(mid) | Possível? | Novo intervalo |
|---|---:|---:|---:|---:|---|---|
| 1 | 0 | 16 | 8 | 7 | Não | [9, 16] |
| 2 | 9 | 16 | 12 | 11 | Sim | [9, 12] |
| 3 | 9 | 12 | 10 | 9 | Sim | [9, 10] |
| 4 | 9 | 10 | 9 | 8 | Sim | [9, 9] |

Quando `low == high`, encontramos a resposta.

Resultado:

```text
9
```

Observe que não precisamos testar todos os valores de tempo.

A cada iteração, eliminamos aproximadamente metade dos candidatos.

### Implementação completa

A solução utiliza `long long`, pois os tempos podem ser grandes.

```cpp
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll target;
    cin >> n >> target;

    vector<ll> t(n);

    for (int i = 0; i < n; i++) {
        cin >> t[i];
    }

    auto possible = [&](ll time) -> bool {
        ll produced = 0;

        for (ll x : t) {
            ll count = time / x;

            // Evita overflow na soma.
            if (count >= target - produced) {
                return true;
            }

            produced += count;
        }

        return false;
    };

    ll fastest = *min_element(t.begin(), t.end());

    ll low = 0;
    ll high = fastest * target;

    while (low < high) {
        ll mid = low + (high - low) / 2;

        if (possible(mid)) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }

    cout << low << '\n';

    return 0;
}
```

#### Entrada de exemplo

```text
3 8
2 3 7
```

#### Saída

```text
9
```

!!! cuidado "Overflow"
    É importante evitar somar a produção de todas as máquinas sem verificar se o resultado ultrapassará o limite do tipo inteiro.

    Como só precisamos saber se a produção atingiu `target`, podemos interromper a verificação assim que isso acontecer.

    O limite superior `fastest * target` também precisa caber em `long long`. Isso é garantido pelas restrições do problema Factory Machines, mas deve ser verificado ao adaptar a solução para outros problemas.

### Como reconhecer a busca na resposta

Uma boa estratégia é fazer três perguntas.

#### O problema pede um valor mínimo ou máximo?

Expressões como "menor tempo", "maior distância" ou "capacidade mínima" são pistas importantes.

Porém, não garantem que a técnica seja aplicável.

#### É mais fácil verificar uma resposta do que calculá-la diretamente?

Em Factory Machines, calcular diretamente o tempo mínimo é difícil.

Mas verificar se determinado tempo é suficiente exige apenas uma soma.

#### A condição de viabilidade é monotônica?

Essa é a pergunta mais importante.

Se um tempo é suficiente, qualquer tempo maior também será.

Portanto, podemos procurar a fronteira entre valores inviáveis e viáveis.

Se a condição não for monotônica, a busca binária convencional não será adequada.

### Erros comuns

#### Não demonstrar a monotonicidade

Não basta criar uma função `possible`.

É necessário justificar por que sua resposta segue um dos padrões monotônicos.

#### Escolher limites incorretos

O intervalo inicial deve conter a resposta ótima.

Um limite superior muito pequeno pode excluir a solução correta.

#### Utilizar o template errado

A busca pelo primeiro `true` não utiliza exatamente as mesmas atualizações da busca pelo último `true`.

#### Não considerar overflow

Problemas de otimização frequentemente envolvem valores grandes.

Utilize `long long` quando necessário e evite somas ou multiplicações que possam ultrapassar seus limites.

#### Confundir complexidade em N com complexidade no valor da resposta

Em Factory Machines, a busca binária não é realizada sobre os índices das máquinas.

Ela é realizada sobre os possíveis tempos.

Portanto, a complexidade depende de $\log U$, e não necessariamente de $\log N$.
