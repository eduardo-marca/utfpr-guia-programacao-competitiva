---
title: "Favorite Tree"
description: "Editorial em português de Favorite Tree, da Final Brasileira de 2022."
problema: https://codeforces.com/gym/104252/problem/F
---

# Favorite Tree

<!-- editorial:problema -->

## Enunciado resumido

São dadas duas árvores, $T_1$ e $T_2$. Existe um pedaço conexo de $T_1$ com exatamente a mesma forma de $T_2$? Os números dos vértices não importam, só as ligações. Imprima `Y` ou `N`.

**Limites:** cada árvore tem de $1$ a $100$ vértices. Os limites são os do caderno da prova. O tempo limite está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escolha um vértice de $T_2$ como raiz e tente colocá-lo em cima de cada vértice de $T_1$. O que precisa acontecer com os filhos dele?

??? dica "Dica 2"

    Cada filho precisa de um vizinho **diferente** em $T_1$, e a subárvore do filho precisa caber ali. Isso é uma pergunta menor do mesmo tipo.

??? dica "Dica 3"

    Escolher um vizinho para cada filho não pode ser feito na pressa. Que problema clássico distribui filhos entre vizinhos permitidos?

## Solução

**Por que testar tudo falha.** Tentar todas as formas de associar os vértices de $T_2$ aos de $T_1$ dá uma quantidade enorme de casos, mesmo com $20$ vértices.

**Encaixar a partir da raiz.** Escolha o vértice $1$ de $T_2$ como raiz. Se existe uma cópia de $T_2$ em $T_1$, essa raiz está em cima de **algum** vértice de $T_1$. Testamos todos.

Suponha que o vértice $v$ de $T_2$ foi colocado em cima do vértice $u$ de $T_1$. Cada filho de $v$ precisa ir para um vizinho de $u$, dois filhos não podem usar o mesmo vizinho, e nenhum pode voltar para o vizinho $p$ de onde viemos. Definimos:

> $\text{cabe}(u, p, v)$: a subárvore de $v$ cabe em $T_1$, com $v$ em cima de $u$ e sem usar o vizinho $p$.

O filho $c$ pode ir para o vizinho $w$ quando $\text{cabe}(w, u, c)$ é verdade. Como a subárvore de $c$ é menor, a recursão termina.

**Por que não escolher o primeiro que serve.** Veja a figura: a raiz $r$ vai em cima de $u$.

<figure class="figura" markdown="span">
![T1: o vértice u tem os vizinhos a e b, e a tem o vizinho x. T2: a raiz r tem os filhos 1 e 2, e 2 tem o filho 3.](../../assets/figuras/editoriais/problemas/final2022-f.svg){ .diagrama }
</figure>

O filho $1$ não tem filhos e cabe em $a$ ou em $b$. O filho $2$ tem um filho e só cabe em $a$. Se o filho $1$ pega $a$, o filho $2$ fica sem lugar, e a resposta sairia `N`, o que está errado.

**Emparelhamento.** O que queremos é dar um vizinho diferente a cada filho, respeitando os pares permitidos. Isso é um **emparelhamento bipartido**, com os filhos de um lado e os vizinhos do outro. O algoritmo de Kuhn resolve: quando um filho quer um vizinho ocupado, ele pede que o dono atual procure outro. No exemplo, o filho $2$ quer $a$, o filho $1$ muda para $b$, e tudo se encaixa.

Vizinhos de $u$ podem sobrar, porque $T_1$ pode ter mais vértices que $T_2$.

**Não repetir contas.** O resultado de $\text{cabe}(u, p, v)$ é guardado. Só importam os $p$ que são vizinhos de $u$, além de "nenhum", então há no máximo $3 n_1 \cdot n_2$ estados, perto de $30\,000$.

!!! exemplo "Exemplo: o segundo caso oficial"

    $T_1$ é uma estrela com centro $2$, e $T_2$ é o caminho $1, 2, 3, 4$, com raiz $1$.

    A raiz tem um filho, que tem um filho, que tem um filho. Em $T_1$, começando em uma ponta, vamos para o centro e depois para outra ponta. De lá, o único vizinho é o centro, de onde viemos. O último vértice não cabe, e começar pelo centro é pior. A resposta é `N`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n_1^2 \cdot n_2^2}$

**Memória:** $\bigO{n_1^2 \cdot n_2}$

</div>

O limite de tempo é folgado: na prática, os vértices com muitos vizinhos são poucos.

## Código

```cpp title="Favorite Tree"
--8<-- "editoriais/problemas/final2022-f.cpp"
```

!!! cuidado "Erros comuns"

    -   Dar a cada filho o primeiro vizinho que serve, sem deixar que ele mude depois.

    -   Permitir que um filho volte para o vizinho de onde viemos. O mesmo vértice de $T_1$ seria usado duas vezes.

    -   Enraizar $T_1$ uma vez só e olhar apenas para baixo. A cópia de $T_2$ pode crescer em qualquer direção.

    -   Confundir com isomorfismo de subárvores completas. Aqui podem sobrar vizinhos.

**No guia:** [Seção 8.12](../../08-arvores/subarvore-isomorfa.md) (uma árvore dentro de outra) e [Seção 9.5](../../09-fluxo-e-emparelhamento/emparelhamento.md) (emparelhamento bipartido).

**Testes:** os 3 casos oficiais, 700 pares de árvores aleatórias contra todas as associações possíveis (446 com resposta `Y`) e 6 pares de árvores grandes, com estrelas e vértices de muitos vizinhos (menos de 0,01 s). Sem envio ao juiz.
