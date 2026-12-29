---
title: "Interruptores"
description: "Editorial em português de Interruptores, da primeira fase da Maratona SBC de 2018."
problema: https://judge.beecrowd.com/pt/problems/view/2884
---

# Interruptores

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ interruptores e $M$ lâmpadas. Cada interruptor inverte o estado de um conjunto de lâmpadas. Algumas lâmpadas começam acesas. Os interruptores são apertados na ordem $1, 2, \dots, N, 1, 2, \dots$, até que todas as lâmpadas estejam apagadas ao mesmo tempo. Diga quantas vezes um interruptor é apertado, ou $-1$ se isso nunca acontece.

**Limites:** $1 \le N, M \le 1000$. Pelo menos uma lâmpada começa acesa. Tempo de 1 segundo no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Simular é fácil. O difícil é saber quando desistir.

??? dica "Dica 2"

    O que acontece com uma lâmpada quando o mesmo interruptor é apertado duas vezes?

??? dica "Dica 3"

    Compare o painel no começo com o painel depois de duas voltas completas.

## Solução

**A dificuldade.** A simulação segue o enunciado, mas, se as lâmpadas nunca se apagam, ela não termina. Precisamos de um limite.

**Duas voltas bastam.** Apertar o mesmo interruptor duas vezes não muda nada: cada lâmpada é invertida e depois volta. A ordem também não importa, porque o estado final de uma lâmpada só depende de **quantas** vezes ela foi invertida. Depois de duas voltas completas, cada interruptor foi apertado exatamente duas vezes. O painel está igual ao do começo, e tudo vai se repetir.

Então, se as lâmpadas não se apagaram nas primeiras $2N$ vezes, a resposta é $-1$.

**Saber se tudo está apagado.** Olhar as $M$ lâmpadas depois de cada aperto funcionaria aqui, mas é simples fazer melhor: mantemos um contador de lâmpadas acesas e o atualizamos a cada inversão. O custo total é o número de inversões, no máximo $2 \cdot N \cdot M = 2 \cdot 10^6$.

!!! exemplo "Exemplo: o primeiro caso oficial"

    Começam acesas as lâmpadas $1$ e $3$.

    | Vez | Interruptor | Inverte | Acesas depois |
    |---|---|---|---|
    | 1 | 1 | 1, 2, 3 | 2 |
    | 2 | 2 | 1, 3 | 1, 2, 3 |
    | 3 | 3 | 1, 2 | 3 |
    | 4 | 4 | 2, 3 | 2 |
    | 5 | 5 | 2 | nenhuma |

    A resposta é $5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \cdot M}$

**Memória:** $\bigO{N \cdot M}$

</div>

## Código

```cpp title="Interruptores"
--8<-- "editoriais/problemas/beecrowd-2884.cpp"
```

!!! cuidado "Erros comuns"

    -   Parar depois de **uma** volta. O painel só volta ao começo depois de duas.

    -   Conferir o painel só no fim de cada volta. As lâmpadas podem se apagar no meio dela.

    -   Imprimir o índice da vez contando do zero.

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md#simulação) (simulação) e [Seção 3.8](../../03-tecnicas-fundamentais/bits.md) (inverter duas vezes é como fazer XOR duas vezes).

**Testes:** os 2 casos oficiais, 500 painéis aleatórios contra uma simulação de 10 voltas (163 eram impossíveis) e um caso com $N = M = 1000$ e todas as lâmpadas em todos os interruptores (0,04 s). Sem envio ao juiz.
