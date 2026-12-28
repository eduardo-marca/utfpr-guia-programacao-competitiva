---
title: "D///v///s///ble"
description: "Editorial em português de D///v///s///ble, do AtCoder Beginner Contest 487."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# D///v///s///ble

<!-- editorial:abc487/g -->

## Enunciado resumido

São dados $N$ pares $(A_i, B_i)$. Procuramos uma sequência $s_1, \ldots, s_L$ de inteiros positivos em que, para cada $i$, o valor $A_i$ apareça em pelo menos $B_i$ posições $k$ que sejam múltiplas de $A_i$. Qual é o menor tamanho $L$ possível?

**Limites:** $1 \le N \le 18$; $1 \le A_1 < \cdots < A_N \le 6 \cdot 10^5$; $1 \le B_i \le 10^9$; tempo limite de 3 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Cada posição guarda um valor só. Então o problema é *distribuir* as posições $1, \ldots, L$ entre os valores $A_i$. Quem pode ficar com quem?

??? dica "Dica 2"

    Fixe $L$. Se não existe distribuição, há um grupo de valores disputando posições de menos. Que condição garante que isso não acontece?

??? dica "Dica 3"

    $N \le 18$ permite olhar todos os subconjuntos. Para cada um, conte as posições que são múltiplas de *algum* dos seus elementos.

## Solução

**Passo 1: um emparelhamento.** Para um $L$ fixo, crie $B_i$ vagas para cada valor $A_i$. Uma posição $k \le L$ pode ocupar uma vaga de $A_i$ quando $A_i \mid k$. Queremos preencher todas as vagas com posições diferentes. As posições que sobram recebem um valor qualquer.

Se $L$ serve, $L + 1$ também serve: basta acrescentar uma posição. Dá para fazer busca binária em $L$, desde que saibamos testar um valor.

**Passo 2: teorema de Hall.** É possível preencher todas as vagas **se, e somente se**, todo grupo de vagas tem, somando as opções de todas elas, pelo menos tantas posições quanto vagas. As vagas de um mesmo $A_i$ têm as mesmas opções, então o pior grupo com alguma vaga de $A_i$ tem todas elas. Basta testar os subconjuntos $T$ de $\{1, \ldots, N\}$:

$$
\unicode{35}\{k \le L : A_i \mid k \text{ para algum } i \in T\}
\ \ge\ \sum_{i \in T} B_i.
$$

São $2^{18} = 262144$ condições. Os valores enormes de $B_i$ não importam mais.

**Passo 3: contar as posições.** Seja $z(T)$ o número de posições $k \le L$ que *não* são múltiplas de nenhum $A_i$ com $i \in T$. O lado esquerdo da condição é $L - z(T)$. Por inclusão-exclusão,

$$
z(T) = \sum_{U \subseteq T} (-1)^{\abs{U}}
\Floor{\frac{L}{\mmc(U)}},
$$

em que $\mmc(U)$ é o MMC dos $A_i$ com $i \in U$, e $\mmc(\emptyset) = 1$.

**Passo 4: todos os $T$ de uma vez.** Aplicar a fórmula a cada $T$ custa $3^N \approx 3{,}9 \cdot 10^8$ parcelas, e isso para cada passo da busca binária. Mas essa é uma *soma sobre subconjuntos*: processando um elemento por vez, calculamos $z$ para todos os $T$ em $N \cdot 2^N \approx 4{,}7 \cdot 10^6$ somas.

**Limite da busca.** Com $L = A_N \cdot \sum B_i$, cada $A_i$ sozinho já tem pelo menos $\sum B_i$ múltiplos, e todas as condições valem. Esse limite é no máximo $1{,}08 \cdot 10^{16}$, o que dá até $54$ testes e cerca de $2{,}5 \cdot 10^8$ operações muito simples.

**Por que a ideia ingênua falha.** Olhar cada valor isoladamente dá $L \ge \max_i A_i B_i$, mas isso ignora a disputa por posições, como mostra o exemplo. E montar o emparelhamento de fato é impossível, com até $1{,}8 \cdot 10^{10}$ vagas.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Os pares são $(2, 3)$, $(3, 2)$ e $(5, 1)$. Isoladamente, os valores pedem $L \ge 6$, $L \ge 6$ e $L \ge 5$. A tabela mostra as posições disponíveis para cada subconjunto:

    | Valores em $T$ | Vagas | Posições com $L = 7$ | Posições com $L = 8$ |
    |---|---|---|---|
    | $\{2\}$ | 3 | 3 | 4 |
    | $\{3\}$ | 2 | 2 | 2 |
    | $\{5\}$ | 1 | 1 | 1 |
    | $\{2, 3\}$ | 5 | **4** | 5 |
    | $\{2, 5\}$ | 4 | 4 | 5 |
    | $\{3, 5\}$ | 3 | 3 | 3 |
    | $\{2, 3, 5\}$ | 6 | **5** | 6 |

    Com $L = 7$, cada valor sozinho está satisfeito, mas $2$ e $3$ disputam a posição $6$: os múltiplos de algum deles são $2, 3, 4, 6$, e são necessárias $5$ posições. Pela fórmula, $\floor{7/2} + \floor{7/3} - \floor{7/6} = 3 + 2 - 1 = 4$. Com $L = 8$, todas as condições valem, e a resposta é $8$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \, 2^N \log(A_N \textstyle\sum B_i)}$

**Memória:** $\bigO{2^N}$

</div>

## Código

```cpp title="D///v///s///ble"
--8<-- "editoriais/abc487/g.cpp"
```

O vetor `livres` começa com as parcelas $\pm\floor{L/\mmc(U)}$ e termina com $z(T)$. Durante a soma, os valores nunca passam de $L$ em módulo. Cada resultado parcial é, a menos do sinal, uma contagem de posições: as múltiplas de alguns dos elementos e não múltiplas de outros.

!!! cuidado "Erros comuns"

    -   Exigir que a *quantidade* de $A_i$ na sequência seja múltipla de algo, ou que o valor seja múltiplo de $A_i$. Quem precisa ser múltipla de $A_i$ é a posição.

    -   Deixar o MMC estourar: com $18$ números de até $6 \cdot 10^5$ ele não cabe em $64$ bits. Quando passa do limite da busca, basta guardar limite $+\,1$, já que o quociente é $0$. O teste é feito com divisão, antes de multiplicar.

    -   Usar $\sum B_i$ como limite superior da busca. Ele só basta quando todas as posições servem para alguém.

**No guia:** [Seção 9.5.4](../../09-fluxo-e-emparelhamento/emparelhamento.md#hall) (teorema de Hall), [Seção 9.5](../../09-fluxo-e-emparelhamento/emparelhamento.md) (emparelhamento bipartido), [Seção 11.4](../../11-combinatoria-e-probabilidade/inclusao-exclusao.md), [Seção 6.9](../../06-programacao-dinamica/sos.md) e [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md).

**Testes:** os 2 exemplos oficiais e 3000 casos aleatórios com $N \le 5$ e valores pequenos, contra um emparelhamento construído posição por posição. Com $N = 18$ e valores máximos, o programa levou cerca de $0{,}2$ s na máquina de teste. Sem envio ao juiz.
