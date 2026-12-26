# 2-SAT

<!-- apostila:inicio -->

**Problema.** Há $n$ variáveis booleanas e cláusulas da forma $(a \lor b)$, em que $a$ e $b$ são *literais* (uma variável ou sua negação). Existe uma atribuição que satisfaz todas? Com três literais por cláusula o problema é NP-completo, mas com dois ele é linear.

!!! exemplo "Exemplo: Giant Pizza, CSES"

    Cada pessoa faz dois pedidos, como “com queijo” ou “sem azeitona”, e quer que pelo menos um seja atendido. Cada ingrediente é uma variável e cada pessoa, uma cláusula $(a \lor b)$.

!!! ideia "Ideia principal"

    A cláusula $(a \lor b)$ equivale a duas implicações: $\lnot a \Rightarrow b$ e $\lnot b \Rightarrow a$. Monte o **grafo de implicações** com $2n$ vértices (um por literal) e procure contradições com SCCs.

!!! teorema "Teorema 7.10"

    A fórmula é satisfazível se e somente se, para nenhuma variável $x$, os literais $x$ e $\lnot x$ estão na mesma SCC do grafo de implicações. Nesse caso, uma solução é: $x$ verdadeiro se e somente se a componente de $x$ vem *depois* da de $\lnot x$ na ordem topológica.

??? prova "Ideia da prova"

    Se $x$ e $\lnot x$ estão na mesma SCC, então $x \Rightarrow \lnot x$ e $\lnot x \Rightarrow x$, uma contradição. Caso contrário, escolher o literal mais “para o fim” da ordem topológica nunca força um literal falso. Seja $o(\ell)$ a posição da componente de $\ell$ na ordem topológica. Se $a$ é escolhido, $o(a) > o(\lnot a)$. Se $a \Rightarrow b$, então $o(b) \ge o(a)$ e, pela contrapositiva $\lnot b \Rightarrow \lnot a$ (que o grafo também tem), $o(\lnot a) \ge o(\lnot b)$. Juntando, $o(b) \ge o(a) > o(\lnot a) \ge o(\lnot b)$, e $b$ também é escolhido.

Na implementação, o literal “$x$ verdadeiro” é o vértice $2x$ e “$x$ falso” é $2x + 1$, de modo que a negação é `l ^ 1`. Com Tarjan, a componente que vem depois na ordem topológica tem número *menor*.

<a id="cod-2sat" class="ancora"></a>

```cpp title="Código 7.15 · 2-SAT"
--8<-- "07-grafos/2sat.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n + m}$

</div>

**Modelagem.** Além de $(a \lor b)$, o código oferece:

-   $a \Rightarrow b$: `implica(a, b)`;

-   $a$ obrigatoriamente verdadeiro: $(a \lor a)$, `forca(a)`;

-   exatamente um de $a$, $b$: `xou(a, b)`;

-   $a = b$: `igual(a, b)`;

-   no máximo um de $a$, $b$: $(\lnot a \lor \lnot b)$.

“No máximo um” entre $k$ literais exige $\bigO{k^2}$ cláusulas diretamente; com variáveis auxiliares de prefixo, fica $\bigO{k}$.

!!! exemplo "Exemplo: The Door Problem, CF 776D"

    Cada porta é controlada por exatamente dois interruptores, e queremos todas abertas. Se a porta está fechada, exatamente um dos dois interruptores deve ser acionado (`xou`); se aberta, ou os dois ou nenhum (`igual`).

<!-- apostila:fim -->
