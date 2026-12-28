---
title: "Qualification"
description: "Editorial em português de Qualification, do AtCoder Beginner Contest 483."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Qualification

<!-- editorial:abc483/g -->

## Enunciado resumido

Um grupo de $N$ pessoas participou dos contests A e B, sem empates; as classificações são duas permutações, $P$ e $Q$. Queremos escolher $2K$ pessoas, com $2K \le N$, e há dois métodos:

-   **Método 1:** as $K$ melhores do contest A e depois, entre as que sobraram, as $K$ melhores do contest B.

-   **Método 2:** as $K$ melhores do contest B e depois, entre as que sobraram, as $K$ melhores do contest A.

Seja $f(P, Q)$ o número de pessoas escolhidas pelo método 1 e não pelo método 2. Calcule a soma de $f(P, Q)$ sobre todos os $(N!)^2$ pares de permutações, módulo $998244353$. São $T$ casos.

**Limites:** $1 \le T \le 2 \cdot 10^5$; $2 \le N \le 10^6$; $1 \le K \le N/2$; a soma dos $N$ é no máximo $10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quem está entre as $K$ melhores de algum dos contests é escolhido pelos dois métodos? De onde, então, vem a diferença?

??? dica "Dica 2"

    Seja $m$ o número de pessoas entre as $K$ melhores dos *dois* contests. Quantas vagas cada método ainda preenche depois dessas pessoas óbvias? Com qual critério?

??? dica "Dica 3"

    Com $m$ fixo, troque “somar sobre todas as permutações” por “calcular a média”. Qual é a chance de uma pessoa de fora ser escolhida por um método e não pelo outro?

## Solução

Chamamos de $T_A$ o conjunto das $K$ melhores do contest A, de $T_B$ o das $K$ melhores do B, e de $m = \abs{T_A \cap T_B}$ o tamanho da interseção.

**Os dois métodos concordam em quase tudo.** O método 1 escolhe $T_A$ e depois percorre a classificação do B, pulando quem já entrou. As primeiras pessoas que ele encontra são as $K - m$ de $T_B$ que não estão em $T_A$, e todas entram. Restam $m$ vagas, que vão para as melhores do B entre as pessoas que não estão em $T_A$ nem em $T_B$. O método 2 é simétrico: ele também escolhe todo o conjunto $T_A \cup T_B$, e as $m$ vagas restantes vão para as melhores *do A* entre essas mesmas pessoas de fora.

<figure class="figura" markdown="span">
![Figura explicada no texto](../../assets/figuras/editoriais/abc483/g-1.svg){ .diagrama }
</figure>

O número de pessoas de fora é

$$
r = N - \abs{T_A \cup T_B} = N - (2K - m) = N - 2K + m.
$$

A diferença entre os métodos está toda aí: cada um escolhe $m$ das $r$ pessoas de fora, um pela ordem do B e o outro pela ordem do A.

**A média com $m$ fixo.** Sorteamos $P$ e $Q$ ao acaso. Depois de fixados $T_A$ e $T_B$, a ordem relativa das pessoas de fora em cada contest continua uniforme, e as duas ordens são independentes. Por isso, uma pessoa de fora é escolhida pelo método 1 com probabilidade $m/r$ e, de forma independente, pelo método 2 também com $m/r$. A chance de ser escolhida só pelo método 1 é $\frac{m}{r}\left(1 - \frac{m}{r}\right)$. Somando para as $r$ pessoas, pela linearidade da esperança, a média de $f$ é

$$
r \cdot \frac{m}{r}\left(1 - \frac{m}{r}\right)
= \frac{m (r - m)}{r} = \frac{m (N - 2K)}{N - 2K + m}.
$$

**A chance de cada $m$.** Fixado $T_A$, o conjunto $T_B$ é um dos $\binom{N}{K}$ subconjuntos de tamanho $K$, todos com a mesma chance. Os que têm $m$ pessoas em $T_A$ são $\binom{K}{m}\binom{N-K}{K-m}$.

**Juntando tudo.** A soma pedida é a média de $f$ multiplicada pelo número de pares, $(N!)^2$:

$$
\frac{(N!)^2}{\binom{N}{K}} \sum_{m=1}^{K}
\binom{K}{m}\binom{N-K}{K-m} \cdot \frac{m (N - 2K)}{N - 2K + m}.
$$

O termo $m = 0$ vale zero: se $T_A$ e $T_B$ não têm ninguém em comum, os dois métodos escolhem as mesmas pessoas. O fator da frente se simplifica para $N!\,K!\,(N-K)!$. Cada caso custa $\bigO{K}$, com fatoriais e inversos calculados uma vez. O inverso de $r$ sai deles: $1/r = (r-1)!/r!$.

**Por que as ideias ingênuas falham.** Enumerar permutações só serve para $N$ minúsculo, embora seja ótimo para testar a fórmula. Tentar contar direto as pessoas em comum também complica: seria preciso somar sobre $m$ *e* sobre o número de pessoas de fora escolhidas pelos dois métodos. A média resolve essa segunda soma sem calculá-la.

!!! exemplo "Exemplo: um par do primeiro caso"

    Com $N = 3$, $K = 1$, $P = (2, 1, 3)$ e $Q = (3, 1, 2)$, a pessoa $2$ é a melhor nos dois contests, e $m = 1$. As de fora são $1$ e $3$. O método 1 completa com a melhor delas no B, que é a pessoa $3$. O método 2 completa com a melhor no A, que é a pessoa $1$. Logo, $f(P, Q) = 1$.

    Para a soma, só existe $m = 1$. A chance é $1/3$, e a média é $\frac{1 \cdot 1}{1 + 1} = \frac{1}{2}$. O total é $36 \cdot \frac{1}{3} \cdot \frac{1}{2} = 6$, como no enunciado.

!!! exemplo "Exemplo: um caso com dois valores de $m$"

    Para $N = 5$ e $K = 2$, temos $N - 2K = 1$ e $\binom{5}{2} = 10$:

    | $m$ | Conjuntos $T_B$ | Média de $f$ | Produto |
    |---|---|---|---|
    | 0 | $1 \cdot 3 = 3$ | $0$ | $0$ |
    | 1 | $2 \cdot 3 = 6$ | $1/2$ | $3$ |
    | 2 | $1 \cdot 1 = 1$ | $2/3$ | $2/3$ |

    A média geral é $\left(3 + \frac{2}{3}\right)/10 = \frac{11}{30}$, e a soma é $(5!)^2 \cdot \frac{11}{30} = 5280$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\max N + \sum K}$

**Memória:** $\bigO{\max N + T}$

</div>

## Código

```cpp title="Qualification"
--8<-- "editoriais/abc483/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Incluir $m = 0$ no laço. Quando $N = 2K$, o denominador $r$ seria zero, e o código leria `fat[-1]`.

    -   Calcular um inverso por exponenciação para cada $m$. São até $5 \cdot 10^5$ potências, um fator de cerca de $30$ que os fatoriais evitam.

    -   Multiplicar três fatores antes de tirar o módulo: o produto de dois já ocupa quase $60$ bits.

    -   Refazer os fatoriais em cada caso até $10^6$: com $T = 2 \cdot 10^5$, o tempo estoura.

**No guia:** [Seção 11.2](../../11-combinatoria-e-probabilidade/binomiais.md) (binomiais módulo um primo), [Seção 11.7](../../11-combinatoria-e-probabilidade/probabilidade.md) (linearidade da esperança) e [Seção 10.3](../../10-teoria-dos-numeros/modular.md) (inverso modular).

**Testes:** o exemplo oficial, com 4 casos, e todos os $K$ possíveis para $N \le 6$ contra a enumeração de todos os pares de permutações. Os tamanhos máximos ($N = 10^6$, e $T = 2 \cdot 10^5$ com $N = 5$) foram executados para medir o tempo. Sem envio ao juiz.
