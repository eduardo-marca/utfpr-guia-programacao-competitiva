---
title: "Tree Reduction Game"
description: "Editorial em português de Tree Reduction Game, do Codeforces Round 1130 (Div. 2)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Tree Reduction Game

<!-- editorial:cf2272/f -->

## Enunciado resumido

Alice e Bob jogam em uma árvore de $n$ vértices que tem sempre uma raiz. Na sua vez, o jogador escolhe um filho $v$ da raiz atual e faz uma destas operações:

-   torna $v$ a nova raiz;

-   apaga a subárvore de $v$ inteira.

Pais e filhos são sempre relativos à raiz atual, e cada vértice pode ser raiz no máximo uma vez no jogo. Quem não tem jogada perde. Alice começa, mas Bob escolhe a raiz inicial.

Diga quem vence se os dois jogam da melhor forma. Se for Bob, imprima também, em ordem crescente, todas as raízes iniciais com que ele vence.

**Limites:** até $10^4$ casos de teste; $2 \le n \le 5 \cdot 10^5$; a soma dos $n$ é no máximo $5 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A raiz vai de $u$ para o filho $v$. O que ainda se pode fazer com o lado de $u$? O tamanho dele importa?

??? dica "Dica 2"

    Suponha que mudar a raiz para qualquer filho seja uma jogada ruim. Então os dois só apagam. O que decide o jogo?

??? dica "Dica 3"

    Você tem uma resposta para cada vértice *e* cada vizinho de onde se chegou a ele. Como calcular todas em tempo linear?

## Solução

**Observação 1: não há volta.** Quando a raiz passa de $u$ para $v$, o vértice $u$ vira filho de $v$. Ele não pode ser raiz de novo, então a única jogada possível com esse lado é apagá-lo. Tudo o que está atrás de $u$ virou uma ficha: serve para gastar uma vez, e o tamanho não importa.

**Observação 2: os filhos chegam inteiros.** Na raiz $v$, só se apagam subárvores de filhos de $v$, por inteiro. As que restam estão intactas. A situação ao entrar em $w$ vindo de $v$ depende, portanto, só do par $(v, w)$, e não do que aconteceu antes.

Diga que $w$ é **ruim a partir de $v$** se quem recebe a vez com a raiz em $w$, tendo a raiz vindo de $v$, perde.

**Observação 3: a paridade do grau.** Considere a raiz em $v$. Ela tem $\mathit{grau}(v)$ vizinhos, contando a ficha do lado de onde se veio.

-   *Se há um vizinho $w \ne u$ ruim a partir de $v$*, em que $u$ é o vértice de onde se veio, quem joga muda a raiz para $w$ e vence.

-   *Se não há*, mudar a raiz entrega a vitória ao adversário. Os dois preferem apagar, uma subárvore por vez, e quem não tiver mais nenhuma perde. Quem joga perde exatamente quando $\mathit{grau}(v)$ é par. Apagar subárvores não cria vizinhos ruins, então a situação não muda no meio do caminho.

Resumindo:

*$v$ é ruim a partir de $u$ se $\mathit{grau}(v)$ é par e nenhum vizinho $w \ne u$ é ruim a partir de $v$.*

A raiz inicial segue a mesma regra, sem o $u$: Bob vence começando em $v$ se $\mathit{grau}(v)$ é par e nenhum vizinho é ruim a partir de $v$.

**Calcular tudo em tempo linear.** Aplicar a regra a partir de cada raiz inicial custa $\bigO{n^2}$. Usamos *rerooting*. Enraizamos a árvore no vértice 1 e guardamos $\mathit{ruins}[v]$, o número de vizinhos ruins a partir de $v$:

1.  *Subida*, das folhas para a raiz: descobrimos se cada $v$ é ruim a partir do pai. Nesse momento, $\mathit{ruins}[v]$ conta só os filhos, que é o que a regra pede.

2.  *Descida*, da raiz para as folhas: descobrimos se o pai $p$ é ruim a partir do filho $v$. A regra manda ignorar $v$, então descontamos $v$ de $\mathit{ruins}[p]$, que já está completo. O resultado entra em $\mathit{ruins}[v]$.

O desconto funciona porque guardamos uma *contagem*. Com um simples “existe vizinho ruim”, não daria para retirar um deles.

!!! exemplo "Exemplo: quarto caso do exemplo oficial"

    No caminho $1 - 2 - 3 - 4 - 5$, as pontas têm grau $1$, ímpar, e nunca são ruins. Uma seta de $v$ para $w$ indica que $w$ é ruim a partir de $v$, e os vértices cinza são as raízes com que Bob vence:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/cf2272/f-1.svg){ .diagrama }
    </figure>

    O vértice 2 é ruim a partir do 3: o grau é par, e o outro vizinho é uma ponta. Pelo mesmo motivo, o 4 é ruim a partir do 3. Já o 3 não é ruim a partir do 2, porque dele se vai para o 4. Falta conferir a partir das pontas: o 2 é ruim a partir do 1, pois o 3 não é ruim a partir dele, e o mesmo vale para o 4 a partir do 5. Bob vence em 2 e em 4, que têm grau par e nenhuma seta saindo.

!!! nota "Observação"

    A regra tem uma leitura conhecida. Vértices de grau ímpar nunca são ruins, então ninguém ganha indo para eles, e podemos descartá-los. No que sobra, o jogo é andar por vértices ainda não visitados até não poder mais. Bob vence começando em $v$ exatamente quando algum emparelhamento máximo da floresta de vértices de grau par deixa $v$ de fora.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Tree Reduction Game"
--8<-- "editoriais/cf2272/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer a ficha do lado de onde se veio. Fora da raiz inicial, o número de jogadas de apagar é o de filhos *mais um*, isto é, o grau.

    -   Usar só a paridade do grau. No exemplo, o vértice 3 tem grau par, e Bob perde se começar nele.

    -   Não descontar o filho $v$ na descida. O valor do pai dependeria do próprio $v$.

    -   Fazer uma DFS recursiva em um caminho com $5 \cdot 10^5$ vértices, que pode estourar a pilha. O código usa a ordem de uma BFS.

    -   Imprimir a quantidade e a lista quando Alice vence. Nesse caso, a saída é só o nome.

**No guia:** [Seção 13.1](../../13-teoria-dos-jogos/imparciais.md) (posições de vitória e de derrota) e [Seção 8.7](../../08-arvores/rerooting.md). Sobre emparelhamentos, veja a [Seção 9.5](../../09-fluxo-e-emparelhamento/emparelhamento.md) e a [Seção 6.7](../../06-programacao-dinamica/arvores.md).

**Testes:** o exemplo oficial, todas as árvores com $n \le 6$ e 1000 árvores aleatórias com $n$ de $7$ a $9$ contra o jogo resolvido por busca exaustiva, e caminhos com $499999$ e $500000$ vértices. A leitura da nota, com emparelhamentos, foi conferida à parte nas árvores com $n \le 7$. Sem envio ao juiz.
