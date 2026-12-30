---
title: "Frangolino ali na mesa"
description: "Editorial em português de Frangolino ali na mesa, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Frangolino ali na mesa

<!-- editorial:sbc2025/f -->

## Enunciado resumido

Um robô garçom começa na mesa $1$ e recebe $q$ comandos, cada um com um número $x$. Com chance $1/2$ ele entende “vá para a mesa $x$”, e com chance $1/2$, “anote $x$ milanesas na mesa atual”. Para cada uma das $n$ mesas, qual é o número esperado de milanesas anotadas, módulo $10^9 + 7$? **Limites:** $n, q \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quanto o comando $t$ acrescenta, em média, à mesa $v$? De que probabilidade isso depende?

??? dica "Dica 2"

    Depois de cada comando, a chance de todas as mesas cai pela metade e só uma ganha algo. Como evitar atualizar todas?

??? dica "Dica 3"

    Escreva a chance como $c_v / 2^t$. Enquanto $c_v$ não muda, o que a mesa $v$ acumula é $c_v$ vezes uma soma que não depende dela.

## Solução

**Linearidade.** O comando $t$ anota $x_t$ milanesas na mesa $v$ quando o robô está em $v$ (chance $P_t(v)$) e entende “anote” (chance $1/2$, independente). O total esperado em $v$ é $\sum_t P_t(v) \cdot x_t / 2$.

**Como $P$ muda.** Depois do comando $t$, a chance de cada mesa cai pela metade, e a mesa $x_t$ ganha $1/2$. Fazer isso para todas as mesas custa $\bigO{n q}$.

**Tire o fator comum.** Escreva $P_t(v) = c_v / 2^t$. Agora $c_v$ só muda para a mesa do comando: $c_{x_t}$ aumenta $2^{t+1} / 2 = 2^t$ (contando os comandos a partir de $t = 0$). Enquanto $c_v$ está parado, a mesa $v$ acumula $c_v \sum_t x_t / 2^{t+1}$, uma soma que não depende de $v$. Guarde essa soma global em `s` e, para cada mesa, o valor de `s` na última vez em que ela foi acertada. Acerte a mesa antes de mudar $c_v$, e todas no fim.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + q}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Frangolino ali na mesa"
--8<-- "editoriais/sbc2025/f.cpp"
```

**No guia:** Seções [11.7](../../11-combinatoria-e-probabilidade/probabilidade.md) e [10.3](../../10-teoria-dos-numeros/modular.md).
