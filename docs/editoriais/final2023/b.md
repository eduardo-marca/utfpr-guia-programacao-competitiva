---
title: "Blackboard Game"
description: "Editorial em português de Blackboard Game, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Blackboard Game

<!-- editorial:final2023/b -->

## Enunciado resumido

Há $3N$ números. Em cada rodada, Carlinhos marca um de vermelho, e depois Equalizer marca um de azul e apaga outro. No fim, Carlinhos vence se a soma dos vermelhos é diferente da soma dos azuis. Quem vence com jogo perfeito? **Limite:** $N \le 1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Resolva à mão o caso $N = 1$. Com que três números Equalizer vence?

??? dica "Dica 2"

    Pense em uma estratégia de resposta: o que Equalizer pode fazer com as cópias do valor que Carlinhos acabou de marcar?

??? dica "Dica 3"

    Escreva uma força bruta para $N$ pequeno e olhe quantas vezes cada valor aparece nos quadros em que Equalizer vence.

## Solução

**Quando Equalizer vence.** Se cada valor aparece um número de vezes múltiplo de $3$, ele responde sempre com o mesmo valor: marca uma cópia e apaga outra. As somas ficam iguais em todas as rodadas, e a propriedade se mantém.

**E nos outros casos?** Com três números, Equalizer só vence se os três são iguais: contra $a, b, b$ com $a \ne b$, Carlinhos escolhe $a$. Em geral, a resposta é que Carlinhos vence sempre que algum valor foge da regra. Uma força bruta com $N$ pequeno sugere isso em minutos. O teste resolve o jogo inteiro para todos os quadros com valores em $\{0, 1, 2, 4\}$ e $N \le 4$, e a regra vale em todos.

!!! nota "Observação"

    Aqui conferimos a regra, mas não a provamos para todo $N$. Na prova, é uma aposta razoável: uma condição simples, que a força bruta confirma em todos os casos pequenos.

!!! cuidado "Cuidado"

    Um valor que aparece $3$ vezes e outro que aparece $4$ não se compensam: a condição é sobre *cada* valor.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Blackboard Game"
--8<-- "editoriais/final2023/b.cpp"
```

**No guia:** [Seção 13.6](../../13-teoria-dos-jogos/estrategias.md).
