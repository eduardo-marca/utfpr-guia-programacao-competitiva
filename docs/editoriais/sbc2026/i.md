---
title: "Porquinho-da-Índia"
description: "Editorial em português de Porquinho-da-Índia, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Porquinho-da-Índia

<!-- editorial:sbc2026/i -->

## Enunciado resumido

Uma festa tem $N$ convites, cada um para um amigo $k_i$ (de $1$ a $F$) e seu grupo de $p_i$ pessoas. A resposta de cada um é `A` $a$ $t$ (vem no minuto $a$ e fica $t$ minutos), `D` (não vem) ou `T` $x$ (vem se e somente se o amigo $x$ vier, no mesmo horário dele). Quem depende de alguém que recusou, de um não convidado ou de um ciclo não vem. As cadeiras de quem sai servem a quem chega no mesmo minuto. Quantas cadeiras são necessárias? **Limites:** $F, a, t \le 10^9$; $N, p_i \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Seguir as dependências a partir de cada amigo obriga a tratar ciclos e recusas. E se você partir de quem com certeza vem?

??? dica "Dica 2"

    Com os horários conhecidos, cada grupo gera uma chegada e uma saída. Em que ordem processá-las quando o minuto é o mesmo?

## Solução

**Resolva de trás para a frente.** Seguir as dependências a partir de cada amigo obriga a tratar ciclos, recusas e não convidados, e sem memorização é quadrático numa cadeia longa. Inverta as arestas: guarde, para cada amigo, *quem depende dele*, e faça uma BFS a partir dos que aceitaram, copiando o horário. Quem não for alcançado não vem, e os três casos especiais desaparecem.

**Varredura.** Cada grupo presente gera dois eventos, $(a, +p)$ e $(a + t, -p)$. Ordenados por minuto, a maior soma parcial é a resposta. No empate, as saídas vêm antes, e a ordem natural dos pares já faz isso, porque $-p < +p$.

**Limites.** Como $F$ vai a $10^9$, um `map` leva o amigo ao seu convite. A soma de pessoas chega a $10^{10}$ e o minuto de saída, a $2 \cdot 10^9$: `long long` nos dois.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Porquinho-da-Índia"
--8<-- "editoriais/sbc2026/i.cpp"
```

**No guia:** Seções [7.2](../../07-grafos/bfs.md) e [16.2](../../16-topicos-adicionais/offline.md).
