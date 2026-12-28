---
title: "Concat (maximize)"
description: "Editorial em português de Concat (maximize), do AtCoder Beginner Contest 471."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Concat (maximize)

<!-- editorial:abc471/f -->

## Enunciado resumido

São dadas $N$ strings de dígitos, que podem começar com zeros. Escolha exatamente $K$ delas, concatene-as na ordem que quiser e leia o resultado como um número decimal, sem os zeros à esquerda. Qual é o maior número possível? Uma string só de zeros vale $0$.

**Limites:** $1 \le K \le N \le 10^5$; cada string tem de $1$ a $10$ dígitos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Suponha primeiro que nenhuma string começa com zero. Quais $K$ você escolhe? Em que ordem as coloca?

??? dica "Dica 2"

    Com zeros à esquerda, quais strings perdem dígitos no resultado? Todas as escolhidas ou só algumas?

??? dica "Dica 3"

    Fixe a string que vem primeiro. O que dá para dizer das outras $K - 1$? E quantas opções realmente diferentes existem para a primeira?

## Solução

**Passo 1: a ordem, com o conjunto fixo.** Se as $K$ strings já estão escolhidas, todas as ordens dão o mesmo total de dígitos, contando os zeros da frente. Entre strings do mesmo tamanho, a maior como número é também a maior em ordem alfabética. É o problema clássico de concatenar para obter o maior número: $a$ vem antes de $b$ quando $ab > ba$. Os zeros à esquerda não atrapalham essa parte. A ordem alfabética comum não serve: ela poria `95` antes de `9`, mas $995 > 959$.

**Passo 2: o conjunto, sem zeros.** Se nenhuma string começa com zero, mais dígitos sempre é melhor. Pegamos as $K$ mais longas e, entre as de mesmo tamanho, as maiores. Chame essa lista ordenada de *ordem de prioridade*.

**Passo 3: onde os zeros atrapalham.** Com $K = 1$ e as strings `0001` e `5`, a mais longa vale $1$, e a resposta é $5$. Mas trocar tudo por strings sem zeros também falha: com `012`, `034`, `5` e $K = 2$, o melhor é $34012$. Usar o `5` na frente daria só $5034$.

A chave é que **só a primeira string perde zeros**. Nas outras, os zeros ficam no meio do número e contam como dígitos. (Se a primeira fosse toda de zeros, bastaria movê-la para o fim e o número cresceria, a menos que todas as escolhidas sejam zeros.)

!!! ideia "as $K - 1$ primeiras sempre entram"

    Fixe a primeira string $f$. As outras $K - 1$ contam por inteiro, então devem ser as de maior prioridade entre as que sobram: trocar uma delas por outra mais longa aumenta o número de dígitos, e por outra maior de mesmo tamanho aumenta o valor. Se $f$ está entre as $K - 1$ primeiras da ordem de prioridade, o conjunto são as $K$ primeiras. Senão, são as $K - 1$ primeiras e $f$. Nos dois casos, **as $K - 1$ primeiras entram, e só falta escolher uma string $r$**.

**Passo 4: poucos candidatos para $r$.** Testar todas as strings restantes custaria até $10^5$ concatenações de até $10^6$ dígitos. Mas compare duas candidatas com o mesmo tamanho e a mesma quantidade de zeros à esquerda. Trocar a menor pela maior, na mesma posição, mantém o número de dígitos do resultado e não diminui o valor. Isso vale até quando ela é a primeira, porque as duas perdem os mesmos zeros. Então basta testar, para cada par (tamanho, zeros à esquerda), a primeira que aparece na ordem de prioridade.

Um tamanho $t$ admite de $0$ a $t$ zeros. Somando $t + 1$ para $t$ de $1$ a $10$, são no máximo $65$ candidatas. Para cada uma, montamos o número e comparamos com o melhor: primeiro o tamanho sem os zeros à esquerda, depois a ordem alfabética.

!!! exemplo "Exemplo: quatro strings e $K = 2$"

    Com `0045`, `003`, `12` e `7`, a ordem de prioridade é a própria ordem em que foram escritas. A string `0045` sempre entra, e testamos as outras três:

    | $r$ | (tamanho, zeros) | concatenação | número |
    |---|---|---|---|
    | `003` | $(3, 2)$ | `0045003` | $45003$ |
    | `12` | $(2, 0)$ | `120045` | $120045$ |
    | `7` | $(1, 0)$ | `70045` | $70045$ |

    A resposta é $120045$. A candidata mais longa perdeu dois zeros da primeira string e ficou com um dígito a menos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{L N \log N + c L N}$

**Memória:** $\bigO{L N}$

</div>

Aqui, $L \le 10$ é o tamanho máximo de uma string e $c \le 65$ é o número de candidatas. O segundo termo é no máximo $6{,}5 \cdot 10^7$ cópias de caracteres.

## Código

```cpp title="Concat (maximize)"
--8<-- "editoriais/abc471/f.cpp"
```

## Sobre a implementação

A ordem de concatenação das $N$ strings é calculada uma vez só. Para montar cada número, percorremos essa ordem e pulamos as strings que não foram escolhidas. Assim não é preciso ordenar de novo a cada candidata.

!!! cuidado "Erros comuns"

    -   Escolher as $K$ de maior valor numérico. Com `9`, `8`, `07` e $K = 2$, o melhor é $907$, e não $98$: o zero no meio conta.

    -   Converter o resultado para inteiro. Ele pode ter $10^6$ dígitos.

    -   Imprimir uma linha vazia, ou vários zeros, quando todas as escolhidas são só de zeros. A saída deve ser `0`.

    -   Escrever o comparador com `>=`. O `sort` exige que ele devolva falso para elementos equivalentes, como `0` e `00`.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md), com o argumento de troca, e [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md), sobre comparadores.

**Testes:** os 3 exemplos oficiais, 6000 casos aleatórios com $N \le 6$ contra todas as escolhas e ordens e 2 casos com $N = 10^5$. Nestes, conferimos o número inteiro quando todas as strings são iguais e, no outro, só que a execução termina e o primeiro dígito está certo. Sem envio ao juiz.
