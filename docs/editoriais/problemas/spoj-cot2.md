---
title: "Count on a tree II"
description: "Editorial em português de Count on a tree II, do SPOJ."
problema: https://www.spoj.com/problems/COT2/
---

# Count on a tree II

<!-- editorial:problema -->

## Enunciado resumido

Uma árvore tem $N$ vértices, cada um com um peso inteiro. Responda $M$ perguntas $(u, v)$: quantos pesos **diferentes** existem no caminho de $u$ até $v$?

**Limites:** $N \le 40\,000$ e $M \le 100\,000$. Tempo de 1,2 segundo e memória de 1536 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Resolva primeiro em um vetor: quantos valores diferentes há em $a[l..r]$, com todas as perguntas conhecidas antes? Procure o algoritmo de Mo.

??? dica "Dica 2"

    Para usar isso na árvore, o caminho precisa virar um trecho de uma lista. O que acontece se cada vértice for anotado ao entrar **e** ao sair na DFS?

??? dica "Dica 3"

    Em um trecho dessa lista, um vértice que entrou e saiu aparece duas vezes. O que fazer com ele?

## Solução

**Por que a ideia direta falha.** Percorrer o caminho em cada pergunta custa até $40\,000$ passos. Com $10^5$ perguntas, são $4 \cdot 10^9$. E, sabendo quantos pesos diferentes há em duas partes do caminho, não dá para saber quantos há na união, então somas parciais não ajudam.

**O algoritmo de Mo em um vetor.** Mantemos uma janela $[l, r]$ e um contador de cada valor. Mover uma ponta em um passo custa $\bigO{1}$. Se as perguntas forem ordenadas pelo bloco de $l$ e, dentro do bloco, por $r$, o total de passos fica perto de $n\sqrt{M}$, e não de $n \cdot M$.

**Transformar caminhos em trechos.** Faça uma DFS e anote cada vértice duas vezes: ao entrar e ao sair. Uma subárvore que foi visitada por completo dentro do trecho aparece com todos os seus vértices **duas** vezes. Se vértices com duas aparições forem ignorados, sobra só o caminho.

Suponha que $u$ é visitado antes de $v$, e seja $w$ o ancestral comum mais baixo dos dois:

- se $w = u$, o trecho vai da **entrada** de $u$ até a entrada de $v$;
- se não, vai da **saída** de $u$ até a entrada de $v$. O vértice $w$ não aparece nesse trecho e é somado à parte.

Na janela do Mo, cada passo **inverte** a presença de um vértice: se ele estava fora, entra; se estava dentro, sai. Assim, a segunda aparição cancela a primeira.

!!! exemplo "Exemplo: a segunda pergunta oficial, de 7 a 8"

    <figure class="figura" markdown="span">
    ![Árvore com o caminho 7, 3, 1, 4, 8 destacado e a lista de entradas e saídas da DFS, com o trecho das posições 9 a 12.](../../assets/figuras/editoriais/problemas/spoj-cot2.svg){ .diagrama }
    </figure>

    O ancestral comum é o vértice $1$. O trecho vai da saída de $7$, na posição $9$, até a entrada de $8$, na posição $12$: vértices $7, 3, 4, 8$. Somando o vértice $1$, temos o caminho completo.

    Os pesos são $7, 9, 3, 7$ e $105$. São $4$ diferentes.

**Detalhes que importam.** Os pesos podem ser grandes, então são trocados por posições entre $0$ e $N - 1$. A DFS é feita sem recursão, porque a árvore pode ser uma linha com $40\,000$ vértices.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \sqrt{M} + (N + M) \log N}$

**Memória:** $\bigO{N \log N + M}$

</div>

O tamanho de bloco usado é $2N / \sqrt{M}$, que equilibra os passos das duas pontas.

## Código

```cpp title="Count on a tree II"
--8<-- "editoriais/problemas/spoj-cot2.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer de somar o ancestral comum quando ele não é $u$, ou esquecer de **tirá-lo** depois da resposta.

    -   Não trocar $u$ e $v$ quando $v$ é visitado primeiro.

    -   Usar um `map` para contar os pesos. Cada passo da janela ficaria muito mais lento.

    -   Encolher a janela antes de aumentar. Ela pode ficar com $l > r + 1$ no meio do caminho.

**No guia:** [Seção 8.6](../../08-arvores/mo.md) (Mo em árvores) e [Seção 8.3](../../08-arvores/lca.md) (LCA).

**Testes:** o caso oficial, 300 árvores aleatórias com 20 perguntas cada contra uma força bruta e três árvores com $N = 40\,000$ e $M = 100\,000$: uma linha, uma quase linha e uma aleatória (até 0,22 s). Sem envio ao juiz.
