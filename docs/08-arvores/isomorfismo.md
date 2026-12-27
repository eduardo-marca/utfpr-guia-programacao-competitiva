# Isomorfismo de árvores

<!-- apostila:inicio -->

**Problema.** Duas árvores têm a mesma forma? Isto é, dá para renomear os vértices de uma e obter a outra? Duas árvores assim são **isomorfas**. Para grafos gerais não se conhece algoritmo polinomial; para árvores, dá em tempo linear.

!!! ideia "Ideia principal"

    Com raiz, a forma de uma subárvore é o *multiconjunto* das formas dos filhos. Dê um número a cada forma, calculado de baixo para cima a partir dos números dos filhos, sem depender da ordem deles.

**Versão exata.** Guarde num `map` a lista ordenada dos números dos filhos. Lista nova recebe um número novo; lista já vista, o mesmo de antes. Duas subárvores têm o mesmo número se e somente se são isomorfas. As listas somam $n - 1$ elementos, e o custo é $\bigO{n \log n}$.

**Versão com hash.** Em vez do `map`, use

$$
h(v) = 1 + \sum_{c \text{ filho de } v} g(h(c)) \pmod{2^{64}},
$$

em que $g$ é uma função que embaralha os bits. A soma não depende da ordem dos filhos, e uma boa $g$, com semente aleatória, torna uma colisão desprezível ([Seção 14.2](../14-strings/hashing.md)).

**Sem raiz.** Um isomorfismo leva centro em centro ([Seção 8.1](propriedades.md)). Enraíze cada árvore no seu centro. Se há dois centros, calcule o hash com cada um e compare os pares ordenados.

**Todas as raízes.** Como a soma tem inversa, o rerooting ([Seção 8.7](rerooting.md)) dá o hash da árvore inteira com raiz em cada vértice $v$. Se $t(p)$ é o do pai de $v$, então $t(p) - g(h(v))$ é o do pai sem a subárvore de $v$, e $t(v) = h(v) + g\bigl(t(p) - g(h(v))\bigr)$. Dois vértices têm o mesmo $t$ quando algum isomorfismo leva um no outro.

<a id="cod-isomorfismo" class="ancora"></a>

```cpp title="Código 8.16 · Isomorfismo de árvores: hash e versão exata"
--8<-- "08-arvores/isomorfismo.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ com hash, } \bigO{n \log n} \text{ exata}$

**Memória:** $\bigO{n}$

</div>

!!! cuidado "Cuidado"

    -   A função $g$ é essencial. Com $h(v) = 1 + 2 \sum h(c)$, por exemplo, só contamos vértices por profundidade: uma raiz com dois filhos dá o mesmo valor se os netos se dividem em $3 + 1$ ou em $2 + 2$.

    -   Comparar só os graus, ou só o diâmetro, também não basta.

    -   O hash muda a cada execução. Compare valores calculados no mesmo programa; não os escreva no código.

!!! dica "Dica"

    O mesmo hash conta *quantas* subárvores diferentes há (conjunto dos $h(v)$) e testa simetria: uma árvore com raiz é simétrica se os filhos se agrupam em pares de mesmo hash, sobrando no máximo um, também simétrico (Codeforces 1800G).

<!-- apostila:fim -->
