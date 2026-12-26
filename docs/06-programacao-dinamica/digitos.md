# DP em dígitos

<!-- apostila:inicio -->

**Problema.** Quantos inteiros em $[a, b]$ não têm dois dígitos vizinhos iguais (CSES *Counting Numbers*, com $b \le 10^{18}$)? Percorrer o intervalo é impossível, mas a propriedade depende só dos dígitos, escritos da esquerda para a direita.

!!! ideia "Ideia principal"

    Conte $f(x)$ = quantos números em $[0, x]$ têm a propriedade e responda $f(b) - f(a - 1)$. Para $f(x)$, construa o número dígito a dígito, lembrando apenas o necessário sobre o prefixo já escrito.

O estado típico tem:

-   a **posição** atual no número (com o mesmo número de dígitos que $x$);

-   a informação que a propriedade exige (aqui, o último dígito);

-   `justo`: o prefixo escrito é *igual* ao prefixo de $x$. Nesse caso o próximo dígito vai só até o dígito de $x$ naquela posição; senão, vai até 9;

-   `zeros`: até agora só escrevemos zeros à esquerda (o número ainda não “começou”). Isso importa sempre que zeros à esquerda não devem contar para a propriedade: aqui, o número 7 é escrito $007$, e os zeros iguais não podem ser considerados vizinhos.

Os estados com `justo` ou `zeros` verdadeiros formam um único caminho de cada um, então só vale a pena memorizar os “livres”.

<a id="cod-digitos" class="ancora"></a>

```cpp title="Código 6.11 · DP em dígitos"
--8<-- "06-programacao-dinamica/digitos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{L \cdot 10 \cdot 10}, \text{ com } L \text{ dígitos}$

**Memória:** $\bigO{L \cdot 10}$

</div>

!!! exemplo "Exemplo: Outras propriedades"

    -   Soma dos dígitos múltipla de $D$ (*Digit Sum*, AtCoder DP): o estado guarda a soma módulo $D$ no lugar do último dígito ([Código 6.13](#cod-digitos-mod)).

    -   No máximo três dígitos não nulos (*Classy Numbers*, Codeforces): o estado guarda quantos já foram usados.

    -   Números divisíveis por $k$: o estado guarda o resto do prefixo ($r \to (10r + d) \bmod k$).

    -   Números divisíveis por cada um dos seus dígitos não nulos (*Beautiful Numbers*, Codeforces): basta saber o resto módulo $\operatorname{mmc}(1, \ldots, 9) = 2520$ e o mmc dos dígitos usados (um dos 48 divisores de 2520).

!!! cuidado "Cuidado"

    Lembre de tratar $a = 0$ ($f(-1) = 0$) e de verificar se o próprio 0 satisfaz a propriedade. Se a memória é reaproveitada entre chamadas de $f$, ela só é válida para estados livres, que não dependem de $x$ além do número de dígitos restantes.

## Somando em vez de contar

Às vezes a pergunta não é “quantos números”, mas uma soma sobre eles: por exemplo, a soma dos dígitos de todos os inteiros de $a$ até $b$. A DP passa a devolver um par $(q, s)$: o número $q$ de completamentos possíveis a partir do estado e a soma $s$ da grandeza sobre eles. Ao escolher o dígito $d$ numa posição, cada um dos $q'$ completamentos seguintes ganha $d$, então a transição soma $s' + d \cdot q'$.

<a id="cod-digitos-soma" class="ancora"></a>

```cpp title="Código 6.12 · DP em dígitos que soma: soma dos dígitos de [0, x]"
--8<-- "06-programacao-dinamica/digitos-soma.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{L \cdot 10}$

**Memória:** $\bigO{L}$

</div>

Aqui os zeros à esquerda não atrapalham (somam zero), e o estado livre depende só da posição. Para somar outra grandeza que se acumula dígito a dígito (o próprio valor dos números, por exemplo), a transição muda para $s' + d \cdot 10^{\text{resto}} \cdot q'$.

## Números enormes: a versão iterativa

Quando $x$ chega a $10^{10\,000}$ (dado como *string*, como no *Digit Sum* do AtCoder), a recursão fica profunda demais e a resposta é pedida módulo um primo. A DP fica mais simples na forma iterativa, percorrendo os dígitos de $x$ da esquerda para a direita e mantendo:

-   `livre[r]`: quantos prefixos já ficaram *menores* que o prefixo de $x$ e têm o estado $r$ (aqui, a soma dos dígitos módulo $D$). Eles aceitam qualquer dígito daqui em diante;

-   o estado do único prefixo *igual* ao de $x$. Ao escrever um dígito $d$ menor que o dígito $c$ de $x$, ele vira livre; ao escrever $c$, continua justo.

<a id="cod-digitos-mod" class="ancora"></a>

```cpp title="Código 6.13 · DP em dígitos iterativa (número dado como string)"
--8<-- "06-programacao-dinamica/digitos-mod.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{L \cdot D \cdot 10}$

**Memória:** $\bigO{D}$

</div>

## O $k$-ésimo número

“Qual é o $k$-ésimo número sem dois dígitos vizinhos iguais?” Como $f(x)$ é não decrescente, a resposta é o menor $x$ com $f(x) \ge k$, que uma busca binária na resposta ([Seção 3.6](../03-tecnicas-fundamentais/busca-binaria.md)) encontra com $\bigO{\log x}$ chamadas de $f$.

<a id="cod-digitos-kesimo" class="ancora"></a>

```cpp title="Código 6.14 · k-ésimo número com a propriedade (busca binária sobre a DP)"
--8<-- "06-programacao-dinamica/digitos-kesimo.cpp"
```

Uma alternativa mais rápida, mas mais trabalhosa, é construir a resposta dígito a dígito: tente $d = 0, 1, \ldots$ na posição atual e desconte de $k$ quantos números começam com cada escolha, até achar a faixa que contém o $k$-ésimo. Na prova, a busca binária quase sempre basta.

## A decomposição em blocos { #digitos-blocos }

Por trás do `justo` há uma observação que, às vezes, dispensa a DP: $y < x$ (com o mesmo número de dígitos, completando com zeros à esquerda) se e somente se existe uma posição $i$ em que $y$ tem um dígito *menor* que o de $x$ e, antes dela, os dois são iguais. Depois de $i$, os dígitos de $y$ são livres. Assim, $[0, x)$ se divide em no máximo $9L$ **blocos**, um para cada posição $i$ e cada dígito menor que $x_i$: “prefixo de $x$ até $i - 1$, dígito $d < x_i$ em $i$, qualquer coisa depois”. Se a propriedade pode ser contada em fórmula fechada sobre um sufixo livre, basta somar os blocos.

## DP em dígitos binários { #digitos-binarios }

Em base 2 os blocos são especialmente simples: para cada bit $i$ em que $x$ tem 1, o bloco “bits de $x$ acima de $i$, 0 no bit $i$, $i$ bits livres” tem $2^i$ números ([Figura 6.1](#fig-blocos-binarios)). Isso resolve de imediato duas perguntas comuns:

-   **Total de bits 1 em $[0, n]$** (CSES *Counting Bits*): num bloco com $j$ bits 1 fixos acima de $i$, os fixos contribuem $j \cdot 2^i$ e os livres, metade 1 e metade 0, contribuem $i \cdot 2^{i-1}$.

-   **Quantos $y \le n$ têm exatamente $k$ bits 1**: no mesmo bloco, faltam $k - j$ uns entre os $i$ bits livres, que podem ser escolhidos de $\binom{i}{k - j}$ formas.

Em ambos, some ainda a contribuição do próprio $n$.

<figure class="figura" markdown="span" id="fig-blocos-binarios">
![Os números em (0, 22), com 22 = 10110_2, divididos em blocos: em cada bit 1 de n, fixamos os bits acima, colocamos 0 e deixamos livres (\ast) os bits abaixo. São 16 + 4 + 2 = 22 números.](../assets/figuras/06-programacao-dinamica/blocos-binarios.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 6.1.</strong> Os números em $[0, 22)$, com $22 = 10110_2$, divididos em blocos: em cada bit 1 de $n$, fixamos os bits acima, colocamos 0 e deixamos livres ($\ast$) os bits abaixo. São $16 + 4 + 2 = 22$ números.</figcaption>
</figure>

<a id="cod-bits-contagem" class="ancora"></a>

```cpp title="Código 6.15 · Bits 1 em [0, n] e números com k bits 1"
--8<-- "06-programacao-dinamica/bits-contagem.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n}$

**Memória:** $\bigO{1}$

</div>

## Dois números ao mesmo tempo

Muitos problemas de bits envolvem pares: “quantos pares $(a, b)$ com $0 \le a \le A$ e $0 \le b \le B$ satisfazem $a \mathbin{\&} b = 0$?”. A DP percorre os bits do mais alto ao mais baixo, escolhendo os dois bits $(x, y)$ de uma vez, e guarda um `justo` para *cada* número: o bit de $a$ vai até o de $A$ só enquanto o prefixo de $a$ é igual ao de $A$, e o mesmo para $b$. A condição $a \mathbin{\&} b = 0$ proíbe só a escolha $(1, 1)$.

<a id="cod-bits-pares" class="ancora"></a>

```cpp title="Código 6.16 · DP em bits com dois números: pares com a & b = 0"
--8<-- "06-programacao-dinamica/bits-pares.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{L \cdot 4 \cdot 4}, \text{ com } L \text{ bits}$

**Memória:** $\bigO{L}$

</div>

!!! exemplo "Exemplo: Daniel and Spring Cleaning, Codeforces"

    Conte os pares $(a, b)$ com $l \le a, b \le r$ e $a + b = a \oplus b$. A soma não ter “vai um” é o mesmo que $a \mathbin{\&} b = 0$. Com $g(A, B)$ = `pares(A, B)`, pela inclusão-exclusão nos dois intervalos, a resposta é $g(r, r) - 2\,g(l - 1, r) + g(l - 1, l - 1)$ (o fator 2 vem da simetria entre $a$ e $b$).

!!! dica "Dica"

    Outras condições entram como novos estados ou novas flags:

    -   $a \oplus b \le C$: um terceiro `justo`, para o prefixo de $a \oplus b$ em relação ao de $C$;

    -   $a + b = S$: percorra os bits do mais baixo ao mais alto, guardando o “vai um” ($0$ ou $1$) como estado;

    -   $l \le a$: além do `justo` de cima, um `justo` de baixo (o prefixo de $a$ igual ao de $l$), que impede dígitos menores que os de $l$. Isso evita a subtração $f(r) - f(l - 1)$ quando ela não funciona (por exemplo, com várias variáveis).

    O mesmo vale em qualquer base $b$: escreva $x$ em base $b$ e use dígitos de $0$ a $b - 1$.

<!-- apostila:fim -->
