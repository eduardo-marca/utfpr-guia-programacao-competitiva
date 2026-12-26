# Função de prefixo e KMP

<!-- animacao:kmp -->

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

<!-- apostila:fim -->
