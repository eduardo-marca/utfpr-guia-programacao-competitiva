---
title: "Linhas Telefônicas"
description: "Editorial em português de Linhas Telefônicas, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Linhas Telefônicas

<!-- editorial:sbc2026/j -->

## Enunciado resumido

Há $N$ empresas e $M$ linhas dirigidas. Uma linha $(U, L, R, X, K)$ leva da empresa $U$ a qualquer empresa $i$ de $L$ a $R$, com custo $X + (i - L) \cdot K$, que nunca é negativo. Calcule a soma das distâncias mínimas da empresa $1$ às empresas $A$ e $B$, ou $-1$ se alguma for inalcançável. **Limites:** $N, M \le 10^5$; $0 \le X \le 10^{13}$; $|K| \le 10^8$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Não dá para criar todas as arestas. Depois que a empresa $U$ tem a distância definitiva, que função de $i$ a linha oferece às empresas do intervalo?

??? dica "Dica 2"

    O Dijkstra só precisa inserir uma dessas funções em um intervalo, achar o vértice não visitado de menor valor e removê-lo. Que estrutura guarda retas em intervalos?

??? dica "Dica 3"

    Em um nó com uma reta só, onde está o menor valor entre os vértices não visitados? O que guardar para achar o mínimo de toda a árvore?

## Solução

**O tamanho do grafo.** Com até $10^{10}$ arestas, não dá para criá-las. Quando $K = 0$, o truque conhecido é ligar $U$ aos nós de uma *segment tree*. Aqui o custo muda dentro do intervalo, e ele não serve.

**Uma tentativa que falha.** Pôr no heap uma entrada por linha, com o seu melhor destino ainda não visitado, parece bom. Mas, quando outra linha visita esse destino, a entrada precisa andar para o próximo. Com muitas linhas sobre os mesmos vértices, todas andam a cada passo, e o total pode chegar a $NM$.

**Linhas são retas.** Depois que $U$ sai do Dijkstra com distância $d$, a linha oferece ao vértice $i$ o valor $K i + (d + X - L K)$: uma reta em $i$, válida em $[L, R]$. O Dijkstra só precisa de três operações:

1.  inserir uma reta num intervalo;

2.  achar o vértice não visitado com o menor valor;

3.  remover um vértice.

**Li Chao com mínimo global.** A primeira operação é a da Li Chao tree com segmentos: cada nó guarda *uma* reta, e a melhor reta de um vértice está em algum nó acima dele. Acrescente a cada nó o primeiro e o último vértice ainda não visitados do seu intervalo. O menor valor da reta do nó está num desses dois extremos: no primeiro se $K \ge 0$, no último se $K < 0$. O mínimo do nó é o menor entre esse valor e os mínimos dos filhos, e a raiz tem o mínimo global. Remover um vértice só atualiza os extremos e os mínimos no caminho até a raiz; as retas continuam onde estão.

**Por que o Dijkstra vale.** Todo custo dentro do intervalo é não negativo, então nenhuma reta nova oferece menos do que $d$.

**Tamanho dos números.** Um caminho tem até $10^5$ arestas de custo até cerca de $2 \cdot 10^{13}$: as distâncias ficam perto de $2 \cdot 10^{18}$, e a soma das duas, de $4 \cdot 10^{18}$. Cabe em `long long`, mas com pouca folga. Fora do seu intervalo uma reta pode até ser negativa; por isso ela só é avaliada dentro dele.

<div class="complexidade" markdown>

**Tempo:** $\bigO{M \log^2 N + N \log N}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Linhas Telefônicas"
--8<-- "editoriais/sbc2026/j.cpp"
```

**No guia:** Seções [7.5](../../07-grafos/menor-caminho.md) e [6.10](../../06-programacao-dinamica/otimizacoes.md).
