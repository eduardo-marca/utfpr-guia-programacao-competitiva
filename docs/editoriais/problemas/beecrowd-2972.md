---
title: "Lançando Moedas"
description: "Editorial em português de Lançando Moedas, da primeira fase da Maratona SBC de 2019."
problema: https://judge.beecrowd.com/pt/problems/view/2972
---

# Lançando Moedas

<!-- editorial:problema -->

## Enunciado resumido

Carla e Daniel vão lançar $N$ vezes a mesma moeda, que pode ser viciada, e anotar o resultado como uma string de $N$ bits. Antes disso, cada um recebe um conjunto não vazio de strings, sem nenhuma em comum. Ganha quem tiver a string sorteada. Se ela não for de ninguém, os lançamentos recomeçam. A divisão precisa ser justa **para qualquer moeda**: a chance de sair uma string da Carla tem de ser igual à de sair uma do Daniel. Ache o menor número possível de strings sem dono.

**Limites:** $2 \le N \le 10^{18}$. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Numa moeda viciada, quais strings têm sempre a mesma chance de sair, seja qual for o vício?

??? dica "Dica 2"

    A chance só depende de **quantos** uns a string tem. Junte as strings pelo número de uns. Dentro de um grupo, quantas sobram no mínimo?

??? dica "Dica 3"

    Um grupo com quantidade par se divide sem sobra, e um com quantidade ímpar deixa uma. O problema virou: quantos dos números $\binom{N}{0}, \binom{N}{1}, \dots, \binom{N}{N}$ são ímpares?

## Solução

**Quem tem a mesma chance.** Seja $p$ a probabilidade de sair $1$. Uma string com $k$ uns sai com probabilidade $p^k (1 - p)^{N - k}$, em qualquer ordem dos bits. Então as strings se dividem em grupos pelo número de uns, e o grupo $k$ tem $\binom{N}{k}$ strings.

**Cada grupo se equilibra sozinho.** Suponha que Carla tem $c_k$ strings do grupo $k$ e Daniel tem $d_k$. A divisão é justa quando

$$
\sum_{k=0}^{N} (c_k - d_k) \, p^k (1 - p)^{N-k} = 0 \quad \text{para todo } p \text{ entre } 0 \text{ e } 1.
$$

Dividindo por $(1 - p)^N$ e chamando $t = p / (1 - p)$, a soma vira o polinômio $\sum (c_k - d_k) t^k$, que precisa ser zero para infinitos valores de $t$. Isso só acontece se todos os coeficientes forem zero, ou seja, $c_k = d_k$ em **todo** grupo.

Assim, cada grupo dá a mesma quantidade aos dois. Se $\binom{N}{k}$ é par, não sobra nada. Se é ímpar, sobra uma. O mínimo é o número de binomiais ímpares na linha $N$ do triângulo de Pascal. Os conjuntos não ficam vazios: como $N \ge 2$, o grupo $k = 1$ tem pelo menos duas strings.

<figure class="figura" markdown="span">
![Triângulo de Pascal das linhas 0 a 8, com os números ímpares em cinza. A linha 3 tem quatro ímpares, a linha 5 tem quatro e a linha 8 tem dois.](../../assets/figuras/editoriais/problemas/beecrowd-2972.svg){ .diagrama }
</figure>

**Por que a ideia ingênua falha.** Percorrer a linha $N$ é impossível com $N = 10^{18}$. Precisamos de uma regra para a paridade.

**Paridade de um binomial.** O teorema de Lucas, com o primo $2$, diz que

$$
\binom{N}{k} \equiv \prod_{i} \binom{N_i}{k_i} \pmod 2,
$$

em que $N_i$ e $k_i$ são os bits de $N$ e de $k$. Cada fator é $\binom{0}{0} = \binom{1}{0} = \binom{1}{1} = 1$ ou $\binom{0}{1} = 0$. O produto é $1$ quando nenhum bit de $k$ está ligado onde o de $N$ está desligado.

Então, para montar um $k$ com binomial ímpar, cada bit $1$ de $N$ pode ser copiado ou não, e cada bit $0$ fica em $0$. São duas escolhas por bit ligado. Se $N$ tem $u$ bits iguais a $1$, a resposta é

$$
2^u.
$$

!!! exemplo "Exemplo: os três exemplos da prova"

    | $N$ | Em binário | Bits 1 | Resposta | Linha do triângulo |
    |---|---|---|---|---|
    | 3 | `11` | 2 | 4 | $\mathbf{1}, \mathbf{3}, \mathbf{3}, \mathbf{1}$ |
    | 5 | `101` | 2 | 4 | $\mathbf{1}, \mathbf{5}, 10, 10, \mathbf{5}, \mathbf{1}$ |
    | 8 | `1000` | 1 | 2 | $\mathbf{1}, 8, 28, 56, 70, 56, 28, 8, \mathbf{1}$ |

    Em negrito estão os ímpares.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log N}$

**Memória:** $\bigO{1}$

</div>

**Sem conhecer o teorema.** Na prova, dava para descobrir a regra: calcule a resposta para os primeiros $N$ com o triângulo de Pascal e olhe a sequência $2, 2, 4, 2, 4, 4, 8, 2, \dots$ Só aparecem potências de $2$, e o binário de $N$ explica qual.

## Código

```cpp title="Lançando Moedas"
--8<-- "editoriais/problemas/beecrowd-2972.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `__builtin_popcount`, que recebe um `int`. Para números de 64 bits, a função é `__builtin_popcountll`.

    -   Escrever `1 << uns`. A resposta pode passar de $2^{31}$, então use `1LL`.

    -   Supor que a moeda é honesta. Com $p = 1/2$, todas as strings teriam a mesma chance, e a resposta seria $0$.

**No guia:** [Seção 11.2](../../11-combinatoria-e-probabilidade/binomiais.md#teorema-de-lucas) (teorema de Lucas), [Seção 11.7](../../11-combinatoria-e-probabilidade/probabilidade.md) (probabilidade) e [Seção 3.8](../../03-tecnicas-fundamentais/bits.md) (manipulação de bits).

**Testes:** os 3 exemplos oficiais e todos os $N$ de $2$ a $299$ contra a contagem dos binomiais ímpares. Sem envio ao juiz.
