---
title: "Baralho Alho"
description: "Editorial em português de Baralho Alho, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Baralho Alho

<!-- editorial:sbc2025/b -->

## Enunciado resumido

Um embaralhador leva a carta da posição $i$ para a posição $p_i$, sempre com a mesma permutação $p$. Dadas a sequência inicial $A$ e a final $B$ (pode haver cartas iguais), qual é o menor número de usos que leva $A$ a $B$? Imprima `IMPOSSIVEL` se não há nenhum e `DEMAIS` se o menor passa de $10^9$. **Limites:** $n \le 10^6$; cartas de $1$ a $10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Olhe para um ciclo da permutação. O que $k$ usos fazem com as cartas dele?

??? dica "Dica 2"

    Que giros levam as cartas de $A$ às de $B$ em um ciclo? Com cartas repetidas pode haver mais de um: como eles se relacionam?

??? dica "Dica 3"

    Cada ciclo dá uma congruência em $k$, com módulos que não são primos entre si. Como descobrir se elas se contradizem antes de calcular a solução?

## Solução

**Cada ciclo é independente.** Num ciclo de tamanho $c$ da permutação, $k$ usos giram as cartas $k$ posições. Escreva as cartas de $A$ e de $B$ na ordem do ciclo: $B$ tem de ser $A$ girada.

**Quais giros servem.** Procure $A$ dentro de $B$ repetida duas vezes, com KMP. A primeira ocorrência dá um giro $g$. Com cartas repetidas, outros giros também servem: exatamente os que diferem de $g$ por múltiplos do período $t$ do ciclo, que também sai da função de prefixo. O ciclo exige $k \equiv g \pmod{t}$.

**Juntar as congruências.** É o teorema chinês do resto, com duas dificuldades: os módulos não são primos entre si, e o produto deles pode ser gigantesco. Separe cada módulo em potências de primos. Para cada primo, guarde a maior potência e confira se as outras concordam com ela; se alguma não concorda, é `IMPOSSIVEL`.

**IMPOSSIVEL ou DEMAIS?** Sem conflitos, sempre há solução, e as potências que sobraram são primas entre si. Junte-as uma a uma, mantendo a menor solução $x$ e o produto $l$ dos módulos já usados. Quando $l$ passa de $10^9$, só o próprio $x$ ainda pode servir: a solução seguinte é $x + l$. Se $x$ falha em alguma congruência restante, a resposta é `DEMAIS`. Decidir os conflitos *antes* é o que permite distinguir os dois casos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n} \text{ na prática}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Baralho Alho"
--8<-- "editoriais/sbc2025/b.cpp"
```

**No guia:** Seções [14.3](../../14-strings/kmp.md) e [10.7](../../10-teoria-dos-numeros/crt.md).
