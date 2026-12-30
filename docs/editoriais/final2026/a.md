---
title: "Antonia's Ants"
description: "Editorial em português de Antonia's Ants, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Antonia's Ants

<!-- editorial:final2026/a -->

## Enunciado resumido

Interativo. Pinte $N$ doces em fila com o menor número de cores, de modo que a sequência de cores vista por uma formiga determine o caminho dela. A formiga começa em qualquer doce, anda sempre para um vizinho e passa por todos. Depois, reconstrua os caminhos de $Q$ sequências. **Limites:** $N \le 10^5$, $Q \le 100$ e soma dos tamanhos até $4 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Por que uma cor não basta? O que a formiga vê dos dois lados de um doce, e o que isso deveria revelar?

??? dica "Dica 2"

    Existe um padrão com só duas cores em que os dois vizinhos de qualquer doce são diferentes?

??? dica "Dica 3"

    Falta descobrir o início. Quando a fila pintada é igual ao próprio reverso, há confusão. Como evitar isso com $N$ par?

## Solução

**Uma cor não basta.** O caminho da esquerda para a direita e o contrário dariam a mesma sequência.

**Duas bastam.** No padrão $1\,1\,2\,2\,1\,1\,2\,2 \ldots$, os dois vizinhos de qualquer doce têm cores *diferentes*. Conhecida a posição, a próxima cor diz para que lado a formiga foi. Só o início fica em dúvida.

**O início.** Dois inícios possíveis levam a caminhos iguais a menos de um deslocamento ou de um espelhamento do padrão. Como a formiga passa por todos os doces, o deslocamento se descobre: o trecho visitado é a fila inteira. O espelhamento só engana se a fila pintada é igual ao próprio reverso, como $1\,2\,2\,1$.

**Onde começar o padrão.** O padrão só se espelha em torno do meio de uma dupla de cores iguais. Com $N$ ímpar, o meio da fila é um doce, e não há problema. Com $N$ par, o meio fica entre dois doces, e escolhemos o começo para que eles tenham cores diferentes: $1\,1\,2\,2$ para $N = 4$ e $1\,2\,2\,1\,1\,2$ para $N = 6$.

**Reconstruir.** Simule a partir de cada início com a cor certa, no padrão infinito. Vale o que visita exatamente $N$ posições e começa na mesma fase do padrão que a nossa fila.

!!! cuidado "Cuidado"

    Três cores ($1\,2\,3\,1\,2\,3 \ldots$) funcionam e são mais fáceis de achar, mas não são o mínimo. A frase do exemplo 2, de que existe solução com menos de quatro, não diz quantas são.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + \sum M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Antonia's Ants"
--8<-- "editoriais/final2026/a.cpp"
```

**No guia:** [Seção 16.1](../../16-topicos-adicionais/interativos.md).
