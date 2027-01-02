---
title: "String Formation"
description: "Editorial em português de String Formation, do AtCoder Beginner Contest 158, problema D."
problema: https://atcoder.jp/contests/abc158/tasks/abc158_d
---

# String Formation

<!-- editorial:problema -->

## Enunciado resumido

Uma string $S$ passa por $Q$ operações. Cada uma inverte a string ou acrescenta uma letra no começo ou no fim. Imprima a string final.

**Limites:** $1 \le |S| \le 10^5$ e $1 \le Q \le 2 \cdot 10^5$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quanto custa inverter a string de verdade a cada operação?

??? dica "Dica 2"

    Inverter duas vezes seguidas não muda nada. O que basta lembrar sobre as inversões?

??? dica "Dica 3"

    Se a string está invertida só "no papel", de que lado uma letra nova deve entrar?

## Solução

**Por que simular é lento.** Inverter custa o tamanho da string. Com $2 \cdot 10^5$ operações sobre $10^5$ letras, são $2 \cdot 10^{10}$ passos. Inserir no começo de uma `string` também é caro, porque empurra todas as outras letras.

**Inverter sem mexer em nada.** Em vez de virar as letras, mude o sentido em que você lê. Guarde uma variável `invertida` e, a cada operação do tipo 1, troque o valor dela. Custa um passo.

**Onde a letra entra.** Se a leitura está invertida, o começo da string real é o fim da que está guardada:

| Pedido | Não invertida | Invertida |
|---|---|---|
| no começo | na frente | atrás |
| no fim | atrás | na frente |

A letra vai na frente quando exatamente uma das duas coisas é verdade: o pedido é no começo ou a string está invertida. Em C++, isso é `no_comeco != invertida`.

**A estrutura.** O `deque` insere nas duas pontas em tempo constante. No fim, se `invertida` for verdadeiro, inverta uma única vez.

<figure class="figura" markdown="span">
![Deque com as letras c, p, a. Lido da esquerda para a direita, é a string sem inversão; da direita para a esquerda, a string invertida.](../../assets/figuras/editoriais/problemas/abc158-d.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: o primeiro caso oficial, que começa com `a`"

    | Operação | `invertida` | Deque | String real |
    |---|---|---|---|
    | `p` no começo | não | `pa` | `pa` |
    | inverter | sim | `pa` | `ap` |
    | `c` no fim | sim | `cpa` | `apc` |
    | inverter | não | `cpa` | `cpa` |

    A resposta é `cpa`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{|S| + Q}$

**Memória:** $\bigO{|S| + Q}$

</div>

## Código

```cpp title="String Formation"
--8<-- "editoriais/problemas/abc158-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer a inversão final.

    -   Ler $F$ e $C$ também nas operações do tipo 1, que só têm um número.

    -   Inserir com `s = c + s`, que copia a string inteira a cada vez.

**No guia:** [Seção 2.4](../../02-cpp-e-stl/sequenciais.md) (contêineres sequenciais).

**Testes:** os 3 casos oficiais, 300 sequências aleatórias contra a simulação direta e um caso com $|S| = 10^5$ e $Q = 2 \cdot 10^5$ (0,02 s). Sem envio ao juiz.
