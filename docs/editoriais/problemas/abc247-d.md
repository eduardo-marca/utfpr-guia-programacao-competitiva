---
title: "Cylinder"
description: "Editorial em português de Cylinder, do AtCoder Beginner Contest 247, problema D."
problema: https://atcoder.jp/contests/abc247/tasks/abc247_d
---

# Cylinder

<!-- editorial:problema -->

## Enunciado resumido

Um tubo começa vazio. Cada operação coloca $c$ bolas com o número $x$ na ponta direita ou retira as $c$ bolas mais à esquerda. A cada retirada, imprima a soma dos números das bolas que saíram.

**Limites:** $1 \le Q \le 2 \cdot 10^5$, $0 \le x \le 10^9$ e $1 \le c \le 10^9$. Nunca se retiram mais bolas do que há. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quem entra primeiro sai primeiro. Qual estrutura faz isso?

??? dica "Dica 2"

    Quantas bolas pode haver no tubo? É preciso guardar uma por uma?

??? dica "Dica 3"

    Se uma retirada pega só parte de um grupo de bolas iguais, o que sobra na frente?

## Solução

**Por que guardar cada bola falha.** Uma única operação pode colocar $10^9$ bolas. Não há memória nem tempo para isso.

**Guardar grupos.** As bolas que entram juntas têm o mesmo número e continuam vizinhas. Basta guardar o par (número, quantidade). O tubo é uma fila: entra por um lado, sai pelo outro.

**Retirar $c$ bolas.** Olhe o grupo da frente, com `quantas` bolas de número $x$:

1. tire `min(c, quantas)` bolas e some essa quantidade vezes $x$;
2. desconte do pedido e do grupo;
3. se o grupo acabou, remova-o da fila. Se ainda falta tirar, repita com o próximo.

<figure class="figura" markdown="span">
![Fila com um grupo de 1 bola de número 2 e um de 4 bolas de número 3. A retirada de 3 bolas leva o primeiro grupo e 2 bolas do segundo; sobram 2 bolas de número 3.](../../assets/figuras/editoriais/problemas/abc247-d.svg){ .diagrama }
</figure>

**Por que é rápido.** Uma retirada pode passar por muitos grupos, mas cada grupo sai da fila uma vez só. Em cada retirada, no máximo um grupo é olhado sem ser removido. No total, são no máximo $2Q$ passos.

!!! exemplo "Exemplo: o primeiro caso oficial"

    | Operação | Fila depois, como quantidade × (número) | Saída |
    |---|---|---:|
    | coloca 3 bolas 2 | 3 × (2) | |
    | retira 2 | 1 × (2) | 4 |
    | coloca 4 bolas 3 | 1 × (2), 4 × (3) | |
    | retira 3 | 2 × (3) | 2 + 6 = 8 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{Q}$

**Memória:** $\bigO{Q}$

</div>

A maior soma de uma retirada é $10^9 \cdot 10^9 = 10^{18}$, que cabe em `long long`.

## Código

```cpp title="Cylinder"
--8<-- "editoriais/problemas/abc247-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int` na soma ou na multiplicação.

    -   Copiar o grupo da frente (`auto [x, quantas] = ...`, sem `&`) e descontar da cópia. A fila não muda.

    -   Remover o grupo da frente mesmo quando sobraram bolas nele.

**No guia:** [Seção 2.4](../../02-cpp-e-stl/adaptadores.md) (pilha, fila e fila de prioridade).

**Testes:** os 3 casos oficiais, 300 sequências aleatórias contra a fila bola por bola e dois casos com $Q = 2 \cdot 10^5$ (0,04 s). Sem envio ao juiz.
