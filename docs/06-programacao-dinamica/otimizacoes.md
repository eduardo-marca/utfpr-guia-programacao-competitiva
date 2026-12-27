# Otimizações de DP

<!-- apostila:inicio -->

Muitas DPs têm o formato

$$
\mathit{dp}[i] = \min_{j < i}\ \bigl(\mathit{dp}[j] + \mathrm{custo}(j, i)\bigr),
$$

com $\bigO{n}$ estados e $\bigO{n}$ transições cada: $\bigO{n^2}$ no total. Esta seção mostra como explorar a estrutura do custo para fazer melhor. A primeira pergunta é sempre: “que propriedade o custo tem?”.

## Estruturas de dados nas transições

O caso mais simples é quando o mínimo das transições é uma consulta a uma estrutura de dados:

-   se $j$ varia numa *janela* $[i - k, i - 1]$ e o custo não depende de $i$, o mínimo é o de uma fila monotônica ([Código 5.1](../05-estruturas-de-dados/monotonica.md#cod-monotonica)): $\bigO{n}$ no total;

-   se a transição vem de todos os $j$ com $a[j] < a[i]$, como na LIS, guarde $\mathit{dp}[j]$ numa Fenwick ou segment tree indexada pelo valor $a[j]$ comprimido e consulte o prefixo (Seções [5.4](../05-estruturas-de-dados/fenwick.md) e [5.5](../05-estruturas-de-dados/segtree.md)): $\bigO{n \log n}$;

-   se o custo é $\mathit{dp}[j] + c \cdot (i - j)$, ele se separa em $(\mathit{dp}[j] - c j) + c i$, e basta guardar o mínimo de $\mathit{dp}[j] - c j$.

Quando o custo mistura $i$ e $j$ num produto, a ideia do último item leva ao *Convex Hull Trick*.

## Convex Hull Trick

**Problema.** $\mathit{dp}[i] = \min_{j < i}\ \bigl(\mathit{dp}[j] + b_j \cdot a_i\bigr)$ (Monster Game I, CSES: $b_j$ é o fator do monstro $j$, $a_i$ o fator da arma). Fixado $j$, a expressão é uma *reta* em $x = a_i$: $y = m_j x + c_j$ com $m_j = b_j$ e $c_j = \mathit{dp}[j]$. Cada estado pergunta o mínimo de um conjunto de retas num ponto e depois acrescenta uma reta nova.

!!! ideia "Ideia principal"

    O mínimo de um conjunto de retas é uma função côncava formada por pedaços de algumas delas (o “envelope inferior”, parte de um fecho convexo). Da esquerda para a direita, as retas do envelope aparecem em ordem *decrescente* de inclinação. Uma reta que não aparece no envelope nunca será a resposta e pode ser descartada.

Se as retas chegam em ordem decrescente de inclinação, cada nova reta entra no fim do envelope. Antes de inserir, removemos do fim as retas que ficaram inúteis: a última reta $\ell_2$ é inútil se a nova reta $\ell_3$ cruza a penúltima $\ell_1$ num ponto à esquerda (ou igual) do cruzamento de $\ell_1$ com $\ell_2$. A comparação dos dois pontos de cruzamento é feita com produtos cruzados, em inteiros (`__int128` contra estouro). Uma consulta é uma busca binária pelo trecho que contém $x$; se os $x$ também forem monotônicos, um ponteiro que só avança basta.

<a id="cod-cht" class="ancora"></a>

```cpp title="Código 6.21 · Convex Hull Trick com inclinações monotônicas"
--8<-- "06-programacao-dinamica/cht.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{1} \text{ amortizado por reta},\ \bigO{\log n} \text{ por consulta}$

**Memória:** $\bigO{n}$

</div>

## Li Chao tree

Se as inclinações chegam em ordem qualquer, o envelope precisa de inserções no meio. A **Li Chao tree** é uma alternativa mais simples: uma segment tree sobre os valores possíveis de $x$ (inteiros em $[\mathit{lo}, \mathit{hi}]$) em que cada nó guarda *uma* reta.

!!! ideia "Ideia principal"

    Ao inserir uma reta num nó com intervalo $[l, r]$ e ponto médio $x_m$, comparamos a nova reta com a do nó: a que for menor em $x_m$ fica no nó. Duas retas se cruzam no máximo uma vez, então a perdedora só pode vencer em uma das metades (a que contém o cruzamento): ela desce apenas por essa metade. A consulta em $x$ desce da raiz até a folha de $x$ e devolve o mínimo das retas encontradas.

Toda reta que ganha em $x$ está em algum nó do caminho até $x$: ao ser descartada de um nó, uma reta só perde para a outra na metade em que ela não desceu. Inserção e consulta custam a altura da árvore, $\bigO{\log C}$ com $C = \mathit{hi} - \mathit{lo} + 1$. O código cria os nós sob demanda, como a segment tree dinâmica ([Código 5.20](../05-estruturas-de-dados/segtree-avancada.md#cod-segtree-dinamica)), e por isso aceita $x$ até $10^9$.

<a id="cod-li-chao" class="ancora"></a>

```cpp title="Código 6.22 · Li Chao tree"
--8<-- "06-programacao-dinamica/li-chao.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log C} \text{ por operação}$

**Memória:** $\bigO{n \log C} \text{ no pior caso}$

</div>

!!! dica "Dica"

    A Li Chao tree também aceita *segmentos* (retas válidas só num intervalo de $x$): insira a reta apenas nos $\bigO{\log C}$ nós que cobrem o intervalo, como numa atualização de segment tree, ao custo de $\bigO{\log^2 C}$. E funciona para quaisquer funções que se cruzem no máximo uma vez, não só retas.

!!! cuidado "Cuidado"

    Os valores $m x + b$ podem estourar `long long` antes de serem comparados: com $|m|, |x| \le 10^9$ e $|b| \le 10^{18}$, use `__int128` ou limite os valores. Na Li Chao, a reta “vazia” tem $b =$ `LLONG_MAX` e $m = 0$, que nunca estoura.

## Otimização por divisão e conquista

**Problema.** Dividir $a[0..n-1]$ em $k$ blocos contíguos minimizando a soma de $\mathrm{custo}(\text{bloco})$ (Subarray Squares, CSES: o custo é o quadrado da soma do bloco). A DP natural é

$$
\mathit{dp}[c][i] = \min_{j < i}\ \bigl(\mathit{dp}[c-1][j] + C(j, i)\bigr),
$$

em que $\mathit{dp}[c][i]$ é o melhor custo do prefixo $a[0..i-1]$ com $c$ blocos e $C(j, i)$ é o custo do bloco $a[j..i-1]$: $\bigO{k n^2}$.

!!! ideia "Ideia principal"

    Seja $\mathit{opt}(i)$ o menor $j$ ótimo para $i$. Se $\mathit{opt}(i) \le \mathit{opt}(i+1)$ (o ponto de corte ótimo nunca anda para trás), calcule a camada pelo ponto do meio $m$, percorrendo todos os candidatos, e resolva recursivamente as metades esquerda e direita sabendo que os seus ótimos estão em $[\mathit{opt}_l, \mathit{opt}(m)]$ e $[\mathit{opt}(m), \mathit{opt}_r]$.

Em cada nível da recursão, os intervalos de candidatos se sobrepõem só nas pontas, então cada nível percorre $\bigO{n}$ candidatos; com $\bigO{\log n}$ níveis, uma camada custa $\bigO{n \log n}$ e as $k$ camadas, $\bigO{k n \log n}$.

!!! teorema "Teorema 6.2 (Desigualdade do quadrângulo)"

    Se para todos $a \le b \le c \le d$ vale $C(a, c) + C(b, d) \le C(a, d) + C(b, c)$, então existe um ótimo de $i + 1$ que é $\ge \mathit{opt}(i)$.

??? prova "Demonstração"

    Seja $j = \mathit{opt}(i)$ e $j' < j$. Como $j$ é ótimo para $i$, $\mathit{dp}[j] + C(j, i) \le \mathit{dp}[j'] + C(j', i)$. A desigualdade com $(j', j, i, i+1)$ dá $C(j', i) + C(j, i+1) \le C(j', i+1) + C(j, i)$. Somando as duas e cancelando, $\mathit{dp}[j] + C(j, i+1) \le \mathit{dp}[j'] + C(j', i+1)$: nenhum $j' < j$ é melhor que $j$ para $i + 1$.

Na prática, custos como “quadrado da soma do bloco” ou “número de pares iguais no bloco” satisfazem a desigualdade. Na dúvida, compare com a DP quadrática em entradas aleatórias pequenas ([Seção A.4](../a-ambiente-de-prova/stress.md)).

<a id="cod-dc-opt" class="ancora"></a>

```cpp title="Código 6.23 · Otimização por divisão e conquista"
--8<-- "06-programacao-dinamica/dc-opt.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{k n \log n}$

**Memória:** $\bigO{n}$

</div>

!!! nota "Observação"

    O custo $C(j, i)$ deve ser $\bigO{1}$ (com somas de prefixo, por exemplo). Se ele só puder ser calculado incrementalmente (como o número de pares iguais), mantenha uma janela $[j, i)$ com dois ponteiros, como no algoritmo de Mo ([Código 5.27](../05-estruturas-de-dados/sqrt.md#cod-mo)): o movimento total dos ponteiros continua $\bigO{n \log n}$ por camada.

## Otimização de Knuth

Para DPs em intervalos ([Seção 6.4](intervalos.md)) da forma

$$
\mathit{dp}[i][j] = \min_{i \le k < j}\ \bigl(\mathit{dp}[i][k]
+ \mathit{dp}[k+1][j]\bigr) + C(i, j),
$$

o total é $\bigO{n^3}$. Se $C$ satisfaz a desigualdade do quadrângulo e é *monótona* ($C(b, c) \le C(a, d)$ para $[b, c] \subseteq [a, d]$), então o ponto de divisão ótimo satisfaz

$$
\mathit{opt}[i][j-1] \le \mathit{opt}[i][j] \le \mathit{opt}[i+1][j],
$$

e basta testar $k$ nesse intervalo. Somando sobre todos os intervalos de um mesmo tamanho, os intervalos de busca se encaixam como uma soma telescópica e totalizam $\bigO{n}$; com $n$ tamanhos, o total é $\bigO{n^2}$.

!!! exemplo "Exemplo: Knuth Division, CSES"

    Dividir um vetor em partes de tamanho 1, em que cada corte custa a soma do trecho cortado, é o mesmo que juntar pilhas vizinhas pagando o tamanho da pilha resultante, ao contrário. Com $C(i, j) = a[i] + \cdots + a[j]$, que é monótona e satisfaz o quadrângulo (com igualdade), a otimização de Knuth resolve $n = 5000$ em $\bigO{n^2}$.

<a id="cod-knuth" class="ancora"></a>

```cpp title="Código 6.24 · Otimização de Knuth (juntar pilhas vizinhas)"
--8<-- "06-programacao-dinamica/knuth.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2}$

**Memória:** $\bigO{n^2}$

</div>

## Truque de Aliens

**Problema.** Escolher *exatamente* $k$ itens (blocos, elementos, intervalos) otimizando um valor. A DP natural carrega $k$ no estado e custa $k$ vezes mais. O nome vem do problema *Aliens* da IOI 2016, que popularizou a técnica.

!!! ideia "Ideia principal"

    Tire o limite de $k$ e cobre uma *multa* $\lambda$ por item usado. Sem limite, a DP fica mais barata (sem $k$ no estado). Multa maior, menos itens. Ajuste $\lambda$ por busca binária até que a solução ótima use exatamente $k$ itens; a resposta é o valor encontrado mais $\lambda k$.

Isso só funciona se $g(k)$, o melhor valor com exatamente $k$ itens, for *côncava* (numa maximização): $g(k) - g(k-1)$ não aumenta com $k$. Nesse caso, maximizar $g(k) - \lambda k$ é procurar o ponto em que a reta de inclinação $\lambda$ toca o gráfico de $g$, e todo $k$ é ótimo para algum $\lambda$ (a inclinação $g(k+1) - g(k)$, por exemplo). Se $g$ tiver valores inteiros, basta $\lambda$ inteiro. Como vários $k$ podem empatar para o mesmo $\lambda$ (num trecho reto de $g$), a DP deve desempatar sempre pelo *menor* número de itens; o código procura o menor $\lambda$ com até $k$ itens e soma $\lambda k$, o que dá a resposta certa mesmo nos empates.

<a id="cod-aliens" class="ancora"></a>

```cpp title="Código 6.25 · Truque de Aliens"
--8<-- "06-programacao-dinamica/aliens.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{T \log C}$

**Memória:** $\text{o de uma chamada}$

</div>

em que $T$ é o custo de uma DP sem limite e $C$ cerca as inclinações.

!!! cuidado "Cuidado"

    -   Provar a concavidade costuma ser difícil. Na prova, confira com uma DP $\bigO{nk}$ em entradas pequenas aleatórias: se $g$ não for côncava, a resposta sai errada para alguns $k$.

    -   O desempate por menos itens é essencial; sem ele, a busca binária pode não encontrar nenhum $\lambda$ que use $k$ itens.

    -   Os valores crescem com $\lambda \cdot k$: confira se cabem em `long long`.

## Slope trick { #slope-trick }

**Problema.** Dado um vetor $a$, mude os valores para que ele fique não decrescente. Aumentar ou diminuir um valor em $1$ custa $1$. Qual o menor custo? A DP natural é $f_i(x)$, o menor custo para os $i$ primeiros com $b_i = x$:

$$
f_i(x) = \abs{a_i - x} + \min_{y \le x} f_{i-1}(y).
$$

O valor $x$ pode ir até $10^9$, e guardar $f_i$ ponto a ponto é inviável.

!!! ideia "Ideia principal"

    Se $f$ é *convexa* e linear por partes, com inclinações inteiras, guarde só os pontos em que a inclinação muda. As operações da DP viram inserções e remoções nesses pontos, sem nunca calcular $f$ ponto a ponto.

**Representação.** O mínimo de $f$ é atingido num intervalo. Os pontos de quebra à esquerda dele ficam em $L$, e os da direita, em $R$. Em cada ponto a inclinação aumenta $1$, e um ponto aparece repetido quando ela aumenta mais que isso. Junto com o valor mínimo $m$, eles determinam $f$:

$$
f(x) = m + \sum_{l \in L} \max(0, l - x) + \sum_{r \in R} \max(0, x - r).
$$

Só mexemos perto do mínimo: $L$ é um heap de máximo, e $R$, de mínimo.

<figure class="figura" markdown="span" id="fig-slope-trick">
![f(x) = |x - 2| + |x - 5|: mínimo m = 3 em (2, 5), com L = 2, 2 e R = 5, 5. Os números sobre os trechos são as inclinações.](../assets/figuras/06-programacao-dinamica/slope-trick.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 6.2.</strong> $f(x) = \abs{x - 2} + \abs{x - 5}$: mínimo $m = 3$ em $[2, 5]$, com $L = \{2, 2\}$ e $R = \{5, 5\}$. Os números sobre os trechos são as inclinações.</figcaption>
</figure>

**Somar $\max(0, x - a)$.** A inclinação aumenta $1$ à direita de $a$, e surge o ponto $a$. Se $a$ está à direita de todo $L$, ele entra em $R$ e o mínimo não muda. Se $l = \max L > a$, o mínimo sobe para o valor em $l$, isto é, $m$ aumenta $l - a$, e $l$ passa para o lado direito. Os dois casos são o mesmo código: insira $a$ em $L$, retire o maior e coloque-o em $R$. Somar $\max(0, a - x)$ é simétrico, e $\abs{x - a}$ é a soma dos dois.

**Outras operações.**

-   $f(x) \leftarrow \min_{y \le x} f(y)$: depois do mínimo, a função fica constante. Basta esvaziar $R$. Com $y \ge x$, esvazie $L$.

-   $f(x) \leftarrow \min_{a \le d \le b} f(x - d)$ (andar entre $a$ e $b$ para a direita): a parte esquerda desliza $a$, e a direita, $b$. Um deslocamento somado a cada heap faz isso em $\bigO{1}$.

<a id="cod-slope-trick" class="ancora"></a>

```cpp title="Código 6.26 · Slope trick e vetor não decrescente mais próximo"
--8<-- "06-programacao-dinamica/slope-trick.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n} \text{ por operação}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: $a = (3, 1, 4, 2)$"

    Depois de cada passo (soma do módulo e mínimo de prefixo), $R$ está vazio. Com $3$: $L = \{3\}$, $m = 0$. Com $1$: $L = \{1, 1\}$, $m = 2$. Com $4$: $L = \{1, 1, 4\}$, $m = 2$. Com $2$: $L = \{1, 1, 2, 2\}$, $m = 4$. O custo é $4$. Os máximos de $L$ foram $3, 1, 4, 2$; tomando o mínimo de trás para a frente, $b = (1, 1, 2, 2)$, que custa $2 + 0 + 2 + 0$.

!!! dica "Dica"

    -   Para deixar o vetor *estritamente* crescente (Codeforces 713C), use $a_i - i$: $b_i < b_{i+1}$ equivale a $b_i - i \le b_{i+1} - (i + 1)$.

    -   Valor inicial obrigatório ($f(0) = 0$ e infinito fora): some $\abs{x}$ muitas vezes, para que sair de $0$ nunca compense.

    -   Sinal da técnica: uma DP com um valor enorme no estado, custos em módulo ou $\max(0, \cdot)$, e transições que são mínimos sobre intervalos de tamanho fixo ou prefixos.

!!! cuidado "Cuidado"

    A soma de funções convexas é convexa, e o mínimo sobre uma janela deslizante também preserva a convexidade. Já o $\min(f, g)$ de duas funções convexas em geral *não* é convexo: se a transição escolhe entre dois casos assim, a técnica não vale.

<!-- apostila:fim -->
