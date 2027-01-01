---
title: "Shiritori"
description: "Editorial em português de Shiritori, do AtCoder Beginner Contest 209, problema E."
problema: https://atcoder.jp/contests/abc209/tasks/abc209_e
---

# Shiritori

<!-- editorial:problema -->

## Enunciado resumido

Um dicionário tem $N$ palavras. Dois jogadores se alternam dizendo palavras dele, e cada palavra deve começar com as 3 últimas letras da anterior. Palavras podem se repetir, e quem não consegue jogar perde. Para cada palavra, diga quem vence se Takahashi começa com ela, ou se o jogo nunca acaba (`Draw`). Maiúsculas e minúsculas são diferentes.

**Limites:** $1 \le N \le 2 \cdot 10^5$ e palavras de 3 a 8 letras. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que da última palavra importa para o próximo jogador?

??? dica "Dica 2"

    Quem está em um trecho do qual nenhuma palavra sai já perdeu. Que trechos levam a esse?

??? dica "Dica 3"

    O jogo pode ter ciclos. Por que uma recursão com memorização não funciona? E começar do fim?

## Solução

**O grafo.** Só as 3 últimas letras importam. Cada trecho de 3 letras é um vértice, e cada palavra é uma aresta: sai das 3 primeiras letras e chega às 3 últimas. Jogar é andar por uma aresta. Quem está em um vértice sem saída perde.

<figure class="figura" markdown="span">
![Vértices abc, bcd e cda ligados pelas palavras abcd e bcda. cda não tem saída e perde; bcd vence; abc perde. ada tem uma aresta para si mesmo e empata.](../../assets/figuras/editoriais/problemas/abc209-e.svg){ .diagrama }
</figure>

**As regras.** Para quem vai jogar em um vértice:

- **vence** se alguma aresta leva o adversário a um vértice em que ele perde;
- **perde** se todas as arestas levam o adversário a um vértice em que ele vence. Isso inclui não ter aresta nenhuma;
- **empata** nos outros casos.

**Por que a recursão falha.** O grafo pode ter ciclos, e o resultado de um vértice dependeria dele mesmo.

**Começar do fim.** Os vértices sem saída têm resultado certo. A partir deles, ande pelas arestas ao contrário, com uma fila:

- se um vértice perde, todos os que chegam nele **vencem**;
- se um vértice vence, cada um que chega nele perde uma opção. Desconte 1 do contador de saídas. Quando o contador zera, todas as opções eram ruins, e o vértice **perde**.

Quem nunca recebe resultado é empate: o jogador sempre tem uma jogada que não o leva à derrota, mas não consegue forçar a vitória.

**A resposta.** Takahashi já disse a palavra $i$. Agora Aoki joga a partir das 3 últimas letras dela. Se Aoki perde ali, Takahashi vence.

!!! exemplo "Exemplo: `abcd`, `bcda` e `ada`"

    1. `cda` não tem saída: perde.
    2. `bcd` chega em `cda`: vence.
    3. `abc` só chega em `bcd`, e o contador zera: perde.
    4. `ada` só chega em si mesmo. Nunca recebe resultado: empate.

    | Palavra | Trecho final | Quem joga ali | Resposta |
    |---|---|---|---|
    | `abcd` | `bcd` | Aoki vence | `Aoki` |
    | `bcda` | `cda` | Aoki perde | `Takahashi` |
    | `ada` | `ada` | empate | `Draw` |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

O $\log N$ vem do `map` que numera os trechos.

## Código

```cpp title="Shiritori"
--8<-- "editoriais/problemas/abc209-e.cpp"
```

!!! cuidado "Erros comuns"

    -   Responder pelo trecho inicial da palavra. Ela já foi dita, e o jogo continua do final.

    -   Marcar como perdedor assim que uma opção é ruim. Todas precisam ser.

    -   Processar o mesmo vértice duas vezes. Ignore os que já têm resultado.

    -   Converter tudo para minúsculas.

**No guia:** [Seção 13.8](../../13-teoria-dos-jogos/minimax.md) (jogos com ciclos e retroanálise).

**Testes:** os 3 casos oficiais, 300 dicionários aleatórios contra uma simulação com número limitado de jogadas e um caso com $N = 2 \cdot 10^5$ (0,3 s). Sem envio ao juiz.
