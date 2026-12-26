# Coeficientes binomiais

<!-- apostila:inicio -->

O **coeficiente binomial** $\binom{n}{k}$ conta os subconjuntos de tamanho $k$ de um conjunto de tamanho $n$ (e é $0$ se $k < 0$ ou $k > n$). Ele aparece no binômio de Newton, $(x + y)^n = \sum_k \binom{n}{k} x^k y^{n-k}$, de onde vem o nome.

**Triângulo de Pascal.** Separando os subconjuntos que contêm o elemento $n$ dos que não contêm:

$$
\binom{n}{k} = \binom{n-1}{k-1} + \binom{n-1}{k}, \qquad
\binom{n}{0} = \binom{n}{n} = 1.
$$

Essa recorrência só usa somas, então funciona módulo *qualquer* $m$, mesmo não primo, em $\bigO{N^2}$ para todos os $n \le N$. É a escolha certa para $N$ até alguns milhares. O valor exato de $\binom{n}{k}$ cabe em `long long` para todo $k$ até $n = 66$ (o maior é $\binom{66}{33} \approx 7{,}2 \cdot 10^{18}$); a função `binom_exato` o calcula multiplicando e dividindo alternadamente.

<a id="cod-pascal" class="ancora"></a>

```cpp title="Código 11.1 · Triângulo de Pascal e binomial exato"
--8<-- "11-combinatoria-e-probabilidade/pascal.cpp"
```

## Binomiais módulo um primo

Para $n$ até $10^6$ ou $10^7$ e muitas consultas, use a fórmula com fatoriais. Com $p$ primo e $n < p$, todo $k!$ é invertível módulo $p$:

$$
\binom{n}{k} \equiv n! \cdot (k!)^{-1} \cdot ((n-k)!)^{-1} \pmod p.
$$

Pré-calculamos $\mathit{fat}[i] = i! \bmod p$ e os **fatoriais inversos** $\mathit{ifat}[i] = (i!)^{-1} \bmod p$. Em vez de calcular cada inverso com exponenciação, calculamos só $\mathit{ifat}[N] = \mathit{fat}[N]^{p-2}$ (Fermat, [Seção 10.3](../10-teoria-dos-numeros/modular.md)) e voltamos com $\mathit{ifat}[i-1] = \mathit{ifat}[i] \cdot i$, pois $\frac{1}{(i-1)!} = \frac{i}{i!}$. Cada consulta faz duas multiplicações.

<a id="cod-binomial" class="ancora"></a>

```cpp title="Código 11.2 · Binomiais módulo primo com fatoriais pré-calculados"
--8<-- "11-combinatoria-e-probabilidade/binomial.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + \log p} \text{ de pré-cálculo}, \bigO{1} \text{ por consulta}$

**Memória:** $\bigO{N}$

</div>

!!! cuidado "Cuidado"

    -   A fórmula exige $n < p$: com $n \ge p$, $n! \equiv 0$ e o inverso não existe. Para $n$ enorme e $p$ pequeno, é preciso o teorema de Lucas.

    -   Se o módulo não é primo, não há inversos garantidos: use o triângulo de Pascal (ou a fatoração do módulo).

    -   O tamanho do pré-cálculo deve cobrir o maior $n$ consultado (em *stars and bars*, $n + k - 1$).

**Identidades úteis.**

-   Simetria: $\binom{n}{k} = \binom{n}{n-k}$.

-   Soma de uma linha: $\sum_k \binom{n}{k} = 2^n$; soma alternada: $\sum_k (-1)^k \binom{n}{k} = 0$ para $n \ge 1$.

-   Absorção: $k \binom{n}{k} = n \binom{n-1}{k-1}$.

-   Coluna (*hockey stick*): $\sum_{i=k}^{n} \binom{i}{k} = \binom{n+1}{k+1}$.

-   Vandermonde: $\sum_i \binom{a}{i} \binom{b}{k-i} = \binom{a+b}{k}$ (escolher $k$ entre $a$ homens e $b$ mulheres).

!!! exemplo "Exemplo: Close Tuples, Codeforces 1462E2"

    Contar as triplas de índices $i < j < k$ com $\max - \min \le d$ entre os valores. Ordene o vetor e fixe o *menor* elemento da tripla na posição $i$; com dois ponteiros ([Seção 3.4](../03-tecnicas-fundamentais/dois-ponteiros.md)), encontre o último $r$ com $a_r \le a_i + d$. Os outros dois elementos são escolhidos entre as $r - i$ posições seguintes: $\binom{r - i}{2}$. Some sobre $i$.

## Teorema de Lucas

Os fatoriais módulo $p$ só funcionam para $n < p$: a partir daí, $n! \equiv 0$ e não existe inverso. Quando o primo é *pequeno* (por exemplo, $p = 10007$) e $n$ é enorme, usamos o teorema de Lucas.

!!! teorema "Teorema 11.1 (Lucas)"

    Sejam $p$ primo, $n = n_k p^k + \cdots + n_1 p + n_0$ e $m = m_k p^k + \cdots + m_0$ escritos na base $p$. Então

    $$
    \binom{n}{m} \equiv \prod_{i=0}^{k} \binom{n_i}{m_i} \Mod{p},
    $$

    com $\binom{n_i}{m_i} = 0$ quando $m_i > n_i$.

??? prova "Ideia da prova"

    Módulo $p$, $(1 + x)^p \equiv 1 + x^p$, pois $p$ divide $\binom{p}{j}$ para $0 < j < p$. Logo $(1 + x)^n = \prod_i \big((1 + x)^{p^i}\big)^{n_i} \equiv \prod_i (1 + x^{p^i})^{n_i}$. O coeficiente de $x^m$ à esquerda é $\binom{n}{m}$; à direita, como a escrita de $m$ na base $p$ é única, ele é o produto dos $\binom{n_i}{m_i}$.

Cada fator usa fatoriais até $p - 1$, pré-calculados em $\bigO{p}$. Um caso particular muito útil: com $p = 2$, $\binom{n}{m}$ é ímpar se e somente se todo bit de $m$ também está em $n$, ou seja, `(n & m) == m`.

<a id="cod-lucas" class="ancora"></a>

```cpp title="Código 11.3 · Binomial módulo primo pequeno (Lucas)"
--8<-- "11-combinatoria-e-probabilidade/lucas.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{p} \text{ de pré-cálculo}, \bigO{\log_p n} \text{ por consulta}$

**Memória:** $\bigO{p}$

</div>

!!! dica "Dica"

    Para um módulo composto *livre de quadrados* (produto de primos distintos, como $m = 2 \cdot 3 \cdot 5 \cdot 7 \cdot 11 = 2310$), calcule o binomial módulo cada primo com Lucas e junte os resultados com o teorema chinês do resto ([Seção 10.7](../10-teoria-dos-numeros/crt.md)). Módulos com potências de primos exigem uma generalização do teorema, raramente necessária.

<!-- apostila:fim -->

## Exemplos e detalhes

### Teorema binomial e multinomiais

O teorema binomial é:

$$
(a+b)^n = \sum_{k=0}^{n}\binom{n}{k}a^{n-k}b^k
$$

O coeficiente escolhe quais `k` dos `n` fatores contribuem com `b`. É também a razão para $\binom{n}{k}$ contar strings binárias de tamanho `n` com exatamente `k` uns.

Para mais de dois tipos, usamos o coeficiente multinomial:

$$
\binom{n}{c_1,c_2,\ldots,c_m}=\frac{n!}{c_1!c_2!\cdots c_m!}
$$

Ele conta strings com quantidades fixas de cada símbolo. Por exemplo, é a fórmula dos anagramas de `MISSISSIPPI` estudada no capítulo anterior.

Para sequências de parênteses, triangulações e outras estruturas recursivas, prossiga para [Números de Catalan](sequencias.md).
