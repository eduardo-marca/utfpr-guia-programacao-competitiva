# Princípio da inclusão-exclusão

<!-- apostila:inicio -->

**Problema.** Quantos números entre 1 e $n$ são divisíveis por pelo menos um dos números $a_1, \ldots, a_k$ (CSES *Prime Multiples*)? Somar $\floor{n / a_i}$ conta duas vezes os múltiplos de dois deles, e assim por diante.

!!! teorema "Teorema 11.2 (Inclusão-exclusão)"

    Para conjuntos finitos $A_1, \ldots, A_k$,

    $$
    \Big| \bigcup_{i=1}^{k} A_i \Big|
    = \sum_{\emptyset \ne S \subseteq \{1..k\}} (-1)^{|S|+1}
    \Big| \bigcap_{i \in S} A_i \Big|.
    $$

??? prova "Demonstração"

    Um elemento que pertence a exatamente $t \ge 1$ dos conjuntos é contado, à direita, $\binom{t}{1} - \binom{t}{2} + \binom{t}{3} - \cdots = 1 - (1 - 1)^t = 1$ vez.

Com $A_i$ = múltiplos de $a_i$, a interseção de um subconjunto $S$ são os múltiplos de $\text{mmc}(S)$, que são $\floor{n / \text{mmc}(S)}$. Percorremos os $2^k$ subconjuntos com uma máscara de bits. O complemento responde “quantos não são divisíveis por nenhum”; com os primos de $m$, isso conta os números até $n$ coprimos com $m$ (um número tem no máximo 15 primos distintos abaixo de $10^{18}$).

!!! cuidado "Cuidado"

    O mmc cresce rápido e estoura `long long`. Quando ele passa de $n$, o termo vale 0: pare de multiplicar (o código testa com `__int128`).

## Desarranjos

Um **desarranjo** é uma permutação sem pontos fixos ($p_i \ne i$ para todo $i$): é o “amigo secreto” em que ninguém tira a si mesmo (CSES *Christmas Party*). Por inclusão-exclusão sobre os conjuntos $A_i = \{p : p_i = i\}$,

$$
D(n) = \sum_{j=0}^{n} (-1)^j \binom{n}{j} (n - j)!
= n! \sum_{j=0}^{n} \frac{(-1)^j}{j!} \approx \frac{n!}{e}.
$$

Para calcular, a recorrência é mais simples: $D(n) = (n - 1)\big(D(n-1) + D(n-2)\big)$, com $D(0) = 1$ e $D(1) = 0$. (O elemento $n$ vai para alguma posição $i$, de $n - 1$ modos; ou $i$ vai para $n$, e sobram $n - 2$ elementos, ou não vai, e é como se $i$ tomasse o lugar de $n$ num desarranjo de $n - 1$.)

## Funções sobrejetoras

Quantas funções de um conjunto de $n$ elementos num de $k$ elementos atingem todos os $k$? Seja $A_j$ o conjunto das funções que não atingem $j$. Pela inclusão-exclusão,

$$
\text{sobrejetoras}(n, k) = \sum_{j=0}^{k} (-1)^j \binom{k}{j} (k - j)^n.
$$

Isso é $k!\, S(n, k)$, em que $S$ é o número de Stirling de segunda espécie ([Seção 11.5](sequencias.md)).

<a id="cod-inclusao-exclusao" class="ancora"></a>

```cpp title="Código 11.4 · Inclusão-exclusão: divisibilidade, coprimos, desarranjos e sobrejeções"
--8<-- "11-combinatoria-e-probabilidade/inclusao-exclusao.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^k k}; \bigO{n} \text{ para os desarranjos}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Devu and Flowers, CF 451E"

    Escolher $s$ flores de $k$ caixas, a caixa $i$ com no máximo $f_i$ flores. Sem limites, são $\binom{s + k - 1}{k - 1}$ modos (stars and bars, [Seção 11.3](stars-bars.md)). Para cada subconjunto $S$ de caixas que *estouram*, retire $f_i + 1$ flores de cada uma antes de distribuir e aplique o sinal $(-1)^{|S|}$: são $2^k$ termos de stars and bars.

<!-- apostila:fim -->

## Exemplos e detalhes

### Como reconhecer a técnica

Use inclusão-exclusão quando o enunciado pede elementos que satisfazem **pelo menos uma** propriedade e você consegue contar interseções de propriedades.

!!! cuidado "Limite de conjuntos"
    A enumeração de subconjuntos custa $O(2^m)$. Ela é adequada para `m` pequeno; a dificuldade real costuma estar em calcular cada interseção e evitar overflow no MMC.
