---
title: "Férias Cansativas"
description: "Editorial em português de Férias Cansativas, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Férias Cansativas

<!-- editorial:sbc2023/f -->

## Enunciado resumido

William tem disposição $d$, uma lista de $c$ atividades cansativas (a $i$-ésima gasta $c_i$) e uma de $r$ revigorantes (a $i$-ésima devolve $r_i$), cada lista numa ordem fixa. A cada passo, se a próxima cansativa cabe na disposição atual, ele a faz; senão, faz a próxima revigorante. Quando as cansativas acabam, faz as revigorantes que restam. Quantas atividades ele faz? **Limites:** $d, c_i, r_i \le 10^5$; $c, r \le 10^4$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Que informação basta para saber qual é a próxima atividade? Pense em um índice para cada lista.

??? dica "Dica 2"

    Escreva a condição de fazer uma cansativa. Todos os outros casos em que ainda há revigorantes podem ser tratados juntos?

## Solução

Simule com um índice em cada lista. O laço só tem três casos: cabe a cansativa; não cabe (ou acabou), mas há revigorante; nenhum dos dois, e termina. Escrito assim, as revigorantes que sobram no fim entram no segundo caso, sem tratamento especial.

**Cuidado.** A disposição pode chegar a zero: a comparação é $c_i \le d$. E ela pode passar de $10^9$ quando há muitas revigorantes ($10^4$ de $10^5$ cada); `long long` evita ter de pensar nisso.

<div class="complexidade" markdown>

**Tempo:** $\bigO{c + r}$

**Memória:** $\bigO{c + r}$

</div>

## Código

```cpp title="Férias Cansativas"
--8<-- "editoriais/sbc2023/f.cpp"
```

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md).
