# Como adaptar a segment tree a um problema

<!-- apostila:inicio -->

**Problema.** Na prova, quase nenhuma segment tree é “de soma” ou “de mínimo”. O enunciado pede a maior soma de um subvetor, se um trecho de uma string é palíndromo ou o resultado de aplicar várias funções seguidas, e o trabalho está em descobrir *o que guardar em cada nó*. O código da árvore quase não muda: muda só o nó.

!!! ideia "Ideia principal"

    A segment tree precisa de duas coisas: um *resumo* de tamanho fixo de cada trecho (o nó) e um jeito de calcular o resumo de dois trechos vizinhos a partir dos resumos de cada um (a junção). Com lazy, precisa também de uma *marca* que atualize um resumo sem olhar os elementos do trecho e de um jeito de juntar duas marcas.

!!! definicao "Definição 5.1 (Monoide)"

    Um **monoide** é um conjunto com uma operação $\circ$ associativa, $(a \circ b) \circ c = a \circ (b \circ c)$, e um elemento neutro $e$, com $e \circ a = a \circ e = a$. Os nós de uma segment tree, com a junção, formam um monoide; a operação *não* precisa ser comutativa.

## A receita sem lazy

Para montar o nó, responda a quatro perguntas, nesta ordem:

1.  **O que o nó guarda?** Comece pela resposta da consulta e tente juntar dois trechos usando só ela. Se faltar informação, acrescente um campo e tente de novo, até a junção ficar fechada (ela só usa campos que o próprio nó guarda).

2.  **Como juntar?** A função `junta(a, b)` recebe o trecho da esquerda em `a` e o da direita em `b`. Ela precisa ser associativa; a ordem dos argumentos importa quando a operação não é comutativa, e as duas implementações deste capítulo a respeitam.

3.  **Qual é o neutro?** É o resumo de um trecho vazio. A consulta o devolve para os nós fora do intervalo. Se ele não existir de forma natural, use valores “infinitos” ou um campo que marque o nó como vazio.

4.  **Como fica uma folha?** O resumo de um único elemento.

Sem atualizações em intervalo, a segment tree iterativa ([Código 5.11](segtree.md#cod-segtree-iterativa)) já é genérica: basta passar o tipo do nó, o neutro e a junção.

!!! exemplo "Exemplo: Maior soma de subvetor com atualizações"

    Queremos a maior soma de um subvetor de $a[l..r]$ (o vazio vale 0), com trocas de elementos. Só a resposta não basta: o melhor subvetor da junção pode atravessar o meio, começando num sufixo do trecho da esquerda e terminando num prefixo do da direita. Guardamos, então, o melhor prefixo e o melhor sufixo. Para calcular o melhor prefixo da junção, precisamos ainda da soma total da esquerda (o prefixo pode ocupá-la inteira e continuar na direita). Com os quatro campos, a junção fecha. É o [Código 5.14](#cod-segtree-subvetor), que resolve o *Subarray Sum Queries* do CSES em $\bigO{\log n}$ por operação; o algoritmo de Kadane ([Seção 3.1.5](../03-tecnicas-fundamentais/complexidade.md#kadane)) faz o mesmo para um vetor fixo, em $\bigO{n}$.

<a id="cod-segtree-subvetor" class="ancora"></a>

```cpp title="Código 5.14 · Nó da maior soma de subvetor"
--8<-- "05-estruturas-de-dados/segtree-subvetor.cpp"
```

```cpp title="Uso com a segment tree iterativa"
SegIt<NoSub> s(n, NoSub(), [](NoSub a, NoSub b) { return junta(a, b); });
for (int i = 0; i < n; i++) s.t[n + i] = folha_sub(a[i]);
s.build();
s.update(i, folha_sub(v));          // a[i] = v
ll r = s.query(l, r + 1).melhor;    // maior soma em a[l..r]
```

!!! exemplo "Exemplo: Parênteses balanceados"

    Num trecho de parênteses, cancele repetidamente um `(` com o `)` que o fecha. Sobra algo da forma `)))...(((`: uns `)` que nunca serão casados e uns `(` que ainda podem casar com algo à direita. Ao juntar $a$ e $b$, os `(` que sobraram em $a$ casam com os `)` que sobraram em $b$: são $k = \min(\text{abre}_a, \text{fecha}_b)$ pares novos. O nó guarda pares, `(` e `)` soltos ([Código 5.15](#cod-segtree-parenteses)), e a maior subsequência balanceada de um trecho tem tamanho $2 \cdot \text{pares}$ (*Sereja and Brackets*, Codeforces 380C).

<a id="cod-segtree-parenteses" class="ancora"></a>

```cpp title="Código 5.15 · Nó dos parênteses balanceados"
--8<-- "05-estruturas-de-dados/segtree-parenteses.cpp"
```

!!! exemplo "Exemplo: Palíndromos com trocas de caracteres"

    O hash polinomial do [Código 14.1](../14-strings/hashing.md#cod-hashing) é calculado com prefixos e não aceita trocas. Na segment tree, o hash de um trecho é $h = \sum s_i B^{len - 1 - i}$, e o da junção é $h_a B^{len_b} + h_b$: o nó guarda o hash e $B^{len}$. Para testar se um trecho é palíndromo, guardamos também o hash da string ao contrário, $h^R$, que junta na ordem inversa ($h^R_b B^{len_a} + h^R_a$); o trecho é palíndromo se $h = h^R$ (com alta probabilidade). É o [Código 5.16](#cod-segtree-hash), que resolve o *Palindrome Queries* do CSES.

<a id="cod-segtree-hash" class="ancora"></a>

```cpp title="Código 5.16 · Nó do hash com trocas e palíndromos"
--8<-- "05-estruturas-de-dados/segtree-hash.cpp"
```

## A receita com lazy

Com atualizações em intervalo, a marca da [Seção 5.6](segtree-lazy.md) representa uma função $f$ aplicada a *cada elemento* do trecho. Mais quatro perguntas:

1.  **O que a marca representa?** Os parâmetros de $f$: “some $v$”, “atribua $v$”, “multiplique por $b$ e some $c$”.

2.  **Como aplicá-la ao nó?** A função `aplica(x, m, len)` calcula o novo resumo de um trecho de `len` elementos usando só o resumo antigo. Somar $v$ a todos os elementos aumenta a soma em $v \cdot len$ e o mínimo em $v$. Se o resumo não basta, acrescente campos ao nó; se nenhum resumo de tamanho fixo basta (como para “$a_i \gets \min(a_i, x)$” com soma), a lazy comum não serve (veja a *segment tree beats*, [Seção 5.8](segtree-avancada.md)).

3.  **Como compor?** `compoe(nova, velha)` devolve a marca de “aplique a velha e depois a nova”. O resultado precisa ser uma marca do mesmo tipo: a família de funções é *fechada por composição*.

4.  **Qual é a identidade?** A marca que não faz nada, usada como valor inicial.

Para que a resposta esteja certa, aplicar a marca ao resumo precisa dar o mesmo que aplicá-la a cada elemento e resumir depois: $f(\text{junta}(a, b)) = \text{junta}(f(a), f(b))$. Somar $v$ e tirar o mínimo comutam; somar $v$ e tirar o MDC, não.

O [Código 5.17](#cod-segtree-generica) recebe o nó e a marca como parâmetros: para cada problema, escrevemos só os dois `struct`s e as três funções `junta`, `aplica` e `compoe`, sem tocar na árvore. O vetor `pend` diz se o nó tem uma marca a empurrar, para que a marca identidade nunca precise ser comparada.

<a id="cod-segtree-generica" class="ancora"></a>

```cpp title="Código 5.17 · Segment tree genérica com lazy"
--8<-- "05-estruturas-de-dados/segtree-generica.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n} \text{ chamadas de } \text{junta}, \text{aplica} \text{ e } \text{compoe} \text{ por operação}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Funções afins em intervalo e soma"

    A atualização troca cada $a_i$ de $a[l..r]$ por $b \cdot a_i + c$, e a consulta pede a soma (*Range Affine Range Sum*, Library Checker). A marca é o par $(b, c)$, e a identidade é $(1, 0)$. Aplicada a um nó de soma $s$ com $len$ elementos, a soma vira $\sum (b a_i + c) = b s + c \cdot len$. Para compor, aplicamos a velha e depois a nova: $b_1(b_2 x + c_2) + c_1 = (b_1 b_2) x + (b_1 c_2 + c_1)$ ([Código 5.18](#cod-segtree-afim)). A atribuição ($b = 0$) e a soma ($b = 1$) são casos particulares; a segment tree do [Código 5.13](segtree-lazy.md#cod-segtree-lazy) é uma versão especializada dessa ideia.

<a id="cod-segtree-afim" class="ancora"></a>

```cpp title="Código 5.18 · Nó e marca de funções afins com soma"
--8<-- "05-estruturas-de-dados/segtree-afim.cpp"
```

```cpp title="Uso da segment tree genérica"
vector<NoAfim> f(n);
for (int i = 0; i < n; i++) f[i] = {a[i] % MODA};
SegGen<NoAfim, MarcaAfim> s(f);
s.atualiza(l, r, {b, c});          // a[i] = b * a[i] + c em a[l..r]
ll soma = s.consulta(l, r).soma;
```

!!! exemplo "Exemplo: Mínimo e quantas vezes ele aparece"

    Com somas em intervalo, queremos o mínimo de $a[l..r]$ e quantos elementos o atingem. O nó guarda o par $(m, c)$; a junção fica com o menor $m$ e, se os dois forem iguais, soma os $c$. Somar $v$ ao trecho só muda $m$. Um uso clássico: com $a_i$ contando quantos intervalos cobrem a posição $i$, o número de posições descobertas é $c$ quando $m = 0$ (é a ideia da união de retângulos, [Código 15.11](../15-geometria/varredura.md#cod-uniao-retangulos)).

<a id="cod-segtree-minimo-contagem" class="ancora"></a>

```cpp title="Código 5.19 · Nó e marca do mínimo com contagem"
--8<-- "05-estruturas-de-dados/segtree-minimo-contagem.cpp"
```

## Sobre posições ou sobre valores

Até aqui, a folha $i$ representa a posição $i$ do vetor. Muitas vezes é melhor indexar a árvore pelos *valores*: a folha $x$ conta quantos elementos valem $x$. Assim, “quantos elementos estão entre $x$ e $y$” é uma consulta de soma, e o $k$-ésimo menor sai por descida ([Código 5.12](segtree.md#cod-segtree-descida)). Com valores grandes, comprima-os antes ([Código 3.4](../03-tecnicas-fundamentais/ordenacao.md#cod-compressao)). Também é comum processar os elementos numa ordem escolhida (por posição, por valor ou por tempo) e usar a árvore sobre a outra coordenada, como na contagem de inversões e na DP de maior subsequência crescente com segment tree.

A [Tabela 5.1](#tab-segtree-receitas) resume as adaptações mais frequentes.

<a id="tab-segtree-receitas" class="ancora"></a>**Tabela 5.1.** Receitas de segment tree: o que o nó guarda, como juntar e, com lazy, como a marca age e se compõe ($len$ é o tamanho do trecho).
{ .legenda }

| **Problema** | **Nó e junta** | **Marca: aplica; compõe** |
|---|---|---|
| Soma, mín., máx., MDC, XOR | o valor; $a \circ b$ | — |
| Somar $v$; soma | $s$; $s_a + s_b$ | $v$: $s \mathrel{+}= v \cdot len$; $v_1 + v_2$ |
| Atribuir $v$; soma | $s$; $s_a + s_b$ | $v$: $s = v \cdot len$; a nova vence |
| $x \mapsto bx + c$; soma | $s$; $s_a + s_b$ | $(b, c)$: $s = bs + c \cdot len$; $(b_1 b_2,\ b_1 c_2 + c_1)$ |
| Somar $v$; mín. e quantos | $(m, c)$; menor $m$, somando os $c$ se empatar | $v$: $m \mathrel{+}= v$; $v_1 + v_2$ |
| Maior soma de subvetor | (soma, pref, suf, melhor) | — |
| Parênteses balanceados | (pares, abre, fecha); casa $\min(\text{abre}_a, \text{fecha}_b)$ | — |
| Hash, palíndromo | $(h, h^R, B^{len})$; $h = h_a B^{len_b} + h_b$ | — |
| Inverter bits; soma | quantos 1 de cada bit | bits a inverter; XOR |
| Contar, $k$-ésimo por valor | contagem; $a + b$ | — (descida) |
| Composição de funções, DP | função ou matriz; $b \circ a$ (ordem!) | — |

!!! cuidado "Cuidado"

    -   Teste a junção com o neutro: `junta(No(), x)` precisa devolver `x`. Um mínimo com neutro 0 ou um prefixo com neutro $-\infty$ somado a algo dão erros difíceis de ver.

    -   Com operação não comutativa (composição de funções, produto de matrizes, hash), troque a ordem e a resposta muda: `junta(a, b)` sempre tem `a` à esquerda.

    -   Em `compoe(nova, velha)`, a velha é aplicada primeiro.

    -   Se `aplica` precisa do tamanho do trecho, use o `len` recebido; não o guarde só nas folhas.

    -   Um neutro com valores “infinitos” (como em `NoMin`) só é seguro se nenhuma conta for feita com ele: `aplica` nunca o recebe, mas `junta` recebe.

<!-- apostila:fim -->
