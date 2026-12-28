---
title: "A/AB Insertion"
description: "Editorial em português de A/AB Insertion, do AtCoder Beginner Contest 473."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# A/AB Insertion

<!-- editorial:abc473/f -->

## Enunciado resumido

É dada uma string $S$ de tamanho $N$, formada por `A` e `B`. Processe $Q$ consultas de dois tipos:

-   `1 i c`: troca o $i$-ésimo caractere de $S$ por $c$;

-   `2 l r`: seja $T$ o trecho de $S$ da posição $l$ à $r$. Imprima `Yes` se $T$ pode ser construída a partir da string vazia inserindo, quantas vezes quisermos e em qualquer posição, `A` ou `AB`. Caso contrário, imprima `No`.

**Limites:** $1 \le N \le 5 \cdot 10^5$; $1 \le Q \le 2 \cdot 10^5$; $1 \le i \le N$; $1 \le l \le r \le N$; $c$ é `A` ou `B`.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se só existisse a inserção de `AB`, que strings famosas apareceriam? Pense em `A` como `(` e em `B` como `)`. O que muda quando também se pode inserir `A` sozinho?

??? dica "Dica 2"

    Troque `A` por $+1$ e `B` por $-1$. O que precisa valer para as somas de prefixo de $T$?

??? dica "Dica 3"

    Se você conhece a soma e a menor soma de prefixo de duas metades, consegue as duas informações do trecho inteiro?

## Solução

Troque cada `A` por $+1$ e cada `B` por $-1$. O *saldo* de um prefixo é a soma dele.

**Passo 1: a condição.** $T$ pode ser construída se e só se nenhum prefixo tem saldo negativo, ou seja, se todo prefixo tem pelo menos tantos `A` quanto `B`.

-   *É necessário.* A string vazia satisfaz a condição, e nenhuma inserção a estraga. Um `A` novo só aumenta saldos. Um `AB` novo não altera os saldos dos prefixos que já existiam e cria dois: um maior que o do ponto de inserção e outro igual a ele.

-   *É suficiente.* Fazemos o caminho de volta, apagando pedaços. Se $T$ tem algum `B`, o primeiro deles não está no começo, senão o primeiro prefixo teria saldo $-1$. Antes dele há, então, um `A`. Apagamos esse par `AB`. Os outros saldos não mudam, porque o par soma $0$, e a condição continua valendo. Repetimos até acabarem os `B`. Sobram só letras `A`, que apagamos uma a uma. Lendo as remoções de trás para a frente, temos a construção de $T$.

**Passo 2: responder com um mínimo.** Testar todos os prefixos é o mesmo que testar o de menor saldo. Contando também o prefixo vazio, cujo saldo é $0$, a resposta é `Yes` exatamente quando o menor saldo é $0$.

**Passo 3: juntar dois trechos.** Para cada trecho, guardamos a soma e o menor saldo. Se o trecho é a junção de $E$, à esquerda, com $D$, à direita, cada prefixo dele termina em $E$ ou é $E$ inteiro seguido de um prefixo de $D$:

$$
\mathit{soma} = \mathit{soma}_E + \mathit{soma}_D, \qquad
\mathit{menor} = \min(\mathit{menor}_E,\;
\mathit{soma}_E + \mathit{menor}_D).
$$

Isso é o que uma *segment tree* precisa. A folha de um `A` é $(1, 0)$, a de um `B` é $(-1, -1)$, e o elemento neutro é $(0, 0)$. A troca de um caractere recalcula os ancestrais de uma folha, e a consulta junta $\bigO{\log N}$ nós.

**Por que as ideias ingênuas falham.** Comparar só os totais de `A` e `B` não basta: `BA` tem um de cada e não pode ser construída. Percorrer o trecho em cada consulta custa até $N Q = 10^{11}$. E guardar os saldos num vetor não resolve, porque a troca de um caractere altera todos os saldos dali em diante.

!!! exemplo "Exemplo: o trecho `ABBA`"

    Cada nó mostra o par (soma, menor saldo):

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc473/f-1.svg){ .diagrama }
    </figure>

    Na raiz, $\mathit{menor} = \min(0,\; 0 + (-1)) = -1$, e a resposta é `No`. O culpado é o prefixo `ABB`, embora a soma total seja $0$. Se a terceira letra virar `A`, a metade direita passa a ser $(2, 0)$, a raiz vira $(2, 0)$ e a resposta passa a ser `Yes`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="A/AB Insertion"
--8<-- "editoriais/abc473/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Exigir também que a soma final seja $0$, como nos parênteses balanceados. Aqui podem sobrar letras `A`.

    -   Juntar os nós fora de ordem. A operação não é comutativa, e na versão iterativa os nós da direita são acumulados à parte.

    -   Usar $+\infty$ na soma do elemento neutro. O neutro é $(0, 0)$, já que `menor` conta o prefixo vazio.

    -   Esquecer a leitura rápida, com até $5 \cdot 10^5$ caracteres e $2 \cdot 10^5$ consultas.

**No guia:** [Seção 5.5](../../05-estruturas-de-dados/segtree.md) e [Seção 5.7](../../05-estruturas-de-dados/segtree-adaptar.md), que tem um nó para parênteses balanceados.

**Testes:** o exemplo oficial; todas as strings com até $10$ letras, contra o conjunto das que se obtêm fazendo as inserções; $5000$ casos com trocas e consultas contra esse mesmo conjunto; e $20$ casos com $N = Q = 3000$ contra uma varredura do trecho. Com $N$ e $Q$ máximos, o tempo ficou abaixo de $0{,}1$ s. Sem envio ao juiz.
