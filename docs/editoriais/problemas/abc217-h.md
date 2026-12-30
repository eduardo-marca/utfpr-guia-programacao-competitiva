---
title: "Snuketoon"
description: "Editorial em português de Snuketoon, do AtCoder Beginner Contest 217, problema H."
problema: https://atcoder.jp/contests/abc217/tasks/abc217_h
---

# Snuketoon

<!-- editorial:problema -->

## Enunciado resumido

Snuke está na posição 0 de uma reta no instante 0. A cada segundo, ele pode andar 1 para qualquer lado ou ficar parado. Há $N$ disparos, em instantes diferentes. No disparo $i$, no instante $T_i$, se Snuke está em $p$, ele sofre dano $\max(0, X_i - p)$ quando $D_i = 0$, ou $\max(0, p - X_i)$ quando $D_i = 1$. Qual é o menor dano total?

**Limites:** $1 \le N \le 2 \cdot 10^5$, $1 \le T_1 < T_2 < \dots < T_N \le 10^9$ e $|X_i| \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Seja $f_t(p)$ o menor dano para estar em $p$ no instante $t$. Desenhe $f$ depois de um ou dois disparos. Que forma ela tem?

??? dica "Dica 2"

    O que acontece com o desenho quando passa um segundo sem disparos? E em um disparo?

??? dica "Dica 3"

    A função é formada por pedaços de reta. Guarde só os pontos em que a inclinação muda, separando os da esquerda e os da direita do mínimo.

## Solução

**Por que a DP direta falha.** Uma tabela por instante e posição teria até $10^9$ instantes e bilhões de posições.

**A forma de $f$.** Seja $f_t(p)$ o menor dano para estar em $p$ no instante $t$. Essa função é **convexa** e formada por pedaços de reta: desce, fica plana no mínimo e sobe. As duas coisas que acontecem mantêm essa forma:

- **Passa um segundo.** Snuke pode vir de $p - 1$, $p$ ou $p + 1$, então $f$ vira o mínimo dos três. No desenho, a parte que desce anda 1 para a esquerda, e a que sobe, 1 para a direita.
- **Um disparo.** Soma-se uma função que é zero de um lado de $X$ e uma reta de inclinação 1 do outro.

!!! exemplo "Exemplo: o primeiro caso oficial, logo depois do segundo disparo"

    <figure class="figura" markdown="span">
    ![Gráfico de f: desce até a posição menos 1, fica em 2 até a posição 0 e sobe. Um segundo depois, a parte plana vai de menos 2 a 1.](../../assets/figuras/editoriais/problemas/abc217-h.svg){ .diagrama }
    </figure>

    No instante 3, o menor dano possível é 2, para quem está em $-1$ ou $0$. No instante 4, qualquer posição de $-2$ a $1$ serve.

    O disparo desse instante causa dano $6 - p$ para $p < 6$. Estar em 1 dá $2 + 5 = 7$, e nenhuma posição dá menos. É a resposta.

**Guardar só as mudanças.** Esta técnica se chama *slope trick*. Guardamos o valor mínimo e os pontos em que a inclinação muda de 1 em 1: os da esquerda do mínimo em uma fila de prioridade com o **maior** em cima, e os da direita em outra, com o **menor** em cima. Os dois topos são as pontas da parte plana.

**Um disparo com $D = 0$**, que soma $\max(0, X - p)$. Seja $R$ o primeiro ponto da direita:

1. O mínimo aumenta em $\max(0, X - R)$: se $X$ passa de $R$, nem a ponta direita da parte plana escapa do dano.
2. A inclinação de tudo à esquerda de $X$ diminui 1. Então $X$ é um novo ponto de mudança, e a parte plana passa a ser o pedaço seguinte à esquerda. Isso se faz colocando $X$ na fila da direita e passando o menor dela para a da esquerda.

O caso $D = 1$ é o espelho.

**O tempo que passa.** Todos os pontos da esquerda andam juntos, e os da direita também. Em vez de mexer em cada um, guardamos o valor como se fosse no instante 0. No instante $t$, o ponto real da esquerda é o guardado menos $t$, e o da direita, o guardado mais $t$.

**O começo.** No instante 0, só a posição 0 é possível. Isso equivale a paredes muito íngremes dos dois lados. Como cada disparo muda a inclinação em 1, $N + 1$ pontos em 0 de cada lado são suficientes: custaria sempre mais ficar fora do alcance do que o dano evitado.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Snuketoon"
--8<-- "editoriais/problemas/abc217-h.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer as paredes do começo. A função diria que Snuke pode estar em qualquer lugar no instante 0.

    -   Atualizar o mínimo depois de mexer nas filas. Ele usa o topo de antes.

    -   Confundir o valor guardado com o real. Ao passar um ponto de uma fila para a outra, o deslocamento muda de $+t$ para $-t$, uma diferença de $2t$.

    -   Usar `int`: o dano total chega a cerca de $4 \cdot 10^{14}$.

**No guia:** [Seção 6.10](../../06-programacao-dinamica/otimizacoes.md#slope-trick) (*slope trick*).

**Testes:** os 3 casos oficiais, 1200 casos aleatórios contra a DP por instante e posição e três casos com $N = 2 \cdot 10^5$, um deles com resposta conhecida (0,07 s). Sem envio ao juiz.
