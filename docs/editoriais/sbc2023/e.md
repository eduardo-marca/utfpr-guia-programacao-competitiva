---
title: "Extraindo Pólen"
description: "Editorial em português de Extraindo Pólen, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Extraindo Pólen

<!-- editorial:sbc2023/e -->

## Enunciado resumido

Há $n$ flores, a $i$-ésima com $f_i$ grãos de pólen. Uma por vez, cada abelha vai à flor com mais pólen e, se ela tem $p$ grãos, leva a soma dos dígitos de $p$. Quanto leva a $k$-ésima abelha? **Limites:** $n, f_i \le 10^6$; $k \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    São até $10^9$ abelhas, mas quantas quantidades diferentes de pólen existem?

??? dica "Dica 2"

    Guarde quantas flores têm cada quantidade e percorra os valores do maior para o menor. O que as próximas abelhas fazem com todas as flores do valor atual?

## Solução

**Uma fila de prioridade não basta.** São até $10^9$ abelhas. Mas flores com a mesma quantidade são iguais, e só há $10^6$ quantidades possíveis.

**Andar pelos valores.** Guarde `qtd[p]`, o número de flores com $p$ grãos, e percorra $p$ do maior para o menor. Quando chegamos em $p$, nenhuma flor tem mais que isso, então as próximas `qtd[p]` abelhas levam todas a soma dos dígitos de $p$, e essas flores passam para $p$ menos a soma. Como a soma é positiva, elas vão para um valor menor, que ainda será visitado. Se $k$ cabe em `qtd[p]`, achamos a resposta; senão, desconte e continue. Se o pólen acabar, a resposta é $0$.

**Cuidado.** `qtd[p]` nunca passa de $n$, porque cada flor é contada uma vez por valor.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + F} \text{, com } F = 10^6$

**Memória:** $\bigO{F}$

</div>

## Código

```cpp title="Extraindo Pólen"
--8<-- "editoriais/sbc2023/e.cpp"
```

**No guia:** [Seção 3.1](../../03-tecnicas-fundamentais/complexidade.md).
