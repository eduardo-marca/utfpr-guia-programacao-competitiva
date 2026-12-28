---
title: "Partition of a Binary String"
description: "Editorial em português de Partition of a Binary String, do Educational Codeforces Round 196."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Partition of a Binary String

<!-- editorial:cf2283/e -->

## Enunciado resumido

É dada uma string binária $s$ de tamanho $n$. Dividimos as posições de $1$ a $n$ em conjuntos não vazios. Dois elementos distintos $x$ e $y$ só podem ficar no mesmo conjunto se $s_x = s_y$ ou $\abs{x - y} = 1$.

O custo de um conjunto é o seu tamanho vezes o número de caracteres distintos nas suas posições, e o custo da partição é a soma dos custos. Calcule o maior custo possível e quantas partições o atingem, módulo $998244353$. A ordem dos conjuntos e a ordem dentro deles não importam.

**Limites:** até $500$ casos de teste; $1 \le n \le 5000$, *sem* limite para a soma dos $n$; tempo limite de 2 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quais são os formatos possíveis de um conjunto que tem os dois caracteres? Comece pelo tamanho máximo.

??? dica "Dica 2"

    Todo elemento em um conjunto misto vale $2$, e os outros valem $1$. Corte a string onde há dois caracteres iguais vizinhos. Quais posições podem estar em conjuntos mistos?

??? dica "Dica 3"

    Cada pedaço alternado é coberto por blocos de tamanho $2$ e $3$. E as posições que sobram, de quantos modos se agrupam?

## Solução

**Conjuntos mistos são pequenos.** Em um conjunto com os dois caracteres, cada posição com `0` precisa ser vizinha de cada posição com `1`. Uma posição tem só dois vizinhos, então há no máximo dois elementos de cada caractere. Dois de cada é impossível: $x$ e $y$ teriam que ser, ambos, vizinhos das mesmas duas posições. Restam dois formatos:

-   um **par** $\{i, i+1\}$ com caracteres diferentes;

-   um **trio** $\{i-1, i, i+1\}$ com `010` ou `101`.

Os dois são blocos de posições seguidas em que os caracteres se alternam.

**O custo máximo.** Cada elemento contribui com $2$ se está em um conjunto misto e com $1$ se não está. Logo, o custo é $n$ mais o número de elementos em conjuntos mistos. Corte a string em **trechos alternados maximais**, isto é, entre todo par de vizinhos iguais. Um bloco misto nunca atravessa um corte. Então:

-   em um trecho de tamanho $1$, a posição não pode estar em conjunto misto;

-   em um trecho de tamanho $L \ge 2$, *todas* podem, pois todo $L \ge 2$ é soma de parcelas $2$ e $3$.

O custo máximo é $n$ mais a soma dos tamanhos dos trechos com $L \ge 2$.

**Contagem.** Para atingir o máximo, cada trecho com $L \ge 2$ deve ser *todo* coberto por blocos de tamanho $2$ e $3$. Olhando para o último bloco, o número de modos é

$$
T_0 = 1, \qquad T_1 = 0, \qquad T_L = T_{L-2} + T_{L-3},
$$

com $T$ igual a zero em índice negativo. Sobram as posições dos trechos de tamanho $1$: $c_0$ delas com `0` e $c_1$ com `1`. Elas não se misturam, mas posições de mesmo caractere podem se agrupar *à vontade*, sem mudar o custo. O número de partições de um conjunto de $c$ elementos é o **número de Bell** $B_c$. As escolhas são independentes, e a resposta é

$$
B_{c_0} \cdot B_{c_1} \cdot \prod_{L \ge 2} T_L.
$$

**Números de Bell.** O triângulo de Bell usa só somas. Cada linha começa com o último valor da anterior, e cada elemento seguinte é a soma do que está à esquerda com o que está acima deste. O último valor da linha $c$ é $B_c$:

| $1$ |  |  |  | $B_1 = 1$ |
|---|---|---|---|---|
| $1$ | $2$ |  |  | $B_2 = 2$ |
| $2$ | $3$ | $5$ |  | $B_3 = 5$ |
| $5$ | $7$ | $10$ | $15$ | $B_4 = 15$ |

Até $5000$, são cerca de $1{,}25 \cdot 10^7$ somas, feitas uma única vez.

**Por que as ideias ingênuas falham.** Formar só pares não atinge o máximo: em `010`, um par e uma posição sozinha custam $5$, e o trio custa $6$. E uma DP que decide o conjunto de cada posição esbarra nos conjuntos de um caractere só, que podem juntar posições distantes. Separar as duas partes resolve isso.

!!! exemplo "Exemplo: primeiro caso do enunciado"

    Os trechos de `10001000` são

    `10`  $|$  `0`  $|$  `010`  $|$  `0`  $|$  `0`

    O custo máximo é $8 + 2 + 3 = 13$. Os trechos de tamanhos $2$ e $3$ têm $T_2 = T_3 = 1$ modo cada. As posições $3$, $7$ e $8$ sobram, todas com `0`, e podem ser agrupadas de $B_3 = 5$ modos. Resposta: `13 5`.

    Já `01010101` é um trecho só, com $T_8 = 4$: $2+2+2+2$ e as três ordens de $2 + 3 + 3$. O custo é $16$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2 + \textstyle\sum n}$

**Memória:** $\bigO{N}$

</div>

Aqui, $N = 5000$ é o maior $n$ possível. O termo $N^2$ é o do triângulo de Bell, calculado uma vez.

## Código

```cpp title="Partition of a Binary String"
--8<-- "editoriais/cf2283/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Recalcular os números de Bell em cada caso de teste. Com $500$ casos de tamanho $5000$, seriam mais de $6 \cdot 10^9$ somas.

    -   Contar as posições que sobram como conjuntos unitários. Elas podem ser agrupadas entre si, mesmo distantes.

    -   Usar um só número de Bell, $B_{c_0 + c_1}$. Um `0` e um `1` que sobraram não podem ficar juntos.

    -   Aplicar o módulo também ao custo. Só a contagem é modular.

**No guia:** [Seção 11.5](../../11-combinatoria-e-probabilidade/sequencias.md) (sequências notáveis), [Seção 11.1](../../11-combinatoria-e-probabilidade/principios.md) e [Seção 6.1](../../06-programacao-dinamica/fundamentos.md).

**Testes:** o exemplo oficial; todas as strings com $n \le 9$ contra a geração de todas as partições válidas; $500$ strings aleatórias com $n = 5000$, só para o tempo. Sem envio ao juiz.
