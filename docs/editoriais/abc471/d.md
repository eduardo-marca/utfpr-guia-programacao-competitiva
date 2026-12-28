---
title: "Chargers"
description: "Editorial em português de Chargers, do AtCoder Beginner Contest 471."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Chargers

<!-- editorial:abc471/d -->

## Enunciado resumido

Um carregador tem infinitas entradas, todas vazias no início. Enquanto está conectada, uma bateria ganha $1$ unidade de carga por unidade de tempo, até o máximo $V$. Processe $Q$ operações, em ordem crescente de tempo:

-   `1 t w`: no instante $t$, conecte uma bateria com carga $w$;

-   `2 t`: no instante $t$, retire a bateria mais carregada e imprima a carga dela, ou imprima $-1$ se não houver nenhuma.

**Limites:** $1 \le Q \le 3 \cdot 10^5$; $1 \le V \le 10^9$; $1 \le t \le 10^9$, com os $t$ estritamente crescentes; $0 \le w \le V$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Esqueça o limite $V$ por um momento. Se uma bateria tem mais carga que outra agora, isso pode mudar depois?

??? dica "Dica 2"

    Escreva a carga no instante $T$ de uma bateria conectada em $t$ com carga $w$. Que parte da fórmula depende só da bateria?

??? dica "Dica 3"

    Agora volte com o limite $V$. Ele atrapalha a escolha da mais carregada?

## Solução

**A ideia ingênua.** Guardar a carga atual de cada bateria obriga a atualizar todas a cada operação. São $\bigO{Q^2}$ atualizações, mais de $10^{10}$ com $Q$ máximo.

**Uma chave que não muda.** Sem o limite, a bateria conectada em $t$ com carga $w$ tem, no instante $T$, carga

$$
w + (T - t) = T - (t - w).
$$

O número $t - w$ depende só da bateria. Ele é o instante em que ela estaria com carga $0$, se viesse carregando desde antes. Como $T$ é o mesmo para todas, **a mais carregada é a de menor $t - w$**, em qualquer instante.

**O limite não atrapalha.** A carga real é $\min(V, \, T - (t - w))$. Aplicar o mínimo com $V$ não inverte a ordem entre duas baterias, só pode criar empates em $V$. Então a de menor $t - w$ ainda tem a maior carga. No empate, tanto faz qual sai: as cheias que ficam continuam cheias, e as respostas seguintes não mudam.

Basta uma fila de prioridade que entrega o menor valor. A operação do tipo $1$ insere $t - w$. A do tipo $2$ retira o menor valor $x$ e imprime $\min(V, T - x)$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado, com $V = 100$"

    | operação | chaves na fila depois | saída |
    |---|---|---|
    | `1 15 60` | $-45$ |  |
    | `1 25 80` | $-55, -45$ |  |
    | `2 30` | $-45$ | $30 - (-55) = 85$ |
    | `1 45 0` | $-45, 45$ |  |
    | `2 60` | $45$ | $\min(100, \, 60 + 45) = 100$ |
    | `2 70` | vazia | $70 - 45 = 25$ |
    | `2 80` | vazia | $-1$ |

<div class="complexidade" markdown>

**Tempo:** $\bigO{Q \log Q}$

**Memória:** $\bigO{Q}$

</div>

## Código

```cpp title="Chargers"
--8<-- "editoriais/abc471/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Ordenar pela carga $w$ no momento da conexão. Uma bateria que entrou antes, com menos carga, pode estar na frente.

    -   Esquecer que a `priority_queue` entrega o *maior* valor. Use `greater<>` ou guarde $w - t$.

    -   Esquecer o mínimo com $V$ na hora de imprimir.

    -   Supor que as chaves são positivas. A diferença $t - w$ pode ser negativa.

**No guia:** [Seção 2.4](../../02-cpp-e-stl/adaptadores.md), sobre a `priority_queue` e como invertê-la.

**Testes:** os 2 exemplos oficiais, 5000 casos aleatórios contra a simulação unidade por unidade de tempo e 1 caso com $Q = 3 \cdot 10^5$. Sem envio ao juiz.
