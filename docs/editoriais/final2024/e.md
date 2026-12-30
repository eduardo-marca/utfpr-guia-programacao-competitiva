---
title: "Evereth Expedition"
description: "Editorial em português de Evereth Expedition, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Evereth Expedition

<!-- editorial:final2024/e -->

## Enunciado resumido

Uma permutação de $1$ a $N$ deve crescer até $N$ e depois decrescer (uma das partes pode ser vazia). Algumas posições foram apagadas e aparecem como $0$. Complete-a, ou imprima `*`. **Limite:** $N \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Onde pode estar o valor $1$? E o $2$, depois de tirar o $1$?

??? dica "Dica 2"

    Colocando os valores em ordem crescente, que único número descreve o estado?

??? dica "Dica 3"

    Quando chega a vez de um valor legível, a posição dele já é conhecida. Quantos estados sobram?

## Solução

**De fora para dentro.** O valor $1$ está numa das pontas. Tirando ele, o $2$ está numa das pontas do que resta, e assim por diante. Colocar os valores em ordem crescente é escolher, a cada passo, a primeira vaga da esquerda ou a última da direita. O estado é só quantos foram para a esquerda.

**Estados demais.** Sem olhar os números legíveis, há até $N$ estados por valor, e a DP seria quadrática. Mas um valor legível $v$, na posição $x$, entrega quase tudo. Quando ele entra, ou é o último da esquerda, e há $x$ valores à esquerda, ou é o último da direita, e há $N - x + 1$ à direita. São só **dois estados por valor legível**.

**De um legível ao próximo.** Dados dois estados seguidos, sabemos quantos valores ilegíveis vão para cada lado. A transição vale se essas quantidades não são negativas e se as vagas que eles ocupam estão mesmo apagadas, o que uma soma de prefixos responde em $\bigO{1}$. Depois do último legível, tudo o que resta está apagado, e qualquer distribuição serve.

**Refazer a resposta.** Guarde de qual estado veio cada um e volte, preenchendo os trechos.

**Uma tentativa que falha.** O guloso que põe cada ilegível na primeira vaga da esquerda não enxerga o próximo legível. Em $0\ 0\ 0\ 3\ 0$, ele começa com $1$ e $2$ à esquerda, e o $3$ não fica em nenhuma das duas pontas do que sobra. A solução é $1\ 4\ 5\ 3\ 2$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Evereth Expedition"
--8<-- "editoriais/final2024/e.cpp"
```

**No guia:** [Seção 6.1](../../06-programacao-dinamica/fundamentos.md).
