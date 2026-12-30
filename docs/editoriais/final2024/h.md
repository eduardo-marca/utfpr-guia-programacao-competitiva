---
title: "Heraclosures"
description: "Editorial em português de Heraclosures, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Heraclosures

<!-- editorial:final2024/h -->

## Enunciado resumido

Há $N$ funções, e $M$ chamadas entre elas, sem ciclos. O tempo de uma função é o seu tempo próprio $B_i$ mais os tempos das que ela chama, com repetição. Processe $E$ eventos: mudar um $B_i$ ou perguntar o tempo total de uma função. Imprima $\sum k \cdot T(i_k)$, com $k$ o número da pergunta, módulo $10^9 + 7$. **Limites:** $N, M \le 8000$; $E \le 10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se você soubesse o número de caminhos de cada função a cada outra, quanto custaria corrigir uma resposta por causa de uma mudança?

??? dica "Dica 2"

    Recalcular tudo a cada mudança é caro, e acumular todas as mudanças também. O que há no meio?

??? dica "Dica 3"

    Recalcule os totais só depois de $B$ mudanças pendentes. Que $B$ equilibra os dois custos?

## Solução

**Dois extremos.** Recalcular tudo a cada mudança custa $\bigO{N + M}$ por evento. Por outro lado, se $c[i][j]$ é o número de caminhos de $i$ a $j$, uma mudança de $\delta$ em $B_j$ soma $\delta \cdot c[i][j]$ ao tempo de $i$. Isso responde uma pergunta em $\bigO{1}$ por mudança pendente, mas as mudanças se acumulam.

**O meio-termo.** Guarde as mudanças pendentes numa lista. A pergunta usa o último total calculado e soma a contribuição de cada pendente. Quando a lista chega a $B$ mudanças, recalcule todos os totais na ordem topológica e a esvazie. O custo é de $\bigO{E \cdot B}$ nas perguntas e $\bigO{\frac{E}{B} (N + M)}$ nos recálculos: com $B$ perto de $\sqrt{N + M} \approx 126$, são cerca de $10^8$ operações em cada parte.

**A matriz de caminhos.** Com as funções em ordem topológica, a linha de $i$ é a soma das linhas das que ela chama, mais $1$ na diagonal: $\bigO{N M}$ ao todo, ou $6{,}4 \cdot 10^7$. Só a metade de baixo é diferente de zero, e guardar só ela reduz a memória de $256$ para $128$ megabytes.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N M + E \sqrt{N + M}}$

**Memória:** $\bigO{N^2}$

</div>

## Código

```cpp title="Heraclosures"
--8<-- "editoriais/final2024/h.cpp"
```

**No guia:** Seções [5.9.1](../../05-estruturas-de-dados/sqrt.md#sqrt-operacoes) e [7.4](../../07-grafos/topologica.md).
