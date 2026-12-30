---
title: "Divine Lights"
description: "Editorial em português de Divine Lights, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Divine Lights

<!-- editorial:final2026/d -->

## Enunciado resumido

São $N$ lâmpadas, acesas ou apagadas, e $N$ dias. No dia $i$, todas trocam de estado, menos a lâmpada $i$. Diga o menor e o maior número de lâmpadas acesas no fim de um dia. **Limite:** $N \le 2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Você precisa saber quais lâmpadas estão acesas, ou só quantas?

??? dica "Dica 2"

    Se todas trocassem, a quantidade passaria de $x$ para $N - x$. Que correção a lâmpada $i$ traz, e como saber o estado dela no dia $i$?

## Solução

Simular custa $\bigO{N^2}$, mas só a *quantidade* $x$ de acesas importa. Se todas trocassem, ela viraria $N - x$. A lâmpada $i$ não troca, e isso corrige a conta em $1$: soma um se ela está acesa e tira um se está apagada.

Falta saber o estado da lâmpada $i$ no começo do dia $i$. Ela trocou em todos os $i - 1$ dias anteriores, e basta a paridade desse número.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Divine Lights"
--8<-- "editoriais/final2026/d.cpp"
```

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md).
