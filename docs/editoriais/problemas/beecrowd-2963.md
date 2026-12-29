---
title: "Bobo da Corte"
description: "Editorial em português de Bobo da Corte, da primeira fase da Maratona SBC de 2019."
problema: https://judge.beecrowd.com/pt/problems/view/2963
---

# Bobo da Corte

<!-- editorial:problema -->

## Enunciado resumido

Uma eleição tem $N$ candidatos, e vence quem recebe mais votos. Se houver empate, vence quem se inscreveu primeiro. Os votos são dados na ordem de inscrição, e Carlos foi o primeiro a se inscrever. Imprima `S` se ele venceu e `N` se não venceu.

**Limites:** $2 \le N \le 10^4$. Cada candidato tem pelo menos $1$ voto, e a soma dos votos é no máximo $10^5$. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A resposta é só sobre o Carlos. Você precisa saber quem venceu ou basta saber se ele venceu?

??? dica "Dica 2"

    Escreva a condição ao contrário: o que precisa acontecer para o Carlos **perder**? O que o empate muda, sabendo que ele foi o primeiro a se inscrever?

## Solução

Seja $v_1$ a quantidade de votos do Carlos. Ele perde em um único caso: quando alguém tem **mais** votos do que ele. Se o maior número de votos for igual a $v_1$, há empate, e o empate favorece quem se inscreveu antes. Ninguém se inscreveu antes do Carlos.

Então a pergunta vira uma comparação simples:

$$
\text{Carlos vence} \iff v_i \le v_1 \text{ para todo } i.
$$

Basta ler $v_1$, percorrer os outros votos e anotar se algum é maior. Nem é preciso guardar o vetor.

**Onde a ideia ingênua falha.** É comum procurar a posição do maior voto e testar se ela é a primeira. Isso funciona só se a busca guardar a **primeira** posição do máximo. Quem atualiza com `>=` no lugar de `>` fica com a última e erra todos os empates. O mesmo acontece ao ordenar os votos: depois de ordenar, não se sabe mais quem era o Carlos.

!!! exemplo "Exemplo: três votações pequenas"

    | Votos | Maior voto dos outros | Comparação | Resposta |
    |---|---|---|---|
    | $1000, 1000, 1000$ | $1000$ | $1000 \le 1000$, empate | `S` |
    | $1, 2, 3, 4, 5$ | $5$ | $5 > 1$ | `N` |
    | $4, 2, 4, 3$ | $4$ | $4 \le 4$, empate | `S` |

    As duas primeiras são os exemplos da prova.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Bobo da Corte"
--8<-- "editoriais/problemas/beecrowd-2963.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `>=` na comparação e dar a vitória a quem empatou com o Carlos.

    -   Imprimir `s` minúsculo ou `SIM`. A saída é um único caractere maiúsculo.

    -   Parar de ler no primeiro voto maior. Aqui não faz diferença, mas em problemas com vários casos de teste o resto da entrada vira lixo para o próximo caso.

**No guia:** [Seção 1.3](../../01-introducao/juizes.md) (vereditos do juiz e erros de saída) e [Seção 1.4](../../01-introducao/lendo-problema.md) (como ler um enunciado).

**Testes:** os 2 exemplos oficiais e 300 votações aleatórias contra a definição (primeira posição do máximo), com muitos empates. Sem envio ao juiz.
