# Soma sobre subconjuntos (SOS DP)

<!-- apostila:inicio -->

**Problema.** Dado $f$ definido nas máscaras de $n$ bits, calcular, para *toda* máscara $m$,

$$
F[m] = \sum_{s \subseteq m} f[s].
$$

Percorrer as submáscaras de cada máscara ([Código 3.11](../03-tecnicas-fundamentais/bits.md#cod-bits)) custa $\bigO{3^n}$ no total; para $n = 20$ são $3{,}5 \cdot 10^9$ passos.

!!! ideia "Ideia principal"

    Some uma dimensão (um bit) de cada vez, como nas somas de prefixo 2D ([Seção 3.3](../03-tecnicas-fundamentais/prefixos.md)): uma máscara é um ponto num cubo $\{0,1\}^n$, e $F$ é a “soma de prefixo” em todas as $n$ dimensões. Fazer o prefixo numa dimensão é somar, a cada máscara com o bit $b$ ligado, o valor da máscara com o bit $b$ desligado.

Mais formalmente, depois de processar os bits $0, \ldots, b$, o valor em $m$ é a soma de $f[s]$ para as submáscaras $s$ de $m$ que diferem de $m$ *apenas* nos bits $0..b$. Processar o bit $b+1$ junta as submáscaras com esse bit igual ao de $m$ e, se ele estiver ligado em $m$, as com esse bit desligado. Ao fim dos $n$ bits, todas as submáscaras foram somadas, cada uma exatamente uma vez. Trocando a condição do bit, obtemos a soma sobre as *supermáscaras*; trocando $+$ por $-$, a inversa (a **transformada de Möbius** em subconjuntos, que recupera $f$ a partir de $F$, como as diferenças recuperam um vetor das suas somas de prefixo).

<a id="cod-sos" class="ancora"></a>

```cpp title="Código 6.20 · SOS DP: somas sobre submáscaras e supermáscaras"
--8<-- "06-programacao-dinamica/sos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n 2^n}$

**Memória:** $\bigO{2^n}$

</div>

!!! exemplo "Exemplo: SOS Bit Problem, CSES"

    Para cada $x_i$, conte os $x_j$ com $x_j \mid x_i = x_i$ ($x_j$ submáscara de $x_i$), os com $x_j \,\&\, x_i = x_i$ (supermáscara) e os com $x_j \,\&\, x_i \neq 0$. Com $f[v]$ = número de ocorrências de $v$, as duas primeiras respostas são `sos_sub` e `sos_sup` em $x_i$. A terceira é $n$ menos os $x_j$ disjuntos de $x_i$, isto é, as submáscaras do complemento: `sub[~x & (2^n - 1)]`.

!!! dica "Dica"

    -   A mesma varredura funciona para qualquer operação associativa e comutativa (mínimo, máximo, OR); sem inversa, só a ida.

    -   Se $f$ e $g$ são transformadas, multiplicadas ponto a ponto e trazidas de volta, o resultado é uma convolução: some $f[i] \cdot g[j]$ sobre os pares com $i \mid j = m$ ([Seção 12.8](../12-matrizes-e-polinomios/convolucao-bits.md)).

    -   Para contar subconjuntos com $\&$ igual a zero (Jzzhu and Numbers, Codeforces 449D), calcule com `sos_sup` quantos números são supermáscaras de cada $m$ e combine com inclusão-exclusão ([Seção 11.4](../11-combinatoria-e-probabilidade/inclusao-exclusao.md)), que nada mais é que a transformada de Möbius.

<!-- apostila:fim -->
