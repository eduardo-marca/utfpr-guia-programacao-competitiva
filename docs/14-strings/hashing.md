# Hashing de strings

<!-- apostila:inicio -->

**Problema.** Responder muitas perguntas “$s[a..a+L)$ é igual a $s[b..b+L)$?”. Comparar caractere a caractere custa $\bigO{L}$ por pergunta.

!!! ideia "Ideia principal"

    Associe a cada string um número (o *hash*) de forma que strings iguais tenham hashes iguais e strings diferentes, com altíssima probabilidade, hashes diferentes. Com hashes de prefixos pré-calculados, o hash de qualquer substring sai em $\bigO{1}$.

O **hash polinomial** de $s$ com base $B$ módulo um primo $M$ é

$$
H(s) = \big(s[0] B^{n-1} + s[1] B^{n-2} + \cdots + s[n-1] B^0\big) \bmod M,
$$

tratando cada caractere como um número positivo (o código usa o código do caractere mais 1, para que nenhum valha 0). Com os prefixos $h[i] = H(s[0..i))$, calculados por $h[i+1] = h[i] \cdot B + s[i]$, temos

$$
H(s[l..r)) = h[r] - h[l] \cdot B^{r - l} \pmod M,
$$

pois $h[r]$ é $h[l]$ “deslocado” de $r - l$ posições mais os termos da substring. Com as potências $B^k$ pré-calculadas, cada consulta custa $\bigO{1}$.

**Colisões.** Duas strings diferentes de tamanho $L$ têm o mesmo hash para no máximo $L - 1$ valores de $B$ (a diferença é um polinômio de grau $< L$, que tem no máximo $L - 1$ raízes módulo $M$). Com $B$ aleatório, a probabilidade de uma comparação errar é no máximo $L / M$. Com $M = 2^{61} - 1$, mesmo $10^{12}$ comparações de strings de tamanho $10^6$ dão probabilidade de erro desprezível. Já com $M \approx 10^9$, *paradoxo do aniversário*: entre $10^5$ strings, a chance de duas terem o mesmo hash é alta, e é preciso usar dois módulos (**hash duplo**).

<a id="cod-hashing" class="ancora"></a>

```cpp title="Código 14.1 · Hash polinomial módulo 2⁶¹ - 1"
--8<-- "14-strings/hashing.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ de pré-cálculo}, \bigO{1} \text{ por substring}$

**Memória:** $\bigO{n}$

</div>

O módulo $2^{61} - 1$ (um primo de Mersenne) permite reduzir o produto de 122 bits com deslocamentos e somas em vez de uma divisão (`mulmod`): como $2^{61} \equiv 1$, a parte alta é somada à baixa. A base é sorteada na execução, então nenhum teste preparado contra uma base fixa funciona ([Código 2.7](../02-cpp-e-stl/associativos.md#cod-hash-seguro)).

**Aplicações.**

-   **Busca de padrão**: compare $H(p)$ com o hash de cada janela de tamanho $|p|$ do texto (algoritmo de Rabin-Karp), $\bigO{|p| + |t|}$.

-   **Maior prefixo comum** de dois sufixos, com busca binária no tamanho: $\bigO{\log n}$. Isso permite comparar lexicograficamente duas substrings em $\bigO{\log n}$.

-   **Palíndromos**: $s[l..r)$ é palíndromo se o seu hash é igual ao do trecho correspondente na string invertida.

-   **Substrings distintas de tamanho $L$**: insira os hashes num `set`. Com busca binária em $L$, encontra a maior substring que se repete.

!!! cuidado "Cuidado"

    -   Hashing é probabilístico; prefira KMP ou Z quando eles resolvem o problema diretamente.

    -   Nunca use base e módulo fixos e pequenos (como $B = 31$, $M = 10^9 + 7$) em juízes com *hacks* (Codeforces): existem testes feitos para gerar colisões.

    -   Não use a conversão implícita para `unsigned long long` sem módulo (“módulo $2^{64}$”): há strings (Thue-Morse) que colidem para qualquer base.

<!-- apostila:fim -->
