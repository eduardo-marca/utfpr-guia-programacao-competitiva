---
title: "Candy Rush"
description: "Editorial em português de Candy Rush, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Candy Rush

<!-- editorial:final2023/c -->

## Enunciado resumido

Em uma sequência de $N$ valores de $1$ a $K$, ache o maior trecho contíguo em que todos os $K$ valores aparecem a mesma quantidade de vezes. **Limites:** $N, K \le 4 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Compare as contagens de dois prefixos. O que a diferença entre elas precisa ter para o trecho servir?

??? dica "Dica 2"

    Comparar vetores de $K$ contagens é caro. Dá para trocar cada valor por um número e olhar só para a soma?

??? dica "Dica 3"

    Que condição sobre os pesos faz um trecho equilibrado somar sempre o mesmo, não importa quantas cópias de cada valor ele tenha?

## Solução

**Prefixos.** Um trecho serve se as contagens dos dois prefixos diferem da *mesma* constante em todos os valores. Comparar vetores de $K$ contagens é caro demais. Usamos um hash.

**Pesos com soma zero.** Dê a cada valor um peso aleatório de 64 bits, com a soma de todos igual a zero (módulo $2^{64}$). Um trecho com $c$ cópias de cada valor soma $c \cdot 0 = 0$. Um trecho desequilibrado só soma zero por azar. Agora é o problema clássico do maior trecho de soma zero: para cada soma de prefixo, a primeira e a última posição em que ela aparece.

**Uma tentativa que falha.** Com pesos simples, como $1, 2, \ldots$, os trechos errados também somam zero. O sorteio é o que protege, e a semente vem do relógio para ninguém preparar um contraexemplo.

!!! nota "Observação"

    Há uma solução sem sorteio: guarde o vetor de contagens menos o seu mínimo, com um hash polinomial. O mínimo só muda quando todos os valores apareceram mais uma vez, e atualizar custa pouco.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N + K}$

</div>

## Código

```cpp title="Candy Rush"
--8<-- "editoriais/final2023/c.cpp"
```

**No guia:** [Seção 16.3](../../16-topicos-adicionais/aleatorizacao.md).
