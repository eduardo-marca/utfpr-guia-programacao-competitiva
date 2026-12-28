---
title: "Cascading Grid"
description: "Editorial em português de Cascading Grid, do AtCoder Beginner Contest 472."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Cascading Grid

<!-- editorial:abc472/g -->

## Enunciado resumido

Cada célula de uma grade $H \times W$ tem `+`, `-` ou `#`. Uma operação escolhe uma célula que não seja `#` e transforma em `#` todas as que podem ser alcançadas a partir dela, incluindo ela mesma, com passos para a esquerda, para a direita e para baixo, sem passar por `#`. Podemos fazer quantas operações quisermos, inclusive nenhuma. Qual é o maior valor final de (quantidade de `+`) menos (quantidade de `-`)?

**Limites:** $1 \le H, W \le 30$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Esqueça a ordem das operações. Que conjuntos de células podem sobrar no fim?

??? dica "Dica 2"

    Se uma célula sobra, o que se pode dizer das vizinhas à esquerda, à direita e acima dela?

??? dica "Dica 3"

    Cada `+` que fica vale $1$, cada `-` que fica custa $1$, e ficar com uma célula obriga a ficar com outras. Esse é um modelo clássico de corte mínimo.

## Solução

**Passo 1: descrever o que pode sobrar.** Dizemos que $a$ *derruba* $b$ se $b$ é vizinha de $a$ à esquerda, à direita ou abaixo, e nenhuma das duas é `#` na grade inicial. Um conjunto de células pode ser o que sobra no fim se e só se vale a regra:

se $b$ sobra e $a$ derruba $b$, então $a$ também sobra.

-   *A regra é necessária.* Quando uma operação apaga $a$, ela também chega a $b$, a não ser que $b$ já esteja apagada. Nos dois casos, $b$ não sobra.

-   *A regra é suficiente.* Dado um conjunto que a respeita, aplicamos a operação em cada célula que queremos apagar e que ainda não foi apagada. Pela regra, uma célula apagada só derruba células que também queremos apagar. A operação nunca atinge uma célula que deve sobrar.

A ordem das operações sumiu. Resta escolher um conjunto que respeite a regra e tenha a maior soma, com `+` valendo $1$ e `-` valendo $-1$.

**Passo 2: reconhecer a seleção de projetos.** Cada célula é um projeto: manter um `+` dá lucro $1$, e manter um `-` custa $1$. Os requisitos são “manter $b$ obriga a manter $a$”. Montamos uma rede com fonte $s$ e sumidouro $t$:

-   $s \to v$ com capacidade $1$, para cada `+`;

-   $v \to t$ com capacidade $1$, para cada `-`;

-   de cada célula para as vizinhas à esquerda, à direita e *acima* que não são `#`, com capacidade infinita.

**Passo 3: por que o corte dá a resposta.** Em um corte, as células do lado de $s$ são as mantidas. Uma aresta infinita que saísse desse lado custaria demais, então um corte mínimo sempre respeita os requisitos. O custo dele é a quantidade de `+` apagados mais a de `-` mantidos. Logo,

$$
(\text{`+` mantidos}) - (\text{`-` mantidos}) =
(\text{total de `+`}) - (\text{custo do corte}),
$$

e o maior valor é o total de `+` menos o corte mínimo, que é igual ao fluxo máximo.

**Por que a ideia ingênua falha.** Parece natural aplicar uma operação sempre que ela melhora o valor, e parar quando nenhuma melhora. Nesta grade, de valor $3 - 4 = -1$, isso não funciona:

<figure class="figura" markdown="span">
![Figura explicada no texto](../../assets/figuras/editoriais/abc472/g-1.svg){ .diagrama }
</figure>

Operar em um dos lados de cima apaga dois `-` e os três `+`, e o valor cai para $-2$. Operar embaixo deixa $-4$. Nenhuma operação sozinha ajuda. Mas operar nos dois lados apaga tudo e deixa $0$, que é a resposta. Os três `+` são perdidos uma vez só, e o corte mínimo enxerga essa perda compartilhada.

!!! exemplo "Exemplo: segundo exemplo do enunciado"

    A grade e a rede. O `+` da última linha tem `#` dos lados e acima, e não exige nada.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc472/g-2.svg){ .diagrama }
    </figure>

    O único caminho aumentante sai do `+` de cima e passa por um `-` (traço grosso). Depois dele, $s$ só chega ao `+` de baixo, que não leva a lugar nenhum. O fluxo é $1$, e a resposta é $2 - 1 = 1$. Ela corresponde a apagar as duas primeiras linhas e manter o `+` isolado.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(HW)^2}$

**Memória:** $\bigO{HW}$

</div>

As capacidades que limitam o fluxo são $1$, e ele não passa da menor das duas quantidades, a de `+` e a de `-`, que é no máximo $450$. Cada busca percorre uma rede com $\bigO{HW}$ arestas. Por isso o Ford-Fulkerson simples basta, com poucos milhões de passos.

## Código

```cpp title="Cascading Grid"
--8<-- "editoriais/abc472/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Inverter o sentido das arestas infinitas. A operação desce, mas a obrigação de *manter* sobe.

    -   Esquecer que apagar tudo é permitido. A resposta nunca é negativa, e o corte já inclui esse caso.

    -   Ligar células através de um `#`. Ele bloqueia o alcance nos três sentidos.

    -   Escolher a melhor operação de cada vez, sem desfazer. É o erro mostrado acima.

**No guia:** [Seção 9.4](../../09-fluxo-e-emparelhamento/corte-minimo.md), no trecho sobre seleção de projetos, e [Seção 9.1](../../09-fluxo-e-emparelhamento/conceitos.md). Para redes maiores, use [Seção 9.3](../../09-fluxo-e-emparelhamento/dinic.md).

**Testes:** os 3 exemplos oficiais, a grade em que nenhuma operação sozinha compensa, $20000$ grades com até $12$ células contra a busca em todos os estados alcançáveis, e 4 grades $30 \times 30$ com resposta conhecida. Sem envio ao juiz.
