---
title: "Blackout 2"
description: "Editorial em português de Blackout 2, do AtCoder Beginner Contest 264, problema E."
problema: https://atcoder.jp/contests/abc264/tasks/abc264_e
---

# Blackout 2

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ cidades, $M$ usinas e $E$ linhas elétricas entre esses lugares. Uma cidade tem energia se alcança alguma usina pelas linhas. Acontecem $Q$ eventos, e cada um quebra uma linha para sempre. Depois de cada evento, diga quantas cidades têm energia.

**Limites:** $N, M \ge 1$, $N + M \le 2 \cdot 10^5$ e $1 \le Q \le E \le 5 \cdot 10^5$. Os eventos quebram linhas diferentes. Tempo de 3 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A DSU junta grupos com facilidade. Ela consegue separar?

??? dica "Dica 2"

    Todos os eventos são conhecidos desde o começo. E se você assistir ao filme de trás para frente?

??? dica "Dica 3"

    Faz diferença qual usina alcança a cidade?

## Solução

**Por que refazer a conta falha.** Uma busca depois de cada evento custa até $5 \cdot 10^5 \cdot 7 \cdot 10^5$ passos.

**De trás para frente.** Separar componentes é difícil, mas juntar é o que a **DSU** faz bem. Como todos os eventos são dados de uma vez, leia tudo e processe do último para o primeiro:

1. comece só com as linhas que **nunca** quebram. É a situação depois do último evento;
2. anote a resposta do evento $i$;
3. coloque de volta a linha que ele quebrou. É a situação depois do evento $i - 1$.

Guarde as respostas e imprima na ordem normal. Resolver as consultas fora da ordem em que chegam é uma técnica **offline**.

**Uma usina só.** Não importa qual usina alimenta a cidade. Troque todas por um único vértice 0. Uma cidade tem energia quando está no componente do 0, e a resposta é o tamanho desse componente menos 1.

<figure class="figura" markdown="span">
![Cidades 1, 2 e 3 e a usina U. A linha 1 liga 1 e 2, a linha 2 liga 2 e U, e a linha 3 liga U e 3.](../../assets/figuras/editoriais/problemas/abc264-e.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: quebram, em ordem, as linhas 2, 1 e 3"

    Todas as linhas quebram, então começamos sem nenhuma.

    | Evento | Componente da usina | Resposta | Linha que volta |
    |---:|---|---:|---|
    | 3º | U | 0 | 3, entre U e 3 |
    | 2º | U, 3 | 1 | 1, entre 1 e 2 |
    | 1º | U, 3 | 1 | 2, entre 2 e U |

    Na ordem normal: 1, 1, 0.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(E + N) \log N}$

**Memória:** $\bigO{N + E}$

</div>

Com união por tamanho e compressão de caminho, o logaritmo é quase constante na prática.

## Código

```cpp title="Blackout 2"
--8<-- "editoriais/problemas/abc264-e.cpp"
```

!!! cuidado "Erros comuns"

    -   Anotar a resposta depois de colocar a linha de volta. Ela seria a do evento anterior.

    -   Começar com todas as linhas, e não só com as que nunca quebram.

    -   Contar a usina como cidade.

    -   Contar cidades com energia somando os componentes de várias usinas, sem juntá-las antes.

**No guia:** [Seção 16.2](../../16-topicos-adicionais/offline.md) (técnicas offline) e [Seção 5.2](../../05-estruturas-de-dados/dsu.md) (DSU).

**Testes:** o caso oficial, 300 casos aleatórios contra uma busca depois de cada evento e dois casos grandes, um com $E = Q = 5 \cdot 10^5$ (0,12 s). Sem envio ao juiz.
