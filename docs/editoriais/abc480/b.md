---
title: "Invalid Vote"
description: "Editorial em português de Invalid Vote, do AtCoder Beginner Contest 480."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Invalid Vote

<!-- editorial:abc480/b -->

## Enunciado resumido

Uma eleição tem $N$ candidatos, com nomes distintos $S_1, \ldots, S_N$, e $M$ votos escritos $T_1, \ldots, T_M$. Cada voto é apurado assim:

-   se algum candidato se chama exatamente $T_j$, o voto é dele;

-   senão, se existe *exatamente um* candidato cujo nome se obtém trocando $1$ letra de $T_j$ por outra, o voto é dele;

-   senão, o voto é anulado.

Imprima quantos votos cada candidato recebeu.

**Limites:** $1 \le N, M \le 100$; todas as strings têm de $1$ a $10$ letras minúsculas.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quando é que trocar uma letra de $T_j$ produz $S_i$? O que isso exige dos tamanhos das duas strings?

??? dica "Dica 2"

    Para cada voto, conte em quantas posições ele difere de cada nome. O que significam os valores $0$ e $1$?

??? dica "Dica 3"

    Só decida o voto depois de olhar todos os candidatos.

## Solução

**Observação 1: trocar não muda o tamanho.** Não se pode inserir nem apagar letras. Se $S_i$ e $T_j$ têm tamanhos diferentes, o candidato $i$ não tem relação com o voto.

**Observação 2: basta contar as diferenças.** Para strings do mesmo tamanho, seja $d$ o número de posições em que elas diferem. Os nomes são iguais quando $d = 0$, e uma troca basta quando $d = 1$. Com $d \ge 2$, uma troca não resolve.

Para cada voto, percorremos todos os candidatos e guardamos duas informações: quem tem $d = 0$, se alguém tiver, e quantos têm $d = 1$. Depois do laço, aplicamos as regras na ordem do enunciado. Como os nomes são distintos, no máximo um candidato tem $d = 0$.

**Por que não decidir dentro do laço.** Ao achar um nome com $d = 1$, ainda não sabemos se mais adiante há outro, o que anularia o voto, ou o nome exato, que tem prioridade. Só o conjunto completo dá a resposta.

São no máximo $100 \cdot 100 \cdot 10 = 10^5$ comparações de letras.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Os candidatos são `takahashi`, `aoki`, `sato`, `kato` e `kano`.

    | **Voto** | **$d = 0$** | **$d = 1$** | **Resultado** |
    |---|---|---|---|
    | `aoki` (duas vezes) | `aoki` | — | `aoki` |
    | `takanashi` | — | `takahashi` | `takahashi` |
    | `sano` | — | `sato`, `kano` | anulado |
    | `atcoder` | — | — | anulado |
    | `chokudai` | — | — | anulado |
    | `kato` | `kato` | `sato`, `kano` | `kato` |
    | `yato` | — | `sato`, `kato` | anulado |

    O voto `kato` mostra a prioridade do nome exato: dois outros candidatos estão a uma letra de distância, e mesmo assim ele é válido.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N M L}$

**Memória:** $\bigO{N L}$

</div>

Aqui, $L$ é o maior tamanho de uma string.

## Código

```cpp title="Invalid Vote"
--8<-- "editoriais/abc480/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Comparar strings de tamanhos diferentes. Com `a` e `aa`, comparar só o começo daria $d = 0$, e percorrer até o tamanho da maior acessaria posições inválidas.

    -   Dar o voto ao primeiro candidato com $d = 1$, sem verificar se há outro.

    -   Anular o voto com nome exato porque existem outros nomes parecidos.

**No guia:** [Seção 14.1](../../14-strings/fundamentos.md).

**Testes:** os 2 exemplos oficiais e 5000 casos aleatórios contra a definição ao pé da letra, que troca cada letra do voto por todas as outras. Sem envio ao juiz.
