# DP com máscaras de bits

<!-- apostila:inicio -->

Quando o estado precisa lembrar *quais* elementos de um conjunto pequeno (até uns 20) já foram usados, codificamos esse subconjunto como um inteiro de $n$ bits ([Seção 3.8](../03-tecnicas-fundamentais/bits.md)). São $2^n$ estados para o conjunto, multiplicados pelo que mais o estado precisar guardar.

## Caixeiro-viajante

**Problema.** Dadas as distâncias $w[i][j]$ entre $n$ cidades, encontrar o ciclo de menor custo que visita cada cidade exatamente uma vez (*Travelling Salesman Problem*). Testar as $(n-1)!$ ordens é inviável já para $n = 13$.

!!! ideia "Ideia principal"

    Para continuar um caminho, não importa a ordem em que as cidades já visitadas foram percorridas: só importa *quais* foram visitadas e *onde* estamos agora.

Seja $dp[S][v]$ o menor custo de um caminho que começa em 0, visita exatamente as cidades de $S$ e termina em $v \in S$. Então $dp[\{0\}][0] = 0$ e, para cada cidade $u \notin S$,

$$
dp[S \cup \{u\}][u] \gets \min\big(dp[S \cup \{u\}][u],\ dp[S][v] + w[v][u]\big).
$$

A resposta é $\min_v dp[\text{todas}][v] + w[v][0]$. Como $S \cup \{u\} > S$ numericamente, percorrer as máscaras em ordem crescente processa cada estado depois de todos os seus antecessores.

<a id="cod-tsp" class="ancora"></a>

```cpp title="Código 6.10 · Caixeiro-viajante e designação com máscaras de bits"
--8<-- "06-programacao-dinamica/tsp.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^n n^2}$

**Memória:** $\bigO{2^n n}$

</div>

!!! cuidado "Cuidado"

    Para $n = 20$, a tabela tem $2^{20} \cdot 20 \approx 2 \cdot 10^7$ posições: com `long long` e o vetor de reconstrução, passa de 250 MB. Se os custos cabem em `int`, use `int`; se não precisa do ciclo, descarte `ant`. Ao *contar* caminhos hamiltonianos (CSES *Hamiltonian Flights*), a mesma tabela guarda contagens módulo $10^9+7$.

## Designação

**Problema.** $n$ pessoas e $n$ tarefas; a pessoa $i$ faz a tarefa $j$ com custo $c[i][j]$. Qual a atribuição (uma tarefa por pessoa) de menor custo total?

Aqui basta a máscara $S$ das tarefas já atribuídas: se as pessoas são atendidas em ordem, a próxima pessoa é a de índice $|S|$ (o número de bits de $S$). Assim, $dp[S \cup \{j\}] \gets \min(\ldots,\ dp[S] + c[|S|][j])$ e são só $2^n$ estados, em $\bigO{2^n n}$ (função `designacao` do [Código 6.10](#cod-tsp)). Para $n$ grande, o algoritmo húngaro resolve o mesmo problema em $\bigO{n^3}$ ([Capítulo 9](../09-fluxo-e-emparelhamento/index.md)).

## DP sobre perfis (broken profile)

**Problema.** De quantas formas uma grade $n \times m$ pode ser coberta por dominós $1 \times 2$ (CSES *Counting Tilings*, com $n \le 10$ e $m \le 1000$)?

!!! ideia "Ideia principal"

    Preencha as células uma a uma, coluna por coluna. O que separa o que já foi decidido do que falta é uma “fronteira” de $n$ células (o *perfil*), e só precisamos saber quais delas já estão ocupadas por dominós colocados antes.

Antes de decidir a célula $(i, j)$, o bit $r$ da máscara indica se a célula da fronteira na linha $r$ está ocupada; para $r < i$ ela é $(r, j+1)$ e para $r \ge i$ é $(r, j)$. Para a célula $(i, j)$:

-   se já está ocupada (bit $i$ ligado), nada a colocar: o bit $i$ passa a representar $(i, j+1)$, que está livre;

-   senão, colocamos um dominó horizontal (ocupa $(i, j+1)$: liga o bit $i$) ou, se $(i+1, j)$ estiver livre, um vertical (liga o bit $i+1$).

Começamos com a máscara 0 e a resposta é o número de formas de terminar com a máscara 0 (nenhum dominó saindo da grade).

<a id="cod-perfil" class="ancora"></a>

```cpp title="Código 6.11 · DP sobre perfis: contagem de coberturas por dominós"
--8<-- "06-programacao-dinamica/perfil.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n m 2^n}$

**Memória:** $\bigO{2^n}$

</div>

!!! dica "Dica"

    Deixe na máscara a dimensão *menor* da grade (troque $n$ e $m$ se preciso). Grades com células bloqueadas se resolvem do mesmo modo: uma célula bloqueada é tratada como já ocupada.

<!-- apostila:fim -->
