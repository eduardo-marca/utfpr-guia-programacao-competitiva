# Princípios de contagem

<!-- apostila:inicio -->

**Princípio aditivo.** Se uma escolha pode ser feita de $a$ formas *ou* (exclusivamente) de $b$ formas, há $a + b$ formas. Em termos de conjuntos disjuntos: $|A \cup B| = |A| + |B|$.

**Princípio multiplicativo.** Se uma escolha é feita em etapas, com $a$ opções na primeira *e*, para cada uma delas, $b$ opções na segunda, há $a \cdot b$ formas. Por exemplo, há $2^n$ subconjuntos de um conjunto de $n$ elementos (cada elemento entra ou não) e $26^3 \cdot 10^4$ placas com 3 letras e 4 dígitos.

**Permutações, arranjos e combinações.**

-   **Permutações** de $n$ elementos distintos (ordenar todos): $n! = n \cdot (n-1) \cdots 1$.

-   **Arranjos** (sequências de $k$ elementos distintos escolhidos entre $n$, a ordem importa): $A(n, k) = n (n-1) \cdots (n-k+1) = \frac{n!}{(n-k)!}$.

-   **Combinações** (subconjuntos de $k$ elementos, a ordem não importa): cada subconjunto corresponde a $k!$ arranjos, então $\binom{n}{k} = \frac{A(n, k)}{k!} = \frac{n!}{k!\,(n-k)!}$.

-   **Permutações com repetição**: os anagramas de uma palavra com $n$ letras, em que a letra $i$ aparece $k_i$ vezes, são $\frac{n!}{k_1!\, k_2! \cdots k_r!}$ (o **multinomial**): permutar letras iguais entre si não gera anagramas novos. Por exemplo, `BANANA` tem $\frac{6!}{1!\,3!\,2!} = 60$ anagramas.

Para *listar* todas as permutações (e não só contá-las), use `next_permutation` ([Seção 2.6](../02-cpp-e-stl/algoritmos.md)), que também lida com elementos repetidos.

**Contagem pelo complemento.** Muitas vezes é mais fácil contar o que *não* queremos: o número de senhas de 4 dígitos com pelo menos um dígito repetido é $10^4 - A(10, 4) = 10\,000 - 5\,040 = 4\,960$.

**Princípio da casa dos pombos.** Se $n + 1$ objetos são distribuídos em $n$ caixas, alguma caixa recebe pelo menos dois. É uma ferramenta de *existência*, útil para limitar respostas e provar que uma busca termina cedo. Exemplos clássicos: entre $n + 1$ prefixos $s_0, s_1, \ldots, s_n$ de um vetor, dois têm o mesmo resto módulo $n$, logo sempre existe um subvetor (não vazio) com soma divisível por $n$; e uma sequência $x_{i+1} = f(x_i) \bmod m$ repete um valor em no máximo $m + 1$ passos.

!!! cuidado "Cuidado"

    Antes de multiplicar, confira se as etapas são realmente independentes (o número de opções da segunda não pode depender da escolha na primeira) e se cada objeto é contado uma única vez. Conferir a fórmula contra uma força bruta para $n$ pequeno evita muitos **WA**.

<!-- apostila:fim -->

## Exemplos e detalhes

### Princípio da casa dos pombos

Ao distribuir `N` objetos em `K` caixas, alguma caixa recebe pelo menos:

$$
\left\lceil \frac{N}{K} \right\rceil
$$

objetos.

Exemplo: entre 13 pessoas, ao menos duas fazem aniversário no mesmo mês, pois existem apenas 12 meses.

### Escolhendo as caixas

A parte difícil é definir o que são “pombos” e “casas”.

| Objetos | Caixas | Conclusão |
|---|---|---|
| 13 pessoas | meses de aniversário | duas compartilham um mês |
| 11 inteiros | restos módulo 10 | dois têm o mesmo resto |
| `n + 1` números em `[1, 2n]` | pares `{1,2}`, `{3,4}`, ... | dois números diferem no máximo 1 |

No último exemplo, os pares consecutivos são as caixas. Não basta dizer que os números estão no intervalo: a escolha das categorias deve produzir exatamente a propriedade desejada.

### Casa dos pombos com restos

Entre `K + 1` prefix sums, sempre existem dois com o mesmo resto módulo `K`. A diferença entre eles é divisível por `K`, logo o subvetor correspondente possui soma múltipla de `K`.

Essa prova explica a solução de problemas que usam [prefix sums](../03-tecnicas-fundamentais/prefixos.md) e frequências de restos.

!!! dica "Para provar existência"
    O princípio normalmente mostra que um objeto existe, mas não o encontra. Em algoritmos, guarde a primeira ocorrência de cada caixa para localizar o par ou subvetor quando a colisão aparecer.

### Permutação circular

Em uma mesa redonda, rotações representam o mesmo arranjo. Podemos fixar uma pessoa e ordenar as demais:

$$
(n-1)!
$$

Se reflexões também são consideradas iguais — por exemplo, colares que podem ser virados — normalmente dividimos por 2, obtendo $(n-1)!/2$ para `n > 2`. Não faça essa divisão em uma mesa comum: sentar à esquerda ou à direita de alguém produz disposições diferentes.

### Escolhas sem adjacência

Quantas strings binárias de tamanho `n` têm exatamente `k` uns, sem dois uns consecutivos?

Coloque primeiro os `k` uns, que criam `k-1` separações obrigatórias. Depois escolha as posições adicionais entre os espaços disponíveis. O resultado é:

$$
\binom{n-k+1}{k}
$$

Por exemplo, para `n=5` e `k=2`, a resposta é $\binom{4}{2}=6$. Esse método de “reservar espaços” é útil em strings, posições em uma reta e seleções com distância mínima.

Outra forma de pensar para chegar na fórmula, é primeiro colocar os `n-k` zeros da string, e adicionar os `k` uns nos `n-k+1` espaços formados antes, entre, e depois dos zeros. Cada espaço só pode ser ocupado um único `1` porque dois uns não podem ser adjacentes.

Para identidades e cálculo eficiente de $\binom{n}{k}$, siga para [Coeficientes Binomiais](binomiais.md).
