# Análise de complexidade

<!-- apostila:inicio -->

## Motivação: um problema, três algoritmos

Considere o problema: *dado um vetor $a$ de $n$ inteiros (positivos ou negativos), encontre a maior soma de um subvetor não vazio $a[l] + a[l+1] + \cdots + a[r]$.* Para $a = [-1, 2, 4, -3, 5, 2, -5, 2]$, a resposta é $10$, do subvetor $[2, 4, -3, 5, 2]$.

A solução mais direta testa todos os pares $(l, r)$ e soma os elementos entre eles: três laços aninhados. Uma melhora simples é perceber que, para um $l$ fixo, a soma até $r$ é a soma até $r - 1$ mais $a[r]$: dois laços. A melhor solução percorre o vetor uma única vez (algoritmo de Kadane, explicado adiante). As três versões estão no [Código 3.1](#cod-soma-maxima).

<a id="cod-soma-maxima" class="ancora"></a>

```cpp title="Código 3.1 · Soma máxima de subvetor em O(n³), O(n²) e O(n)"
--8<-- "03-tecnicas-fundamentais/soma-maxima.cpp"
```

Com $n = 10^5$, a primeira faz cerca de $10^{15}/6$ operações (anos), a segunda cerca de $5 \cdot 10^9$ (dezenas de segundos) e a terceira $10^5$ (instantânea). A **análise de complexidade** permite fazer essa comparação *antes* de programar.

## Notação assintótica

A **complexidade de tempo** de um algoritmo é o número de operações básicas que ele executa em função do tamanho $n$ da entrada, no pior caso. Não interessam as constantes nem os termos menores: interessa como o custo *cresce*.

!!! definicao "Definição 3.1 (Notações assintóticas)"

    Para funções $f, g \colon \N \to \R_{\ge 0}$:

    -   $f(n) = \bigO{g(n)}$ se existem $c > 0$ e $n_0$ tais que $f(n) \le c \cdot g(n)$ para todo $n \ge n_0$ (limite superior);

    -   $f(n) = \bigOmega{g(n)}$ se existem $c > 0$ e $n_0$ tais que $f(n) \ge c \cdot g(n)$ para todo $n \ge n_0$ (limite inferior);

    -   $f(n) = \bigTheta{g(n)}$ se valem as duas anteriores.

Por exemplo, $3n^2 + 10n + 7 = \bigO{n^2}$. Em competição, escrevemos $\bigO{\cdot}$ no sentido de “cresce como”, geralmente o limite justo.

**Regras práticas.**

-   Laços em sequência *somam*: um laço de $n$ seguido de outro de $m$ custa $\bigO{n + m}$.

-   Laços aninhados *multiplicam*: dois laços de $n$ um dentro do outro custam $\bigO{n^2}$. Isso vale mesmo que o laço interno comece em $i$: $\sum_{i=0}^{n-1}(n - i) = n(n+1)/2 = \bigO{n^2}$.

-   Um laço que divide (ou multiplica) a variável por uma constante a cada passo roda $\bigO{\log n}$ vezes.

-   Chamadas a funções da STL têm o seu próprio custo ([Capítulo 2](../02-cpp-e-stl/index.md)): um `sort` dentro de um laço de $n$ iterações custa $\bigO{n \cdot m \log m}$.

-   Algoritmos recursivos são analisados por recorrências ([Seção 4.5](../04-paradigmas/divisao-conquista.md)).

| **Complexidade** | **Nome** | **Exemplo** |
|---|---|---|
| $\bigO{1}$ | constante | acesso a `v[i]`, fórmula fechada |
| $\bigO{\log n}$ | logarítmica | busca binária |
| $\bigO{\sqrt{n}}$ | raiz quadrada | testar divisores até $\sqrt n$ |
| $\bigO{n}$ | linear | percorrer o vetor, Kadane |
| $\bigO{n \log n}$ |  | ordenação |
| $\bigO{n^2}$, $\bigO{n^3}$ | quadrática, cúbica | laços aninhados |
| $\bigO{2^n}$ | exponencial | todos os subconjuntos |
| $\bigO{n!}$ | fatorial | todas as permutações |

## Estimando o tempo de execução

Um computador executa da ordem de $10^8$ operações simples por segundo em código C++ compilado com otimização. Substituindo o maior $n$ da entrada na complexidade, obtemos uma estimativa do número de operações: até cerca de $10^8$ por segundo de limite, a solução provavelmente passa; acima de $10^9$, quase certamente não. A [Tabela 1.1](../01-introducao/lendo-problema.md#tab-limites-introducao) resume essa conta: ela diz, olhando apenas as restrições, qual complexidade o problema espera.

!!! dica "Dica"

    A constante escondida importa perto do limite. Acessos sequenciais à memória (percorrer um `vector`) são muito mais rápidos que acessos aleatórios (`map`, `set`, listas de adjacência grandes), e divisões e operações `%` são mais caras que somas. Uma solução $\bigO{n \log n}$ com $n = 10^6$ e um `map` pode ser lenta, enquanto a mesma conta com `sort` em um vetor passa folgada.

**Complexidade de memória.** Também medimos a memória usada. Um `int` ocupa 4 bytes e um `long long` 8: um vetor de $10^7$ `int` usa 40 MB, e uma matriz `int` de $5000 \times 5000$ usa 100 MB. Com o limite típico de 256 MB, é possível guardar algumas dezenas de milhões de inteiros.

## Análise amortizada

Às vezes uma operação isolada é cara, mas o *total* de uma sequência de operações é pequeno. A **análise amortizada** mede o custo médio por operação no pior caso de toda a sequência. Já vimos o `push_back` do `vector` ([Seção 2.3](../02-cpp-e-stl/sequenciais.md)); outro exemplo típico é um laço interno que avança um ponteiro que nunca volta: mesmo dentro de um laço externo de $n$ iterações, ele anda no máximo $n$ vezes *no total*, e o algoritmo é $\bigO{n}$, não $\bigO{n^2}$. É o argumento que justifica os dois ponteiros e as janelas deslizantes (Seções [3.4](dois-ponteiros.md) e [3.5](janela.md)).

## O algoritmo de Kadane { #kadane }

!!! ideia "Ideia principal"

    Para cada posição $i$, calcule a maior soma de um subvetor que *termina* em $i$. Esse subvetor ou é só $a[i]$, ou é o melhor subvetor que termina em $i-1$ estendido com $a[i]$.

Seja $\mathit{atual}_i$ a maior soma de um subvetor que termina na posição $i$. Então $\mathit{atual}_i = \max(a[i],\ \mathit{atual}_{i-1} + a[i])$: se a melhor soma terminando em $i-1$ é negativa, vale mais a pena começar de novo em $i$. A resposta é o maior $\mathit{atual}_i$. Cada posição é processada em $\bigO{1}$, então o algoritmo é $\bigO{n}$; é um primeiro exemplo de programação dinâmica ([Capítulo 6](../06-programacao-dinamica/index.md)).

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{1}$

</div>

!!! exemplo "Exemplo: Kadane em $a = [-1, 2, 4, -3, 5, 2, -5, 2]$"

    | $i$ | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
    |---|---|---|---|---|---|---|---|---|
    | $a[i]$ | $-1$ | 2 | 4 | $-3$ | 5 | 2 | $-5$ | 2 |
    | $\mathit{atual}_i$ | $-1$ | 2 | 6 | 3 | 8 | **10** | 5 | 7 |

    Em $i = 1$, o valor anterior ($-1$) é descartado e começamos de novo. O máximo, $10$, ocorre em $i = 5$.

!!! cuidado "Cuidado"

    Se o problema permite o subvetor *vazio* (soma $0$), inicialize `melhor = 0`. Com todos os elementos negativos, as duas versões dão respostas diferentes.

<!-- apostila:fim -->
