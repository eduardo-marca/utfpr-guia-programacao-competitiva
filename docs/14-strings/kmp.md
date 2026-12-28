# Função de prefixo e KMP

<!-- animacao:prefixo antes:"**Busca de padrão (KMP).**" -->
<!-- animacao:kmp antes:cod-kmp -->

<!-- apostila:inicio -->

!!! definicao "Definição 14.3 (Função de prefixo)"

    Para cada $i$, $\pi[i]$ é o tamanho da maior borda de $s[0..i]$, isto é, o maior $k < i + 1$ com $s[0..k) = s[i-k+1..i]$.

Para $s = \texttt{aabaaab}$, $\pi = [0, 1, 0, 1, 2, 2, 3]$. Por exemplo, $\pi[6] = 3$ porque `aab` é a maior borda de `aabaaab`.

<figure class="figura" markdown="span" id="fig-prefixo">
![Função de prefixo de aabaaab: o prefixo e o sufixo destacados são iguais.](../assets/figuras/14-strings/prefixo.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 14.1.</strong> Função de prefixo de `aabaaab`: o prefixo e o sufixo destacados são iguais.</figcaption>
</figure>

**Cálculo em $\bigO{n}$.** Duas observações:

-   $\pi[i] \le \pi[i-1] + 1$: retirando o último caractere de uma borda de $s[0..i]$, obtemos uma borda de $s[0..i-1]$.

-   As bordas de $s[0..i-1]$, da maior para a menor, são $k_1 = \pi[i-1]$, $k_2 = \pi[k_1 - 1]$, $k_3 = \pi[k_2 - 1]$, …: uma borda de uma borda também é borda.

Então, para calcular $\pi[i]$, testamos as bordas de $s[0..i-1]$ em ordem decrescente, procurando a primeira $k$ que pode ser estendida ($s[k] = s[i]$). Cada passo do `while` diminui $k$, e $k$ aumenta no máximo 1 por iteração do `for`; logo, o total de passos é $\bigO{n}$.

**Busca de padrão (KMP).** O algoritmo de Knuth-Morris-Pratt percorre o texto mantendo $k$, o número de caracteres do padrão casados com o final do que já foi lido. Ao ler $t[i]$: enquanto o próximo caractere do padrão não casar, recue $k$ para $\pi[k-1]$ (a próxima borda); se casar, avance $k$. Quando $k = |p|$, há uma ocorrência terminando em $i$. O texto nunca é relido, e o custo é $\bigO{|p| + |t|}$. Uma alternativa comum é calcular a função de prefixo de $p + \texttt{#} + t$ e procurar as posições com $\pi = |p|$.

<a id="cod-kmp" class="ancora"></a>

```cpp title="Código 14.2 · Função de prefixo, busca KMP e menor período"
--8<-- "14-strings/kmp.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{|p| + |t|}$

**Memória:** $\bigO{|p|}$

</div>

!!! exemplo "Exemplo: Bordas e períodos"

    As bordas de $s$ são $\pi[n-1]$, $\pi[\pi[n-1]-1]$, …(CSES *Finding Borders*). Pelo lema da [Seção 14.1](fundamentos.md), o menor período é $n - \pi[n-1]$, e todos os períodos são $n$ menos o tamanho de cada borda (CSES *Finding Periods*). Se o menor período $d$ divide $n$, $s$ é $s[0..d)$ repetida $n/d$ vezes; senão, $s$ não é repetição de nenhuma string menor.

## Autômato KMP

O laço `while` do KMP pode ser substituído por uma tabela: $\mathit{aut}[k][c]$ é o novo número de caracteres casados depois de ler $c$ com $k$ casados. Ela é preenchida em $\bigO{|p| \cdot |\Sigma|}$: se $c = p[k]$, avança para $k + 1$; senão, a resposta é a mesma do estado $\pi[k-1]$, já calculado.

O autômato é útil em DP sobre strings: “quantas strings de tamanho $n$ contêm $p$ como substring?” (CSES *Required Substring*). O estado da DP é (posição, estado do autômato), e cada caractere escolhido leva de $k$ para $\mathit{aut}[k][c]$: $\bigO{n \cdot |p| \cdot |\Sigma|}$.

<a id="cod-kmp-automato" class="ancora"></a>

```cpp title="Código 14.3 · Autômato KMP"
--8<-- "14-strings/kmp-automato.cpp"
```

## Construção de subconjuntos { #subconjuntos }

**Problema.** Quantas strings de tamanho $n$ podem ser formadas juntando blocos de uma lista, como `a`, `ab` e `ba`? A DP natural, que escolhe o próximo bloco, conta *divisões*, e não strings: `aba` é `a`+`ba` e também `ab`+`a`, e seria contada duas vezes.

!!! ideia "Ideia principal"

    Leia a string uma letra por vez, acompanhando *todas* as divisões possíveis ao mesmo tempo. O estado da DP é o *conjunto* das situações em que alguma divisão pode estar. Cada string leva a um único conjunto, então é contada uma única vez.

**Autômatos.** Um autômato tem estados, e cada letra leva de um estado a outro. Ele é **determinístico** (DFA) se cada letra leva a exatamente um estado, como o autômato KMP, e **não determinístico** (NFA) se pode levar a vários, ou a nenhum. Um NFA aceita uma string se *algum* dos seus percursos termina num estado final. Contar strings exige um DFA: nele, cada string tem um só percurso.

A **construção de subconjuntos** transforma um NFA num DFA. Os estados novos são conjuntos de estados antigos, guardados como máscaras; de um conjunto, uma letra leva à união dos destinos dos seus elementos. Um conjunto é final se contém algum estado final. Partindo do conjunto inicial, uma busca cria só os que são alcançáveis.

<a id="cod-subconjuntos-automato" class="ancora"></a>

```cpp title="Código 14.4 · Construção de subconjuntos e contagem de strings"
--8<-- "14-strings/subconjuntos-automato.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{D \cdot |\Sigma| \cdot (k + \log D)} \text{ e } \bigO{n D |\Sigma|} \text{ a DP, com } D \text{ conjuntos}$

**Memória:** $\bigO{D \cdot |\Sigma|}$

</div>

!!! exemplo "Exemplo: Blocos `a`, `ab` e `ba`"

    Os estados do NFA são $0$ (no limite entre dois blocos), $1$ (depois do `a` de `ab`) e $2$ (depois do `b` de `ba`). Os conjuntos alcançáveis são cinco:

    | Conjunto | lendo `a` | lendo `b` | final? |
    |---|---|---|---|
    | $\{0\}$ | $\{0, 1\}$ | $\{2\}$ | sim |
    | $\{0, 1\}$ | $\{0, 1\}$ | $\{0, 2\}$ | sim |
    | $\{2\}$ | $\{0\}$ | $\emptyset$ | não |
    | $\{0, 2\}$ | $\{0, 1\}$ | $\{2\}$ | sim |
    | $\emptyset$ | $\emptyset$ | $\emptyset$ | não |

    Com $n = 3$, são $4$ strings: `aaa`, `aab`, `aba` e `baa`. A DP por blocos daria $5$.

**Quantos conjuntos?** Até $2^k$, e há casos em que quase todos aparecem: para “a $t$-ésima letra a partir do fim é `b`”, um NFA de $t + 1$ estados vira um DFA de $2^t$. Mas, na maioria dos problemas, são poucos. Antes de descartar a ideia, conte-os com o código.

!!! dica "Dica"

    O sinal para usar esta técnica é a frase “quantas strings *diferentes*” junto com um processo que pode gerar a mesma string de vários jeitos. Com letras fixas ou curingas no texto, faça a DP diretamente sobre as máscaras, posição por posição (ABC 484 G).

<!-- apostila:fim -->
